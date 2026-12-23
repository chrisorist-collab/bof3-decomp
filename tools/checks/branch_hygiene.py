#!/usr/bin/env python3
"""Enforce clean main <-> enhanced hook-seam and branch hygiene rules.

Checks:
1. Every `#if !HOOK_PROVIDER_ENABLED` or `#if HOOK_PROVIDER_ENABLED` directive in
   `include/hooks/*.h` must be balanced with an `#else` branch so both retail
   (`HOOK_PROVIDER_ENABLED=0`) and hook-enabled builds stay defined.
2. In `src/**/*.c`, reject `#if !HOOK_PROVIDER_ENABLED` blocks missing `#else`
   (which would drop the hook-enabled path) and require non-`.inc.c` sources
   using `HOOK_VALUE`/`HOOK_UPDATE`/`HOOK_EVENT`/`HOOK_FIX`/`HOOK_FEATURE`/
   `HOOK_CAP` to declare their header dependency (directly or via a same-dir
   header including `hooks/*.h`).
3. With `--diff BASE [HEAD]`, verify `enhanced`-side changes relative to
   `BASE` stay inside the declared hook/seam allowlist instead of drifting in
   unrelated tool, config, or workflow files.

Usage:
    python3 tools/checks/branch_hygiene.py
    python3 tools/checks/branch_hygiene.py --diff origin/main HEAD
"""

from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.paths import ROOT

_PP_RE = re.compile(r"^[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b(.*)$")
_HOOK_GUARD_RE = re.compile(r"\bHOOK_PROVIDER_ENABLED\b")
_NEG_HOOK_GUARD_RE = re.compile(
    r"!\s*HOOK_PROVIDER_ENABLED\b|\bHOOK_PROVIDER_ENABLED\s*==\s*0\b"
)
_LOCAL_INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include\s+"([^"]+)"', re.M)
_HOOK_CALL_RE = re.compile(
    r"\b(?:HOOK_VALUE|HOOK_UPDATE|HOOK_EVENT|HOOK_FIX|HOOK_FEATURE|HOOK_CAP)\s*\("
)
_HOOK_INCLUDE_RE = re.compile(r'^[ \t]*#[ \t]*include\s+[<"]hooks/[^>"]+[>"]', re.M)

# Paths allowed to differ between `enhanced` and `main` beyond `src/` and `include/`.
_ENHANCED_ALLOWED_PREFIXES = (
    "src/",
    "include/hooks/",
    "include/game/",
    "include/menu/",
    "include/slus/",
    "config/hooks.toml",
    "config/kept/",
    "config/naming_tags.toml",
    "docs/mod-hooks.md",
    "docs/README.md",
    "docs/portability.md",
    "docs/seams.md",
    "docs/subsystems.md",
    "AGENTS.md",
    "README.md",
    "tools/README.md",
    "tools/gate.txt",
    "tools/build/native.py",
    "tools/checks/branch_hygiene.py",
    "tools/checks/mod_hooks.py",
    "tools/checks/names.py",
    "tools/checks/port_seams.py",
    "tools/bof3/status/claims.py",
    "tools/harness/mod_hooks_prelude.h",
    "tools/tests/",
)


def _strip_comments(text: str) -> str:
    """Replace C block and line comments with spaces while keeping newlines."""

    def _blank(match: re.Match[str]) -> str:
        return "".join("\n" if ch == "\n" else " " for ch in match.group(0))

    return re.sub(r"/\*.*?\*/|//[^\n]*", _blank, text, flags=re.DOTALL)


def check_hook_guards(
    path: Path, text: str, *, require_else_on_positive: bool
) -> list[str]:
    """Require hook-provider guards to carry `#else` where both modes must exist."""
    errors: list[str] = []
    # Each entry: [must_have_else, start_line, has_else]
    stack: list[list[object]] = []
    for lineno, line in enumerate(text.splitlines(), 1):
        match = _PP_RE.match(line)
        if not match:
            continue
        kw, rest = match.group(1), match.group(2)
        if kw in ("if", "ifdef", "ifndef"):
            if require_else_on_positive:
                must_have_else = bool(_HOOK_GUARD_RE.search(rest))
            else:
                must_have_else = bool(_NEG_HOOK_GUARD_RE.search(rest))
            stack.append([must_have_else, lineno, False])
        elif kw == "else" and stack:
            stack[-1][2] = True
        elif kw == "endif" and stack:
            must_have_else, start_line, has_else = stack.pop()
            if must_have_else and not has_else:
                errors.append(
                    f"{path}:{start_line}: #if [!]HOOK_PROVIDER_ENABLED block missing #else fallback"
                )
    return errors


def _includes_hooks_header(root: Path, source: Path, text: str) -> bool:
    """Return True if `text` or any same-directory/include header it includes pulls `hooks/*.h`."""
    if _HOOK_INCLUDE_RE.search(text):
        return True
    for inc in _LOCAL_INCLUDE_RE.findall(text):
        for candidate in (source.parent / inc, root / "include" / inc):
            if candidate.is_file() and _HOOK_INCLUDE_RE.search(
                candidate.read_text(encoding="utf-8", errors="ignore")
            ):
                return True
    return False


def check_hook_includes(
    root: Path, source: Path, rel: Path, raw_text: str
) -> list[str]:
    """Require non-`.inc.c` C sources invoking hook macros to include `hooks/*.h`."""
    if source.name.endswith(".inc.c"):
        return []
    cleaned = _strip_comments(raw_text)
    if _HOOK_CALL_RE.search(cleaned) and not _includes_hooks_header(
        root, source, cleaned
    ):
        return [f"{rel}: calls HOOK_* macro without including a hooks/*.h header"]
    return []


def check_tree(root: Path) -> list[str]:
    """Check hook guard balance and includes under `include/hooks/` and `src/`."""
    errors: list[str] = []
    hooks_dir = root / "include" / "hooks"
    if hooks_dir.is_dir():
        for header in sorted(hooks_dir.rglob("*.h")):
            rel = header.relative_to(root)
            text = header.read_text(encoding="utf-8")
            errors.extend(check_hook_guards(rel, text, require_else_on_positive=True))

    src_dir = root / "src"
    if src_dir.is_dir():
        for source in sorted(src_dir.rglob("*.c")):
            rel = source.relative_to(root)
            text = source.read_text(encoding="utf-8")
            errors.extend(check_hook_guards(rel, text, require_else_on_positive=False))
            errors.extend(check_hook_includes(root, source, rel, text))
    return errors


def check_diff_scope(root: Path, base: str, head: str) -> list[str]:
    """Flag files changed between `base` and `head` outside the enhanced seam allowlist."""
    out = subprocess.check_output(
        ["git", "-C", str(root), "diff", "--name-only", f"{base}..{head}"],
        text=True,
    )
    errors: list[str] = []
    for rel in sorted(line.strip() for line in out.splitlines() if line.strip()):
        if not any(rel == p or rel.startswith(p) for p in _ENHANCED_ALLOWED_PREFIXES):
            errors.append(
                f"{rel}: drifted outside enhanced seam allowlist relative to {base}"
            )
    return errors


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--diff",
        nargs="+",
        metavar="REF",
        help="Check changed paths for BASE [HEAD] against the enhanced allowlist.",
    )
    parser.add_argument(
        "--root",
        type=Path,
        default=ROOT,
        help="Repository root to inspect (defaults to this repository).",
    )
    args = parser.parse_args(argv)

    errors = check_tree(args.root)
    if args.diff:
        if len(args.diff) not in (1, 2):
            parser.error("--diff accepts BASE or BASE HEAD")
        base = args.diff[0]
        head = args.diff[1] if len(args.diff) == 2 else "HEAD"
        errors.extend(check_diff_scope(args.root, base, head))

    if errors:
        for err in errors:
            print(err, file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
