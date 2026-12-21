#!/usr/bin/env python3
"""Split stale targets with Splat, write each target's link script and print the build graph.

The link scripts go into ``build/ld``. The graph goes to stdout, one tab-separated row per line:

``dep PATH``                     a file the graph depends on, relative to the repository
``target ID SHA1 BINARY SCRIPT DISC``
                                 an image, its retail SHA-1, its payload, its link script and the
                                 disc entries it fills (``BIN/..EMI#SLOT``, or a file), space separated
``d NAME SOURCE ASM_DIR``        compile the draft SOURCE (it holds a NON_MATCHING function)
                                 to the object NAME, for the progress report
``c NAME SOURCE ASM_DIR``        compile SOURCE to the object NAME
``s NAME SOURCE``                assemble SOURCE
``b NAME SOURCE``                wrap the binary SOURCE
``m PATH``                       a symbol map the image's names may come from

Rows after a ``target`` row belong to it, in link order. The ``dep`` and ``d`` rows come first.

A successful run records a cache in ``build/split-cache.json`` keyed on every input the graph
reads (see ``_global_key`` and ``_target_key``). A later run whose keys still match, and whose
generated files still hash as recorded, replays the cached rows for each unchanged target and
only re-splits the targets an input change actually touches. Any doubt -- a missing or corrupt
cache, a format mismatch, a deleted input or output, an unreadable file -- falls back to the
full computation below, which writes the same files the cache would have replayed.
"""

from __future__ import annotations

import hashlib
import json
import os
import re
import shutil
import stat
import sys
from concurrent.futures import ProcessPoolExecutor
from dataclasses import dataclass
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.io import repo_layout, write_atomic
from bof3.core.paths import BUILD, CONFIG, SPLIT_ASM
from bof3.link import graph, symbols
from bof3.link.inputs import write_if_changed
from bof3.resolve import TargetManifest, load_target_manifests
from bof3.resolve.manifests import load_target_manifest
from bof3.status.claims import DRAFT_BYTES
from bof3.status.claims import _closure as _include_closure
from harness.link_script import prepare_link
from harness.splat import (
    SPLAT_STAMP,
    splat_output_current,
    split_target,
    split_tool_versions,
)


def _available_cpus() -> int:
    """Return the CPUs this process may run on."""
    count = os.cpu_count() or 1
    try:
        return max(1, min(count, len(os.sched_getaffinity(0))))
    except (AttributeError, OSError):
        return count


#: Bounded so a split leaves cores free for the rest of the build.
WORKERS = max(1, min(16, _available_cpus()))

#: The files under ``config/`` that decide the graph: a target's layout and manifest, and the two
#: tables its link script resolves names against. The rest of ``config/`` is bookkeeping (address names), the disc manifest or the SDK unit list, and none of it decides a row.
GRAPH_CONFIG = frozenset({"splat.yaml", "target.toml", "link.toml"})

#: Bump when the cache schema or the meaning of a key component changes; a mismatch is a miss.
CACHE_FORMAT = 2
CACHE_PATH = f"{BUILD}/split-cache.json"
#: Tool trees whose Python decides the graph. Only ``tools/build/split.py`` itself from ``tools/build/`` runs here;
#: sibling tools (native, objdiff, disc, port_manifest, etc.) do not affect the split graph.
_TOOL_DIRS = ("tools/bof3", "tools/harness")
_TOOL_FILES = ("tools/build/split.py",)

#: A cached relative path: plain repository filenames only, never ``..`` or a leading ``/``.
#: Stricter than the paths this tool writes, so a foreign cache entry simply misses.
_SAFE_REL = re.compile(r"\A[A-Za-z0-9_./+@-]+\Z")


def _safe_rel(rel: str) -> bool:
    """Return True when a cached path cannot escape the repository root."""
    return bool(_SAFE_REL.match(rel)) and ".." not in rel.split("/")


def ensure_payload(root: Path, manifest: TargetManifest) -> Path:
    """Return the target's generated binary, deriving it from the disc when missing."""
    binary = root / manifest.binary
    if binary.is_file():
        return binary
    if manifest.type == "executable":
        source = root / BUILD / "disc" / manifest.disc_id
    else:
        _, family, archive, slot = manifest.id.value.split("/")
        source = (
            root
            / BUILD
            / "disc"
            / "BIN"
            / family.upper()
            / archive.upper()
            / f"{int(slot)}.bin"
        )
    if not source.is_file():
        raise RuntimeError(f"missing retail payload {source}; run tools/setup.sh")
    binary.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source, binary)
    return binary


@dataclass(frozen=True, slots=True)
class Done:
    """One target's split result."""

    re_split: int = 0
    error: str | None = None
    #: The target's graph rows.
    rows: tuple[str, ...] = ()
    #: Sources outside ``config`` that the target's link script depends on.
    sources: tuple[str, ...] = ()
    #: Source files the computation read beyond the target's folder listing (cache bookkeeping).
    inputs: tuple[str, ...] = ()


def split_one(job: tuple[str, str]) -> Done:
    """Split one target in a worker and describe its graph."""
    root_s, target = job
    root = Path(root_s)
    manifest = load_target_manifest(
        root / CONFIG / target / "target.toml", root=root, target=target
    )
    ensure_payload(root, manifest)
    linker = root / SPLIT_ASM / target / "linker.ld"
    re_split = 0
    if not splat_output_current(root, target) or not linker.is_file():
        result = split_target(root, manifest.splat)
        if result.returncode:
            return Done(error=result.stdout + result.stderr)
        re_split = 1
    prepared = prepare_link(root, target)
    flat = target.replace("/", "+")
    script = Path(BUILD) / "ld" / f"{flat}.ld"
    write_if_changed(root / script, graph.link_script(root, prepared.text))
    sha1 = re.search(
        r"^sha1:\s*(\w+)", (root / manifest.splat).read_text(), re.MULTILINE
    )
    if sha1 is None:
        return Done(error=f"{manifest.splat}: no sha1")
    disc = " ".join([manifest.disc_id, *(copy.disc_id for copy in manifest.copies)])
    head = "\t".join(
        ("target", target, sha1[1], manifest.binary, script.as_posix(), disc)
    )
    body = ("\t".join(row) for row in graph.rows(root, target, prepared.objects))
    maps = tuple(symbols.link_map(owner) for owner in symbols.link_owners(root, target))
    write_if_changed(
        root / BUILD / "ld" / f"{flat}.maps", "".join(f"{m}\n" for m in maps)
    )
    sources = tuple(path.relative_to(root).as_posix() for path in prepared.sources)
    rows = (head, *(f"m\t{m}" for m in maps), *body)
    return Done(
        re_split,
        rows=rows,
        sources=sources,
        inputs=_extra_inputs(root, manifest, rows),
    )


def graph_inputs(root: Path, sources: set[str]) -> list[str]:
    """List the files a graph depends on: the config, the Python that wrote it, and ``sources``."""
    files = {
        path.relative_to(root).as_posix()
        for path in (root / CONFIG).rglob("*")
        if path.is_file()
        and (path.name in GRAPH_CONFIG or path.parent.name == "symbols")
    }
    for module in list(sys.modules.values()):
        path = getattr(module, "__file__", None)
        if path and Path(path).is_relative_to(root / "tools"):
            files.add(Path(path).relative_to(root).as_posix())
    files.add(Path(__file__).resolve().relative_to(root).as_posix())
    # The locked splat, spimdisasm and rabbitizer decide the split; an upgrade configures CMake again.
    files.add("uv.lock")
    return sorted(files | sources)


def run_jobs(jobs: list[tuple[str, str]]) -> list[Done]:
    """Split the jobs, in parallel when there are several."""
    if len(jobs) == 1:
        return [split_one(jobs[0])]
    workers = max(1, min(WORKERS, _available_cpus()))
    with ProcessPoolExecutor(max_workers=workers) as pool:
        return list(pool.map(split_one, jobs, chunksize=8))


def draft_rows(root: Path, rows: list[str]) -> list[str]:
    """Return a ``d`` row for each compiled source that holds a draft function."""
    result = []
    for row in rows:
        fields = row.split("\t")
        if fields[0] == "c" and DRAFT_BYTES.search((root / fields[2]).read_bytes()):
            name = graph.source_object(Path(fields[2]).relative_to("src"), draft=True)
            result.append("\t".join(("d", name, fields[2], fields[3])))
    return result


class _Digests:
    """Memoized content hashes, keyed on each file's size and mtime so a rewrite rehashes."""

    def __init__(self) -> None:
        self._memo: dict[str, tuple[tuple[int, int], str]] = {}

    def get(self, root: Path, rel: str) -> str | None:
        """Return the SHA-256 of ``rel`` under ``root``, or None when it is not a file."""
        path = f"{root}/{rel}"
        try:
            info = os.stat(path)
        except OSError:
            return None
        if not stat.S_ISREG(info.st_mode):
            return None
        stamp = (info.st_size, info.st_mtime_ns)
        memo = self._memo.get(rel)
        if memo is not None and memo[0] == stamp:
            return memo[1]
        try:
            with open(path, "rb") as stream:
                digest = hashlib.sha256(stream.read()).hexdigest()
        except OSError:
            return None
        self._memo[rel] = (stamp, digest)
        return digest


def _feed(digest: hashlib._Hash, label: str, value: str | None) -> None:
    """Fold one ``label``/value pair into a running hash; a missing file hashes as absent."""
    digest.update(label.encode())
    digest.update(b"\0")
    digest.update((value if value is not None else "<missing>").encode())
    digest.update(b"\n")


def _global_key(root: Path, digests: _Digests) -> str:
    """Hash of everything that decides every target's rows at once.

    The tool sources, the locked splitter versions, ``uv.lock``, ``config/link.toml``, every
    header a source can include (its marker claims follow quoted includes), and the hand
    assembly whose presence picks an ``ASM_DIR``. A header or tool edit therefore recomputes
    each target, through the same per-target path a config edit takes; no Splat re-split
    follows unless the Splat stamp itself also went stale.
    """
    digest = hashlib.sha256()
    _feed(digest, "format", str(CACHE_FORMAT))
    _feed(digest, "root", str(root))
    _feed(digest, "python", sys.version)
    _feed(digest, "split-tools", split_tool_versions())
    try:
        import yaml

        _feed(digest, "yaml", yaml.__version__)
    except ImportError:
        _feed(digest, "yaml", "<missing>")
    for base in _TOOL_DIRS:
        directory = root / base
        if not directory.is_dir():
            _feed(digest, f"{base}/", "<missing>")
            continue
        for path in sorted(directory.rglob("*.py")):
            rel = path.relative_to(root).as_posix()
            _feed(digest, rel, digests.get(root, rel))
    for rel in _TOOL_FILES:
        _feed(digest, rel, digests.get(root, rel))
    _feed(digest, "uv.lock", digests.get(root, "uv.lock"))
    _feed(digest, "config/link.toml", digests.get(root, "config/link.toml"))
    headers: set[str] = set()
    for base, pattern in (("include", "*"), ("src", "*.h")):
        directory = root / base
        if directory.is_dir():
            headers.update(
                path.relative_to(root).as_posix()
                for path in directory.rglob(pattern)
                if path.is_file()
            )
    for rel in sorted(headers):
        _feed(digest, rel, digests.get(root, rel))
    asm = root / "asm"
    if asm.is_dir():
        for path in sorted(asm.rglob("*.s")):
            if path.parent.name == "hand":
                rel = path.relative_to(root).as_posix()
                _feed(digest, rel, digests.get(root, rel))
    return digest.hexdigest()


def _symbols_key(root: Path, digests: _Digests, global_key: str) -> str:
    """Hash of the symbol tables and layout set ``symbols.generate`` reads."""
    digest = hashlib.sha256()
    _feed(digest, "global", global_key)
    for target in symbols.splat_targets(root):
        _feed(digest, f"target:{target}", target)
    symbols_dir = root / CONFIG / "symbols"
    if symbols_dir.is_dir():
        for path in sorted(symbols_dir.glob("*.toml")):
            rel = path.relative_to(root).as_posix()
            _feed(digest, rel, digests.get(root, rel))
    else:
        _feed(digest, f"{CONFIG}/symbols/", "<missing>")
    return digest.hexdigest()


def _symbol_outputs(root: Path, digests: _Digests) -> dict[str, str]:
    """Hashes of the generated symbol maps currently on disk."""
    out: dict[str, str] = {}
    directory = root / BUILD / "symbols"
    if directory.is_dir():
        for pattern in ("*.splat", "*.link"):
            for path in sorted(directory.glob(pattern)):
                rel = path.relative_to(root).as_posix()
                if (value := digests.get(root, rel)) is not None:
                    out[rel] = value
    return out


def _outputs_match(root: Path, outputs: object, digests: _Digests) -> bool:
    """Return True when every recorded output still hashes as written."""
    if not isinstance(outputs, dict):
        return False
    return all(
        isinstance(rel, str)
        and isinstance(expected, str)
        and _safe_rel(rel)
        and digests.get(root, rel) == expected
        for rel, expected in outputs.items()
    )


def _disc_rel(manifest: TargetManifest) -> str:
    """Return the disc file ``ensure_payload`` derives a missing binary from."""
    if manifest.type == "executable":
        return f"{BUILD}/disc/{manifest.disc_id}"
    _, family, archive, slot = manifest.id.value.split("/")
    return f"{BUILD}/disc/BIN/{family.upper()}/{archive.upper()}/{int(slot)}.bin"


def _target_key(
    root: Path,
    target: str,
    manifest: TargetManifest,
    global_key: str,
    digests: _Digests,
    extra: tuple[str, ...],
) -> str:
    """Hash of everything one target's rows, link script and maps are computed from.

    Its layout and manifest, the symbol tables and generated maps of the targets it links
    against, Splat's linker script and stamp, the payload binary and the disc file it would
    be derived from, the sources in its folder (the index the link preparation reads), the
    outside sources its rows name, and the extra inputs recorded when its rows were computed
    (its compiled sources and their include closure).
    """
    digest = hashlib.sha256()
    _feed(digest, "global", global_key)
    _feed(digest, "target", target)
    _feed(digest, "splat.yaml", digests.get(root, f"{CONFIG}/{target}/splat.yaml"))
    _feed(digest, "target.toml", digests.get(root, f"{CONFIG}/{target}/target.toml"))
    owners = sorted(
        set(symbols.splat_owners(root, target))
        | set(symbols.link_owners(root, target))
        | {target}
    )
    for owner in owners:
        flat = owner.replace("/", "+")
        _feed(
            digest,
            f"symbol:{owner}",
            digests.get(root, f"{CONFIG}/symbols/{flat}.toml"),
        )
        _feed(
            digest,
            f"splatmap:{owner}",
            digests.get(root, f"{BUILD}/symbols/{flat}.splat"),
        )
        _feed(
            digest,
            f"linkmap:{owner}",
            digests.get(root, f"{BUILD}/symbols/{flat}.link"),
        )
    _feed(digest, "linker.ld", digests.get(root, f"{SPLIT_ASM}/{target}/linker.ld"))
    _feed(digest, "stamp", digests.get(root, f"{SPLIT_ASM}/{target}/{SPLAT_STAMP}"))
    _feed(digest, "binary", digests.get(root, manifest.binary))
    _feed(digest, _disc_rel(manifest), digests.get(root, _disc_rel(manifest)))
    source_dir = root / manifest.source_dir
    if source_dir.is_dir():
        for path in sorted(source_dir.glob("*.c")):
            rel = path.relative_to(root).as_posix()
            _feed(digest, rel, digests.get(root, rel))
    else:
        _feed(digest, f"source_dir:{manifest.source_dir}", "<missing>")
    for rel in manifest.outside_sources:
        _feed(digest, rel, digests.get(root, rel))
    for rel in extra:
        if not _safe_rel(rel):
            raise ValueError(f"unsafe cached input for {target}: {rel}")
        _feed(digest, f"extra:{rel}", digests.get(root, rel))
    return digest.hexdigest()


def _target_outputs(root: Path, target: str, digests: _Digests) -> dict[str, str]:
    """Hashes of the files computing one target writes (or Splat wrote for it)."""
    flat = target.replace("/", "+")
    candidates = [
        f"{BUILD}/ld/{flat}.ld",
        f"{BUILD}/ld/{flat}.maps",
        f"{SPLIT_ASM}/{target}/linker.ld",
        f"{SPLIT_ASM}/{target}/{SPLAT_STAMP}",
    ]
    placements = root / BUILD / "p2" / target / "placements"
    if placements.is_dir():
        candidates += [
            path.relative_to(root).as_posix() for path in sorted(placements.glob("*.s"))
        ]
    out: dict[str, str] = {}
    for rel in candidates:
        if (value := digests.get(root, rel)) is not None:
            out[rel] = value
    return out


def _extra_inputs(
    root: Path, manifest: TargetManifest, rows: tuple[str, ...]
) -> tuple[str, ...]:
    """Return the source files one target's computation read beyond its folder listing.

    Every compiled source its rows name, the outside sources, and the include closure of
    all of those -- the files marker claims are read through. Headers are already in the
    global key; this records the rest, such as an included ``.inc.c``.
    """
    # Already fingerprinted per target: the folder listing and the outside sources.
    # Already fingerprinted globally: every header. What remains is worth recording.
    covered: set[str] = set(manifest.outside_sources)
    source_dir = root / manifest.source_dir
    if source_dir.is_dir():
        covered.update(
            path.relative_to(root).as_posix() for path in source_dir.glob("*.c")
        )
    inputs = set(covered)
    for row in rows:
        fields = row.split("\t")
        if len(fields) > 2 and fields[0] == "c":
            inputs.add(fields[2])
    closure: set[str] = set()
    for rel in list(inputs):
        path = root / rel
        if not path.is_file():
            continue
        try:
            found = _include_closure(path)
        except OSError:
            continue
        for included in found:
            try:
                closure.add(included.resolve().relative_to(root).as_posix())
            except ValueError:
                continue
    extra = (inputs | closure) - covered
    return tuple(sorted(rel for rel in extra if not rel.endswith(".h")))


def _load_cache(root: Path) -> dict | None:
    """Return the recorded cache, or None when it is absent, corrupt or from another format."""
    try:
        data = json.loads((root / CACHE_PATH).read_text(encoding="utf-8"))
    except (OSError, ValueError):
        return None
    if not isinstance(data, dict) or data.get("format") != CACHE_FORMAT:
        return None
    if not isinstance(data.get("targets"), dict):
        return None
    return data


def _cached_done(entry: object) -> Done | None:
    """Return the replayable result a cache entry holds, or None when it is malformed."""
    if not isinstance(entry, dict) or not isinstance(entry.get("key"), str):
        return None
    rows, sources, inputs = (
        entry.get("rows"),
        entry.get("sources"),
        entry.get("inputs", []),
    )
    if not isinstance(rows, list) or not all(isinstance(r, str) for r in rows):
        return None
    if not isinstance(sources, list) or not all(isinstance(s, str) for s in sources):
        return None
    if not isinstance(inputs, list) or not all(
        isinstance(i, str) and _safe_rel(i) for i in inputs
    ):
        return None
    if not isinstance(entry.get("outputs"), dict):
        return None
    return Done(rows=tuple(rows), sources=tuple(sources))


def _lines(value: object) -> list[str] | None:
    """Return a cached line list, or None when it is malformed."""
    if isinstance(value, list) and all(isinstance(v, str) for v in value):
        return list(value)
    return None


def main() -> int:
    """Split every stale target and print the build graph."""
    if sys.argv[1:] in (["-h"], ["--help"]):
        print(__doc__.strip())
        return 0
    root = repo_layout().root
    # The cache is only ever an optimisation of the computation below: fingerprinting it
    # must not change which errors a full run reports, so any failure here disables it.
    digests = _Digests()
    cache = _load_cache(root)
    global_key: str | None = None
    try:
        global_key = _global_key(root, digests)
    except Exception:  # a failed fingerprint means a full run, never a guess
        cache = None
    symbols_key: str | None = None
    symbols_regenerated = False
    if cache is not None and global_key is not None:
        try:
            symbols_key = _symbols_key(root, digests, global_key)
            recorded = cache.get("symbols")
            recorded = recorded if isinstance(recorded, dict) else {}
            if not (
                recorded.get("key") == symbols_key
                and _outputs_match(root, recorded.get("outputs"), digests)
            ):
                symbols_key = None  # stale or absent maps: regenerate below
        except Exception:  # fall through to the generating call below
            symbols_key = None
    if symbols_key is None:
        try:
            symbols.generate(root)
        except symbols.LinkError as error:
            sys.stderr.write(f"split: {error}\n")
            return 2
        symbols_regenerated = True
        if global_key is not None:
            try:
                symbols_key = _symbols_key(root, digests, global_key)
            except Exception:  # the run below still succeeds without a cache
                symbols_key = None
    selected = load_target_manifests(root)
    hits: dict[str, Done] = {}
    misses: list[str] = list(selected)
    if (
        cache is not None
        and global_key is not None
        and cache.get("global") == global_key
    ):
        try:
            misses = []
            for target, manifest in selected.items():
                entry = cache["targets"].get(target)
                cached = _cached_done(entry)
                if cached is None or not isinstance(entry, dict):
                    misses.append(target)
                    continue
                extra = tuple(entry.get("inputs", []))
                key = _target_key(root, target, manifest, global_key, digests, extra)
                if key != entry.get("key") or not _outputs_match(
                    root, entry.get("outputs"), digests
                ):
                    misses.append(target)
                else:
                    hits[target] = cached
        except Exception:  # any doubt recomputes every target
            hits, misses = {}, list(selected)
    by_target: dict[str, Done] = dict(hits)
    if misses:
        done = run_jobs([(str(root), target) for target in misses])
        for item in done:
            if item.error is not None:
                sys.stderr.write(item.error)
                return 2
        by_target.update(zip(misses, done, strict=True))
    done = [by_target[target] for target in selected]
    seen: set[str] = set()
    for item in done:
        for row in item.rows:
            fields = row.split("\t")
            if fields[0] in "csb":
                if fields[1] in seen:
                    sys.stderr.write(f"split: object {fields[1]} is in two images\n")
                    return 2
                seen.add(fields[1])
    dep_lines = draft_lines = None
    if not misses and cache is not None:
        dep_lines = _lines(cache.get("dep_lines"))
        draft_lines = _lines(cache.get("draft_lines"))
    if dep_lines is None or draft_lines is None:
        sources = {path for item in done for path in item.sources}
        dep_lines = [f"dep\t{path}" for path in graph_inputs(root, sources)]
        draft_lines = draft_rows(root, [row for item in done for row in item.rows])
    lines = [*dep_lines, *draft_lines]
    lines += (row for item in done for row in item.rows)
    sys.stdout.write("\n".join(lines) + "\n")
    if global_key is not None and (misses or cache is None or symbols_regenerated):
        # Best effort only: the graph above is already correct, so a failed cache write
        # costs the next run its shortcut and nothing else.
        try:
            targets: dict[str, object] = {}
            for target, manifest in selected.items():
                if target in hits and isinstance(cache, dict):
                    targets[target] = cache["targets"][target]
                    continue
                item = by_target[target]
                extra = item.inputs or _extra_inputs(root, manifest, item.rows)
                targets[target] = {
                    "key": _target_key(
                        root, target, manifest, global_key, digests, extra
                    ),
                    "rows": list(item.rows),
                    "sources": list(item.sources),
                    "inputs": list(extra),
                    "outputs": _target_outputs(root, target, digests),
                }
            write_atomic(
                root / CACHE_PATH,
                json.dumps(
                    {
                        "format": CACHE_FORMAT,
                        "global": global_key,
                        "symbols": {
                            "key": symbols_key,
                            "outputs": _symbol_outputs(root, digests),
                        },
                        "targets": targets,
                        "dep_lines": dep_lines,
                        "draft_lines": draft_lines,
                    },
                    sort_keys=True,
                )
                + "\n",
            )
        except Exception:  # cache writes never fail a correct graph
            pass
    sys.stderr.write(
        f"split: {len(done)} target(s), {sum(item.re_split for item in done)} re-split\n"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
