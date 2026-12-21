#!/usr/bin/env python3
"""PSX plain-C compile and symbol-row sweep (no disc needed).

Compiles every tracked C source once with GCC 2.7.2 PSX without TARGET_PSX=1 to assembly:
1. Fails if any source does not compile as plain C (no reliance on MATCHING helpers).
2. Parses the assembly for every image unit and fails if any referenced name lacks a
   definition or symbol row in an image table the target links against.

Usage: tools/checks/psx_plain.py PLAIN_FLAGS [JOBS]
"""

from __future__ import annotations

import collections
import hashlib
import json
import os
import re
import shlex
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.adapters.git import ls_files
from bof3.core.io import repo_layout
from bof3.link import symbols
from bof3.resolve.layout import read_splat
from checks import sources as check_sources
from harness.direct import DirectCache, compiler_deps, make_watch

COMPILER = Path("toolchains/gcc-2.7.2-psx")
BASE_INCLUDES = ("-Isrc", "-Iinclude", "-isystem", "include/platform/psx/psyq")
LABEL = re.compile(r"^([A-Za-z_]\w*):")
DEFINING = re.compile(r"^\s*\.(?:comm|lcomm|globl|extern)\s+([A-Za-z_]\w*)")
WORD_DIRECTIVES = (".word", ".gpword", ".dword", ".half", ".byte")
REGISTER = re.compile(r"\$\w+|%\w+|\b\d\w*")
IDENTIFIER = re.compile(r"[A-Za-z_]\w*")


def parse_assembly(text: str) -> tuple[set[str], set[str]]:
    """Return (needed, defined) symbol names from a GCC MIPS assembly listing."""
    needed: set[str] = set()
    defined: set[str] = set()
    inline = False
    for line in text.splitlines():
        marker = line.strip()
        if marker == "#APP":
            inline = True
        elif marker == "#NO_APP":
            inline = False
        if inline or line.lstrip().startswith("#"):
            continue
        if label := LABEL.match(line):
            defined.add(label[1])
            line = line[label.end() :]
        if directive := DEFINING.match(line):
            if ".globl" not in line and ".extern" not in line:
                defined.add(directive[1])
            continue
        parts = line.split(None, 1)
        if len(parts) < 2:
            continue
        op, operands = parts
        if op.startswith("."):
            if op not in WORD_DIRECTIVES:
                continue
        elif op.startswith("#") or op == ".def":
            continue
        needed.update(IDENTIFIER.findall(REGISTER.sub(" ", operands.split("#", 1)[0])))
    return needed - defined, defined


def compile_and_scan(
    root: Path,
    tool: str,
    flags: list[str],
    cache: Path | None,
    source: str,
    includes: tuple[str, ...],
) -> tuple[set[str], set[str], str]:
    """Return (needed, defined, error) for one source, cached by preprocessed text."""
    cc = [str(root / COMPILER / "gcc"), f"-B{root / COMPILER}/"]
    args = [*flags, *includes, source]
    direct = DirectCache(root, "psx-plain") if cache is not None else None
    direct_key = (
        direct.key([tool, *flags, *includes, source]) if direct is not None else None
    )
    if direct is not None and direct_key is not None:
        payload = direct.load(direct_key)
        if isinstance(payload, dict):
            return set(payload["needed"]), set(payload["defined"]), ""

    def remember(payload: dict) -> None:
        if direct is None or direct_key is None:
            return
        deps = compiler_deps([*cc, *flags, *includes], source, cwd=root)
        if deps is None:
            return
        direct.store(
            direct_key,
            payload,
            make_watch(root, source, deps, [*flags, *includes]),
        )

    key = None
    if cache is not None:
        pre = subprocess.run(
            [*cc, "-E", *args], check=False, capture_output=True, cwd=root
        )
        pre_sha = hashlib.sha1(pre.stdout).hexdigest()
        key = hashlib.sha1(
            f"psx_plain1\0{tool}\0{' '.join(flags)}\0{pre_sha}".encode()
        ).hexdigest()
        hit = cache / key
        if hit.is_file() and hit.stat().st_size:
            stored = json.loads(hit.read_text(encoding="utf-8"))
            hit.touch()
            remember(stored)
            return set(stored["needed"]), set(stored["defined"]), ""
    made = subprocess.run(
        [*cc, "-S", "-o", "-", *args],
        check=False,
        capture_output=True,
        text=True,
        cwd=root,
    )
    if made.returncode != 0:
        lines = [
            ln for ln in (made.stdout + made.stderr).splitlines() if "warning" not in ln
        ]
        return (
            set(),
            set(),
            f"psx-plain: {source} does not compile\n" + "\n".join(lines),
        )
    needed, defined = parse_assembly(made.stdout)
    payload = {"needed": sorted(needed), "defined": sorted(defined)}
    if key is not None and cache is not None:
        (cache / key).write_text(json.dumps(payload), encoding="utf-8")
        remember(payload)
    return needed, defined, ""


def build_units(database: Path, root: Path) -> list[tuple[str, str, tuple[str, ...]]]:
    """Return (image, source, include flags) of every game source CMake builds."""
    if not database.is_file():
        units_file = database.parent / "units.tsv"
        if units_file.is_file():
            found = set()
            for row in units_file.read_text(encoding="utf-8").splitlines():
                if not row:
                    continue
                image, source, _ = row.split("\t", 2)
                inc = f"-I{Path(source).parent}"
                found.add((image, source, () if inc in BASE_INCLUDES else (inc,)))
            return sorted(found)
        return []
    found = set()
    for entry in json.loads(database.read_text(encoding="utf-8")):
        if not entry["file"].endswith(".c") or not entry["output"].startswith("src+"):
            continue
        words = (
            entry["arguments"]
            if "arguments" in entry
            else shlex.split(entry["command"])
        )
        asm = next(w for w in words if w.startswith("-DASM_DIR="))
        parts = asm.split("=", 1)[1].strip('"').split("/")
        image = "/".join(parts[parts[0] == "build" :][1:]).removesuffix("/hand")
        includes = tuple(
            w
            for w in words
            if w.startswith("-I")
            and not w.startswith(("-I/", "-Wa"))
            and w not in BASE_INCLUDES
        )
        source = os.path.relpath(Path(entry["directory"]) / entry["file"], root)
        found.add((image, source, includes))
    return sorted(found)


def missing_rows(
    root: Path, units: dict[tuple[str, str], tuple[set[str], set[str]]]
) -> list[tuple[str, str, str]]:
    """Return (image, name, source) for every name an image needs and cannot link."""
    by_image: dict[str, list[str]] = collections.defaultdict(list)
    for image, source in units:
        by_image[image].append(source)
    problems = []
    for target, sources in sorted(by_image.items()):
        defined: set[str] = set()
        splat = root / "config" / target / "splat.yaml"
        if splat.is_file():
            defined |= check_sources.layout_names(read_splat(splat)[1])
        for source in sources:
            defined |= units[(target, source)][1]
        rows: set[str] = set()
        for owner in symbols.link_owners(root, target):
            rows.update(entry.name for entry in symbols.target_rows(root, owner))
        reported: set[str] = set()
        for source in sorted(sources):
            for name in sorted(units[(target, source)][0] - defined - rows):
                if name not in reported and symbols.address_of(name) is None:
                    reported.add(name)
                    problems.append((target, name, source))
    return problems


def main(argv: list[str]) -> int:
    if argv[:1] in (["-h"], ["--help"]):
        print(__doc__.strip())
        return 0
    root = repo_layout().root
    if not argv or not Path(argv[0]).is_file():
        flag_arg = argv[0] if argv else "<plain-flags.txt>"
        print(
            f"psx-plain: {flag_arg} is missing; configure CMake first",
            file=sys.stderr,
        )
        return 1
    flag_file = Path(argv[0])
    jobs = (
        max(1, int(argv[1]))
        if len(argv) > 1
        else (
            int(os.environ.get("HEAVY_JOBS", 0)) or max(1, (os.cpu_count() or 4) // 4)
        )
    )
    if not (root / COMPILER / "gcc").is_file():
        print(f"psx-plain: {COMPILER} is missing; run tools/setup.sh", file=sys.stderr)
        return 1
    flags = [f for f in flag_file.read_text(encoding="utf-8").split() if f != "-gcoff"]
    tool = hashlib.sha1(
        (root / COMPILER / "gcc").read_bytes() + (root / COMPILER / "cc1").read_bytes()
    ).hexdigest()
    cache = None
    if os.environ.get("BOF3_CC_CACHE") != "0":
        cache = (
            Path(os.environ.get("BOF3_CC_CACHE_DIR", Path.home() / ".cache/bof3-cc"))
            / "psx-plain"
        )
        cache.mkdir(parents=True, exist_ok=True)
    built = build_units(flag_file.parent / "compile_commands.json", root)
    tasks: dict[tuple[str, tuple[str, ...]], None] = {
        (src, incs): None for _, src, incs in built
    }
    for src in sorted(ls_files("src", root=root)):
        if src.endswith(".c") and not src.endswith(".inc.c") and (root / src).is_file():
            inc = f"-I{Path(src).parent}"
            incs = () if inc in BASE_INCLUDES else (inc,)
            tasks.setdefault((src, incs), None)
    task_list = list(tasks)
    with ThreadPoolExecutor(jobs) as pool:
        results = list(
            pool.map(
                lambda t: compile_and_scan(root, tool, flags, cache, t[0], t[1]),
                task_list,
            )
        )
    errors = [err for _, _, err in results if err]
    if errors:
        print("\n".join(errors), file=sys.stderr)
        return 1
    by_task = {
        task: (needed, defined)
        for task, (needed, defined, _) in zip(task_list, results, strict=True)
    }
    units = {(img, src): by_task[(src, incs)] for img, src, incs in built}
    problems = missing_rows(root, units)
    for target, name, source in problems:
        print(
            f"{target}: {name} (needed by {source}) has no row; "
            f"add it to config/symbols/{target.replace('/', '+')}.toml"
        )
    if problems:
        return 1
    print(
        f"psx-plain: {len(task_list)} sources compile as plain C; every symbol row resolved"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
