#!/usr/bin/env python3
"""Reject multi-statement or braced inline blocks inside PORT(...)/FIX(...) macros.

Every non-matching/portability seam must live in a named static inline helper or
clean named seam macro (in include/platform/ or the owning file), leaving retail
function bodies as single readable statements.

Usage: python3 tools/checks/port_seams.py
"""

from __future__ import annotations

import re
import sys
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.paths import ROOT
from harness.cparse import mask

SCAN_DIRS = ("src",)
SUFFIXES = (".c",)
EXEMPT_PREFIXES = ("include/platform/", "include/match/", "include/hooks/")
SEAM_MACRO_RE = re.compile(r"\b(PORT|FIX|HOOK_FIX_DO)\s*\(")


def _extract_calls(masked: str) -> list[tuple[int, str, str]]:
    """Return (1-based line, macro_name, inner_body) for each seam macro call."""
    calls: list[tuple[int, str, str]] = []
    for match in SEAM_MACRO_RE.finditer(masked):
        macro = match.group(1)
        pos = match.end()
        depth = 1
        while pos < len(masked) and depth > 0:
            ch = masked[pos]
            if ch == "(":
                depth += 1
            elif ch == ")":
                depth -= 1
            pos += 1
        if depth != 0:
            continue
        body = masked[match.end() : pos - 1]
        line = masked.count("\n", 0, match.start()) + 1
        calls.append((line, macro, body))
    return calls


def _is_multi_statement_block(body: str) -> bool:
    """Return True when a PORT/FIX macro argument contains a braced multi-statement block or >= 2 statements."""
    stripped = body.strip()
    if not stripped:
        return False
    # Allow simple aggregate initializer fragments like PORT(= {0}).
    if stripped.startswith("="):
        return False
    # Count semicolons outside for(...) headers.
    without_for_hdr = re.sub(r"\bfor\s*\([^)]*\)", "", stripped)
    semicolons = without_for_hdr.count(";")
    if semicolons >= 2:
        return True
    if "{" in stripped and "\n" in stripped:
        return True
    if "{" in stripped and re.search(r"\bif\s*\(\s*1\s*\)", stripped):
        return True
    if "{" in stripped and re.search(r"\}\s*else\b", stripped):
        return True
    return False


def check_text(rel_path: str, text: str) -> list[str]:
    """Return violation lines for one source file."""
    if rel_path.startswith(EXEMPT_PREFIXES):
        return []
    masked = mask(text)
    violations: list[str] = []
    for line, macro, body in _extract_calls(masked):
        if _is_multi_statement_block(body):
            snippet = " ".join(body.split())[:80]
            violations.append(
                f"{rel_path}:{line}: inline multi-statement/braced {macro}({snippet}...) — "
                "extract into a named static inline helper or include/platform/ seam macro"
            )
    return violations


def scan(root: Path = ROOT) -> list[str]:
    """Scan include/ and src/ under root and return all violations."""
    violations: list[str] = []
    for folder in SCAN_DIRS:
        base = root / folder
        if not base.is_dir():
            continue
        for path in sorted(base.rglob("*")):
            if path.suffix not in SUFFIXES or not path.is_file():
                continue
            rel = path.relative_to(root).as_posix()
            violations.extend(check_text(rel, path.read_text(errors="ignore")))
    return violations


def main() -> int:
    violations = scan(ROOT)
    for item in violations:
        print(item)
    if violations:
        print(
            f"port-seams: {len(violations)} inline multi-statement PORT/FIX block(s) found"
        )
        return 1
    print("port-seams: 0 inline multi-statement PORT/FIX blocks")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
