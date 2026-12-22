"""The Splat toolchain and the per-target split stamps."""

from __future__ import annotations

import contextlib
import functools
import hashlib
import importlib.metadata
import os
import re
import shutil
import subprocess
from pathlib import Path

import yaml

from bof3.core.io import write_atomic
from bof3.core.paths import BUILD, CONFIG, SPLIT_ASM
from bof3.link.inputs import write_if_changed
from bof3.link.symbols import imported_map, splat_map
from bof3.link.symbols import load as load_symbols
from bof3.resolve.layout import outside_sources, read_splat


def split_target(root: Path, manifest_splat: str) -> subprocess.CompletedProcess[str]:
    """Run one target's Splat split; the caller decides what a failure means."""
    executable = root / ".venv/bin/splat"
    if not executable.is_file():
        raise FileNotFoundError(
            f"missing Splat executable: {executable}; run tools/setup.sh"
        )
    target = _target_of(root, manifest_splat)
    srcdir = root / "src"
    before = set(srcdir.rglob("*.c")) if srcdir.is_dir() else set()
    # Splat only adds files: a unit the map no longer splits would leave
    # its old split assembly behind for the link to pick up.
    _clean_asm_tree(root / SPLIT_ASM / target)
    result = subprocess.run(
        [
            str(executable),
            "split",
            "--make-full-disasm-for-code",
            str(_build_manifest(root, target)),
        ],
        cwd=root,
        capture_output=True,
        text=True,
        check=False,
    )
    if result.returncode == 0:
        _normalize_stubs(srcdir, before)
        _extract_functions(root / SPLIT_ASM / target)
        _close_functions(root / SPLIT_ASM / target)
        _flatten_asm_tree(root / SPLIT_ASM / target)
        record_splat_stamp(root, target)
        normalize_linker_script(root, target)
    return result


_DATA_DIR = "data"


def _clean_asm_tree(base: Path) -> None:
    """Remove one target's generated assembly."""
    if not base.is_dir():
        return
    for name in ("nonmatchings", "matchings", _DATA_DIR):
        shutil.rmtree(base / name, ignore_errors=True)
    for child in base.iterdir():
        if child.name == ".splat.stamp":
            continue
        if child.is_dir():
            shutil.rmtree(child, ignore_errors=True)
        elif child.suffix == ".s":
            child.unlink()


_NONMATCHING = re.compile(r"^nonmatching\s+([A-Za-z_]\w*),")
_GLABEL = re.compile(r"^glabel\s+([A-Za-z_]\w*)\s*$")
_ENDLABEL = re.compile(r"^endlabel\s+([A-Za-z_]\w*)\s*$")


def _extract_functions(base: Path) -> None:
    """Write one file per function from Splat's per-TU full-disassembly files.

    A function of a multi-function unit gets the unit file's header (`macro.inc`, `.set`, the
    section), so its file assembles alone, as the file of a one-function unit does.
    """
    for path in sorted(base.rglob("*.s")):
        if path.relative_to(base).parts[0] == _DATA_DIR:
            continue
        lines = path.read_text(encoding="utf-8", errors="replace").splitlines(
            keepends=True
        )
        first = next(
            (
                i
                for i, line in enumerate(lines)
                if _NONMATCHING.match(line) or _GLABEL.match(line)
            ),
            0,
        )
        header = "".join(lines[:first])
        index = 0
        while index < len(lines):
            start = _NONMATCHING.match(lines[index]) or _GLABEL.match(lines[index])
            if start is None:
                index += 1
                continue
            name = start[1]
            end = next(
                (
                    offset
                    for offset in range(index, len(lines))
                    if (match := _ENDLABEL.match(lines[offset])) and match[1] == name
                ),
                None,
            )
            if end is None:
                index += 1
                continue
            destination = base / f"{name}.s"
            if name != path.stem and not destination.exists():
                destination.write_text(
                    header + "".join(lines[index : end + 1]), encoding="utf-8"
                )
            index = end + 1


def _close_functions(base: Path) -> None:
    """Close every function that Splat leaves open."""
    for path in base.rglob("*.s"):
        if path.relative_to(base).parts[0] == _DATA_DIR:
            continue
        text = path.read_text(encoding="utf-8", errors="replace")
        open_name = None
        for line in text.splitlines():
            if match := _GLABEL.match(line):
                open_name = match[1]
            elif _ENDLABEL.match(line):
                open_name = None
        if open_name is not None:
            suffix = "" if text.endswith("\n") else "\n"
            path.write_text(f"{text}{suffix}endlabel {open_name}\n", encoding="utf-8")


_TWO_ARG_INCLUDE = re.compile(r'INCLUDE_ASM\(\s*"[^"]*"\s*,\s*([A-Za-z_]\w*)\s*\)')
_IDENTIFIER = re.compile(r"^[A-Za-z_]\w*$")


def _normalize_stubs(srcdir: Path, before: set[Path]) -> None:
    """Write a Splat-generated C stub in the source convention."""
    for path in sorted(set(srcdir.rglob("*.c")) - before):
        text = path.read_text(encoding="utf-8", errors="replace")
        if "INCLUDE_ASM(" not in text:
            continue
        if _IDENTIFIER.match(path.stem):
            head = text[: text.index("INCLUDE_ASM(")]
            updated = head + f"INCLUDE_ASM({path.stem});\n"
        else:
            updated = _TWO_ARG_INCLUDE.sub(r"INCLUDE_ASM(\1)", text)
        if updated != text:
            path.write_text(updated, encoding="utf-8")


def _flatten_asm_tree(base: Path) -> None:
    """Move Splat's per-TU function files up into the image's one asm folder."""
    for path in sorted(base.rglob("*.s")):
        relative = path.relative_to(base)
        if len(relative.parts) == 1 or relative.parts[0] == _DATA_DIR:
            continue
        destination = base / path.name
        if destination.exists():
            if path.parent.name != path.stem and destination.read_text(
                encoding="utf-8", errors="replace"
            ) != path.read_text(encoding="utf-8", errors="replace"):
                raise RuntimeError(f"duplicate split assembly: {destination}")
            path.unlink()
            continue
        path.replace(destination)
    for directory in sorted(
        (path for path in base.rglob("*") if path.is_dir()), reverse=True
    ):
        if directory.parent == base and directory.name == _DATA_DIR:
            continue
        with contextlib.suppress(OSError):
            directory.rmdir()


def _build_manifest(root: Path, target: str) -> Path:
    """Write ``build/splat/<target>/splat.yaml``: the full manifest Splat reads."""
    manifest = root / CONFIG / target / "splat.yaml"
    text, document = read_splat(manifest)
    start = text.find("\nsegments:")
    if start < 0 or not document.get("sha1"):
        raise ValueError(f"{manifest}: needs `sha1:` and `segments:`")
    directory = root / BUILD / "splat" / target
    imported = directory / "symbols.imported.txt"
    write_if_changed(imported, imported_map(root, target))
    maps = [splat_map(target), str(imported)]
    auto = directory / "symbols.auto.txt"
    write_if_changed(auto, _function_symbols(document, root, [root / m for m in maps]))
    options = {
        **document["options"],
        "base_path": f"{root}/",
        "symbol_addrs_path": [*maps, str(auto)],
    }
    rows = _from_common_folder(root, document, text[start + 1 :], options)
    head = yaml.safe_dump(
        {"name": document["name"], "sha1": document["sha1"], "options": options},
        sort_keys=False,
        width=1 << 30,
    )
    path = directory / "splat.yaml"
    write_atomic(path, head + rows)
    return path


_ROW_NAME = re.compile(r"^(\s+- \[0x[0-9A-Fa-f]+, ([.\w]+), )([./\w]+)\]", re.M)
_C_ROW = re.compile(r"^\s+- \[0x[0-9A-Fa-f]+, c, ([./\w]+)\]", re.M)


def _from_common_folder(root: Path, document: dict, rows: str, options: dict) -> str:
    """Name each row of an image that takes files from other folders from their common folder.

    Splat writes a row's assembly beside the source it names, so a row named ``engine/sound/SND_Init``
    (a path from ``src/``) would leave the image's asm folder. The returned rows name ``sound/SND_Init``
    and ``slus/func_8014AA04`` from ``src/engine``, which ``options["src_path"]`` becomes.
    """
    outside = outside_sources(document)
    if not outside:
        return rows
    home = document["options"]["src_path"]
    common = os.path.commonpath([home, *map(os.path.dirname, outside)])
    prefix = os.path.relpath(home, common)
    stems = {name for name in _C_ROW.findall(rows) if "/" not in name}

    def rename(match: re.Match[str]) -> str:
        kind, name = match[2], match[3]
        if (
            kind in ("c", ".rodata", ".data")
            and "/" in name
            and not name.startswith(".")
        ):
            name = os.path.relpath(f"src/{name}", common)
        elif (
            name.startswith("../")
            or name in stems
            or (root / home / f"{name}.c").is_file()
        ):
            name = os.path.normpath(f"{prefix}/{name}")
        return f"{match[1]}{name}]"

    options["src_path"] = common
    return _ROW_NAME.sub(rename, rows)


def _function_symbols(document: dict, root: Path, maps: list[Path]) -> str:
    """Return one ``type:func`` row per text subsegment start not already named."""
    declared = _declared_addresses(maps)
    lines = ["// Generated from the layout's text rows; never edit.\n"]
    seen: set[int] = set()
    for segment in document.get("segments") or []:
        if not isinstance(segment, dict) or not isinstance(
            segment.get("subsegments"), list
        ):
            continue
        vram = _integer(segment.get("vram", 0))
        start = _integer(segment.get("start", 0))
        for row in segment["subsegments"]:
            if isinstance(row, list):
                offset = _integer(row[0])
                kind = str(row[1])
            else:
                offset = _integer(row["start"])
                kind = str(row["type"])
            if kind not in ("c", "asm"):
                continue
            address = vram + offset - start
            if address in seen or address in declared:
                continue
            seen.add(address)
            lines.append(f"func_{address:08X} = 0x{address:08X}; // type:func\n")
    return "".join(lines)


_SYMBOL_ROW = re.compile(r"=\s*0x([0-9A-Fa-f]+)\s*;")


def _declared_addresses(maps: list[Path]) -> set[int]:
    """Return every address the generated symbol maps already name."""
    found: set[int] = set()
    for path in maps:
        found.update(
            int(m, 16) for m in _SYMBOL_ROW.findall(path.read_text(encoding="utf-8"))
        )
    return found


def _integer(value: str | int) -> int:
    return int(value, 0) if isinstance(value, str) else value


def normalize_linker_script(root: Path, target: str) -> bool:
    """Correct Splat's build prefix in generated asset and PsyQ object selectors."""
    path = root / SPLIT_ASM / target / "linker.ld"
    try:
        original = path.read_text(encoding="utf-8")
    except FileNotFoundError:
        return False
    updated = (
        original.replace("build/build/assets", "build/assets")
        .replace("build/build/asm/", "build/asm/")
        .replace("build/build/toolchains/psyq/", "toolchains/psyq/")
    )
    updated = re.sub(r"(toolchains/psyq/\S+\.o)\(\.rodata\)", r"\1(.rdata)", updated)
    if updated == original:
        return False
    write_atomic(path, updated)
    return True


#: Digest of the files that decide one target's generated ``build/asm/`` tree.
SPLAT_STAMP = ".splat.stamp"


def _target_of(root: Path, manifest_splat: str) -> str:
    """Return the target id a manifest path belongs to."""
    parent = Path(manifest_splat)
    if parent.is_absolute():
        try:
            return parent.resolve().parent.relative_to(root / CONFIG).as_posix()
        except ValueError:
            return parent.parent.name
    return parent.parent.as_posix().removeprefix("config/")


def splat_inputs(root: Path, target: str) -> list[Path]:
    """Return the files that decide one target's Splat output."""
    manifest = root / CONFIG / target / "splat.yaml"
    paths = [manifest]
    try:
        _text, document = read_splat(manifest)
    except (OSError, yaml.YAMLError):
        document = None
    data = document or {}
    paths += [root / splat_map(owner) for owner in data.get("symbol_owners") or ()]
    target_path = (data.get("options") or {}).get("target_path")
    if isinstance(target_path, str):
        paths.append(root / target_path)
    return [path for path in paths if path.is_file()]


#: The distributions that write the split output; an upgrade changes it without touching the repository.
SPLIT_PACKAGES = ("splat64", "spimdisasm", "rabbitizer")


@functools.cache
def split_tool_versions() -> str:
    """Return the installed version of each package that writes the split output."""
    versions = []
    for name in SPLIT_PACKAGES:
        try:
            versions.append(f"{name}=={importlib.metadata.version(name)}")
        except importlib.metadata.PackageNotFoundError:
            versions.append(f"{name} missing")
    return "\n".join(versions)


def splat_input_digest(root: Path, target: str) -> str:
    """Digest over the paths and bytes Splat reads for one target, its tool versions and this post-processor."""
    digest = hashlib.sha1(Path(__file__).read_bytes())
    digest.update(split_tool_versions().encode())
    layout = root / CONFIG / target / "splat.yaml"
    try:
        _text, document = read_splat(layout)
        # The parsed layout, not its bytes: a comment edit changes no output.
        digest.update(repr(document).encode())
    except yaml.YAMLError:
        digest.update(layout.read_bytes())
    except OSError:
        pass
    # An edit to one target's rows re-splits that target and no other.
    for entry in load_symbols(root).get(target, ()):
        if not entry.alias:
            digest.update(
                f"{entry.name} {entry.addr:x} {entry.type} {entry.size}\n".encode()
            )
    for path in sorted(splat_inputs(root, target)):
        if path == layout:
            continue
        digest.update(path.relative_to(root).as_posix().encode())
        digest.update(hashlib.sha1(path.read_bytes()).digest())
    return digest.hexdigest()


def splat_output_current(root: Path, target: str) -> bool:
    """Return True when ``build/asm/<target>`` was split from the current Splat inputs."""
    recorded = root / SPLIT_ASM / target / SPLAT_STAMP
    try:
        saved = recorded.read_text(encoding="utf-8").strip()
    except OSError:
        return False
    return saved == splat_input_digest(root, target)


def record_splat_stamp(root: Path, target: str) -> None:
    """Record the digest of the inputs used to produce ``build/asm/<target>``."""
    write_atomic(
        root / SPLIT_ASM / target / SPLAT_STAMP, splat_input_digest(root, target) + "\n"
    )
