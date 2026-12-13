#!/usr/bin/env python3
"""Check public header include layers and format-header purity.

Reads ``config/include_layers.toml`` and checks every header under ``include/``
(excluding ``include/platform/psx/psyq/``):

1. Every header's top-level unit (folder or top-level file) is assigned a layer
   in ``[layers]``, and every ``#include`` targeting ``include/`` stays within
   the same unit or points to a strictly lower layer.
2. Every header listed in ``[format].headers`` includes only the configured primitive headers (or
   another format header) and declares no ``extern`` variables or function
   prototypes.

Usage: python3 tools/checks/include_layers.py
"""

from __future__ import annotations

import re
import sys
import tomllib
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from harness.cparse import mask

CONFIG = Path("config/include_layers.toml")
INCLUDE_ROOT = Path("include")

BLOCK_OR_LINE_COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)[">]', re.M)
EXTERN_RE = re.compile(r"\bextern\b")
PROTOTYPE_RE = re.compile(
    r"^[ \t]*(?!#)(?!typedef\b)(?!ASSERT_[A-Z_]+\s*\()[A-Za-z_][A-Za-z0-9_ \t*]*\b([A-Za-z_][A-Za-z0-9_]*)[ \t]*\([^;{}]*\)[ \t]*;[ \t]*$",
    re.M,
)


def strip_comments(text: str) -> str:
    """Replace C comments with spaces while keeping line count and string literals."""
    return BLOCK_OR_LINE_COMMENT.sub(
        lambda m: "\n" * m.group(0).count("\n") or " ", text
    )


def unit_of(rel: str) -> str:
    """Top-level folder or file name relative to ``include/``."""
    return rel.split("/", 1)[0] if "/" in rel else rel


def resolve_include(header: Path, target: str, include_root: Path) -> str | None:
    """Return path relative to ``include_root`` if ``target`` lives under it, else None."""
    for base in (include_root, include_root / "platform/psx/psyq", header.parent):
        candidate = (base / target).resolve()
        try:
            rel = candidate.relative_to(include_root.resolve()).as_posix()
        except ValueError:
            continue
        if candidate.is_file():
            return rel
    return None


def check_format_header(
    rel: str,
    text: str,
    header: Path,
    include_root: Path,
    allowed_includes: set[str],
    format_rels: set[str],
) -> list[str]:
    """Return purity violations for one format header."""
    problems: list[str] = []
    no_comments = strip_comments(text)
    for match in INCLUDE_RE.finditer(no_comments):
        raw = match.group(1)
        resolved = resolve_include(header, raw, include_root)
        if resolved is None or (
            resolved not in allowed_includes and resolved not in format_rels
        ):
            problems.append(
                f"{header.as_posix()}: format header includes {raw!r}; "
                f"only {sorted(allowed_includes)} and format headers are allowed"
            )
    masked = mask(text)
    if EXTERN_RE.search(masked):
        problems.append(
            f"{header.as_posix()}: format header declares extern state; "
            "move runtime globals to the owning system header"
        )
    for match in PROTOTYPE_RE.finditer(masked):
        problems.append(
            f"{header.as_posix()}: format header declares function {match.group(1)}(); "
            "move prototypes to the owning system header"
        )
    return problems


def check_tree(
    include_root: Path = INCLUDE_ROOT, config_path: Path = CONFIG
) -> list[str]:
    """Check include layers and format headers under ``include_root``."""
    if not config_path.is_file():
        return []
    data = tomllib.loads(config_path.read_text(encoding="utf-8"))
    layers: dict[str, int] = {str(k): int(v) for k, v in data.get("layers", {}).items()}
    fmt = data.get("format", {})
    format_headers = {str(p) for p in fmt.get("headers", [])}
    allowed_includes = {str(p) for p in fmt.get("allowed_includes", ["types.h"])}
    format_rels = {
        p[len("include/") :] if p.startswith("include/") else p for p in format_headers
    }

    problems: list[str] = []
    if not include_root.is_dir():
        return problems

    for header in sorted(include_root.rglob("*.h")):
        rel = header.relative_to(include_root).as_posix()
        src_unit = unit_of(rel)
        if rel.startswith("platform/psx/psyq/"):
            continue
        if src_unit not in layers:
            problems.append(
                f"{header.as_posix()}: unknown include layer unit {src_unit!r}; "
                f"add it to {config_path.as_posix()}"
            )
            continue
        text = header.read_text(encoding="utf-8", errors="replace")
        src_layer = layers[src_unit]
        for match in INCLUDE_RE.finditer(strip_comments(text)):
            raw = match.group(1)
            resolved = resolve_include(header, raw, include_root)
            if resolved is None:
                continue
            tgt_unit = unit_of(resolved)
            if tgt_unit == src_unit:
                continue
            if tgt_unit not in layers:
                problems.append(
                    f"{header.as_posix()}: includes {raw!r} in unknown layer unit {tgt_unit!r}"
                )
                continue
            tgt_layer = layers[tgt_unit]
            if tgt_layer >= src_layer:
                problems.append(
                    f"{header.as_posix()} (L{src_layer} {src_unit}): forbidden include "
                    f"of {resolved} (L{tgt_layer} {tgt_unit}); may only include same unit or < L{src_layer}"
                )
        if f"include/{rel}" in format_headers or rel in format_rels:
            problems.extend(
                check_format_header(
                    rel, text, header, include_root, allowed_includes, format_rels
                )
            )
    return problems


def main(argv: list[str]) -> int:
    if argv and argv[0] in ("-h", "--help"):
        print(__doc__.strip())
        return 0
    if argv:
        print("usage: python3 tools/checks/include_layers.py", file=sys.stderr)
        return 2
    problems = check_tree()
    for problem in problems:
        print(problem, file=sys.stderr)
    if problems:
        print(f"check-include-layers: {len(problems)} violation(s)", file=sys.stderr)
        return 1
    print("check-include-layers: ok")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
