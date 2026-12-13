#!/usr/bin/env python3
"""`check-portability`: the portability seams hold (docs/portability.md).

1. No `#if` on TARGET_PSX, MATCHING, a port symbol, a compiler or an OS outside the seam headers (`#if USE_ASM` is the exception).
2. No integer-literal-to-pointer cast and no raw RAM, scratchpad or hardware address literal outside the memory-seam macros
   (a `#define` that names an address is the one other place).
3. No `__attribute__`, `asm`, `typeof` or statement expression outside the seam headers.
4. Each conditional testing AVOID_UB needs a reason in the same list, rule `avoid-ub`.
5. Game code includes the SDK through platform/platform.h only.

A violation must be counted in config/kept/portability.toml (`kind` is the rule, then `file`, `count`, `reason`). A count that differs from the
file's real count fails both ways, so the list only shrinks.

Usage: tools/checks/portability.py
"""

from __future__ import annotations

import sys
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

import re
import tomllib
from collections import Counter

from bof3.adapters.git import ls_files
from bof3.core.paths import ROOT
from checks.include_layers import INCLUDE_RE, resolve_include
from checks.quality import literal_args
from harness.cparse import avoid_ub_guards, mask

# The native ordering-table tag can be wider than one PlayStation word.
PACKET_SIZE_ARGS = {
    "GFX_AddPrim": (1,),
    "Area_CellAddPrim": (3,),
    "Battle_CellAddPrims": (5,),
    "Area_ReservePrimBytes": (0,),
}
KEPT = "config/kept/portability.toml"
SEAM_PREFIXES = (
    "include/platform/",
    "include/hooks/",
    "include/match/",
)
SEAMS = {"include/types.h"}
CONDITIONAL = re.compile(r"^\s*#\s*(?:if|ifdef|ifndef|elif|elifdef|elifndef)\b(.*)")
PLATFORM = re.compile(
    r"\b(?:TARGET_PSX|PSX_ABI|DECOMP_\w+|MATCHING|NON_MATCHING|BOF3_PORT|M2CTX|PORT_\w+|__GNUC__|__clang__|_MSC_VER|__STDC__|"
    r"__STDC_VERSION__|__cplusplus|__linux__|_WIN32|__APPLE__|__mips__|__psx__|__x86_64__|__i386__)\b"
)
DIALECT = re.compile(
    r"\b\w+\s*\.\.\.|__attribute__|__asm__|__declspec\b|__builtin_\w+|\basm\s*\(|\bregister\b[^;]*\basm\b|\btypeof\b|__typeof__|\(\{"
)
ADDRESS = r"(?i:0x(?:(?:[8A]0[01]|BFC)[0-9A-F]{5}|1F80[0-9A-F]{4})[UL]*\b)"
ADDRESS_MACRO = (
    r"\b(?:PSX_ARENA_\w+|SCRATCH_PAD|SP\s*\(|SCENE_TABLE_BASE|RESOURCE_TABLE_BASE|"
    r"BATTLE_SCRIPT_TABLE|AREA_WORK\b|AREA_PALETTE_WORK|AREA_PALETTE_ARENA\w*|AREA_PALETTE_UPLOAD_ROW\s*\()"
)
POINTER_CAST = re.compile(
    r"\(\s*(?:(?:const|volatile|struct|unsigned)\s+)*[A-Za-z_]\w*\s*\*+\s*\)\s*\(?\s*(?:"
    + ADDRESS
    + r"|"
    + ADDRESS_MACRO
    + r")"
)
RAW = re.compile(ADDRESS)
STRIDE_MAGIC = re.compile(
    r"\b(?:ACTOR_SIZE|FISHING_ROW_STRIDE|BATTLE_ENTRY_STRIDE|ACTOR_LINK_MULTIPLIER|"
    r"0[xX][dD]79435[eE]5[uUlL]*|SCRATCH_AT)\b|\(\s*\(\s*u8\s*\*\s*\)\s*&\s*g_ScratchPad\s*\+"
)
PTR_OFFSET_CAST = re.compile(
    r"(?:\*\s*)?\(\s*(?:(?:const|volatile|struct)\s+)*"
    r"(?:[A-Za-z_]\w*\s*\*{2,}|[A-Za-z_]*Callback\s*\*)\s*\)\s*\(\s*&[^;\n]*\+"
)
MACROS = re.compile(
    r"\b(?:MEM_PTR|MEM|HW_REF|SP_PTR|SP_REF|AREA_WORK_AS|KERNEL_RAM|FIELD_PTR|FIELD)[ \t]*\("
)
PORT_HOOK = re.compile(r"\bPORT_\w+")


def hide_memory_calls(text: str) -> str:
    """Hide balanced arguments of memory helpers in already masked C."""
    out, i = [], 0
    while (m := MACROS.search(text, i)) is not None:
        j, depth = m.end(), 1
        while j < len(text) and depth:
            depth += (text[j] == "(") - (text[j] == ")")
            j += 1
        out += [text[i : m.start()], re.sub(r"[^\n]", " ", text[m.start() : j])]
        i = j
    return "".join(out) + text[i:]


def is_seam(path: str) -> bool:
    return path in SEAMS or path.startswith(SEAM_PREFIXES)


def scan(path: str, text: str) -> Counter[str]:
    """Count violations per rule in one file."""
    found: Counter[str] = Counter()
    plain = mask(text.replace("\\\n", ""))
    seam = is_seam(path)
    if not path.startswith("include/platform/"):
        for include in INCLUDE_RE.finditer(text):
            target = resolve_include(ROOT / path, include[1], ROOT / "include")
            if target and (
                target == "platform/sdk.h"
                or target.startswith(("platform/psx/", "platform/native/"))
            ):
                found["direct-sdk"] += 1
    if not seam and ("AddPrim" in plain or "Area_ReservePrimBytes" in plain):
        if count := literal_args(plain, PACKET_SIZE_ARGS):
            found["packet-size"] = count
    if guards := avoid_ub_guards(text):
        found["avoid-ub"] = guards
    visible = plain if seam else hide_memory_calls(plain)
    for line, outside in zip(plain.splitlines(), visible.splitlines(), strict=True):
        directive = CONDITIONAL.match(line)
        if directive:
            condition = directive.group(1)
            if PORT_HOOK.search(condition) or (not seam and PLATFORM.search(condition)):
                found["conditional"] += 1
        if seam:
            continue
        if DIALECT.search(line):
            found["dialect"] += 1
        if PTR_OFFSET_CAST.search(line):
            found["ptr-offset-cast"] += 1
        if STRIDE_MAGIC.search(line) and not re.match(
            r"\s*(?:#\s*define\b|ASSERT_(?:PSX_)?SIZE\b)", line
        ):
            found["stride-magic"] += 1

        # A cast inside a memory helper still bypasses guest address translation.
        if POINTER_CAST.search(line) or (
            RAW.search(outside) and not re.match(r"\s*#\s*define\b", line)
        ):
            found["address"] += 1
    return found


def kept_rows(text: str) -> dict[tuple[str, str], tuple[int, str]]:
    return {
        (r["kind"], r["file"]): (int(r.get("count", 0)), str(r.get("reason", "")))
        for r in tomllib.loads(text).get("kept", [])
    }


def judge(
    found: dict[tuple[str, str], int], kept: dict[tuple[str, str], tuple[int, str]]
) -> list[str]:
    hits = []
    for key in sorted(found.keys() | kept.keys()):
        have, (want, reason) = found.get(key, 0), kept.get(key, (0, "x"))
        if key in kept and not reason.strip():
            hits.append(f"{key[1]}: {key[0]} row has no reason")
        elif have != want:
            what = "new" if have > want else "stale row"
            hits.append(
                f"{key[1]}: {key[0]} {what}: {have} found, {want} listed in {KEPT}"
            )
    return hits


def units() -> list[str]:
    return [
        f
        for f in ls_files("src", "include")
        if f.endswith((".c", ".h"))
        and not f.startswith("include/platform/psx/psyq/")
        and (ROOT / f).is_file()
    ]


def main() -> int:
    found: dict[tuple[str, str], int] = {}
    for f in units():
        for rule, n in scan(f, (ROOT / f).read_text(errors="replace")).items():
            found[(rule, f)] = n
    kept_file = ROOT / KEPT
    hits = judge(found, kept_rows(kept_file.read_text() if kept_file.exists() else ""))
    for h in hits:
        print(f"check-portability: {h}")
    if hits:
        print(
            "check-portability: write the game file in standard C through the seam macros (docs/portability.md)"
        )
        return 1
    print("check-portability: ok")
    return 0


if __name__ == "__main__":
    sys.exit(main())
