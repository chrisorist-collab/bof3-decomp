#!/usr/bin/env python3
"""Fail on the source-tree rules `check-tree` runs after its diff rules.

A tracked source under src/ must be a row of its image's Splat layout: the rows are the build graph,
so a source no row names is never compiled. A row's source may include function sources (a
translation unit); those count as named. When it holds a function the image also defines, the
build links the copy in the image's unit, and the progress report asks for an object that was never
made.

A struct or union member in include/ or src/ must not have an enum type: the retail compiler gives
an enum the width of an int, so an enum member moves the layout. A member keeps a fixed-width
integer, and an anonymous enum names its values.

A prototype must be the signature of the function it declares, or carry a `sig-kept: <reason>`
comment above it.
"""

from __future__ import annotations

import os
import re
import sys
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.adapters.git import ls_files
from bof3.core.io import repo_layout
from bof3.resolve.layout import read_splat, source_stem
from harness import cparse as ctext
from harness import cparse as decls


def layout_names(document: dict) -> set[str]:
    """Return the source stem of every row of one layout, segment rows included."""
    names: set[str] = set()

    def add(value: object) -> None:
        # A numeric row name is the source stem as written, unquoted in the YAML.
        if isinstance(value, bool) or value is None:
            return
        if isinstance(value, (int, str)):
            names.add(str(value))

    for segment in document.get("segments", []):
        if isinstance(segment, (list, tuple)):
            if len(segment) >= 3:
                add(segment[2])
            continue
        rows = segment.get("subsegments")
        if not rows:
            add(segment.get("name"))
            continue
        for row in rows:
            if isinstance(row, (list, tuple)):
                if len(row) >= 3:
                    add(row[2])
            elif isinstance(row, dict):
                add(row.get("name"))
    return names


#: A function source that a translation unit pulls in as ``#include "Name.c"`` (its own folder) or
#: ``#include "engine/<module>/Name.c"`` (a path from ``src/``).
INCLUDED_SOURCE = re.compile(
    r'^\s*#\s*include\s+"(?:([^"]+)/)?([^"/]+)\.c"', re.MULTILINE
)


def included(root: Path, folder: str, names: set[str]) -> set[tuple[str, str]]:
    """Return the (folder, stem) of the sources that the rows' own sources include as ``.c`` files."""
    found: set[tuple[str, str]] = set()
    for name in names:
        source = root / "src" / folder / f"{name}.c"
        if source.is_file():
            for where, stem in INCLUDED_SOURCE.findall(
                source.read_text(encoding="utf-8")
            ):
                found.add((where or folder, stem))
    return found


def add_included(
    root: Path,
    found: dict[str, tuple[str, set[str]]],
    layout: str,
    folder: str,
    names: set[str],
) -> None:
    """Count the sources that a unit of ``folder`` includes as named in their own folder."""
    for where, stem in included(root, folder, names):
        found.setdefault(where, (layout, set()))[1].add(stem)


def images(root: Path) -> dict[str, tuple[str, set[str]]]:
    """Return each source folder under src/ with its layout and the source stems it names."""
    found: dict[str, tuple[str, set[str]]] = {}
    for splat in sorted(root.glob("config/**/splat.yaml")):
        document = read_splat(splat)[1]
        src_path = document.get("options", {}).get("src_path")
        if not src_path:
            continue
        folder = src_path.removeprefix("src/")
        layout = splat.relative_to(root).as_posix()
        # A row named for a file in another folder (``engine/sound/SND_Init``) claims it there.
        home = set()
        for name in layout_names(document):
            if "/" not in name:
                home.add(name)
                continue
            path = source_stem(f"src/{folder}", name).removeprefix("src/")
            other, stem = os.path.split(path)
            found.setdefault(other, (layout, set()))[1].add(stem)
            add_included(root, found, layout, other, {stem})
        names = home | found.get(folder, (layout, set()))[1]
        found[folder] = (layout, names)
        add_included(root, found, layout, folder, home)
    return found


def orphans(
    sources: list[str], known: dict[str, tuple[str, set[str]]]
) -> list[tuple[str, str]]:
    """Return each source no row of its image's layout names, with that layout's path."""
    found = []
    for source in sources:
        folder = Path(source).parent.relative_to("src").as_posix()
        image = known.get(folder)
        if image is None or Path(source).stem not in image[1]:
            found.append((source, image[0] if image else f"src/{folder}"))
    return found


def tracked_sources() -> list[str]:
    return [
        name
        for name in ls_files("src")
        if name.endswith(".c") and not name.endswith(".inc.c")
    ]


ENUM_DEF = re.compile(
    r"typedef\s+enum\s*(?:\w+\s*)?\{[^{}]*\}\s*(\w+)\s*;|\benum\s+(\w+)\s*\{"
)
AGGREGATE = re.compile(r"\b(?:struct|union)\s*\w*\s*\{")


def bodies(text):
    """Yield (offset, body) of every struct or union body, nested ones included in their parent."""
    for m in AGGREGATE.finditer(text):
        end = ctext.matching_brace(text, m.end() - 1)
        if end >= 0:
            yield m.end(), text[m.end() : end]


def find_members(files):
    """Return (file, line) for each struct or union member with an enum type; files maps path to text."""
    files = {f: ctext.mask(t) for f, t in files.items()}
    names = {
        m.group(1) or m.group(2) for t in files.values() for m in ENUM_DEF.finditer(t)
    }
    alternatives = "|".join(sorted(names)) or "(?!)"
    typed = re.compile(
        r"^\s*(?:const\s+|volatile\s+)*(?:enum\s+\w+|("
        + alternatives
        + r"))\s*\**\s*\w+\s*(?:\[[^\]]*\])?\s*(?::\s*\d+\s*)?;",
        re.M,
    )
    found = set()
    for f, text in files.items():
        for start, body in bodies(text):
            for m in typed.finditer(body):
                skipped = len(m.group()) - len(m.group().lstrip())
                found.add((f, text.count("\n", 0, start + m.start() + skipped) + 1))
    return sorted(found)


def signature_problems(texts: dict[str, str]) -> list[str]:
    """Return one line per prototype that is not the signature of the function it declares."""
    rows = decls.signature_rows(decls.Tree(texts))
    lines = [f"{r.file}:{r.line}: {r.name}: {r.detail}" for r in rows]
    if rows:
        lines.append(
            "make the prototype the owner's, write `T name();` with the owner's return type, or add"
            " a `sig-kept: <reason>` comment above it"
        )
    return lines


def main() -> int:
    if len(sys.argv) > 1 and sys.argv[1] in ("-h", "--help"):
        print(__doc__.strip())
        return 0
    root = repo_layout().root
    texts = {name: ctext.read(root, name) for name in ctext.tracked_c(root)}
    lines = [
        f"{source}: no row of {where} compiles it"
        for source, where in orphans(tracked_sources(), images(root))
    ]
    if lines:
        lines.append("name the source in its image's layout, or delete it")
    members = find_members(
        {
            f: t
            for f, t in texts.items()
            if not f.startswith("include/platform/psx/psyq/")
        }
    )
    lines += [f"{f}:{line}: struct member has an enum type" for f, line in members]
    if members:
        lines.append("use a fixed-width integer and an anonymous enum for the values")
    lines += signature_problems(texts)
    for line in lines:
        print(line, file=sys.stderr)
    return 1 if lines else 0


if __name__ == "__main__":
    sys.exit(main())
