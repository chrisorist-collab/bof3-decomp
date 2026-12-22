#!/usr/bin/env python3
"""Enforce non-retail seam hygiene across decomp sources and headers.

Checks:
1. Reject multi-statement or braced inline blocks inside PORT(...)/FIX(...)
   macros in src/**/*.c. Every non-matching/portability seam must live in a
   named helper or seam macro (in include/platform/ or the owning file),
   leaving retail function bodies as single readable statements.
2. Require every non-retail function definition (in include/platform/,
   include/hooks/, or under a !MATCHING / !TARGET_PSX / !PSX_ABI /
   HOOK_PROVIDER_ENABLED branch) to carry an explicit provenance qualifier
   at the start of its signature: PORT_HELPER, FIX_HELPER, SEAM_HELPER, or
   MOD_HELPER.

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

SCAN_DIRS = ("include", "src")
SUFFIXES = (".c", ".h")
SEAM_MACRO_EXEMPT_PREFIXES = ("include/platform/", "include/match/", "include/hooks/")
NON_RETAIL_HEADER_PREFIXES = ("include/platform/", "include/hooks/")
TAG_SCAN_EXEMPT_PREFIXES = ("include/match/", "include/platform/psx/")
NON_RETAIL_TAGS = ("PORT_HELPER", "FIX_HELPER", "SEAM_HELPER", "MOD_HELPER")
SEAM_MACRO_RE = re.compile(r"\b(PORT|FIX|HOOK_FIX_DO)\s*\(")

_TOKEN_RE = re.compile(
    r"""
      (?P<comment>/\*.*?\*/|//[^\n]*)
    | (?P<string>"(?:\\.|[^"\\\n])*")
    | (?P<char>'(?:\\.|[^'\\\n])*')
    | (?P<directive>^[ \t]*\#(?:\\\n|[^\n])*)
    | (?P<ident>[A-Za-z_]\w*)
    | (?P<number>\d[\w.]*)
    | (?P<space>[ \t\r]+|\n)
    | (?P<punct>.)
    """,
    re.DOTALL | re.MULTILINE | re.VERBOSE,
)

_NEG_RETAIL_COND_RE = re.compile(
    r"!\s*(?:MATCHING|TARGET_PSX|PSX_ABI)\b"
    r"|\b(?:MATCHING|TARGET_PSX|PSX_ABI)\s*==\s*0\b"
    r"|\bHOOK_PROVIDER_ENABLED\b(?!\s*==\s*0)"
)
_POS_RETAIL_COND_RE = re.compile(
    r"^\s*(?:MATCHING|TARGET_PSX|PSX_ABI)\b"
    r"|!\s*HOOK_PROVIDER_ENABLED\b"
)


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


def _update_pp_stack(stack: list[tuple[str, bool]], directive: str) -> None:
    """Track whether the current preprocessor branch compiles non-retail code."""
    text = directive.lstrip()[1:].lstrip()
    parts = text.split(None, 1)
    if not parts:
        return
    kw = parts[0]
    cond = parts[1] if len(parts) > 1 else ""
    if kw == "if":
        if re.search(r"!\s*HOOK_PROVIDER_ENABLED\b", cond):
            stack.append(("pos", False))
        elif _NEG_RETAIL_COND_RE.search(cond):
            stack.append(("neg", True))
        elif _POS_RETAIL_COND_RE.search(cond):
            stack.append(("pos", False))
        else:
            stack.append(("other", False))
    elif kw in ("ifdef", "ifndef"):
        stack.append(("other", False))
    elif kw == "elif":
        if stack:
            if re.search(r"!\s*HOOK_PROVIDER_ENABLED\b", cond):
                stack[-1] = ("pos", False)
            elif _NEG_RETAIL_COND_RE.search(cond):
                stack[-1] = ("neg", True)
            elif _POS_RETAIL_COND_RE.search(cond):
                stack[-1] = ("pos", False)
            else:
                stack[-1] = ("other", False)
    elif kw == "else":
        if stack:
            kind, _ = stack[-1]
            if kind == "pos":
                stack[-1] = ("pos_else", True)
            else:
                stack[-1] = (kind, False)
    elif kw == "endif":
        if stack:
            stack.pop()


def _function_name(head: list[tuple[str, str, int]]) -> str:
    """Extract the function identifier before the parameter list '(' in a definition head."""
    paren = 0
    for idx in range(len(head) - 1, -1, -1):
        kind, text, _ = head[idx]
        if text == ")":
            paren += 1
        elif text == "(":
            paren -= 1
            if paren == 0 and idx > 0 and head[idx - 1][0] == "ident":
                return head[idx - 1][1]
    return head[0][1] if head else "<unknown>"


def _check_non_retail_tags(rel_path: str, text: str) -> list[str]:
    """Require provenance qualifiers on all non-retail function definitions."""
    if rel_path.startswith(TAG_SCAN_EXEMPT_PREFIXES):
        return []
    always_non_retail = rel_path.startswith(NON_RETAIL_HEADER_PREFIXES)
    violations: list[str] = []
    pp_stack: list[tuple[str, bool]] = []
    head: list[tuple[str, str, int]] = []
    brace_depth = 0
    extern_c_braces: list[int] = []
    paren_depth = 0
    has_top_assign = False
    line = 1

    for match in _TOKEN_RE.finditer(text):
        kind = match.lastgroup
        tok = match.group()
        tok_line = line
        line += tok.count("\n")

        if kind in ("comment", "space"):
            continue
        if kind == "directive":
            _update_pp_stack(pp_stack, tok)
            if brace_depth == 0:
                head.clear()
                paren_depth = 0
                has_top_assign = False
            continue

        if brace_depth > 0:
            if tok == "{":
                brace_depth += 1
            elif tok == "}":
                brace_depth -= 1
                if brace_depth == 0:
                    head.clear()
                    paren_depth = 0
                    has_top_assign = False
            continue

        if tok == "{":
            # Keep `extern "C" { ... }` at top level so enclosed functions are checked.
            if len(head) >= 2 and head[-2][1] == "extern" and head[-1][0] == "string":
                extern_c_braces.append(1)
                head.clear()
                paren_depth = 0
                has_top_assign = False
                continue

            if head and head[-1][1] == ")" and not has_top_assign:
                in_non_retail = always_non_retail or any(nr for _, nr in pp_stack)
                first_tok = head[0][1]
                first_line = head[0][2]
                fn_name = _function_name(head)
                tags_present = [t for _, t, _ in head if t in NON_RETAIL_TAGS]
                has_match = "MATCH" in [t for _, t, _ in head]
                if has_match and tags_present:
                    violations.append(
                        f"{rel_path}:{first_line}: {fn_name}: cannot combine MATCH with {tags_present[0]}"
                    )
                elif in_non_retail and not has_match:
                    if not tags_present:
                        violations.append(
                            f"{rel_path}:{first_line}: {fn_name}: non-retail helper missing provenance tag "
                            f"(prefix with one of {', '.join(NON_RETAIL_TAGS)})"
                        )
                    elif first_tok not in NON_RETAIL_TAGS:
                        violations.append(
                            f"{rel_path}:{first_line}: {fn_name}: provenance tag {tags_present[0]} "
                            "must be the first token of the function signature"
                        )
            brace_depth = 1
            head.clear()
            paren_depth = 0
            has_top_assign = False
            continue

        if tok == "}":
            if extern_c_braces:
                extern_c_braces.pop()
            head.clear()
            paren_depth = 0
            has_top_assign = False
            continue

        if tok == ";" and paren_depth == 0:
            head.clear()
            has_top_assign = False
            continue

        if tok == "(":
            paren_depth += 1
        elif tok == ")" and paren_depth > 0:
            paren_depth -= 1
        elif tok == "=" and paren_depth == 0:
            has_top_assign = True

        head.append((kind or "punct", tok, tok_line))

    return violations


def check_text(rel_path: str, text: str) -> list[str]:
    """Return all seam hygiene violations for one file."""
    violations: list[str] = []
    if rel_path.endswith((".c", ".h")) and not rel_path.startswith(
        SEAM_MACRO_EXEMPT_PREFIXES
    ):
        masked = mask(text)
        for line, macro, body in _extract_calls(masked):
            if _is_multi_statement_block(body):
                snippet = " ".join(body.split())[:80]
                violations.append(
                    f"{rel_path}:{line}: inline multi-statement/braced {macro}({snippet}...) — "
                    "extract into a named PORT_HELPER/FIX_HELPER helper or include/platform/ seam macro"
                )
    violations.extend(_check_non_retail_tags(rel_path, text))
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
        print(f"port-seams: {len(violations)} seam hygiene violation(s) found")
        return 1
    print("port-seams: 0 seam hygiene violations")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
