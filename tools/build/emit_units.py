#!/usr/bin/env python3
"""Write the C sources of every image from the committed Splat layouts, with no disc.

Usage: tools/build/emit_units.py [--output FILE]

One tab-separated row per source, sorted: ``IMAGE SOURCE ASM_DIR``. A source is a row of its
image's layout that has a ``.c`` file under ``src/``; ``ASM_DIR`` is what the build passes as
``-DASM_DIR``. The rows are the sources ``cmake --build`` builds, so a consumer that compiles the
C of the game reads them instead of a compile database, which exists only after a build with the
disc.
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.io import repo_layout, write_atomic
from bof3.resolve.ids import asm_dir
from bof3.resolve.layout import read_splat, source_stem
from bof3.resolve.registry import load_target_manifests


def rows(root: Path) -> list[tuple[str, str, str | None]]:
    """Return ``(image, source, asm_dir)`` for every C source of every layout."""
    found: set[tuple[str, str, str | None]] = set()
    for target, manifest in load_target_manifests(root).items():
        document = read_splat(root / manifest.splat)[1]
        src_dir = document["options"]["src_path"]
        for segment in document.get("segments", []):
            subs = (
                segment.get("subsegments") if isinstance(segment, dict) else [segment]
            )
            for row in subs or []:
                if isinstance(row, dict):
                    name = row.get("name")
                elif isinstance(row, list) and len(row) >= 3:
                    name = row[2]
                else:
                    continue
                if name is None or str(name).startswith("."):
                    continue
                source = f"{source_stem(src_dir, str(name))}.c"
                if (root / source).is_file():
                    found.add((target, source, asm_dir(root / source, root, target)))
    return sorted(found, key=lambda r: (r[0], r[1]))


def main() -> int:
    """Print or write the rows."""
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path)
    args = parser.parse_args()
    root = repo_layout().root
    text = "".join(f"{i}\t{s}\t{a}\n" for i, s, a in rows(root))
    if args.output:
        write_atomic(args.output, text)
    else:
        sys.stdout.write(text)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
