#!/usr/bin/env python3
"""Fail when an inventory or zenny write is missing from docs/mod-hooks.md or loses its hook.

The sites are every call of `Item_Add`, `Party_AddZenny` and `Game_RewardZenny` and every write
to `g_SaveData.zenny` (a direct assignment or a taken address) under `src/` and `include/`. Each
site's file, enclosing function (or macro) and callee must match one row of the inventory table in
docs/mod-hooks.md, as many rows as sites. A row whose classification starts with `reward` must
pass its amount through `HOOK_VALUE(HOOK_REWARD_...)` or `HOOK_VALUE(HOOK_PRICE_...)` in the call
itself.
Line numbers in the table are a guide and are not checked.

Usage: tools/checks/mod_hooks.py          check
       tools/checks/mod_hooks.py --list   print the sites as table rows
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DOC = ROOT / "docs" / "mod-hooks.md"
CALLEES = ("Item_Add", "Party_AddZenny", "Game_RewardZenny")
CALL = re.compile(r"\b(" + "|".join(CALLEES) + r")\s*\(")
ZENNY_WRITE = re.compile(
    r"&g_SaveData\.zenny\b|\bg_SaveData\.zenny\s*(?:[-+*/|&^]|<<|>>)?=(?!=)"
)
DEFINITION = re.compile(
    r"^(?:MATCH\s+|static\s+|inline\s+)*[A-Za-z_][\w \t\*]*?\b(\w+)\s*\([^;]*$"
)
MACRO = re.compile(r"^[ \t]*#\s*define\s+(\w+)\(")
HOOKED = re.compile(r"\bHOOK_VALUE\s*\(\s*HOOK_(?:REWARD|PRICE)_")
ROW = re.compile(
    r"^\|\s*`([^`:]+):([^`:]+):(\d+)`\s*\|\s*`([^`]+)`\s*\|\s*([^|]+?)\s*\|"
)
KEYWORDS = {"if", "for", "while", "switch", "return", "sizeof"}


def enclosing(lines: list[str], index: int) -> str:
    """The function or macro around lines[index], from the nearest definition line above it."""
    for i in range(index, -1, -1):
        line = lines[i]
        m = MACRO.match(line)
        if m:
            return m.group(1)
        if line[:1] in ("", " ", "\t", "/", "*", "#", "}", "{"):
            continue
        m = DEFINITION.match(line)
        if m and m.group(1) not in KEYWORDS:
            return m.group(1)
    return "<file>"


def call_text(text: str, start: int) -> str:
    """The text of the call whose name starts at text[start], through its closing parenthesis."""
    depth = 0
    for i in range(text.index("(", start), len(text)):
        if text[i] == "(":
            depth += 1
        elif text[i] == ")":
            depth -= 1
            if depth == 0:
                return text[start : i + 1]
    return text[start:]


def sites() -> list[tuple[str, str, int, str, str]]:
    """(path, function, line, callee, call text) for every site, definitions and prototypes excluded."""
    found = []
    paths = sorted(
        p
        for d in ("src", "include")
        for p in (ROOT / d).rglob("*")
        if p.suffix in (".c", ".h")
    )
    for path in paths:
        text = path.read_text(errors="replace")
        if not (CALL.search(text) or ZENNY_WRITE.search(text)):
            continue
        rel = path.relative_to(ROOT).as_posix()
        lines = text.split("\n")
        starts = [0]
        for line in lines:
            starts.append(starts[-1] + len(line) + 1)
        for n, line in enumerate(lines):
            code = line.split("//")[0]
            if code.lstrip().startswith(("*", "/*")):
                continue
            for m in CALL.finditer(code):
                if DEFINITION.match(line) and enclosing(lines, n) == m.group(1):
                    continue  # the definition itself
                if re.match(r"^\s*(?:bool|s32|void)\s+" + m.group(1), line):
                    continue  # a prototype
                body = call_text(text, starts[n] + m.start())
                found.append((rel, enclosing(lines, n), n + 1, m.group(1), body))
            for _m in ZENNY_WRITE.finditer(code):
                found.append(
                    (rel, enclosing(lines, n), n + 1, "g_SaveData.zenny", code.strip())
                )
    return found


def rows() -> list[tuple[str, str, int, str, str]]:
    """(path, function, line, callee, classification) for every inventory row of the doc."""
    out = []
    inventory = False
    for line in DOC.read_text().splitlines():
        if line.startswith("## "):
            inventory = line.strip() == "## Inventory"
        m = ROW.match(line) if inventory else None
        if m:
            out.append(
                (m.group(1), m.group(2), int(m.group(3)), m.group(4), m.group(5))
            )
    return out


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument(
        "--list", action="store_true", help="print the sites as table rows"
    )
    args = parser.parse_args()
    found = sites()
    if args.list:
        for rel, func, line, callee, body in found:
            hooked = "hooked" if HOOKED.search(body) else ""
            print(f"| `{rel}:{func}:{line}` | `{callee}` | {hooked} |")
        return 0
    if not DOC.exists():
        print(f"mod-hooks: {DOC.relative_to(ROOT)} is missing", file=sys.stderr)
        return 1
    table = rows()
    want = Counter((r, f, c) for r, f, _, c, _ in found)
    have = Counter((r, f, c) for r, f, _, c, _ in table)
    kinds = {}
    for r, f, _, c, kind in table:
        kinds.setdefault((r, f, c), set()).add(kind.split()[0].strip("*").lower())
    errors = []
    for key in sorted(want | have):
        if want[key] != have[key]:
            r, f, c = key
            errors.append(
                f"{r}: {f} has {want[key]} {c} site(s), docs/mod-hooks.md lists {have[key]}"
            )
    for rel, func, line, callee, body in found:
        if kinds.get((rel, func, callee)) == {"reward"} and not HOOKED.search(body):
            errors.append(
                f"{rel}:{line}: {func} is a reward site but its {callee} call has no HOOK_VALUE reward tag"
            )
    for e in errors:
        print(f"mod-hooks: {e}", file=sys.stderr)
    if not errors:
        print(f"mod-hooks: {len(found)} sites listed")
    return 1 if errors else 0


if __name__ == "__main__":
    sys.exit(main())
