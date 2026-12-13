#!/usr/bin/env python3
"""Verify that every host interior alias in include/match/bss_aliases.h lands at its retail byte offset.

Each object-like ``#define ALIAS EXPR`` in the ``!TARGET_PSX`` half of ``include/match/bss_aliases.h``
(and ``!MATCHING`` aliases in ``include/match/match.h``) maps a retail alias symbol onto a member or
element of its owning object. This check compiles a small 32-bit MIPS probe with Clang under
``-DTARGET_PSX=0 -O2 -S`` that computes ``(const char*)&ALIAS - (const char*)&OWNER`` (or
``(const char*)ALIAS`` for pointer-valued macros) and verifies that the constant-folded offset equals ``alias_addr - owner_addr`` from
``config/symbols``.

Usage: python3 tools/checks/alias_offsets.py
"""

from __future__ import annotations

import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import NamedTuple

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.paths import ROOT
from bof3.link.symbols import load
from build.emit_units import rows as unit_rows
from build.native import SAVE_IMAGE_RANGE, is_fixed_arena_addr, native_images

CLANG = os.environ.get("CHECK_ALIAS_CLANG", "clang")
SKIP_PREFIXES = ("DECOMP_", "FAKE_", "AVOID_", "USE_", "TARGET_", "MATCH")
MACRO_RE = re.compile(r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)([ \t]+)(.+)$", re.M)
ADDR_NAME_RE = re.compile(r"^(?:[A-Z0-9]+_)?D_([0-9A-F]{8})(?:_\w+)?$")
IDENT_RE = re.compile(r"\b[A-Za-z_]\w*\b")
PTR_CAST_RE = re.compile(r"^\([A-Za-z_][\w\s]*(?:\(\s*\*\s*\)\s*\[[^\]]*\]|\*)\)")
PAD_MEMBER_RE = re.compile(r"(?:\.|->)pad_\w+")
MEM_CALL_RE = re.compile(r"\b(?:MEM|MEM_PTR|PSX_ADDR)\s*\(([^)]+)\)")
HEX_ADDR_RE = re.compile(r"\b0x([0-9A-Fa-f]{7,8})[uUlL]*\b")
EXTERN_RE = re.compile(r"^\s*extern\s+[^;(]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*;")
# A file-scope data definition in a .c unit (column 0, not extern/typedef/static-function).
DEFINITION_RE = re.compile(
    r"^(?!extern\b|typedef\b|return\b)[A-Za-z_][\w \t*]*?\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\]\s*)*(?:ALIGNED\(\d+\)\s*)?(?:=|;)"
)
CRUMB_RE = re.compile(r"^\s*/\*\s*D_([0-9A-F]{8})\s*\*/\s*$")
CONST_DEF_RE = re.compile(
    r"^[ \t]*#[ \t]*define[ \t]+([A-Z_][A-Z0-9_]*)[ \t]+\(?((?:0x[0-9A-Fa-f]+|\d+)[uUlL]*)\)?[ \t]*(?:/\*.*\*/)?$"
)
ALIAS_DEF_RE = re.compile(
    r"^[ \t]*#[ \t]*define[ \t]+([A-Z_][A-Z0-9_]*)[ \t]+\(?([A-Z_][A-Z0-9_]*)\)?[ \t]*(?:/\*.*\*/)?$"
)
PP_DIR_RE = re.compile(r"^[ \t]*#[ \t]*(if\w*|elif|else|endif)\b(.*)$")
PSX_ONLY_COND_RE = re.compile(
    r"^\s*(?:defined\s*\(\s*TARGET_PSX\s*\)\s*&&\s*)?TARGET_PSX\s*(?:==\s*1)?\s*$"
    # The legacy-MATCHING spelling: (defined(TARGET_PSX) && TARGET_PSX) || (!defined(TARGET_PSX) && ... MATCHING).
    r"|^\s*\(\s*defined\s*\(\s*TARGET_PSX\s*\)\s*&&\s*TARGET_PSX\s*\)\s*\|\|"
    r"\s*\(\s*!\s*defined\s*\(\s*TARGET_PSX\s*\)\s*&&\s*defined\s*\(\s*MATCHING\s*\)\s*&&\s*MATCHING\s*\)\s*$"
)
# Documented scratchpad, kernel RAM, and fixed PS1 low-RAM arenas legal under PSX_ADDR on host.
# Any 0x80xxxxxx address outside these ranges lies in resident SLUS/game or overlay data/BSS.
LEGAL_PSX_MEM_RANGES = (
    (0x00000100, 0x00000400),  # BIOS kernel RAM (KERNEL_RAM)
    (0x1F800000, 0x1F800400),  # Scratchpad (SCRATCH_PAD)
    (
        0x80010000,
        0x80096800,
    ),  # Low-RAM arenas (text, gfx prim, height, palettes, sprites)
    (
        0x800C1800,
        0x8012C000,
    ),  # Save buffers + script/scene/encounter/work/area-code/map/snd arenas
)


class AliasSpec(NamedTuple):
    name: str
    addr: int
    owner: str
    owner_addr: int
    expr: str


def _symbol_addresses(root: Path) -> dict[str, int]:
    tables = load(root)
    addr_of: dict[str, int] = {}
    for img in ("exe/slus_004_22", "emi/etc/game/00"):
        for e in tables.get(img, ()):
            addr_of.setdefault(e.name, e.addr)
    for rows in tables.values():
        for e in rows:
            addr_of.setdefault(e.name, e.addr)
    return addr_of


def _unwrap_parens(expr: str) -> str:
    s = expr.strip()
    while s.startswith("(") and s.endswith(")"):
        depth, wrapped = 0, True
        for ch in s[:-1]:
            depth += (ch == "(") - (ch == ")")
            if depth == 0:
                wrapped = False
                break
        if not wrapped:
            break
        s = s[1:-1].strip()
    return s


def _is_pointer_expr(expr: str) -> bool:
    inner = _unwrap_parens(expr)
    return (
        inner.startswith("&")
        or (" + " in inner and not inner.startswith("*"))
        or bool(PTR_CAST_RE.match(inner))
    )


def _else_blocks(text: str) -> list[str]:
    """Return every top-level ``#else .. #endif`` block guarded by ``TARGET_PSX`` or ``MATCHING``."""
    guard_re = re.compile(
        r"^[ \t]*#[ \t]*if[ \t]+(?:(?:defined\s*\(\s*TARGET_PSX\s*\)\s*&&\s*)?TARGET_PSX|MATCHING)\b",
        re.M,
    )
    dir_re = re.compile(r"^[ \t]*#[ \t]*(if\w*|else|endif)\b", re.M)
    blocks: list[str] = []
    pos = 0
    while (gm := guard_re.search(text, pos)) is not None:
        depth = 0
        else_pos = -1
        end_pos = len(text)
        for m in dir_re.finditer(text, gm.start()):
            tok = m[1]
            if tok.startswith("if"):
                depth += 1
            elif tok == "endif":
                depth -= 1
                if depth == 0:
                    end_pos = m.start()
                    break
            elif tok == "else" and depth == 1:
                else_pos = m.end()
        if else_pos >= 0:
            blocks.append(text[else_pos:end_pos])
        pos = end_pos
    return blocks


def parse_aliases(header_text: str, addr_of: dict[str, int]) -> list[AliasSpec]:
    """Extract every interior alias macro from ``!TARGET_PSX`` / ``!MATCHING`` blocks."""
    blocks = _else_blocks(header_text)
    if not blocks:
        raise ValueError("header: TARGET_PSX/MATCHING #else branch not found")
    aliases: list[AliasSpec] = []
    for block in blocks:
        for m in MACRO_RE.finditer(block):
            name, expr = m[1], m[3].strip()
            if name.startswith(SKIP_PREFIXES):
                continue
            # Strip trailing C comment on the same line if present.
            expr = re.sub(r"/\*.*?\*/\s*$", "", expr).strip()
            owners = [
                ident
                for ident in IDENT_RE.findall(expr)
                if ident in addr_of and ident != name
            ]
            if not owners:
                continue
            owner = owners[0]
            if name in addr_of:
                addr = addr_of[name]
            elif am := ADDR_NAME_RE.match(name):
                addr = int(am[1], 16)
            else:
                continue
            aliases.append(AliasSpec(name, addr, owner, addr_of[owner], expr))
    return aliases


def _parse_mips_imm(body: str) -> int | None:
    if m := re.search(
        r"lui\s+\$(\d+),\s*(\d+)\s*\n\s*(?:jr[^\n]*\n\s*)?(ori|addiu)\s+\$2,\s*\$\1,\s*(-?\d+)",
        body,
    ):
        hi, op, lo = int(m[2]), m[3], int(m[4])
        return (hi << 16) | lo if op == "ori" else (hi << 16) + lo
    if m := re.search(r"addiu\s+\$2,\s*\$zero,\s*(-?\d+)", body):
        return int(m[1])
    if m := re.search(r"ori\s+\$2,\s*\$zero,\s*(\d+)", body):
        return int(m[1])
    if m := re.search(r"lui\s+\$2,\s*(\d+)", body):
        return int(m[1]) << 16
    if re.search(r"move\s+\$2,\s*\$zero", body):
        return 0
    return None


def check_aliases(
    root: Path,
    aliases: list[AliasSpec],
    extra_defines: list[str] = (),  # type: ignore[assignment]
) -> list[str]:
    """Compile the 32-bit offset probe and return one error string per mismatch."""
    lines = [
        '#include "engine/slus/slus.h"',
        '#include "engine/game/00/data.h"',
        "extern u8 g_BattleEventSlots[8][0x24];",
        "extern u8 g_SaveCardDirectory[0x168];",
        *extra_defines,
    ]
    # Some save fields have no host alias macro. Check the actual member extent
    # even when the symbol row already supplied both a type and a size.
    tables = load(root)
    save = next(e for e in tables["exe/slus_004_22"] if e.name == "g_SaveData")
    for rows in tables.values():
        for entry in rows:
            if not entry.field or not entry.field.startswith("g_SaveData."):
                continue
            member = entry.field.removeprefix("g_SaveData.")
            lines.append(
                f"_Static_assert(__builtin_offsetof(SaveData, {member}) == "
                f'{entry.addr - save.addr}, "{entry.name} offset");'
            )
            if entry.size:
                lines.append(
                    f'_Static_assert(sizeof({entry.field}) == {entry.size}, "{entry.name} size");'
                )
    for i, spec in enumerate(aliases):
        rhs = (
            f"(const char*)({spec.name})"
            if _is_pointer_expr(spec.expr)
            else f"(const char*)&({spec.name})"
        )
        lines.append(
            f"long alias_off_{i}(void) {{ return {rhs} - (const char*)&({spec.owner}); }}"
        )
    with tempfile.NamedTemporaryFile(
        "w", suffix=".c", encoding="utf-8", delete=False
    ) as tf:
        tf.write("\n".join(lines) + "\n")
        cpath = Path(tf.name)
    try:
        run = subprocess.run(
            [
                CLANG,
                "--target=mipsel-unknown-elf",
                "-DPSX_ABI=1",
                "-DLANGUAGE_C",
                "-DTARGET_PSX=0",
                "-Wno-everything",
                "-O2",
                "-S",
                "-o",
                "-",
                f"-I{root / 'include'}",
                f"-I{root / 'src'}",
                "-isystem",
                str(root / "include/platform/psx/psyq"),
                str(cpath),
            ],
            capture_output=True,
            text=True,
            check=False,
        )
    finally:
        cpath.unlink(missing_ok=True)
    if run.returncode != 0:
        return [f"alias-offsets: probe compile failed:\n{run.stderr.strip()}"]
    asm = run.stdout
    errors: list[str] = []
    for i, spec in enumerate(aliases):
        m = re.search(rf"alias_off_{i}:[^\n]*\n(.*?)\.end\s+alias_off_{i}", asm, re.S)
        if not m:
            errors.append(f"{spec.name}: missing probe function in asm")
            continue
        actual = _parse_mips_imm(m[1])
        expected = spec.addr - spec.owner_addr
        if actual is None:
            errors.append(
                f"{spec.name} ({spec.expr}): offset from {spec.owner} did not fold to a constant"
            )
        elif actual != expected:
            errors.append(
                f"{spec.name} ({spec.expr}): offset from {spec.owner} is 0x{actual:X}, "
                f"expected 0x{expected:X} (0x{spec.addr:08X} - 0x{spec.owner_addr:08X})"
            )
    return errors


def check_no_standalone_arena_globals(root: Path) -> list[str]:
    """Fail if any native image has a non-alias data row inside a fixed PS1 scratchpad/DMA arena."""
    tables = load(root)
    images = native_images(root, sorted({img for img, _, _ in unit_rows(root)}))
    errors: list[str] = []
    for image in images:
        for e in sorted(tables.get(image, ()), key=lambda e: e.addr):
            if e.alias or e.field or e.type == "func":
                continue
            if is_fixed_arena_addr(e.addr):
                errors.append(
                    f"{image} {e.name} (0x{e.addr:08X}): fixed PS1 arena symbol must have "
                    "alias = true and route through PSX_ADDR via MEM/MEM_PTR on host"
                )
    return errors


def check_no_pad_alias_macros(root: Path) -> list[str]:
    """Fail if any #define in include/ aliases a struct pad_* member (e.g. &obj.pad_2F)."""
    errors: list[str] = []
    inc = root / "include"
    if not inc.is_dir():
        return errors
    for path in sorted(inc.rglob("*.h")):
        text = path.read_text(encoding="utf-8", errors="replace")
        for lineno, line in enumerate(text.splitlines(), 1):
            m = MACRO_RE.match(line)
            if not m:
                continue
            name, body = m[1], re.sub(r"/\*.*?\*/", "", m[3])
            if pm := PAD_MEMBER_RE.search(body):
                rel = path.relative_to(root).as_posix()
                errors.append(
                    f"{rel}:{lineno}: macro {name} references padding field '{pm[0]}' "
                    "(recover a properly sized typed field instead of aliasing pad_*)"
                )
    return errors


def _is_legal_psx_mem_addr(addr: int) -> bool:
    return any(lo <= addr < hi for lo, hi in LEGAL_PSX_MEM_RANGES)


def _collect_psx_addr_constants(root: Path) -> dict[str, set[int]]:
    """Collect constant macro definitions resolving to PS1 0x80xxxxxx / scratchpad addresses."""
    consts: dict[str, set[int]] = {}
    aliases: list[tuple[str, str]] = []
    for base in (root / "include", root / "src"):
        if not base.is_dir():
            continue
        for path in sorted(base.rglob("*")):
            if path.suffix not in (".c", ".h") or not path.is_file():
                continue
            if "psyq" in path.parts:
                continue
            for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
                if m := CONST_DEF_RE.match(line):
                    val = int(re.sub(r"[uUlL]+$", "", m[2]), 0)
                    if val >= 0x80000000 or (0x1F800000 <= val < 0x1F800400):
                        consts.setdefault(m[1], set()).add(val)
                elif am := ALIAS_DEF_RE.match(line):
                    aliases.append((am[1], am[2]))
    for _ in range(4):
        changed = False
        for dst, src in aliases:
            if src in consts:
                before = len(consts.get(dst, ()))
                consts.setdefault(dst, set()).update(consts[src])
                if len(consts[dst]) != before:
                    changed = True
        if not changed:
            break
    return consts


def _host_lines(root: Path):
    """Yield (rel, lineno, raw_line, line) for every game source line active under TARGET_PSX==0.

    ``line`` has its one-line comments removed; preprocessor directives are not yielded.
    """
    for base in (root / "include", root / "src"):
        if not base.is_dir():
            continue
        for path in sorted(base.rglob("*")):
            if path.suffix not in (".c", ".h") or not path.is_file():
                continue
            if "psyq" in path.parts:
                continue
            text = path.read_text(encoding="utf-8", errors="replace")
            # Track nested #if blocks; stack entries are True while inside a TARGET_PSX==1-only branch.
            psx_stack: list[bool] = []
            for lineno, raw_line in enumerate(text.splitlines(), 1):
                line = re.sub(r"/\*.*?\*/", "", raw_line)
                if dm := PP_DIR_RE.match(line):
                    kw, rest = dm[1], dm[2]
                    if kw == "if":
                        psx_stack.append(bool(PSX_ONLY_COND_RE.match(rest)))
                    elif kw in ("ifdef", "ifndef"):
                        psx_stack.append(False)
                    elif kw == "else":
                        if psx_stack:
                            psx_stack[-1] = False
                    elif kw == "elif":
                        if psx_stack:
                            psx_stack[-1] = bool(PSX_ONLY_COND_RE.match(rest))
                    elif kw == "endif":
                        if psx_stack:
                            psx_stack.pop()
                    continue
                if any(psx_stack):
                    continue
                yield path.relative_to(root).as_posix(), lineno, raw_line, line


def check_no_resident_mem_addr(root: Path) -> list[str]:
    """Fail if any MEM/MEM_PTR/PSX_ADDR active under TARGET_PSX==0 targets resident data/BSS."""
    consts = _collect_psx_addr_constants(root)
    errors: list[str] = []
    for rel, lineno, _, line in _host_lines(root):
        stripped = line.lstrip()
        if stripped.startswith(
            ("#define MEM(", "#define MEM_PTR(", "#define PSX_ADDR(")
        ):
            continue
        for cm in MEM_CALL_RE.finditer(line):
            args = cm[1]
            addrs: list[tuple[int, str]] = []
            for hm in HEX_ADDR_RE.finditer(args):
                val = int(hm[1], 16)
                if val >= 0x80000000:
                    addrs.append((val, hm[0]))
            for im in IDENT_RE.finditer(args):
                name = im[0]
                if name in consts:
                    for val in sorted(consts[name]):
                        if val >= 0x80000000:
                            addrs.append((val, name))
            for val, tok in addrs:
                if not _is_legal_psx_mem_addr(val):
                    errors.append(
                        f"{rel}:{lineno}: {cm[0]} targets resident address 0x{val:08X} ({tok}) "
                        "under TARGET_PSX==0 (access the native C global directly on host)"
                    )
    return errors


def check_no_arena_externs(root: Path) -> list[str]:
    """Fail if an extern active under TARGET_PSX==0 names an address in a fixed arena or the save image.

    No image defines such an object, so the host link has nothing to bind it to; the code must reach the
    bytes through the arena's MEM/MEM_PTR accessor. The address is the name's symbol row, its ``D_<ADDR>``
    spelling, or the ``/* D_<ADDR> */`` breadcrumb above the declaration. In the save image a name that some
    image defines (a non-alias data row covering the address, or a file-scope definition in a .c unit) is that
    image's own object, so it passes.
    """
    owned: set[str] = set()
    spans: list[tuple[int, int]] = []
    row_addr: dict[str, int] = {}
    for rows in load(root).values():
        for e in rows:
            row_addr.setdefault(e.name, e.addr)
            if not e.alias and not e.field:
                owned.add(e.name)
                if e.type != "func":
                    spans.append((e.addr, e.addr + max(e.size, 1)))
    for path in sorted((root / "src").rglob("*.c")):
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            if dm := DEFINITION_RE.match(line):
                owned.add(dm[1])
    errors: list[str] = []
    crumb: int | None = None
    for rel, lineno, raw_line, line in _host_lines(root):
        if cm := CRUMB_RE.match(raw_line):
            crumb = int(cm[1], 16)
            continue
        em = EXTERN_RE.match(line)
        here, crumb = crumb, None
        if not em:
            continue
        name = em[1]
        addr = row_addr.get(name)
        if addr is None and (am := ADDR_NAME_RE.match(name)):
            addr = int(am[1], 16)
        if addr is None:
            addr = here
        if addr is None:
            continue
        in_save = (
            SAVE_IMAGE_RANGE[0] <= addr < SAVE_IMAGE_RANGE[1]
            and name not in owned
            and not any(lo <= addr < hi for lo, hi in spans)
        )
        if is_fixed_arena_addr(addr) or in_save:
            errors.append(
                f"{rel}:{lineno}: extern {name} names arena address 0x{addr:08X}, which no image "
                "defines (reach it through the arena accessor, e.g. a member of MEM(T, PSX_ARENA_*))"
            )
    return errors


def main() -> int:
    alias_headers = [
        p
        for p in (
            ROOT / "include" / "match" / "bss_aliases.h",
            ROOT / "include" / "match" / "match.h",
        )
        if p.is_file()
    ]
    if not alias_headers:
        print("alias-offsets: no include/match/bss_aliases.h or include/match/match.h")
        return 0
    addr_of = _symbol_addresses(ROOT)
    aliases: list[AliasSpec] = []
    for path in alias_headers:
        aliases.extend(parse_aliases(path.read_text(encoding="utf-8"), addr_of))
    errors = check_aliases(ROOT, aliases) if aliases else []
    errors.extend(check_no_standalone_arena_globals(ROOT))
    errors.extend(check_no_pad_alias_macros(ROOT))
    errors.extend(check_no_resident_mem_addr(ROOT))
    errors.extend(check_no_arena_externs(ROOT))
    if errors:
        for err in errors:
            print(f"alias-offsets: {err}", file=sys.stderr)
        print(
            f"alias-offsets: {len(errors)} error(s) across {len(aliases)} interior aliases",
            file=sys.stderr,
        )
        return 1
    print(
        f"alias-offsets: all {len(aliases)} interior aliases match retail offsets, "
        "0 fixed-arena standalone globals, 0 pad_* alias macros, 0 resident MEM/PSX_ADDR sites, 0 arena externs"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
