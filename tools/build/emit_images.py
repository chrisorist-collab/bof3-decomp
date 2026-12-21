#!/usr/bin/env python3
"""Describe every image from the committed configuration alone, with no disc and no compiler.

Usage: tools/build/emit_images.py [--output-dir DIR]

Writes one C header per image, ``<DIR>/<image with + for />.image.h``, made of X-macro rows a
consumer defines before it includes the file:

    IMAGE(id, disc_id, load, end)          the target id, the disc entry (``BIN/ETC/SHOP.EMI#0``)
    FUNC(address, size, name)              one per function of the image, in address order
    DATA(address, name)                    one per data row of the image's symbol table
    IMPORT(address, name)                  one per name another image owns that this one links against

A function starts at a ``func_<ADDR>`` name its source spells, at a ``func`` row of
``config/symbols``, or at an ``asm`` row of the layout; it ends where the next function or layout
row starts. The rows equal the symbols of the linked image.
"""

from __future__ import annotations

import argparse
import bisect
import functools
import re
import sys
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.io import repo_layout
from bof3.link.inputs import write_if_changed
from bof3.link.symbols import imported_map, load
from bof3.resolve.layout import read_splat, source_stem
from bof3.resolve.registry import load_target_manifests

IMPORTED = re.compile(r"^(\w+) = 0x([0-9A-F]+);", re.MULTILINE)
FUNC_NAME = re.compile(r"^func_([0-9A-F]{8})$")
BREADCRUMB = re.compile(r"^/\* func_([0-9A-F]{8}) \*/$")
DEFINITION = re.compile(r"^MATCH\b[^(=;]*?\b([A-Za-z_]\w*)\s*\(", re.MULTILINE)
USE_ASM_ELSE = re.compile(
    r"^[ \t]*#[ \t]*if[ \t]+USE_ASM\b.*?^[ \t]*#[ \t]*else\b(.*?)^[ \t]*#[ \t]*endif\b",
    re.MULTILINE | re.DOTALL,
)
BREADCRUMB_DEF = re.compile(
    r"^/\* func_([0-9A-F]{8}) \*/\n(?:static\s+)?[A-Za-z_][\w\s\*]*?\b([A-Za-z_]\w*)\s*\([^;]*\{",
    re.MULTILINE,
)
INCLUDE_ASM = re.compile(r"INCLUDE_ASM\((?:[^,()]*,)?\s*(\w+)\s*\)")
MACRO_DEFINITION = re.compile(
    r"^[A-Z][A-Z0-9_]*\(\s*(func_[0-9A-F]{8})\b", re.MULTILINE
)
FUNCTION_TYPE = re.compile(r"^\.type\s+(\w+),\s*@function", re.MULTILINE)
INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.MULTILINE)
CODE_TYPES = frozenset({"c", "asm"})


def layout_rows(document: dict) -> list[tuple[int, str, str]]:
    """Return ``(address, type, name)`` for every row of a layout, with its end marker."""
    out: list[tuple[int, str, str]] = []
    base: tuple[int, int] | None = None
    for segment in document.get("segments", []):
        if isinstance(segment, dict):
            if "vram" in segment:
                base = (int(segment["start"]), int(segment["vram"]))
            subs = segment.get("subsegments") or [
                [segment["start"], segment.get("type", ""), segment.get("name", "")]
            ]
        else:
            subs = [segment]
        for row in subs:
            if isinstance(row, dict):
                offset, kind, name = (
                    row["start"],
                    row.get("type", ""),
                    row.get("name", ""),
                )
            else:
                offset = row[0]
                kind = row[1] if len(row) > 1 else ""
                name = row[2] if len(row) > 2 else ""
            start, vram = base or (0, int(document["options"].get("vram", 0)))
            out.append((vram + int(offset) - start, str(kind), str(name or "")))
    return out


@functools.cache
def defined(path: Path, root: Path) -> tuple[tuple[str, int | None], ...]:
    """Return ``(name, breadcrumb address)`` of each function a source and its local includes define."""
    if not path.is_file():
        return ()
    text = path.read_text(errors="replace")
    found: list[tuple[str, int | None]] = []
    for pattern in (INCLUDE_ASM, MACRO_DEFINITION):
        found += [(m[1], None) for m in pattern.finditer(text)]
    for m in DEFINITION.finditer(text):
        end = m.start() - 1
        above = text[text.rfind("\n", 0, end) + 1 : end].strip()
        crumb = BREADCRUMB.match(above)
        found.append((m[1], int(crumb[1], 16) if crumb else None))
    for block in USE_ASM_ELSE.finditer(text):
        for m in BREADCRUMB_DEF.finditer(block[1]):
            found.append((m[2], int(m[1], 16)))
    for name in INCLUDE.findall(text):
        for folder in (path.parent, root / "src", root / "include"):
            if (folder / name).is_file():
                found += defined((folder / name).resolve(), root)
                break
    return tuple(found)


@functools.cache
def included_headers(path: Path, root: Path) -> tuple[Path, ...]:
    """Return the headers a source and the sources it includes name, in first-include order."""
    if not path.is_file():
        return ()
    found: list[Path] = []
    for name in INCLUDE.findall(path.read_text(errors="replace")):
        for folder in (path.parent, root / "src", root / "include"):
            if (folder / name).is_file():
                target = (folder / name).resolve()
                found += (
                    [target]
                    if target.suffix == ".h"
                    else included_headers(target, root)
                )
                break
    return tuple(dict.fromkeys(found))


def describe(root: Path, target: str, manifest, tables: dict) -> str:
    """Return the header text of one image."""
    document = read_splat(root / manifest.splat)[1]
    src_dir = document["options"]["src_path"]
    rows = layout_rows(document)
    own = tables.get(target, ())
    by_name = {e.name: e.addr for e in own}
    starts: dict[int, str] = {}
    hand = tuple(
        (label, None)
        for path in sorted((root / "asm" / target / "hand").glob("*.s"))
        for label in FUNCTION_TYPE.findall(path.read_text(errors="replace"))
    )
    for i, (address, kind, name) in enumerate(rows):
        if kind not in CODE_TYPES:
            continue
        end = next((a for a, _, _ in rows[i + 1 :] if a > address), address)
        if kind == "asm":
            starts[address] = name
            continue
        source = root / f"{source_stem(src_dir, name)}.c"
        for label, crumb in defined(source.resolve(), root) + hand:
            spelled = FUNC_NAME.match(label)
            at = by_name.get(label, int(spelled[1], 16) if spelled else crumb)
            if at is not None and address <= at < end:
                starts[at] = label
    bounds = sorted(set(starts) | {a for a, _, _ in rows})
    lines = [
        f'IMAGE("{target}", "{manifest.disc_id}", 0x{rows[0][0]:08X}, 0x{rows[-1][0]:08X})'
    ]
    for at in sorted(starts):
        after = bounds[bisect.bisect_right(bounds, at)]
        lines.append(f"FUNC(0x{at:08X}, 0x{after - at:X}, {starts[at]})")
    lines += [
        f"DATA(0x{e.addr:08X}, {e.name})"
        for e in sorted(own, key=lambda e: (e.addr, e.name))
        if e.type != "func"
    ]
    imported = {
        m[1]: int(m[2], 16) for m in IMPORTED.finditer(imported_map(root, target))
    } | {
        e.name: e.addr
        for e in own
        if e.type == "func" and (e.alias or e.name not in starts.values())
    }
    lines += [
        f"IMPORT(0x{a:08X}, {n})"
        for n, a in sorted(imported.items(), key=lambda kv: (kv[1], kv[0]))
    ]
    return "\n".join(lines) + "\n"


def headers(root: Path) -> dict[str, str]:
    """Return every image's header text by target id."""
    tables = load(root)
    return {
        target: describe(root, target, manifest, tables)
        for target, manifest in sorted(load_target_manifests(root).items())
    }


def main() -> int:
    """Write the headers."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output-dir", type=Path, required=True)
    args = parser.parse_args()
    args.output_dir.mkdir(parents=True, exist_ok=True)
    for target, text in headers(repo_layout().root).items():
        write_if_changed(args.output_dir / f"{target.replace('/', '+')}.image.h", text)
    return 0


if __name__ == "__main__":
    sys.exit(main())
