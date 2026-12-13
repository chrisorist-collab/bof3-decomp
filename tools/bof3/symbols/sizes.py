"""Fill the ``type`` and ``size`` of data rows from the C the build compiles, then from the address gaps.

The compiler reads the C: each C unit compiles once more with Clang's ``mipsel`` target (the PS1 ABI:
32-bit pointers and longs, MIPS alignment) and two probes per name the unit's image can see. Each
probe is an initialisation that cannot succeed, so the error names the type: ``&NAME`` spells the
declared type and ``(char (*)[sizeof(NAME)])0`` spells its size. A unit that does not declare a
name says so. The units of the image that owns a row decide; another image's units decide only when
the owner's do not declare the name. Every view must agree: an incomplete array (``T x[]``) agrees
with a complete one of the same element type.

A row whose C gives no size, no row type and no complete type is a run of bytes: when it lies inside
its image, its size becomes the gap to the next row (or the image end), and its ``source`` says so.
"""

from __future__ import annotations

import os
import re
import subprocess
from collections import defaultdict
from collections.abc import Callable, Iterable
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from typing import NamedTuple

from bof3.symbols import Entry

INCOMPATIBLE = re.compile(r"incompatible type '([^']*)'")
SIZE_VIEW = re.compile(r"^char \(\*\)\[(\d+)\]$")
ARRAY_VIEW = re.compile(r"^(.*?)\s*\(\*\)((?:\[\d*\])+)$")
QUALIFIER = re.compile(r"\b(?:const|volatile)\b\s*")
ROW_TYPE = re.compile(r"^[A-Za-z_][\w*]*$")
#: The ``source`` sentence of a size taken from the address gap.
INFERRED = "Size: the gap to the next row, an upper bound."
FLAGS = (
    "--target=mipsel-unknown-elf",
    "-fsyntax-only",
    # Diagnostic recovery must never substitute a similarly named symbol.
    "-fno-spell-checking",
    "-ferror-limit=0",
    "-w",
    "-std=gnu89",
    "-funsigned-char",
    "-DTARGET_PSX=1",
    "-DM2CTX",
    "-DLANGUAGE_C",
    "-D_LANGUAGE_C",
    "-Isrc",
    "-Iinclude",
    "-isystem",
    "include/platform/psx/psyq",
)


class View(NamedTuple):
    """What one unit's C says about a name: the spelled type and the size (None: incomplete)."""

    owner_unit: bool
    unit: str
    spelled: str | None
    size: int | None


class Decision(NamedTuple):
    """The verdict on one row: ``fill`` (type, size), ``function``, ``conflict`` or ``unknown``."""

    verdict: str
    type: str | None = None
    size: int | None = None
    why: str = ""


def element(
    spelled: str, accepts: Callable[[str], bool] = str.isidentifier
) -> tuple[str | None, bool]:
    """Return ``(row type, is a function)`` of the type ``&NAME`` spells; None when ``accepts`` takes no type for it."""
    spelled = QUALIFIER.sub("", spelled).strip()
    if m := ARRAY_VIEW.match(spelled):
        base = m[1].replace(" ", "")
    elif spelled.endswith("*") and "(" not in spelled:
        base = spelled[:-1].strip().replace(" ", "")
    else:
        return None, "(*)(" in spelled
    return (base if ROW_TYPE.match(base) and accepts(base) else None), False


def probe_text(unit: Path, names: list[str]) -> str:
    """Return a unit followed by its two probes per name, one probe per line from line 3."""
    lines = [
        f'#include "{unit.as_posix()}"',
        "typedef struct { int probe_; } ProbeSink_;",
    ]
    for k, name in enumerate(names):
        lines.append(f"static ProbeSink_ probe_s{k} = (char (*)[sizeof({name})])0;")
        lines.append(f"static ProbeSink_ probe_t{k} = &{name};")
    return "\n".join(lines) + "\n"


def read_probes(
    stderr: str, path: str, names: list[str]
) -> dict[str, tuple[str | None, int | None, bool]]:
    """Return ``name -> (spelled type, size, complete)`` for each name the unit declares."""
    found: dict[str, list] = {}
    pattern = re.compile(rf"^{re.escape(path)}:(\d+):\d+: error: (.*)$")
    for line in stderr.splitlines():
        m = pattern.match(line)
        if not m or int(m[1]) < 3:
            continue
        index, is_type = divmod(int(m[1]) - 3, 2)
        if index >= len(names) or "undeclared identifier" in m[2]:
            continue
        view = found.setdefault(names[index], [None, None, False])
        spelled = INCOMPATIBLE.search(m[2])
        if is_type and spelled:
            view[0] = spelled[1]
        elif not is_type and spelled and (size := SIZE_VIEW.match(spelled[1])):
            view[1], view[2] = int(size[1]), True
    return {name: tuple(view) for name, view in found.items() if view[0] is not None}


def probe(
    root: Path,
    folder: Path,
    clang: str,
    jobs: Iterable[tuple[str, str, list[tuple[str, str]]]],
) -> dict[tuple[str, str], list[View]]:
    """Compile each ``(image, unit, [(owner, name)])`` job with its probes; return the views by row."""
    folder.mkdir(parents=True, exist_ok=True)

    def run(index_job: tuple[int, tuple[str, str, list[tuple[str, str]]]]):
        index, (image, unit, rows) = index_job
        names = [name for _, name in rows]
        path = folder / f"{index}.c"
        path.write_text(probe_text(root / unit, names), encoding="utf-8")
        proc = subprocess.run(
            [clang, *FLAGS, f"-I{(root / unit).parent}", str(path)],
            capture_output=True,
            text=True,
            check=False,
            cwd=root,
            env={**os.environ, "LC_ALL": "C"},
        )
        seen = read_probes(proc.stderr, str(path), names)
        return [
            ((owner, name), View(owner == image, unit, *seen[name][:2]))
            for owner, name in rows
            if name in seen
        ]

    views: dict[tuple[str, str], list[View]] = defaultdict(list)
    with ThreadPoolExecutor(os.cpu_count() or 4) as pool:
        for found in pool.map(run, enumerate(jobs)):
            for key, view in found:
                views[key].append(view)
    return views


def decide(
    views: list[View], accepts: Callable[[str], bool] = str.isidentifier
) -> Decision:
    """Return the verdict of a row's views: the owner's units first, every view agreeing."""
    own = [v for v in views if v.owner_unit] or views
    shapes = set()
    for v in own:
        base, function = element(v.spelled or "", accepts)
        if function:
            return Decision("function", why=f"{v.unit} declares a function")
        shapes.add(base)
    if len(shapes) != 1:
        spelled = sorted({f"{v.spelled} in {v.unit}" for v in own})
        return Decision("conflict", why="; ".join(spelled[:3]))
    sizes = {v.size for v in own if v.size is not None}
    if len(sizes) > 1:
        return Decision("conflict", why=f"sizes {sorted(sizes)}")
    base = shapes.pop()
    size = sizes.pop() if sizes else None
    if base is None:
        return Decision("fill", None, size, why=f"no row type: {own[0].spelled}")
    return Decision("fill", base, size)


def gap(rows: list[Entry], entry: Entry, end: int) -> int | None:
    """Return the bytes from a row to the next row of its table or the image end; None outside the image."""
    if entry.addr >= end:
        return None
    following = [e.addr for e in rows if not e.alias and e.addr > entry.addr]
    return min([*following, end]) - entry.addr


def overlaps_next(rows: list[Entry], entry: Entry, size: int) -> str | None:
    """Return the next row a size would reach into, if any."""
    for e in sorted(rows, key=lambda e: e.addr):
        if (
            not e.alias
            and e.name != entry.name
            and entry.addr < e.addr < entry.addr + size
        ):
            return e.name
    return None


def coverage(tables: dict[str, list[Entry]]) -> dict[str, int]:
    """Count the data rows by what they carry."""
    counts = {"type+size": 0, "size": 0, "type": 0, "neither": 0, "inferred": 0}
    for rows in tables.values():
        for e in rows:
            if e.type == "func":
                continue
            key = (
                "type+size"
                if e.type and e.size
                else "size"
                if e.size
                else "type"
                if e.type
                else "neither"
            )
            counts[key] += 1
            counts["inferred"] += INFERRED in e.source
    return counts
