#!/usr/bin/env python3
"""Baseline-ratcheted checker for magic code literals and ``FAKE_NO_PROTO`` calls.

Scans tracked C sources under ``src/`` (including ``.inc.c``) while cleanly
exempting static ROM data tables (``data.c``, ``data*.c``, ``overlay_data*.c``,
``*_data.c``, ``*_data_*.c``, ``*_Data.c``, ``D_*.c``).

Rules:
- ``ui-hex-coord``: hexadecimal pixel coordinate or dimension literal passed to
  a ``UI_*`` (or ``WinDrawCueText``) layout argument (write decimal or a named
  layout constant).
- ``ui-text-color``: bare integer literal passed as the palette/color argument
  of a ``UI_TextDraw*`` call (use ``UI_TEXT_*`` from ``include/slus/ui.h``).
- ``ui-window-style``: bare integer literal passed as the frame/outline style
  argument of ``UI_WindowDraw*`` (use ``UI_WINDOW_*`` from
  ``include/game/functions.h``).
- ``raw-msg-offset``: raw numeric message index or base offset in
  ``MESSAGE_TABLE_TEXT(table, expr)`` (use a named ``MSG_*`` / ``*_BASE``
  constant).
- ``frame-hex``: hexadecimal frame count/duration assigned to or compared with
  a timer/frame/tick/delay/wait/cooldown variable or passed to
  ``UI_WindowWaitEffect`` / ``Scene_StartToggleLock`` (write decimal or a named
  constant; ``0xFF``/``0xFFFF`` sentinels are ignored).
- ``step-mul-hex``: hexadecimal step multiplier applied to a
  tick/count/step/frame/timer/delay value (write decimal or a named constant).
- ``fake-no-proto``: ``FAKE_NO_PROTO(...)`` call site (remove whenever the real
  prototype preserves retail PS1 bytes).

Baseline: ``config/kept/magic_values.txt`` (one sorted ``rule:path:detail`` line
per remaining occurrence). New occurrences fail; resolved occurrences also fail
until removed from the baseline so the count only shrinks.

Usage:
    python3 tools/checks/magic_values.py [--list | --summary | --write]
"""

from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.paths import ROOT
from checks.quality import call_args
from harness import cparse

BASELINE_REL = "config/kept/magic_values.txt"

DATA_TABLE_NAME = re.compile(
    r"^(?:D_.*|data.*|overlay_data.*|.*_data(?:_\d+)?|.*_Data)\.c$"
)

# Callee -> argument indices carrying pixel coordinates or dimensions.
UI_COORD_ARGS: dict[str, tuple[int, ...]] = {
    "UI_WindowDraw": (0, 1, 2, 3),
    "UI_WindowDrawOutline": (0, 1, 2, 3),
    "UI_WindowDrawFrame": (0, 1, 2, 3),
    "UI_WindowDrawBoxOutline": (0, 1, 2, 3),
    "UI_WindowDrawPanelBox": (0, 1, 2, 3),
    "UI_WindowDrawLine": (0, 1, 2, 3),
    "UI_WindowDrawPanel": (0, 1, 2, 3),
    "UI_TextDraw": (0, 1),
    "UI_TextDrawString": (0, 1),
    "UI_TextDrawASCII": (0, 1),
    "UI_TextDrawGlyphString": (0, 1),
    "UI_TextDrawAt": (0, 1),
    "UI_CursorDraw": (0, 1),
    "UI_CursorDrawName": (0, 1),
    "UI_CursorDrawBox": (0, 1, 2, 3),
    "UI_SpriteDraw": (0, 1),
    "UI_SpriteDrawRun": (0, 1),
    "UI_IconDraw": (0, 1),
    "UI_IconDrawCell": (1, 2, 3, 4),
    "UI_ListDrawItemRow": (0, 1),
    "UI_ListDrawScrollbar": (2, 3),
    "UI_MessageDrawWaitMarker": (0, 1),
    "WinDrawCueText": (0, 1),
}

# Callee -> argument indices carrying a stage-palette text color/cell.
UI_TEXT_COLOR_ARGS: dict[str, tuple[int, ...]] = {
    "UI_TextDraw": (2,),
    "UI_TextDrawGlyphs": (0,),
    "UI_TextDrawString": (2,),
    "UI_TextDrawASCII": (2,),
    "UI_TextDrawGlyphString": (2,),
    "UI_TextDrawGlyph": (0,),
}

# Callee -> argument indices carrying UI_WindowDraw* style/outline flags.
UI_WINDOW_STYLE_ARGS: dict[str, tuple[int, ...]] = {
    "UI_WindowDraw": (4,),
    "UI_WindowDrawOutline": (4,),
    "UI_WindowDrawFrame": (4,),
}

# Callee -> argument indices carrying a wait frame count.
WAIT_FRAME_ARGS: dict[str, tuple[int, ...]] = {
    "UI_WindowWaitEffect": (0,),
    "Scene_StartToggleLock": (0,),
}

HEX_RE = re.compile(r"\b(0[xX][0-9A-Fa-f]+)[uUlL]*\b")
BARE_INT_RE = re.compile(r"^-?\s*(?:0[xX][0-9A-Fa-f]+|[0-9]+)[uUlL]*$")
BITWISE_RE = re.compile(r"[&|^~]|<<|>>")
FAKE_NO_PROTO_RE = re.compile(r"\bFAKE_NO_PROTO\s*\(\s*([A-Za-z_]\w*)\s*\)")
RANDOM_CALL_RE = re.compile(r"\bRANDOM_(?:MASK|MOD)\s*\([^)]*\)")
RAW_MSG_LIT_RE = re.compile(r"\b(0[xX][0-9A-Fa-f]+|[1-9][0-9]+)[uUlL]*\b")
SENTINEL_HEX = frozenset({0x0, 0x1, 0xFF, 0xFFFF, 0xFFFFFFFF})
FRAME_HEX_RE = re.compile(
    r"\b([A-Za-z_0-9]*(?:timer|frames?|tick|delay|wait|cooldown|duration)[A-Za-z_0-9]*)"
    r"\s*(?:[=<>!]=|[-+]?=|[<>])\s*(0[xX][0-9A-Fa-f]+)[uUlL]*\b"
)
STEP_MUL_HEX_RE = re.compile(
    r"(?:\b([A-Za-z_0-9]*(?:tick|count|counter|step|frame|timer|delay)[A-Za-z_0-9]*)"
    r"|\(\s*([A-Za-z_0-9]*(?:tick|count|counter|step|frame|timer|delay)[A-Za-z_0-9]*)\s*&\s*[^)]+\))"
    r"\s*\*\s*(0[xX][0-9A-Fa-f]+)[uUlL]*\b"
)


def is_exempt_path(rel: str) -> bool:
    """Return True for files excluded from magic-value code scanning."""
    if not rel.startswith("src/") or not rel.endswith(".c"):
        return True
    return bool(DATA_TABLE_NAME.match(Path(rel).name))


def _norm_hex(token: str) -> str:
    return f"0x{int(token, 16):X}"


def violations(source: str, path: str) -> list[str]:
    """Return ``rule:path:detail`` entries for one C source file."""
    plain = cparse.strip_comments(source)
    found: list[str] = []

    for match in FAKE_NO_PROTO_RE.finditer(plain):
        found.append(f"fake-no-proto:{path}:{match.group(1)}")

    # Unwrap FAKE_NO_PROTO(fn)(...) so the underlying UI_* call is still checked.
    unwrapped = FAKE_NO_PROTO_RE.sub(r"\1", plain)

    for callee, args in call_args(unwrapped):
        if callee in UI_COORD_ARGS:
            for idx in UI_COORD_ARGS[callee]:
                if idx >= len(args):
                    continue
                expr = args[idx]
                if BITWISE_RE.search(expr):
                    continue
                for lit in HEX_RE.finditer(expr):
                    found.append(
                        f"ui-hex-coord:{path}:{callee}[{idx}]={_norm_hex(lit.group(1))}"
                    )
        if callee in UI_TEXT_COLOR_ARGS:
            for idx in UI_TEXT_COLOR_ARGS[callee]:
                if idx < len(args) and BARE_INT_RE.match(args[idx].strip()):
                    val = int(args[idx].strip().rstrip("uUlL"), 0)
                    found.append(f"ui-text-color:{path}:{callee}[{idx}]={val}")
        if callee in UI_WINDOW_STYLE_ARGS:
            for idx in UI_WINDOW_STYLE_ARGS[callee]:
                if idx < len(args) and BARE_INT_RE.match(args[idx].strip()):
                    raw = args[idx].strip().rstrip("uUlL")
                    val = int(raw, 0)
                    tag = f"0x{val:X}" if raw.lower().startswith("0x") else str(val)
                    found.append(f"ui-window-style:{path}:{callee}[{idx}]={tag}")
        if callee in WAIT_FRAME_ARGS:
            for idx in WAIT_FRAME_ARGS[callee]:
                if idx < len(args):
                    m = HEX_RE.fullmatch(args[idx].strip())
                    if m and int(m.group(1), 16) not in SENTINEL_HEX:
                        found.append(
                            f"frame-hex:{path}:{callee}={_norm_hex(m.group(1))}"
                        )
        if callee == "MESSAGE_TABLE_TEXT" and len(args) >= 2:
            expr = RANDOM_CALL_RE.sub("", args[1])
            for lit in RAW_MSG_LIT_RE.finditer(expr):
                tok = lit.group(1)
                tag = _norm_hex(tok) if tok.lower().startswith("0x") else tok
                found.append(f"raw-msg-offset:{path}:{tag}")

    for match in FRAME_HEX_RE.finditer(plain):
        val = int(match.group(2), 16)
        if val not in SENTINEL_HEX:
            found.append(
                f"frame-hex:{path}:{match.group(1)}={_norm_hex(match.group(2))}"
            )

    for match in STEP_MUL_HEX_RE.finditer(plain):
        ident = match.group(1) or match.group(2)
        val = int(match.group(3), 16)
        if val not in SENTINEL_HEX:
            found.append(f"step-mul-hex:{path}:{ident}*{_norm_hex(match.group(3))}")

    return found


def scan(root: Path = ROOT) -> Counter[str]:
    """Scan all tracked non-data C sources under ``root/src``."""
    sites: Counter[str] = Counter()
    for rel in cparse.tracked_c(root):
        if is_exempt_path(rel):
            continue
        sites.update(violations(cparse.read(root, rel), rel))
    return sites


def load_baseline(path: Path) -> Counter[str]:
    """Read newline-delimited baseline entries; missing file counts as empty."""
    if not path.is_file():
        return Counter()
    return Counter(
        line.strip()
        for line in path.read_text(encoding="utf-8").splitlines()
        if line.strip() and not line.lstrip().startswith("#")
    )


def format_summary(sites: Counter[str]) -> str:
    """Return a concise per-rule count summary plus total."""
    by_rule: Counter[str] = Counter()
    for entry, count in sites.items():
        by_rule[entry.partition(":")[0]] += count
    lines = [f"{rule}: {by_rule[rule]}" for rule in sorted(by_rule)]
    lines.append(f"total: {sum(by_rule.values())}")
    return "\n".join(lines)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--list", action="store_true", help="print sorted findings")
    mode.add_argument("--summary", action="store_true", help="print counts per rule")
    mode.add_argument(
        "--write", action="store_true", help=f"write sorted findings to {BASELINE_REL}"
    )
    args = parser.parse_args(argv)

    sites = scan(ROOT)
    baseline_path = ROOT / BASELINE_REL
    if args.list:
        for entry in sorted(sites.elements()):
            print(entry)
        return 0
    if args.summary:
        print(format_summary(sites))
        return 0
    if args.write:
        baseline_path.parent.mkdir(parents=True, exist_ok=True)
        text = "\n".join(sorted(sites.elements()))
        baseline_path.write_text(f"{text}\n" if text else "", encoding="utf-8")
        print(f"magic-values: wrote {sum(sites.values())} entries to {BASELINE_REL}")
        return 0

    baseline = load_baseline(baseline_path)
    added = sorted((sites - baseline).elements())
    stale = sorted((baseline - sites).elements())
    for entry in added:
        print(f"magic-values: new violation: {entry}")
    for entry in stale:
        print(f"magic-values: remove stale baseline entry: {entry}")
    if added or stale:
        print(
            f"magic-values: {len(added)} new, {len(stale)} stale against {BASELINE_REL}"
        )
        return 1
    print(f"magic-values: ok ({sum(sites.values())} baselined)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
