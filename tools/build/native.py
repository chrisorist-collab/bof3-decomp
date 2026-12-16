#!/usr/bin/env python3
"""Lay out the native build of the game C and report what keeps it from linking.

Usage: tools/build/native.py emit --output-dir DIR
       tools/build/native.py report --build-dir DIR [--nm NM] [--output FILE]

The native build compiles every C unit of the resident images and of every image that links
against them, with ``TARGET_PSX=0`` and the host compiler, into one program. Overlays share load
addresses, so one name can mean an object in each of several images. ``emit`` gives each image a
namespace from ``config/symbols`` alone: ``DIR/<image>/prefix.h`` holds ``#define NAME
NAME__<image>`` for every name the image sees whose owner is not resident and whose name more than
one image's table holds. A name resolves to its owner as the PS1 link resolves it (the image's own
table, then the resident tables, then its Splat owners); a row whose address a later owner gives the
same name names that owner's object. Each unit compiles through ``DIR/<image>/<unit>.c``, which
includes the prefix and then the unit. ``DIR/<image>/data.c`` defines each data row the image owns
that no C defines (its address lies outside the image's C and code rows) from the row's type and
size, after the headers the image's units include, so the compiler checks each definition against
its declaration. A typedef row counts its PS1 elements with ``PSX_SIZEOF`` (``include/types.h``).
``DIR/sources.tsv`` lists ``WRAPPER UNIT_DIR IMAGE``.

Overlays that load at one address take turns there: that address is a slot. A call by address name
(``func_XXXXXXXX``) to a function of an image the caller does not link against goes through a
dispatcher in the caller's ``data.c``, typed by the caller's own declaration, that asks the slot
runtime ``DIR/slots.c`` for the function at that address in the images now loaded and calls it.
Each image's functions that others call this way are exported by the wrapper of the unit that
defines them (``native_export_ADDR__<image>``), so static functions need no change.
``native_slot_load`` is the EMI load hook; a call no loaded image exports traps with its address,
name, caller and the loaded slots.

``report`` builds the CMake target ``native_game`` with every unit it can compile, reads the
objects with ``nm`` and writes ``DIR/native-report.json``: compile errors, undefined data,
undefined functions, other undefined names and duplicate definitions, counted and grouped by the
image that owns each name. Then it tries the link (the target ``native``) and prints the counts.
"""

from __future__ import annotations

import argparse
import functools
import hashlib
import json
import re
import shutil
import subprocess
import sys
import tomllib
from collections import Counter, defaultdict
from pathlib import Path
from typing import NamedTuple

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.adapters.config import read_link
from bof3.core.io import repo_layout
from bof3.link.inputs import write_if_changed
from bof3.link.symbols import Entry, link_owners, load
from build.emit_images import (
    INCLUDE,
    MACRO_DEFINITION,
    defined,
    included_headers,
    layout_rows,
)
from build.emit_units import rows as unit_rows
from harness import cparse

SEPARATOR = "__"
ADDRESS_FUNC = re.compile(r"^(?:[A-Z][A-Z0-9]*_)*func_[0-9A-Fa-f]{8}$")
ADDRESS_DATA = re.compile(r"^(?:[A-Z][A-Z0-9]*_)*(?:D|jtbl)_[0-9A-Fa-f]{8}$")
FUNC_ROW = re.compile(r"^FUNC\(0x([0-9A-F]+), 0x[0-9A-F]+, (\w+)\)$", re.MULTILINE)
DEFINED = re.compile(r"^\w[\w \t*]*\bfunc_([0-9A-F]{8})\s*\([^;]*?\)\s*\{", re.M)
CALL = re.compile(r"\bfunc_([0-9A-F]{8})\b")
DATA_REF = re.compile(r"\bD_([0-9A-F]{8})\b")
EXTERN_DATA = re.compile(
    r"(?:^|[;}])[ \t\n]*extern[ \t]+([^;{}()]*?)\b([A-Za-z_]\w*)[ \t]*((?:\[[^;{}\]]*\])*)[ \t\n]*;",
    re.M,
)
FAKE_DECL_IFDEF = re.compile(
    r"^[ \t]*#[ \t]*ifdef[ \t]+FAKE_DECL_\w+.*?^[ \t]*#[ \t]*else\b(.*?)^[ \t]*#[ \t]*endif\b",
    re.M | re.S,
)
FUNC_GLOBAL = re.compile(
    r"^(?!static\b)(?:(?:MATCH|extern|inline)\s+)*"
    r"(?:(?:const|volatile|struct|union|enum)\s+)*[A-Za-z_]\w*(?:\s*\*)*\s+"
    r"([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{",
    re.M,
)
DATA_GLOBAL = re.compile(
    r"^(?!static\b|extern\b|typedef\b|return\b|goto\b|else\b|case\b|struct\b|union\b|enum\b)"
    r"(?:(?:const|volatile|PORT\(\s*const\s*\))\s+)*"
    r"(?:(?:struct|union|enum)\s+)?([A-Za-z_]\w*(?:\s*\*)*(?:\s+(?:const|volatile|PORT\(\s*const\s*\)))*)(?:\s+|\s*\*+\s*)"
    r"(?:\(\s*\*\s*([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*\s*\)\s*\([^;{}]*\)|([A-Za-z_]\w*)\s*(?:\[[^\]]*\])*)"
    r"\s*(?:ALIGNED\([^)]*\)\s*)?(?:=|;)",
    re.M,
)
DATA_DEF = re.compile(
    r"^(?:(?:static|const|volatile|PORT\(\s*const\s*\))\s+)*"
    r"(?:(?:struct|union|enum)\s+)?([A-Za-z_]\w*(?:\s*\*)*(?:\s+(?:const|volatile|PORT\(\s*const\s*\)))*)(?:(?<=\*)\s*|\s+)"
    r"([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*(?:ALIGNED\([^)]*\)\s*)?(?:=|;)",
    re.M,
)
DATA_CRUMB = re.compile(r"/\*\s*(?:D_|0x)([0-9A-F]{8})\s*\*/\s*$")
DATA_ADDR_NAME = re.compile(
    r"^(?:(?:D|jtbl)_([0-9A-F]{8})(?:_Data)?|(?:s_gap|pad)_([0-9A-F]{8}))$"
)
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
FAILED = re.compile(r"^FAILED: (?:\[code=\d+\] )?(\S+)")
ERROR = re.compile(r"^(\S+?):\d+(?::\d+)?: (?:fatal )?(?:error|Error): (.*)$")
#: Names the host compiler's runtime defines (``__stack_chk_fail``, the PIC offset table).
RESERVED = re.compile(r"^(?:__|_GLOBAL_OFFSET_TABLE_$)")
#: ISO C names the host library supplies to the game and native slot runtime.
HOSTED = frozenset(
    "malloc memchr memcpy memmove memset printf puts rand setjmp sprintf strcat strcmp strcpy strlen"
    " strncmp strncpy abort fprintf fputc stderr".split()
)
DEFINED_TYPES = frozenset("ABCDGRSTVW")
#: PsyQ SDK .data/.rodata span in exe/slus_004_22 (_spu_RXX..g_GpuGp1); supplied by the PsyQ provider.
SLUS_SDK_DATA_RANGE = (0x80183AB0, 0x8018B2B4)
#: PS1 scratchpad and fixed low-RAM DMA arenas (include/platform/mem.h): must alias via PSX_ADDR, never standalone globals.
FIXED_ARENA_RANGES = (
    (0x1F800000, 0x1F800400),  # SCRATCH_PAD
    (0x80010000, 0x80096800),  # text, gfx prim, area height, palettes, party sprites
    (
        0x800C3800,
        0x800F5000,
    ),  # bmagic/area scripts, scenes, encounter, area work, battle scripts
    (0x80104000, 0x80117000),  # PSX_ARENA_MAP_BUNDLE
    (0x8011A000, 0x8012C000),  # PSX_ARENA_SND_HEAP
)
#: PSX_ARENA_SAVE_IMAGE (include/menu/save.h SAVE_IMAGE): host code reaches it only through that accessor.
#: Not a fixed arena: battle-time overlays (boss*/16) load over it, so their own rows may lie inside.
SAVE_IMAGE_RANGE = (0x800C1A00, 0x800C3800)


def _is_sdk_data(image: str, addr: int) -> bool:
    return (
        image == "exe/slus_004_22"
        and SLUS_SDK_DATA_RANGE[0] <= addr < SLUS_SDK_DATA_RANGE[1]
    )


def is_fixed_arena_addr(addr: int) -> bool:
    return any(lo <= addr < hi for lo, hi in FIXED_ARENA_RANGES)


#: Layout rows whose bytes come from C (or are code): their rows need no generated definition.
C_KINDS = frozenset({"c", ".data", ".rodata", "asm", "o"})
#: The PS1 size of each scalar row type; a pointer type (``Actor*``) is 4 bytes.
SCALAR_SIZES = {
    **dict.fromkeys(("u8", "s8", "vu8", "vs8", "char"), 1),
    **dict.fromkeys(("u16", "s16", "vu16", "vs16"), 2),
    **dict.fromkeys(
        (
            "u32",
            "s32",
            "vu32",
            "vs32",
            "f32",
            "uptr",
            "sptr",
            "OT_TYPE",
            "O_TAG",
            "Callback",
        ),
        4,
    ),
    **dict.fromkeys(("u64", "s64", "vu64", "vs64", "f64"), 8),
}
#: Structs that hold pointers and therefore grow on 64-bit hosts; never index them by PS1 byte offset.
GROWN_STRUCTS = frozenset(
    {"WorldMapRegion", "AreaLoad", "Actor", "ActorBase", "SaveData", "GameState"}
)


class DataObj(NamedTuple):
    """One data object owned by an image (defined in C or generated in ``data.c``)."""

    addr: int
    size: int
    name: str
    source: str | None
    is_ptr: bool = False
    is_static: bool = False
    is_const: bool = False
    c_type: str = ""
    is_array: bool = False


class SlotExport(NamedTuple):
    """One function (``size == 0``) or data (``size > 0``) object exported to the slot runtime."""

    kind: str
    addr: int
    size: int
    name: str
    source: str | None = None
    scene_arity: int | None = None


class MutableVar(NamedTuple):
    """One file-scope mutable global variable (for state-reset and save-state metadata)."""

    name: str
    c_type: str
    dims: str
    has_init: bool


_STATE_SKIP_KW = frozenset(
    {
        "return",
        "extern",
        "typedef",
        "goto",
        "else",
        "case",
        "default",
        "break",
        "continue",
        "do",
        "if",
        "for",
        "while",
        "switch",
        "ASSERT_SIZE",
        "ASSERT_OFFSET",
        "ASSERT_PSX_SIZE",
        "ASSERT_PSX_OFFSET",
        "ASSERT_GUEST_SIZE",
        "ASSERT_GUEST_OFFSET",
        "FAKE_ALIAS_DECL",
    }
)
_STATE_VAR_DECL = re.compile(
    r"^(?:(?:static|volatile|const|PORT\(\s*const\s*\))\s+)*"
    r"(?:(?:struct|union|enum)\s+)?"
    r"([A-Za-z_]\w*(?:\s*(?:\*|const|volatile|PORT\(\s*const\s*\)))*)"
    r"(?:\s+|(?<=\*))"
    r"(?:"
    r"\(\s*\*\s*([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)\s*\)\s*\([^;{}]*\)"
    r"|([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)"
    r")"
    r"(?:\s*ALIGNED\([^)]*\))?"
    r"\s*(=|;)"
)
_PSYQ_PRIM_TAG_PATHS: dict[str, str] = {
    **dict.fromkeys(
        (
            "POLY_FT4",
            "POLY_G4",
            "POLY_F4",
            "POLY_GT4",
            "POLY_FT3",
            "POLY_G3",
            "POLY_F3",
            "DR_MODE",
            "DR_TPAGE",
            "DR_AREA",
            "DR_OFFSET",
            "DR_ENV",
            "TILE",
            "SPRT",
            "SPRT_8",
            "SPRT_16",
            "LINE_F2",
            "LINE_G2",
            "LINE_F3",
            "LINE_G3",
            "LINE_F4",
            "LINE_G4",
        ),
        "tag",
    ),
    "DRAWENV": "dr_env.tag",
}
_BUILTIN_PTR_TYPEDEFS = frozenset({"Callback", "OT_TYPE", "O_TAG", "uptr", "sptr"})
#: Typedefs that are pointers in standalone native builds (u8*) but 32-bit guest ints under -DBOF3_PORT.
_CONDITIONAL_PTR_TYPEDEFS = frozenset({"PsxAddress"})
_TYPEDEF_RECORD = re.compile(r"\btypedef\s+(struct|union)\s*(\w*)\s*\{")
_BARE_RECORD = re.compile(r"\b(struct|union)\s+([A-Za-z_]\w*)\s*\{")
_TYPEDEF_SIMPLE = re.compile(r"\btypedef\b([^;{}]+);")


class TypeInfo(NamedTuple):
    #: ``name -> (struct|union, body, is_bare_tag)``
    structs: dict[str, tuple[str, str, bool]]
    ptr_typedefs: frozenset[str]
    #: ``name -> (elem_type, dim_expr)`` for array typedefs like ``typedef Callback InterruptCallbacks[2];``
    array_typedefs: dict[str, tuple[str, str]]
    #: ``name -> int`` for simple integer ``#define`` / ``enum`` constants used as struct array bounds
    int_consts: dict[str, int] = {}


def _strip_blocks_at_depth0(raw: str) -> str:
    """Strip comments and collapse ``{...}`` blocks at brace depth 0 to ``{}``."""
    txt = COMMENT.sub(lambda m: "\n" * m.group(0).count("\n"), raw)
    out: list[str] = []
    depth = 0
    in_str: str | None = None
    i = 0
    n = len(txt)
    while i < n:
        ch = txt[i]
        if in_str:
            if ch == "\\" and i + 1 < n:
                i += 2
                continue
            if ch == in_str:
                in_str = None
            if depth == 0:
                out.append(ch)
            i += 1
            continue
        if ch in ('"', "'"):
            in_str = ch
            if depth == 0:
                out.append(ch)
            i += 1
            continue
        if ch == "{":
            if depth == 0:
                out.append("{}")
            depth += 1
            i += 1
            continue
        if ch == "}":
            depth = max(0, depth - 1)
            i += 1
            continue
        if depth == 0:
            out.append(ch)
        i += 1
    return "".join(out)


def _strip_preprocessor(txt: str) -> str:
    lines: list[str] = []
    in_pp = False
    for line in txt.splitlines():
        s = line.strip()
        if in_pp:
            in_pp = s.endswith("\\")
            continue
        if s.startswith("#"):
            in_pp = s.endswith("\\")
            continue
        lines.append(line)
    return "\n".join(lines)


@functools.cache
def _depth0_inc_c_paths(root: Path, path: Path) -> tuple[Path, ...]:
    """Return ``.inc.c`` files ``#include``d at file scope (brace depth 0) in ``path``."""
    flat_txt = _strip_blocks_at_depth0(_raw_text(path))
    found: list[Path] = []
    for name in INCLUDE.findall(flat_txt):
        if not name.endswith(".inc.c"):
            continue
        for folder in (path.parent, root / "src", root / "include"):
            cand = folder / name
            if _is_file(cand):
                found.append(_resolve_path(cand))
                break
    return tuple(found)


@functools.cache
def _raw_text(path: Path) -> str:
    return path.read_text(errors="replace")


@functools.cache
def _file_mutable_globals(path: Path) -> tuple[MutableVar, ...]:
    return tuple(parse_mutable_globals(_raw_text(path)))


def _unwrap_port_decls(txt: str) -> str:
    """Unwrap ``PORT(<declaration>)`` so a native-only definition parses as the plain declaration.

    ``PORT(const)`` and other small spellings keep their wrapper; only a group holding a
    declaration (an ``=`` or a ``[...]`` dimension, and no statement terminator) is unwrapped.
    """
    out: list[str] = []
    i = 0
    while True:
        j = txt.find("PORT(", i)
        if j < 0:
            out.append(txt[i:])
            break
        depth = 0
        k = j + 4
        while k < len(txt):
            if txt[k] == "(":
                depth += 1
            elif txt[k] == ")":
                depth -= 1
                if depth == 0:
                    break
            k += 1
        inner = txt[j + 5 : k] if k < len(txt) else ""
        body = inner.rstrip()
        if body.endswith(";"):
            body = body[:-1]
        if k < len(txt) and ";" not in body and ("=" in body or "[" in body):
            out.append(txt[i:j])
            out.append(inner)
        else:
            out.append(txt[i : k + 1])
        i = k + 1
    return "".join(out)


def _split_top_level_commas(s: str) -> list[str]:
    """Split a declaration statement on top-level commas outside ``(...)`` and ``[...]``."""
    parts: list[str] = []
    depth_p = 0
    depth_b = 0
    start = 0
    for i, ch in enumerate(s):
        if ch == "(":
            depth_p += 1
        elif ch == ")":
            depth_p = max(0, depth_p - 1)
        elif ch == "[":
            depth_b += 1
        elif ch == "]":
            depth_b = max(0, depth_b - 1)
        elif ch == "," and depth_p == 0 and depth_b == 0:
            parts.append(s[start:i].strip())
            start = i + 1
    parts.append(s[start:].strip())
    return parts


def parse_mutable_globals(text: str) -> list[MutableVar]:
    """Return deduplicated file-scope non-``const`` variable definitions from C source ``text``."""
    flat_txt = _unwrap_port_decls(_strip_preprocessor(_strip_blocks_at_depth0(text)))
    by_name: dict[str, MutableVar] = {}
    const_names: set[str] = set()
    for stmt in re.split(r";|\{\}", flat_txt):
        s = " ".join(stmt.split()).strip()
        if not s or s.startswith(("extern ", "typedef ", "ASSERT_", "FAKE_ALIAS_DECL")):
            continue
        parts = _split_top_level_commas(s)
        base_spec: str | None = None
        for idx, part in enumerate(parts):
            if not part:
                continue
            cand = part if idx == 0 else (f"{base_spec} {part}" if base_spec else "")
            if not cand:
                break
            eq = cand.find("=")
            has_init = eq >= 0
            head = cand[: eq + 1] if has_init else cand + ";"
            # Ignore function prototypes (parens outside `(*name)` / `PORT(...)` / `ALIGNED(...)` / `[...]`).
            no_brackets = re.sub(r"\[[^\]]*\]", "", head)
            if (
                "(" in no_brackets
                and "(*" not in no_brackets
                and "PORT(" not in no_brackets
                and "ALIGNED(" not in no_brackets
            ):
                break
            m = _STATE_VAR_DECL.match(head)
            if not m:
                if idx == 0:
                    break
                continue
            is_fnptr = m[2] is not None
            name = m[2] or m[4]
            dims = m[3] if is_fnptr else m[5]
            if name in _STATE_SKIP_KW:
                if idx == 0:
                    break
                continue
            full_prefix = head[: m.start(2) if is_fnptr else m.start(4)]
            if idx == 0:
                if is_fnptr:
                    paren = full_prefix.find("(")
                    base_spec = (
                        full_prefix[:paren].strip()
                        if paren >= 0
                        else full_prefix.strip()
                    )
                else:
                    star = full_prefix.find("*")
                    base_spec = (
                        full_prefix[:star].strip() if star >= 0 else full_prefix.strip()
                    )
            if is_fnptr:
                is_const = bool(
                    re.search(r"\(\s*\*\s*(?:const|PORT\(\s*const\s*\))\b", head)
                )
                ty = "Callback"
            else:
                last_star = full_prefix.rfind("*")
                if last_star >= 0:
                    tail = full_prefix[last_star + 1 :]
                    is_const = bool(re.search(r"\bconst\b|PORT\(\s*const\s*\)", tail))
                else:
                    is_const = bool(
                        re.search(r"\bconst\b|PORT\(\s*const\s*\)", full_prefix)
                    )
                ty = re.sub(
                    r"\b(?:static|const|volatile|struct|union|enum)\b|PORT\(\s*const\s*\)",
                    "",
                    full_prefix,
                ).strip()
                ty = " ".join(ty.split())
            if is_const:
                const_names.add(name)
                by_name.pop(name, None)
                continue
            if name in const_names:
                continue
            prev = by_name.get(name)
            if prev is None:
                by_name[name] = MutableVar(name, ty, dims, has_init)
            elif has_init and not prev.has_init:
                by_name[name] = prev._replace(has_init=True)
    return list(by_name.values())


def _unit_mutable_globals(root: Path, src: str) -> list[MutableVar]:
    """Return file-scope mutable globals defined in ``src`` and any file-scope ``.inc.c`` it includes."""
    path = _resolve_path(root / src)
    if not _is_file(path):
        return []
    combined: dict[str, MutableVar] = {}
    for p in (path, *_depth0_inc_c_paths(root, path)):
        for var in _file_mutable_globals(p):
            prev = combined.get(var.name)
            if prev is None or (var.has_init and not prev.has_init):
                combined[var.name] = var
    return list(combined.values())


def _parse_types_into(
    raw: str,
    structs: dict[str, tuple[str, str, bool]],
    ptr_typedefs: set[str],
    array_typedefs: dict[str, tuple[str, str]],
    aliases: dict[str, str],
    int_consts: dict[str, int] | None = None,
) -> None:
    """Extract struct/union definitions (typedef'd and bare tag) and pointer/array typedefs from C text."""
    text = COMMENT.sub(" ", raw)
    if int_consts is not None:
        for m in re.finditer(
            r"^\s*#\s*define\s+([A-Za-z_]\w*)\s+\(?\s*(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\s*\)?\s*$",
            text,
            re.M,
        ):
            int_consts[m[1]] = int(m[2], 0)
        for m in re.finditer(
            r"\b([A-Za-z_]\w*)\s*=\s*(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\s*[,}]",
            text,
        ):
            int_consts.setdefault(m[1], int(m[2], 0))
    # 1. typedef struct/union [Tag] { ... } Name;
    typedef_spans: list[tuple[int, int]] = []
    for m in _TYPEDEF_RECORD.finditer(text):
        depth, i = 1, m.end()
        while depth and i < len(text):
            depth += (text[i] == "{") - (text[i] == "}")
            i += 1
        body = text[m.end() : i - 1]
        nm = re.match(r"\s*(\w+)\s*;", text[i:])
        if nm:
            structs[nm[1]] = (m[1], body, False)
            typedef_spans.append((m.start(), i))
            if m[2] and m[2] not in structs:
                structs[m[2]] = (m[1], body, True)
    # 2. Bare struct/union Tag { ... }; (not preceded by typedef)
    for m in _BARE_RECORD.finditer(text):
        if any(s <= m.start() < e for s, e in typedef_spans):
            continue
        pre = text[max(0, m.start() - 16) : m.start()].rstrip()
        if pre.endswith("typedef"):
            continue
        depth, i = 1, m.end()
        while depth and i < len(text):
            depth += (text[i] == "{") - (text[i] == "}")
            i += 1
        # Only file-scope definitions followed by optional attributes and `;` (skip inline member structs).
        if re.match(
            r"\s*(?:(?:ALIGN(?:ED)?\s*\([^)]*\)|__attribute__\s*\(\([^)]*\)\))\s*)*;",
            text[i:],
        ):
            tag_name = m[2]
            if tag_name not in structs or structs[tag_name][2]:
                structs[tag_name] = (m[1], text[m.end() : i - 1], True)
    # 3. Non-record typedefs: function pointers, data pointers, array typedefs, and simple aliases.
    for m in _TYPEDEF_SIMPLE.finditer(text):
        body = " ".join(m[1].split()).strip()
        if not body:
            continue
        fm = re.search(r"\(\s*\*\s*([A-Za-z_]\w*)\s*\)\s*\(", body)
        if fm:
            ptr_typedefs.add(fm[1])
            continue
        am = re.match(
            r"^(?:(?:const|volatile|struct|union|enum)\s+)*([A-Za-z_]\w*)\s*(\*+)?\s*([A-Za-z_]\w*)\s*\[([^\]]+)\]$",
            body,
        )
        if am:
            elem = am[1] + ("*" if am[2] else "")
            array_typedefs[am[3]] = (elem, am[4].strip())
            continue
        if "*" in body:
            pm = re.search(r"([A-Za-z_]\w*)\s*$", body)
            if pm:
                ptr_typedefs.add(pm[1])
            continue
        sm = re.match(
            r"^(?:(?:const|volatile|struct|union|enum)\s+)*([A-Za-z_]\w*)\s+([A-Za-z_]\w*)$",
            body,
        )
        if sm:
            aliases[sm[2]] = sm[1]


def _resolve_aliases(
    structs: dict[str, tuple[str, str, bool]],
    ptr_typedefs: set[str],
    array_typedefs: dict[str, tuple[str, str]],
    aliases: dict[str, str],
) -> None:
    for _ in range(4):
        changed = False
        for dst, src in aliases.items():
            if src in ptr_typedefs and dst not in ptr_typedefs:
                ptr_typedefs.add(dst)
                changed = True
            elif src in array_typedefs and dst not in array_typedefs:
                array_typedefs[dst] = array_typedefs[src]
                changed = True
            elif src in structs and dst not in structs:
                kind, body, _ = structs[src]
                structs[dst] = (kind, body, False)
                changed = True
        if not changed:
            break


@functools.cache
def _load_type_info(root: Path) -> TypeInfo:
    """Scan all project headers for struct/union defs and pointer/array typedefs."""
    structs: dict[str, tuple[str, str, bool]] = {}
    ptr_typedefs: set[str] = set(_BUILTIN_PTR_TYPEDEFS)
    array_typedefs: dict[str, tuple[str, str]] = {}
    aliases: dict[str, str] = {}
    int_consts: dict[str, int] = {}
    for base in (root / "include", root / "src"):
        if not base.is_dir():
            continue
        for p in sorted(base.rglob("*.h")):
            if "psyq" in p.parts:
                continue
            _parse_types_into(
                p.read_text(errors="replace"),
                structs,
                ptr_typedefs,
                array_typedefs,
                aliases,
                int_consts,
            )
    _resolve_aliases(structs, ptr_typedefs, array_typedefs, aliases)
    return TypeInfo(structs, frozenset(ptr_typedefs), array_typedefs, int_consts)


def _unit_type_info(root: Path, src: str, base: TypeInfo) -> TypeInfo:
    """Overlay any ``.c``-local struct/union/typedef definitions from ``src`` onto ``base``."""
    path = _resolve_path(root / src)
    if not _is_file(path):
        return base
    files = (path, *_depth0_inc_c_paths(root, path))
    texts = [_raw_text(p) for p in files]
    if not any("typedef" in t or "struct " in t or "union " in t for t in texts):
        return base
    structs = dict(base.structs)
    ptr_typedefs = set(base.ptr_typedefs)
    array_typedefs = dict(base.array_typedefs)
    int_consts = dict(base.int_consts)
    aliases: dict[str, str] = {}
    for t in texts:
        _parse_types_into(t, structs, ptr_typedefs, array_typedefs, aliases, int_consts)
    if (
        len(structs) == len(base.structs)
        and len(ptr_typedefs) == len(base.ptr_typedefs)
        and len(array_typedefs) == len(base.array_typedefs)
        and len(int_consts) == len(base.int_consts)
        and not aliases
    ):
        return base
    _resolve_aliases(structs, ptr_typedefs, array_typedefs, aliases)
    return TypeInfo(structs, frozenset(ptr_typedefs), array_typedefs, int_consts)


def _coerce_type_info(
    types: TypeInfo | dict[str, tuple[str, str]],
) -> TypeInfo:
    if isinstance(types, TypeInfo):
        return types
    return TypeInfo(
        {k: (v[0], v[1], False) for k, v in types.items()},
        _BUILTIN_PTR_TYPEDEFS,
        {},
    )


def _split_record_members(body: str) -> list[str]:
    out: list[str] = []
    cur: list[str] = []
    depth = 0
    for ch in body:
        if ch == "{":
            depth += 1
            cur.append(ch)
        elif ch == "}":
            depth = max(0, depth - 1)
            cur.append(ch)
        elif ch == ";" and depth == 0:
            s = " ".join("".join(cur).split()).strip()
            if s:
                out.append(s)
            cur = []
        else:
            cur.append(ch)
    return out


def _pointer_paths_for_record(
    types: TypeInfo,
    kind: str,
    body: str,
    seen: frozenset[str],
) -> list[tuple[str, bool]]:
    """Return ``(member_path, is_conditional_psx_addr)`` for every pointer/tag field in a record."""
    results: list[tuple[str, bool]] = []
    for decl in _split_record_members(body):
        if decl.startswith("#"):
            continue
        nm = re.match(
            r"^(struct|union)\s*(?:\w+\s*)?\{(.*)\}\s*([A-Za-z_]\w*)((?:\[[^\]]*\])*)$",
            decl,
            re.S,
        )
        if nm:
            sub = _pointer_paths_for_record(types, nm[1], nm[2], seen)
            for sp, cond in sub:
                results.append((f"{nm[3]}{nm[4]}.{sp}", cond))
            if kind == "union" and sub:
                break
            continue
        decl = re.sub(r"\bPORT\(\s*const\s*\)", "const", decl)
        fm = re.match(
            r"^.*\(\s*\*\s*([A-Za-z_]\w*)((?:\[[^\]]*\])*)\s*\)\s*\([^)]*\)$", decl
        )
        if fm:
            results.append((f"{fm[1]}{fm[2]}", False))
            if kind == "union":
                break
            continue
        m = re.match(
            r"^(?:(?:const|volatile|struct|union|enum)\s+)*([A-Za-z_]\w*)(\s*\*.*|\s+.*)$",
            decl,
        )
        if not m:
            continue
        base_ty, rest = m[1], m[2].strip()
        hit_union = False
        for part in rest.split(","):
            part = part.strip()
            pm = re.match(
                r"^((?:\*\s*(?:const|volatile)?\s*)*)([A-Za-z_]\w*)((?:\[[^\]]*\])*)$",
                part,
            )
            if not pm:
                continue
            stars, fname, fdims = pm[1].strip(), pm[2], pm[3]
            if stars or base_ty in types.ptr_typedefs:
                is_cond = (not stars) and (base_ty in _CONDITIONAL_PTR_TYPEDEFS)
                results.append((f"{fname}{fdims}", is_cond))
                if kind == "union":
                    hit_union = True
                    break
            elif base_ty in _PSYQ_PRIM_TAG_PATHS:
                results.append(
                    (f"{fname}{fdims}.{_PSYQ_PRIM_TAG_PATHS[base_ty]}", False)
                )
                if kind == "union":
                    hit_union = True
                    break
            elif base_ty in types.array_typedefs:
                elem_ty, dim_expr = types.array_typedefs[base_ty]
                if "*" in elem_ty or elem_ty in types.ptr_typedefs:
                    results.append(
                        (
                            f"{fname}{fdims}[{dim_expr}]",
                            elem_ty in _CONDITIONAL_PTR_TYPEDEFS,
                        )
                    )
                    if kind == "union":
                        hit_union = True
                        break
                elif elem_ty in types.structs and elem_ty not in seen:
                    sub_kind, sub_body, _ = types.structs[elem_ty]
                    sub = _pointer_paths_for_record(
                        types, sub_kind, sub_body, seen | {elem_ty}
                    )
                    for sp, cond in sub:
                        results.append((f"{fname}{fdims}[{dim_expr}].{sp}", cond))
                    if kind == "union" and sub:
                        hit_union = True
                        break
            elif base_ty in types.structs and base_ty not in seen:
                sub_kind, sub_body, _ = types.structs[base_ty]
                sub = _pointer_paths_for_record(
                    types, sub_kind, sub_body, seen | {base_ty}
                )
                for sp, cond in sub:
                    results.append((f"{fname}{fdims}.{sp}", cond))
                if kind == "union" and sub:
                    hit_union = True
                    break
        if hit_union:
            break
    return results


def _wrap_count(expr: str, is_cond: bool) -> str:
    if not is_cond:
        return expr
    return f"((sizeof(PsxAddress) == sizeof(void*)) ? ({expr}) : 0ul)"


def _pointer_span_inits(var: MutableVar, types: TypeInfo) -> list[str]:
    """Return C initializer strings ``{ base, count, stride, field_offset }`` for ``var``."""
    ty = var.c_type
    dims = var.dims
    if ty in types.array_typedefs:
        elem_ty, dim_expr = types.array_typedefs[ty]
        ty = elem_ty
        dims = f"{dims}[{dim_expr}]"
    ndims = len(re.findall(r"\[[^\]]*\]", dims))
    elem0 = var.name + "[0]" * ndims
    # Direct pointer or pointer-sized typedef (Callback, ActorStepCallback, OT_TYPE, O_TAG, uptr, sptr, ...).
    if "*" in ty or ty in types.ptr_typedefs:
        is_cond = ("*" not in ty) and (ty in _CONDITIONAL_PTR_TYPEDEFS)
        if ndims == 0:
            return [
                f"{{(void*)&{var.name}, {_wrap_count('1ul', is_cond)}, (unsigned long)sizeof({var.name}), 0ul}}"
            ]
        return [
            f"{{(void*)&{elem0}, {_wrap_count(f'(unsigned long)(sizeof({var.name}) / sizeof({elem0}))', is_cond)}, "
            f"(unsigned long)sizeof({elem0}), 0ul}}"
        ]
    if ty in _PSYQ_PRIM_TAG_PATHS:
        tag_path = _PSYQ_PRIM_TAG_PATHS[ty]
        if ndims == 0:
            return [
                f"{{(void*)&{var.name}, 1ul, (unsigned long)sizeof({var.name}), "
                f"NATIVE_OFFSETOF({ty}, {tag_path})}}"
            ]
        return [
            f"{{(void*)&{elem0}, (unsigned long)(sizeof({var.name}) / sizeof({elem0})), "
            f"(unsigned long)sizeof({elem0}), NATIVE_OFFSETOF({ty}, {tag_path})}}"
        ]
    if ty not in types.structs:
        return []
    rec_kind, rec_body, is_bare = types.structs[ty]
    c_ty = f"{rec_kind} {ty}" if is_bare else ty
    paths = _pointer_paths_for_record(types, rec_kind, rec_body, frozenset({ty}))
    if not paths:
        return []
    spans: list[str] = []
    for path, is_cond in paths:
        # Check for an array segment inside the struct path (e.g. `ot[8]` or `members[3].linked`).
        am = re.match(r"^([^.\[]+(?:\.[^.\[]+)*)\[([^\]]+)\](?:\.(.*))?$", path)
        if not am:
            if ndims == 0:
                spans.append(
                    f"{{(void*)&{var.name}, {_wrap_count('1ul', is_cond)}, (unsigned long)sizeof({var.name}), "
                    f"NATIVE_OFFSETOF({c_ty}, {path})}}"
                )
            else:
                spans.append(
                    f"{{(void*)&{elem0}, {_wrap_count(f'(unsigned long)(sizeof({var.name}) / sizeof({elem0}))', is_cond)}, "
                    f"(unsigned long)sizeof({elem0}), NATIVE_OFFSETOF({c_ty}, {path})}}"
                )
            continue
        arr_field, dim_expr, tail = am[1], am[2].strip(), am[3]
        if ndims == 0:
            cnt = _wrap_count(
                f"(unsigned long)(sizeof({var.name}.{arr_field}) / sizeof({var.name}.{arr_field}[0]))",
                is_cond,
            )
            if not tail:
                spans.append(
                    f"{{(void*)&{var.name}.{arr_field}[0], {cnt}, "
                    f"(unsigned long)sizeof({var.name}.{arr_field}[0]), 0ul}}"
                )
            else:
                spans.append(
                    f"{{(void*)&{var.name}.{arr_field}[0], {cnt}, "
                    f"(unsigned long)sizeof({var.name}.{arr_field}[0]), "
                    f"NATIVE_OFFSETOF({c_ty}, {arr_field}[0].{tail}) - "
                    f"NATIVE_OFFSETOF({c_ty}, {arr_field})}}"
                )
        else:
            dim_count = (
                int(dim_expr) if dim_expr.isdigit() else types.int_consts.get(dim_expr)
            )
            if dim_count is not None:
                cnt = _wrap_count(
                    f"(unsigned long)(sizeof({var.name}) / sizeof({elem0}))", is_cond
                )
                for k in range(dim_count):
                    member = f"{arr_field}[{k}].{tail}" if tail else f"{arr_field}[{k}]"
                    spans.append(
                        f"{{(void*)&{elem0}, {cnt}, "
                        f"(unsigned long)sizeof({elem0}), NATIVE_OFFSETOF({c_ty}, {member})}}"
                    )
    return spans


def state_chunk_symbol(image: str, chunk_id: str) -> str:
    return f"native_state_{slug(image)}_{chunk_id}"


def pointer_chunk_symbol(image: str, chunk_id: str) -> str:
    return f"native_ptrs_{slug(image)}_{chunk_id}"


def state_and_pointer_lines(
    image: str,
    chunk_id: str,
    variables: list[MutableVar],
    structs: TypeInfo | dict[str, tuple[str, str]],
) -> tuple[list[str], int, int]:
    """Return C definitions for one unit's ``NativeStateRegion[]`` and ``NativePointerSpan[]``."""
    types = _coerce_type_info(structs)
    lines: list[str] = []
    state_count = len(variables)
    if variables:
        sym = state_chunk_symbol(image, chunk_id)
        lines.append("")
        lines.append("/* Mutable global state regions (native_slots.h). */")
        lines.append(f"const NativeStateRegion {sym}[{state_count}] = {{")
        for var in variables:
            has_init = 1 if var.has_init else 0
            lines.append(
                f'    {{(void*)&{var.name}, (unsigned long)sizeof({var.name}), "{var.name}", {has_init}}},'
            )
        lines.append("};")
    span_inits: list[str] = []
    for var in variables:
        span_inits.extend(_pointer_span_inits(var, types))
    ptr_count = len(span_inits)
    if span_inits:
        psym = pointer_chunk_symbol(image, chunk_id)
        lines.append("")
        lines.append(
            "/* 64-bit pointer spans inside mutable globals (native_slots.h). */"
        )
        lines.append(f"const NativePointerSpan {psym}[{ptr_count}] = {{")
        for init in span_inits:
            lines.append(f"    {init},")
        lines.append("};")
    return lines, state_count, ptr_count


def slug(image: str) -> str:
    """Return the identifier suffix of an image: ``emi/battle/battle/03`` -> ``emi_battle_battle_03``."""
    return re.sub(r"\W", "_", image)


def flat(image: str) -> str:
    return image.replace("/", "+")


def native_images(root: Path, images: list[str]) -> list[str]:
    """Return the images of the native program: the resident ones and those that link against them."""
    resident = {r["target"] for r in read_link(root).get("resident", ())}
    return [
        image
        for image in images
        if image in resident or resident & set(link_owners(root, image))
    ]


class World(NamedTuple):
    """What the generator reads once: the rows, the native images and where each image lies."""

    tables: dict[str, list[Entry]]
    images: list[str]
    ranges: dict[str, tuple[int, int]]
    holders: dict[str, list[tuple[str, int]]]
    functions: dict[str, list[tuple[int, str]]]
    globals: dict[str, frozenset[str]] = {}
    disc_ids: dict[str, str] = {}
    module_ids: dict[str, int | None] = {}
    resident: frozenset[str] = frozenset()
    emi_slots: dict[str, tuple[int, int]] = {}
    emi_aliases: dict[tuple[int, int], str] = {}
    emi_slot_paths: tuple[str, ...] = ()


def _load_emi_slot_paths(root: Path) -> tuple[str, ...]:
    """Return all canonical ISO disc paths from ``config/disc.toml`` in 0-based ``g_EmiSlotLbas`` order."""
    disc_path = root / "config" / "disc.toml"
    if not disc_path.is_file():
        return ()
    doc = tomllib.loads(disc_path.read_text(encoding="utf-8"))
    files = doc.get("iso", {}).get("files", ())
    return tuple(f["path"] for f in files if f.get("path"))


def _load_emi_slot_index(root: Path) -> dict[str, int]:
    """Map each ``BIN/...`` disc path in ``config/disc.toml`` to its 0-based ``g_EmiSlotLbas`` index."""
    return {
        path: idx
        for idx, path in enumerate(_load_emi_slot_paths(root))
        if path.startswith("BIN/")
    }


def _parse_emi_disc_id(disc_id: str, slot_by_path: dict[str, int]) -> tuple[int, int]:
    if not disc_id or "#" not in disc_id:
        return (-1, -1)
    archive_path, entry_str = disc_id.split("#", 1)
    slot = slot_by_path.get(archive_path)
    if slot is None:
        return (-1, -1)
    try:
        entry = int(entry_str, 10)
    except ValueError:
        return (-1, -1)
    return (slot, entry)


def _c_global_names(root: Path, sources: list[str]) -> frozenset[str]:
    """Return the non-static C global functions and data objects defined across ``sources``."""
    out: set[str] = set()
    for p in included(root, sources):
        if p.suffix == ".h":
            continue
        txt = _text(p)
        for m in FUNC_GLOBAL.finditer(txt):
            out.add(m[1])
        for m in MACRO_DEFINITION.finditer(txt):
            out.add(m[1])
        for m in DATA_GLOBAL.finditer(txt):
            if m[1].strip() not in (
                "return",
                "extern",
                "typedef",
                "goto",
                "else",
                "case",
            ):
                out.add(m[2] or m[3])
    return frozenset(out)


def world(
    root: Path,
    images: list[str],
    images_dir: Path | None = None,
    by_image: dict[str, list[str]] | None = None,
) -> World:
    """Read the rows, each image's address range and (from ``emit_images`` headers) its functions."""
    from bof3.resolve.layout import read_splat
    from bof3.resolve.module_id import extract_module_id
    from bof3.resolve.registry import load_target_manifests

    tables = load(root)
    manifests = load_target_manifests(root)
    resident = frozenset(r["target"] for r in read_link(root).get("resident", ()))
    emi_slot_paths = _load_emi_slot_paths(root)
    slot_by_path = {
        path: idx for idx, path in enumerate(emi_slot_paths) if path.startswith("BIN/")
    }
    ranges = {}
    disc_ids: dict[str, str] = {}
    module_ids: dict[str, int | None] = {}
    emi_slots: dict[str, tuple[int, int]] = {}
    emi_aliases: dict[tuple[int, int], str] = {}
    for image in images:
        doc = read_splat(root / manifests[image].splat)[1]
        rows = layout_rows(doc)
        ranges[image] = (rows[0][0], rows[-1][0])
        disc_ids[image] = manifests[image].disc_id or ""
        module_ids[image] = extract_module_id(root, doc["options"]["src_path"], rows)
        emi_slots[image] = _parse_emi_disc_id(disc_ids[image], slot_by_path)
        for copy in manifests[image].copies:
            pair = _parse_emi_disc_id(copy.disc_id, slot_by_path)
            if pair[0] >= 0:
                emi_aliases[pair] = image
    holders: dict[str, list[tuple[str, int]]] = defaultdict(list)
    for image in images:
        for e in tables.get(image, ()):
            if not e.alias:
                holders[e.name].append((image, e.addr))
    functions: dict[str, list[tuple[int, str]]] = {}
    for image in images:
        path = images_dir / f"{flat(image)}.image.h" if images_dir else None
        text = path.read_text(encoding="utf-8") if path and path.is_file() else ""
        functions[image] = [(int(a, 16), n) for a, n in FUNC_ROW.findall(text)]
    c_globals = (
        {image: _c_global_names(root, by_image.get(image, ())) for image in images}
        if by_image is not None
        else {}
    )
    return World(
        tables,
        images,
        ranges,
        holders,
        functions,
        c_globals,
        disc_ids,
        module_ids,
        resident,
        emi_slots,
        emi_aliases,
        emi_slot_paths,
    )


def owners(root: Path, w: World, image: str) -> dict[str, str]:
    """Return the owning image of each name an image sees, as the PS1 link resolves it.

    The image's own table comes first, then the resident tables, then its Splat owners. Among the
    owners that give the name the first owner's address, the one whose range holds the address owns
    it, else the last. A row of the image's own table outside its own range is the object of the
    native image that holds the same name at the same address inside its range. Non-static C
    definitions without a symbol row resolve along the same ``link_owners`` chain.
    """
    cache_key = (id(w), image)
    cached = _OWNERS.get(cache_key)
    if cached is not None:
        return cached
    found: dict[str, list[tuple[str, int]]] = defaultdict(list)
    chain = link_owners(root, image)
    for owner in chain:
        for e in w.tables.get(owner, ()):
            if not e.alias:
                found[e.name].append((owner, e.addr))
    out = {}
    lo, hi = w.ranges.get(image, (0, 0))
    for name, places in found.items():
        addr = places[0][1]
        same = [o for o, at in places if at == addr]
        inside = [
            o for o in same if o in w.ranges and w.ranges[o][0] <= addr < w.ranges[o][1]
        ]
        owner = inside[0] if inside else same[-1]
        o_lo, o_hi = w.ranges.get(owner, (0, 0))
        if not o_lo <= addr < o_hi:
            owner = next(
                (
                    other
                    for other, at in w.holders.get(name, ())
                    if other != owner
                    and at == addr
                    and w.ranges[other][0] <= addr < w.ranges[other][1]
                ),
                owner,
            )
        out[name] = owner
    for e in w.tables.get(image, ()):
        if e.alias and not e.field and e.name not in out:
            owner = next(
                (
                    other
                    for other, at in w.holders.get(e.name, ())
                    if other != image
                    and at == e.addr
                    and w.ranges[other][0] <= e.addr < w.ranges[other][1]
                ),
                None,
            )
            if owner is not None:
                out[e.name] = owner
    for owner in chain:
        for name in w.globals.get(owner, ()):
            out.setdefault(name, owner)
    _OWNERS[cache_key] = out
    return out


def namespaces(root: Path, w: World) -> dict[str, dict[str, str]]:
    """Return, per image, each name it sees that the native build spells with its owner's suffix."""
    resident = {r["target"] for r in read_link(root).get("resident", ())}
    held = Counter(
        name
        for image in w.images
        for name in (
            {e.name for e in w.tables.get(image, ()) if not e.alias}
            | w.globals.get(image, frozenset())
        )
    )

    def spell(name: str, owner: str) -> str:
        return (
            f"{name}{SEPARATOR}{slug(owner)}"
            if owner not in resident and held[name] > 1
            else name
        )

    out = {}
    for image in w.images:
        mine = owners(root, w, image)
        spelled = {n: spell(n, o) for n, o in mine.items() if spell(n, o) != n}
        out[image] = spelled
    return out


def c_spans(root: Path, image: str) -> list[tuple[int, int]]:
    """Return the ``[start, end)`` address spans of an image's layout that its C defines (or code)."""
    from bof3.resolve.layout import read_splat
    from bof3.resolve.registry import load_target_manifests

    rows = layout_rows(read_splat(root / load_target_manifests(root)[image].splat)[1])
    return [
        (at, rows[k + 1][0])
        for k, (at, kind, _) in enumerate(rows[:-1])
        if kind in C_KINDS
    ]


def definition(e: Entry, decl: tuple[str, str] | None = None) -> str | None:
    """Return the native definition of a row from its type, size and (optional) header shape."""
    width = 4 if e.type.endswith("*") else SCALAR_SIZES.get(e.type)
    if not e.type:
        return f"u8 {e.name}[0x{e.size:X}];" if e.size else None
    qual = ""
    if decl is not None:
        quals = []
        for word in decl[0].split():
            if word in ("const", "volatile", "struct", "union", "enum"):
                quals.append(word)
            else:
                break
        if quals and not e.type.startswith(tuple(f"{q} " for q in quals)):
            qual = " ".join(quals) + " "
        dims = decl[1]
        if not dims:
            return f"{qual}{e.type} {e.name};"
        if dims.startswith("[]"):
            if width is None:
                count = f"0x{e.size:X} / PSX_SIZEOF({e.type})" if e.size else "1"
            elif not e.size:
                count = "1"
            elif e.size % width:
                return None
            else:
                count = f"0x{e.size // width:X}"
            rest = dims[2:]
            if rest:
                stride = " * ".join(re.findall(r"\[([^\]]+)\]", rest))
                return f"{qual}{e.type} {e.name}[({count}) / ({stride})]{rest};"
            return f"{qual}{e.type} {e.name}[{count}];"
        return f"{qual}{e.type} {e.name}{dims};"
    if width is None:
        if not e.size:
            return f"{e.type} {e.name};"
        return f"{e.type} {e.name}[0x{e.size:X} / PSX_SIZEOF({e.type})];"
    if not e.size or e.size == width:
        return f"{e.type} {e.name};"
    if e.size % width:
        return None
    return f"{e.type} {e.name}[0x{e.size // width:X}];"


def data_text(
    root: Path,
    w: World,
    image: str,
    sources: list[str],
    spelled: dict[str, str],
    calls: list[str] = [],  # noqa: B006
    slot_exports: list[SlotExport] = [],  # noqa: B006
    routed_data: set[str] = set(),  # noqa: B006
    structs: TypeInfo | dict[str, tuple[str, str]] | None = None,
    state_out: dict[str, int] | None = None,
) -> tuple[str, list[str]]:
    """Return an image's generated data unit and the rows it cannot define."""
    spans = c_spans(root, image)
    mine = owners(root, w, image)
    decls = _headers_extern_data_decls(root, tuple(sources))
    lines, left = [], []
    for e in sorted(w.tables.get(image, ()), key=lambda e: e.addr):
        if (
            e.alias
            or e.field
            or e.type == "func"
            or e.name in routed_data
            or mine.get(e.name) != image
        ):
            continue
        if spelled.get(e.name, e.name).split(SEPARATOR)[0] != e.name:
            continue
        if _is_sdk_data(image, e.addr):
            continue
        if is_fixed_arena_addr(e.addr):
            left.append(
                f"{image} {e.name}: fixed arena 0x{e.addr:08X} must be an alias"
            )
            continue
        if any(start <= e.addr < end for start, end in spans):
            continue
        text = definition(e, decls.get(e.name))
        if text is None:
            left.append(f"{image} {e.name}: no type and no size")
        else:
            lines.append(text)
    if image == "exe/slus_004_22":
        row_spans = [
            (e.addr, e.addr + (e.size or 4))
            for e in w.tables.get(image, ())
            if not e.alias and not e.field and e.type != "func"
        ]
        match_macros = set(
            re.findall(
                r"^\s*#\s*define\s+(D_[0-9A-F]{8})\b",
                _text(root / "include/match/match.h"),
                re.M,
            )
        )
        slus_hdr_text = "\n".join(
            _text(p) for p in included(root, sources) if p.suffix == ".h"
        )
        emitted = {e.name for e in w.tables.get(image, ()) if not e.alias} | set(
            routed_data
        )
        fp_decls: dict[str, str] = {}
        for m in re.finditer(
            r"^[ \t]*extern[ \t]+([^;{}]+?\(\s*\*\s*(D_[0-9A-F]{8})\s*\)\s*\([^;{}]*\))[ \t]*;",
            slus_hdr_text,
            re.M,
        ):
            fp_decls.setdefault(m[2], " ".join(m[1].split()))
        extra_unrowed: list[tuple[int, str]] = []
        for name, (ty, dims) in decls.items():
            if not DATA_REF.fullmatch(name) or name in emitted or name in match_macros:
                continue
            addr = int(name[2:], 16)
            if not (0x80140000 <= addr < 0x80149800 or 0x8018B300 <= addr < 0x80198000):
                continue
            if any(start <= addr < end for start, end in spans) or any(
                start <= addr < end for start, end in row_spans
            ):
                continue
            if dims.startswith("[]"):
                continue
            extra_unrowed.append((addr, f"{ty} {name}{dims};"))
            emitted.add(name)
        for name, fp_decl in fp_decls.items():
            if name in emitted or name in match_macros:
                continue
            addr = int(name[2:], 16)
            if not (0x80140000 <= addr < 0x80149800 or 0x8018B300 <= addr < 0x80198000):
                continue
            if any(start <= addr < end for start, end in spans) or any(
                start <= addr < end for start, end in row_spans
            ):
                continue
            extra_unrowed.append((addr, f"{fp_decl};"))
            emitted.add(name)
        for _, decl_line in sorted(extra_unrowed):
            lines.append(decl_line)
    included_list = list(
        dict.fromkeys(h for s in sources for h in included_headers(root / s, root))
    )
    dc_vars = parse_mutable_globals("\n".join(lines))
    state_block: list[str] = []
    if dc_vars and structs is not None:
        state_block, sc, pc = state_and_pointer_lines(image, "data", dc_vars, structs)
        if state_out is not None:
            state_out["state"] = sc
            state_out["ptrs"] = pc
    need_slots_hdr = bool(calls or slot_exports or state_block)
    head = [
        f"/* Generated by tools/build/native.py: the data of {image} that no C defines. */",
        '#include "prefix.h"',
        *(('#include "native_slots.h"',) if need_slots_hdr else ()),
        *(f'#include "{h.as_posix()}"' for h in included_list),
    ]
    exports = export_lines(image, slot_exports, emit_typedef=False)
    return (
        "\n".join([*head, "", *lines, "", *calls, *exports, *state_block]) + "\n",
        left,
    )


SDK_UNIT_PREFIX = "src/engine/sdk/"


def native_unit_rows(
    root: Path, *, host_sdk: bool = True
) -> list[tuple[str, str, str]]:
    """Return the C unit rows compiled into ``native_game`` (omitting PsyQ SDK units when ``host_sdk`` is False)."""
    units = unit_rows(root)
    if not host_sdk:
        return [row for row in units if not row[1].startswith(SDK_UNIT_PREFIX)]
    # The host provides key status. Only the PS1 implementation reads SPU registers.
    return [row for row in units if row[1] != SDK_UNIT_PREFIX + "SpuGetKeyStatus.c"]


_EMIT_DIGEST_VERSION = "v1"


def _emit_inputs_digest(root: Path, images_dir: Path | None, *, host_sdk: bool) -> str:
    """Return a content SHA-256 over every input ``emit()`` reads."""
    h = hashlib.sha256()
    h.update(
        f"{_EMIT_DIGEST_VERSION}\0{root.resolve().as_posix()}\0"
        f"host_sdk={int(host_sdk)}\0"
        f"clang={int(bool(host_sdk and shutil.which('clang')))}\0".encode()
    )
    roots: list[tuple[Path, str]] = [
        (root / "config" / "symbols", "*.toml"),
        (root / "config" / "emi", "*"),
        (root / "config" / "exe", "*"),
        (root / "tools" / "build", "*.py"),
        (root / "tools" / "bof3", "*.py"),
        (root / "tools" / "harness", "cparse.py"),
        (root / "src", "*.c"),
        (root / "src", "*.h"),
        (root / "include", "*.h"),
    ]
    if images_dir is not None:
        roots.append((images_dir, "*"))
    for base, pat in roots:
        if not base.is_dir():
            continue
        for p in sorted(base.rglob(pat)):
            if p.is_file() and "__pycache__" not in p.parts:
                rel = p.relative_to(base).as_posix()
                h.update(base.name.encode())
                h.update(b"/")
                h.update(rel.encode())
                h.update(b"\0")
                h.update(p.read_bytes())
                h.update(b"\0")
    link_toml = root / "config" / "link.toml"
    if link_toml.is_file():
        h.update(b"config/link.toml\0")
        h.update(link_toml.read_bytes())
        h.update(b"\0")
    return h.hexdigest()


def _sdk_headers(sdk: Path) -> list[Path]:
    return sorted(p for p in sdk.rglob("*.h") if p.name != "stddef.h")


def _emit_outputs_present(root: Path, out: Path, *, host_sdk: bool) -> bool:
    """A matching input digest cannot detect a partially cleaned output tree."""
    manifest = out / "sources.tsv"
    if not manifest.is_file():
        return False
    rows = manifest.read_text(encoding="utf-8").splitlines()
    required = {out / "slots.c", out / "native_slots.h"}
    for row in rows:
        wrapper = out / row.partition("\t")[0]
        required.update((wrapper, wrapper.parent / "prefix.h"))
    if host_sdk:
        sdk = root / "include/platform/psx/psyq"
        required.add(out / "stub_platform.c")
        required.update(out / "psyq" / p.relative_to(sdk) for p in _sdk_headers(sdk))
    return bool(rows) and all(path.is_file() for path in required)


def emit(
    root: Path, out: Path, images_dir: Path | None, *, host_sdk: bool = True
) -> int:
    """Write each image's prefix header, one wrapper per unit and ``sources.tsv``."""
    digest = _emit_inputs_digest(root, images_dir, host_sdk=host_sdk)
    stamp = out / ".inputs"
    if (
        stamp.is_file()
        and stamp.read_text(encoding="utf-8").strip() == digest
        and _emit_outputs_present(root, out, host_sdk=host_sdk)
    ):
        return 0
    units = native_unit_rows(root, host_sdk=host_sdk)
    images = native_images(root, sorted({image for image, _, _ in units}))
    by_image: dict[str, list[str]] = defaultdict(list)
    for image, source, _ in units:
        by_image[image].append(source)
    w = world(root, images, images_dir, by_image)
    spelled = namespaces(root, w)
    calls: dict[str, list[str]] = {}
    called: dict[int, set[str]] = defaultdict(set)
    for image in images:
        calls[image], targets = slot_calls(root, w, image, by_image[image])
        for addr, held in targets.items():
            called[addr].update(held)
            spelled[image][f"func_{addr:08X}"] = (
                f"func_{addr:08X}{SEPARATOR}{slug(image)}"
            )
    inventory = data_inventory(root, w, by_image)
    unit_data_macros: dict[tuple[str, str], list[tuple[str, str]]] = {}
    unit_data_decls: dict[tuple[str, str], list[str]] = {}
    unit_uses_slot_data: set[tuple[str, str]] = set()
    routed_data: dict[str, set[str]] = defaultdict(set)
    all_exports: dict[str, dict[tuple[str, int], SlotExport]] = defaultdict(dict)
    extra_unit_hdrs: dict[tuple[str, str], str] = {}
    for binder in (
        _area_load_bindings(root, w, by_image, spelled),
        _world_map_bindings(root, w, inventory, spelled),
    ):
        u_key, u_hdr, u_exports = binder
        if u_key is not None and u_hdr:
            extra_unit_hdrs[u_key] = extra_unit_hdrs.get(u_key, "") + u_hdr
        for target_image, target_addr, size, sym_name, sym_src in u_exports:
            all_exports[target_image][("data", target_addr)] = SlotExport(
                "data", target_addr, size, sym_name, sym_src
            )
    tinfo = _load_type_info(root)
    psx_sizes = _psx_assert_sizes(root)
    for image in images:
        macros_by_unit, decls_by_unit, slot_units, targets = slot_data(
            root,
            w,
            image,
            by_image[image],
            inventory,
            spelled,
            ptr_typedefs=tinfo.ptr_typedefs,
            struct_sizes=psx_sizes,
        )
        for src, macros in macros_by_unit.items():
            unit_data_macros[(image, src)] = macros
            for name, _ in macros:
                routed_data[image].add(name)
                spelled[image].pop(name, None)
        for src, dlines in decls_by_unit.items():
            unit_data_decls[(image, src)] = dlines
        for src in slot_units:
            unit_uses_slot_data.add((image, src))
        for target_image, target_addr, size, sym_name, sym_src in targets:
            all_exports[target_image][("data", target_addr)] = SlotExport(
                "data", target_addr, size, sym_name, sym_src
            )
    scene_addresses = _scene_addresses(root)
    scene_addresses.difference_update(
        a for a, _ in w.functions.get("emi/etc/game/00", ())
    )
    for image, source, _ in units:
        if image not in spelled:
            continue
        exported_fns = {
            n: a for a, n in w.functions.get(image, ()) if image in called.get(a, ())
        }
        for n in dict.fromkeys(n for n, _ in defined(root / source, root)):
            if n in exported_fns:
                addr = exported_fns[n]
                all_exports[image][("func", addr)] = SlotExport(
                    "func",
                    addr,
                    0,
                    n,
                    source,
                    _scene_arity(root, source, n) if addr in scene_addresses else None,
                )
    type_info = _load_type_info(root)
    state_chunks: dict[str, list[tuple[str, int]]] = defaultdict(list)
    ptr_chunks: dict[str, list[tuple[str, int]]] = defaultdict(list)
    unit_idx_by_image: dict[str, int] = defaultdict(int)
    listing = []
    for image, source, _ in units:
        if image not in spelled:
            continue
        unit_exports = [
            ex
            for _, ex in sorted(all_exports.get(image, {}).items())
            if ex.source == source
        ]
        macros = unit_data_macros.get((image, source), [])
        dlines = unit_data_decls.get((image, source), [])
        uses_slot = (image, source) in unit_uses_slot_data
        extra_hdr = extra_unit_hdrs.get((image, source), "")
        uid = f"u{unit_idx_by_image[image]}"
        unit_idx_by_image[image] += 1
        u_vars = _unit_mutable_globals(root, source)
        u_types = _unit_type_info(root, source, type_info)
        state_block, sc, pc = state_and_pointer_lines(image, uid, u_vars, u_types)
        if sc:
            state_chunks[image].append((state_chunk_symbol(image, uid), sc))
        if pc:
            ptr_chunks[image].append((pointer_chunk_symbol(image, uid), pc))
        need_slots_hdr = bool(unit_exports or uses_slot or state_block)
        pre_headers = (
            "".join(
                f'#include "{h.as_posix()}"\n'
                for h in included_headers(root / source, root)
                if h.suffix == ".h" and _has_include_guard(h)
            )
            + (
                "\n/* Interior-offset and owner data exports. */\n"
                + "".join(f"{dl}\n" for dl in dlines)
                if dlines
                else ""
            )
            + (
                "".join(
                    f"#ifndef {name}\n"
                    f"#define {name} {expr}\n"
                    f"#define NATIVE_DATA_MACRO_{name}\n"
                    f"#endif\n"
                    for name, expr in macros
                )
                if macros
                else ""
            )
            + extra_hdr
            if (macros or dlines or extra_hdr)
            else ""
        )
        undefs = (
            "".join(
                f"#ifdef NATIVE_DATA_MACRO_{name}\n"
                f"#undef {name}\n"
                f"#undef NATIVE_DATA_MACRO_{name}\n"
                f"#endif\n"
                for name, _ in macros
            )
            if macros
            else ""
        )
        ex_block = export_lines(image, unit_exports, emit_typedef=False)
        folder = out / flat(image)
        wrapper = folder / source.removeprefix("src/").replace("/", "+")
        write_if_changed(
            wrapper,
            f"/* Generated by tools/build/native.py: one unit of {image}. */\n"
            f'#include "prefix.h"\n'
            + ('#include "native_slots.h"\n' if need_slots_hdr else "")
            + pre_headers
            + f'#include "{(root / source).as_posix()}"\n'
            + undefs
            + ("\n".join(ex_block) + "\n" if ex_block else "")
            + ("\n".join(state_block) + "\n" if state_block else ""),
        )
        listing.append(
            f"{wrapper.relative_to(out).as_posix()}\t{(root / source).parent.as_posix()}\t{image}\n"
        )
    slot_table = {
        image: [ex for _, ex in sorted(all_exports.get(image, {}).items())]
        for image in images
    }
    for image in images:
        dc_exports = [ex for ex in slot_table[image] if ex.source is None]
        dc_counts: dict[str, int] = {}
        text, _ = data_text(
            root,
            w,
            image,
            by_image[image],
            spelled[image],
            calls[image],
            dc_exports,
            routed_data[image],
            structs=type_info,
            state_out=dc_counts,
        )
        if dc_counts.get("state"):
            state_chunks[image].append(
                (state_chunk_symbol(image, "data"), dc_counts["state"])
            )
        if dc_counts.get("ptrs"):
            ptr_chunks[image].append(
                (pointer_chunk_symbol(image, "data"), dc_counts["ptrs"])
            )
        unit = out / flat(image) / "data.c"
        write_if_changed(unit, text)
        listing.append(
            f"{unit.relative_to(out).as_posix()}\t{(root / by_image[image][0]).parent.as_posix()}\t{image}\n"
        )
        lines = [f"#define {n} {s}\n" for n, s in sorted(spelled[image].items())]
        write_if_changed(
            out / flat(image) / "prefix.h",
            f"/* Generated by tools/build/native.py: the native names of {image}. */\n"
            "void* native_psx_addr(unsigned int addr);\n"
            "void  native_on_frame_boundary(void);\n"
            "int   native_play_logo_movie(void);\n"
            "#ifndef PSX_ADDR\n"
            "#define PSX_ADDR(addr) native_psx_addr((unsigned int)(addr))\n"
            "#endif\n"
            "#ifndef HOOK_FRAME_BOUNDARY\n"
            "#define HOOK_FRAME_BOUNDARY() native_on_frame_boundary()\n"
            "#endif\n"
            "#ifndef HOOK_LOGO_MOVIE\n"
            "#define HOOK_LOGO_MOVIE() native_play_logo_movie()\n"
            "#endif\n" + "".join(lines),
        )
    if host_sdk:
        emit_host_sdk(root, out / "psyq", shutil.which("clang"))
        write_if_changed(out / "stub_platform.c", stub_text(root, images))
    write_if_changed(out / "native_slots.h", slots_header_text())
    write_if_changed(
        out / "slots.c",
        slots_text(
            w,
            slot_table,
            state_chunks=state_chunks,
            ptr_chunks=ptr_chunks,
            scene_addresses=scene_addresses,
        ),
    )
    write_if_changed(out / "sources.tsv", "".join(listing))
    write_if_changed(stamp, digest + "\n")
    return 0


SDK_TYPES = (
    (re.compile(r"\bunsigned[ \t]+long\b"), "uint32_t"),
    (re.compile(r"\blong\b"), "int32_t"),
    (re.compile(r"\bu_long(\s+tag\b)"), r"O_TAG\1"),
)
SDK_SIZE_T = re.compile(
    r"#ifndef _SIZE_T\n#define _SIZE_T\ntypedef\s+unsigned int size_t;[^\n]*\n#endif"
)
MIPS_ASM_MACRO = re.compile(
    r"^[ \t]*#[ \t]*define[ \t]+(\w+)\s*\(([^)]*)\)((?:[^\n]*\\\n)*[^\n]*)", re.M
)
RECORD = re.compile(r"typedef\s+(?:struct|union)\s*\w*\s*\{")
#: The barrel the size probe compiles: every SDK record the game can see.
PROBE_INCLUDE = "platform/sdk.h"


def _strip_mips_asm(text: str) -> str:
    """Replace MIPS ``__asm__`` macros in SDK headers with host no-op expressions."""

    def replace(m: re.Match[str]) -> str:
        if "__asm__" not in m[3]:
            return m[0]
        params = [p.strip() for p in m[2].split(",") if p.strip()]
        body = ", ".join(f"(void)({p})" for p in params) or "(void)0"
        return f"#define {m[1]}({m[2]}) ({body})"

    return MIPS_ASM_MACRO.sub(replace, text)


def host_sdk_text(text: str) -> str:
    """Return a verbatim SDK header with its 32-bit ``long`` data spelled for a host.

    The PS1 ``long`` is 32 bits; a host's may be 64. Every ``long`` and ``unsigned long`` becomes
    ``int32_t``/``uint32_t`` (32-bit), except a primitive's ``tag`` cell, which links the
    ordering table and keeps the ``O_TAG`` seam (``include/platform/psx/gpu_types.h``). MIPS inline-asm macros
    (``inline_c.h``) become no-op expressions that still evaluate their arguments.
    PsyQ's K&R-era string/format prototypes (``printf``, ``sprintf``, ``strncmp``) take ``const char *``
    on a host so ``-Werror=incompatible-pointer-types-discards-qualifiers`` passes under Clang.
    """
    text = _strip_mips_asm(text)
    # Several SDK headers declare size_t themselves if included before <stddef.h>.
    text = SDK_SIZE_T.sub("#include <stddef.h>", text)
    for pattern, spelled in SDK_TYPES:
        text = pattern.sub(spelled, text)
    # PsyQ leaves memcpy unprototyped. Host calls must pass the full size_t.
    text = text.replace(
        "extern void *memcpy (/*  unsigned char *, unsigned char *, int  */);",
        "extern void *memcpy(void *, const void *, size_t);",
    )
    text = text.replace(
        "extern int printf(char *fmt, ...);",
        "extern int printf(const char *fmt, ...);",
    )
    text = text.replace(
        "extern int sprintf(char *buffer, char *fmt, ...);",
        "extern int sprintf(char *buffer, const char *fmt, ...);",
    )
    text = text.replace(
        "extern int   strncmp(char *, char *, int);",
        "extern int   strncmp(const char *, const char *, int);",
    )
    return (
        "#include <stdint.h>\n#ifndef O_TAG\n#define O_TAG uintptr_t\n#endif\n" + text
    )


def host_gpu_text(text: str) -> str:
    """Keep full native link addresses and place the command after the native tag."""
    guard = "#define _LIBGPU_H_\n"
    text = text.replace(
        guard,
        guard
        + """
#include <stddef.h>
#include <string.h>

/* Ordering-table entries contain only the link. A primitive also has a length. */
typedef struct {
    uintptr_t addr;
    uint8_t len;
} PsyqHostTag;

#undef O_TAG
#define O_TAG PsyqHostTag

#ifndef OT_TYPE
#define OT_TYPE uintptr_t
#endif
""",
        1,
    )
    end = text.index("} P_TAG;")
    start = text.rindex("typedef struct {", 0, end)
    text = (
        text[:start]
        + """typedef struct {
    O_TAG tag;
    u_char r0, g0, b0, code;
"""
        + text[end:]
    )

    start = text.index("#define setlen(")
    end = text.index("#define setSemiTrans(", start)
    text = (
        text[:start]
        + """/* Link updates also accept a bare ordering-table entry. */
static inline void psyq_host_setaddr(void *entry, uintptr_t addr) {
    memcpy(entry, &addr, sizeof(addr));
}

static inline uintptr_t psyq_host_getaddr(const void *entry) {
    uintptr_t addr;
    memcpy(&addr, entry, sizeof(addr));
    return addr;
}

#define setlen(p, value) (((u_char *)(p))[offsetof(O_TAG, len)] = (u_char)(value))
#define setaddr(p, addr) psyq_host_setaddr((p), (uintptr_t)(addr))
#define setcode(p, value) (((u_char *)(p))[offsetof(P_TAG, code)] = (u_char)(value))
#define getlen(p) (((const u_char *)(p))[offsetof(O_TAG, len)])
#define getaddr(p) psyq_host_getaddr(p)
#define getcode(p) (((const u_char *)(p))[offsetof(P_TAG, code)])

#define nextPrim(p) ((void *)getaddr(p))
#define isendprim(p) (getaddr(p) == UINTPTR_MAX)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
#define addPrims(ot, p0, p1) setaddr(p1, getaddr(ot)), setaddr(ot, p0)
#define catPrim(p0, p1) setaddr(p0, p1)
#define termPrim(p) setaddr(p, UINTPTR_MAX)

"""
        + text[end:]
    )
    start = text.index("#define setDrawTPage(")
    end = text.index("\n\n", start)
    return (
        text[:start] + "#define setDrawTPage(p, dfe, dtd, tpage) "
        "setlen(p, 1), ((DR_TPAGE *)(p))->code[0] = _get_mode(dfe, dtd, tpage)"
        + text[end:]
    )


def records(text: str) -> dict[str, bool]:
    """Return each typedef'd record of a header and whether it holds a pointer (or a tag cell)."""
    return {
        n: bool(re.search(r"[*(]|\bO_TAG\b", b)) for n, b in record_bodies(text).items()
    }


def record_bodies(text: str) -> dict[str, str]:
    """Return each typedef'd record of a header and its member text, comments removed."""
    found = {}
    for match in RECORD.finditer(text):
        depth, i = 1, match.end()
        while depth and i < len(text):
            depth += (text[i] == "{") - (text[i] == "}")
            i += 1
        name = re.match(r"\s*(\w+)\s*;", text[i:])
        if name:
            found[name[1]] = COMMENT.sub(" ", text[match.end() : i])
    return found


def ps1_sizes(
    root: Path, names: list[str], clang: str | None, scratch: Path
) -> dict[str, int]:
    """Return the PS1 size of each type the SDK barrel declares (Clang for mipsel); empty without Clang."""
    if not clang or not names:
        return {}
    from bof3.symbols.sizes import FLAGS

    scratch.mkdir(parents=True, exist_ok=True)
    probe = scratch / "sdk_sizes.c"
    lines = [
        f'#include "{PROBE_INCLUDE}"',
        "typedef struct { int probe_; } ProbeSink_;",
    ]
    lines += [
        f"static ProbeSink_ probe_{k} = (char (*)[sizeof({n})])0;"
        for k, n in enumerate(names)
    ]
    probe.write_text("\n".join(lines) + "\n", encoding="utf-8")
    run = subprocess.run(
        [clang, *FLAGS, str(probe)],
        cwd=root,
        capture_output=True,
        text=True,
        check=False,
    )
    sizes = {}
    for m in re.finditer(r":(\d+):\d+: error: .*?'char \(\*\)\[(\d+)\]'", run.stderr):
        line = int(m[1]) - 3
        if 0 <= line < len(names):
            sizes[names[line]] = int(m[2])
    return sizes


def emit_host_sdk(root: Path, out: Path, clang: str | None) -> None:
    """Write the host SDK headers with PS1 size checks for pointer-free records."""
    sdk = root / "include/platform/psx/psyq"
    # Leave <stddef.h> to the compiler, including in an existing build tree.
    (out / "stddef.h").unlink(missing_ok=True)
    headers = _sdk_headers(sdk)
    texts = {p: host_sdk_text(p.read_text(encoding="latin-1")) for p in headers}
    gpu = sdk / "libgpu.h"
    texts[gpu] = host_gpu_text(texts[gpu])
    flat_records = {p: records(t) for p, t in texts.items()}
    bodies = {n: b for t in texts.values() for n, b in record_bodies(t).items()}
    held = {n for found in flat_records.values() for n, ptr in found.items() if ptr}
    while True:  # a record that holds a record with pointers holds pointers
        grown = {
            n
            for n, b in bodies.items()
            if n not in held and any(re.search(rf"\b{h}\b", b) for h in held)
        }
        if not grown:
            break
        held |= grown
    flat_records = {
        p: {n: n in held for n in found} for p, found in flat_records.items()
    }
    plain = sorted(
        {n for found in flat_records.values() for n, ptr in found.items() if not ptr}
    )
    sizes = ps1_sizes(root, plain, clang, out / "probe")
    for path, text in texts.items():
        if path.name == "libgte.h":
            # Geometry includes libgte directly. Its u_long used to come from PsyQ's stddef.
            text = "#include <sys/types.h>\n" + text
        checks = [
            f"typedef char psx_host_size_{n}[(sizeof({n}) == {sizes[n]}) ? 1 : -1];"
            for n, ptr in flat_records[path].items()
            if not ptr and n in sizes
        ]
        if checks:
            end = text.rfind("#endif")
            text = (
                text[:end]
                + "/* The PS1 size of each record without pointers. */\n"
                + "\n".join(checks)
                + "\n"
                + text[end:]
            )
        target = out / path.relative_to(sdk)
        target.parent.mkdir(parents=True, exist_ok=True)
        if not target.is_file() or target.read_text(encoding="latin-1") != text:
            target.write_text(text, encoding="latin-1")


def emit_host_psyq_headers(root: Path, out: Path) -> Path:
    """Write LP64-safe host PsyQ headers (32-bit ``long``) into ``out`` without clang or disc."""
    emit_host_sdk(root, out, None)
    return out


def _scene_addresses(root: Path) -> set[int]:
    """Return addresses used as scene object callbacks, including shared overlay slots."""
    path = root / "src/engine/game/00/data.c"
    if not path.is_file():
        return set()
    text = _text(path).replace("\\\n", "")
    return {
        int(addr, 16)
        for addr in re.findall(r"\bSCENE_HANDLER\s*\(\s*func_([0-9A-F]{8})\s*\)", text)
    }


def _scene_arity(root: Path, source: str, name: str) -> int | None:
    """Read the owning definition. Other overlays can use the same address for unrelated code."""
    texts = {
        str(path): path.read_text(errors="replace")
        for path in included(root, [source])
        if path.suffix == ".c"
    }
    definitions = [d for d in cparse.Tree(texts).decls.get(name, ()) if d.kind == "def"]
    if len(definitions) != 1:
        raise ValueError(f"{source}: expected one scene callback definition for {name}")
    callback = definitions[0]
    if callback.unspecified or len(callback.params) > 2:
        return None
    if any(not ty.endswith("*") for ty, _ in callback.params):
        return None
    return len(callback.params)


def export_name(kind: str, addr: int, image: str) -> str:
    """Return the name of the object that holds an image's function or data export for the slots."""
    prefix = "native_export" if kind == "func" else "native_data_export"
    return f"{prefix}_{addr:08X}{SEPARATOR}{slug(image)}"


def export_lines(
    image: str, exports: list[SlotExport], *, emit_typedef: bool = True
) -> list[str]:
    """Return C definitions exporting an image's functions and data to ``native/slots.c``."""
    if not exports:
        return []
    lines = ["", "/* Objects other images access by address (native/slots.c). */"]
    if emit_typedef and any(ex.kind == "func" for ex in exports):
        lines.append("typedef void (*NativeFn)(void);")
    for ex in exports:
        sym = export_name(ex.kind, ex.addr, image)
        if ex.kind == "func":
            lines.append(f"const NativeFn {sym} = (NativeFn){ex.name};")
            if ex.scene_arity is not None:
                params = ("actor", "flags")
                args = ", ".join(params[: ex.scene_arity])
                lines.append(f"void {sym}_scene(void* actor, void* flags) {{")
                lines.extend(f"    (void){p};" for p in params[ex.scene_arity :])
                lines.append(f"    (void){ex.name}({args});")
                lines.append("}")
        else:
            lines.append(f"const void* const {sym} = (const void*)&{ex.name};")
    return lines


_IDENT = re.compile(r"\b[A-Za-z_]\w*\b")
_IDENT_FULL = re.compile(r"[A-Za-z_]\w*")


@functools.cache
def _is_file(path: Path) -> bool:
    return path.is_file()


@functools.cache
def _resolve_path(path: Path) -> Path:
    return path.resolve()


@functools.cache
def _resolve_include(root: Path, parent: Path, name: str) -> Path | None:
    for folder in (parent, root / "src", root / "include"):
        cand = folder / name
        if _is_file(cand):
            return _resolve_path(cand)
    return None


@functools.cache
def _direct_includes(root: Path, path: Path) -> tuple[Path, ...]:
    if not _is_file(path):
        return ()
    parent = path.parent
    out: list[Path] = []
    for name in INCLUDE.findall(_text(path)):
        hit = _resolve_include(root, parent, name)
        if hit is not None:
            out.append(hit)
    return tuple(out)


@functools.cache
def _included_cached(root: Path, sources: tuple[str, ...]) -> tuple[Path, ...]:
    from collections import deque

    seen: dict[Path, None] = {}
    todo = deque(_resolve_path(root / s) for s in sources)
    while todo:
        path = todo.popleft()
        if path in seen or not _is_file(path):
            continue
        seen[path] = None
        todo.extend(_direct_includes(root, path))
    return tuple(seen)


def included(root: Path, sources: list[str]) -> list[Path]:
    """Return the units and every file they include, transitively, in first-include order."""
    return list(_included_cached(root, tuple(sources)))


DECLARATION = re.compile(
    r"(?:^|[;}])[ \t\n]*(?:extern[ \t]+)?([A-Za-z_][\w \t*]*?[ \t*])\b(func_[0-9A-F]{8})[ \t]*\(([^;{}]*)\)[ \t\n]*;",
    re.M,
)


def prototypes(text: str) -> dict[str, tuple[str, list[str]]]:
    """Return the return type and parameters of the first declaration of each address name in ``text``."""
    found: dict[str, tuple[str, list[str]]] = {}
    for match in DECLARATION.finditer(text):
        if match[2] in found:
            continue
        params, depth, start, raw = [], 0, 0, match[3]
        for i, ch in enumerate(raw + ","):
            depth += (ch == "(") - (ch == ")")
            if ch == "," and depth == 0:
                params.append(" ".join(raw[start:i].split()))
                start = i + 1
        ret = " ".join(match[1].split())
        if ret and ret not in ("return", "else"):
            found[match[2]] = (ret, [] if params in ([""], ["void"]) else params)
    return found


@functools.cache
def _text(path: Path) -> str:
    return COMMENT.sub(" ", path.read_text(errors="replace"))


@functools.cache
def _has_include_guard(path: Path) -> bool:
    return bool(re.search(r"^\s*#\s*(?:ifndef|pragma\s+once)\b", _text(path), re.M))


def named(param: str, index: int) -> str:
    """Return a parameter declaration with its name replaced by ``a<index>`` (added if absent)."""
    name = f"a{index}"
    if "(*" in param:
        return re.sub(r"\(\*\s*\w*\s*\)", f"(*{name})", param, count=1)
    head, bracket, tail = param.partition("[")
    words = re.match(r"^(.*?)(\w+)?\s*$", head)
    assert words is not None
    base, last = words[1], words[2]
    if last and (
        base.strip() and not base.rstrip().endswith(("struct", "union", "enum"))
    ):
        head = base
    return f"{head.rstrip()} {name}{bracket}{tail}"


def dispatcher(name: str, image: str, ret: str, params: list[str]) -> str:
    """Return the definition of a by-address call: it looks the address up in the loaded images."""
    decls = [named(p, i) for i, p in enumerate(params)] or ["void"]
    args = ", ".join(f"a{i}" for i in range(len(params)))
    call = f'((NativeCall_{name}*)native_slot_find(0x{name[5:]}u, "{name}", "{image}"))({args});'
    return "\n".join(
        [
            f"typedef {ret} NativeCall_{name}({', '.join(decls)});",
            f"{ret} {name}({', '.join(decls)}) {{",
            f"    {'' if ret == 'void' else 'return '}{call}",
            "}",
        ]
    )


_HOLDERS: dict[int, dict[int, list[str]]] = {}
_NAMED: dict[tuple[int, str], frozenset[tuple[int, str]]] = {}
_OWNERS: dict[tuple[int, str], dict[str, str]] = {}


def _holders(w: World) -> dict[int, list[str]]:
    if id(w) not in _HOLDERS:
        holders: dict[int, list[str]] = defaultdict(list)
        for other, rows in w.functions.items():
            for addr, _ in rows:
                holders[addr].append(other)
        _HOLDERS[id(w)] = holders
    return _HOLDERS[id(w)]


def _named(w: World, image: str) -> frozenset[tuple[int, str]]:
    if (id(w), image) not in _NAMED:
        _NAMED[(id(w), image)] = frozenset(w.functions.get(image, ()))
    return _NAMED[(id(w), image)]


@functools.cache
def _file_prototypes(path: Path) -> tuple[tuple[str, tuple[str, list[str]]], ...]:
    return tuple(prototypes(_text(path)).items())


@functools.cache
def _file_call_defined(path: Path) -> tuple[frozenset[str], frozenset[str]]:
    txt = DECLARATION.sub("", _text(path)) if path.suffix == ".h" else _text(path)
    return frozenset(CALL.findall(txt)), frozenset(DEFINED.findall(txt))


@functools.cache
def _file_extern_data_decls(path: Path) -> tuple[tuple[str, tuple[str, str]], ...]:
    return tuple(extern_data_declarations(_text(path)).items())


@functools.cache
def _headers_extern_data_decls(
    root: Path, sources: tuple[str, ...]
) -> dict[str, tuple[str, str]]:
    found: dict[str, tuple[str, str]] = {}
    for p in _included_cached(root, sources):
        if p.suffix == ".h":
            for k, v in _file_extern_data_decls(p):
                found.setdefault(k, v)
    return found


def slot_calls(
    root: Path, w: World, image: str, sources: list[str]
) -> tuple[list[str], dict[int, list[str]]]:
    """Return an image's dispatchers and, per address, the images that hold a function there.

    A call by address name to a function of another image that the image does not link against
    statically (``owners``) goes through a dispatcher typed by the caller's own declaration.
    """
    own_addrs = {a for a, _ in w.functions.get(image, ())}
    statically = set(link_owners(root, image))
    files = _included_cached(root, tuple(sources))
    declared: dict[str, tuple[str, list[str]]] = {}
    calls_used: set[str] = set()
    defined_used: set[str] = set()
    for p in files:
        for k, v in _file_prototypes(p):
            declared.setdefault(k, v)
        c_set, d_set = _file_call_defined(p)
        calls_used |= c_set
        defined_used |= d_set
    holders = _holders(w)
    out, targets = [], {}
    for addr_hex in sorted(calls_used - defined_used):
        addr, name = int(addr_hex, 16), f"func_{addr_hex}"
        held = [o for o in holders.get(addr, ()) if o != image]
        in_other_slot = any(
            o != image and o_lo <= addr < o_hi for o, (o_lo, o_hi) in w.ranges.items()
        )
        if (
            addr in own_addrs
            or (not held and not in_other_slot)
            or any(o in statically and (addr, name) in _named(w, o) for o in held)
        ):
            continue
        proto = declared.get(name)
        if proto is None:
            continue
        out.append(dispatcher(name, image, *proto))
        targets[addr] = held
    return out, targets


def extern_data_declarations(text: str) -> dict[str, tuple[str, str]]:
    """Return ``(qual_and_type, dims)`` of the first ``extern`` data declaration of each name."""
    text = FAKE_DECL_IFDEF.sub(r"\1", text)
    text = re.sub(r"\bPORT\(\s*const\s*\)", "const", text)
    found: dict[str, tuple[str, str]] = {}
    for match in EXTERN_DATA.finditer(text):
        if match[2] in found:
            continue
        ty = " ".join(match[1].split())
        if ty:
            found[match[2]] = (ty, "".join(match[3].split()))
    return found


def data_declarations(text: str) -> dict[str, tuple[str, bool]]:
    """Return ``(type, is_array)`` of the first ``extern`` declaration of each ``D_XXXXXXXX`` in ``text``."""
    return {
        name: (ty, bool(dims))
        for name, (ty, dims) in extern_data_declarations(text).items()
        if DATA_REF.fullmatch(name)
    }


_ASSERT_SIZE_RE = re.compile(
    r"ASSERT_(?:PSX_|GUEST_)?SIZE\(\s*([A-Za-z_]\w*)\s*,\s*([^)]+)\)"
)
_SIZEOF_EXPR_RE = re.compile(r"sizeof\(\s*([^)]+?)\s*\)")


def _psx_assert_sizes(root: Path) -> dict[str, int]:
    """Harvest ``ASSERT_SIZE(Type, N)`` PS1 byte sizes across ``include/`` and ``src/``."""
    sizes: dict[str, int] = {}
    for base in (root / "include", root / "src"):
        if not base.is_dir():
            continue
        for path in base.rglob("*.h"):
            for m in _ASSERT_SIZE_RE.finditer(_text(path)):
                try:
                    sizes[m[1]] = int(m[2].strip(), 0)
                except ValueError:
                    pass
    return sizes


def _psx_type_size(
    ty: str, ptr_typedefs: frozenset[str], struct_sizes: dict[str, int]
) -> int | None:
    """Return the PS1 byte size of ``ty``, or ``None`` if unknown."""
    base = re.sub(r"\b(?:const|volatile|struct|union)\b", "", ty).strip()
    if base.endswith("*") or base in ptr_typedefs:
        return 4
    if base in SCALAR_SIZES:
        return SCALAR_SIZES[base]
    return struct_sizes.get(base)


def _unsized_array_count(
    ty: str,
    rest: str,
    remaining: int,
    ptr_typedefs: frozenset[str],
    struct_sizes: dict[str, int],
) -> int | None:
    """Return the element count for an unsized interior alias ``ty[][...]`` over ``remaining`` PS1 bytes.

    Returns ``None`` when the stride is unknown or the resulting count is ``<= 1`` so callers emit
    a plain pointer rather than a 1-element array cast that trips UBSan ``bounds``.
    """
    stride = _psx_type_size(ty, ptr_typedefs, struct_sizes)
    if stride is None or remaining <= 0:
        return None
    for dim in re.findall(r"\[([^\]]*)\]", rest):
        d = dim.strip()
        if d.isdigit() or d.startswith(("0x", "0X")):
            try:
                factor = int(d, 0)
            except ValueError:
                return None
        elif sm := _SIZEOF_EXPR_RE.fullmatch(d):
            factor = _psx_type_size(sm[1], ptr_typedefs, struct_sizes) or 0
        else:
            return None
        if factor <= 0:
            return None
        stride *= factor
    if stride <= 0:
        return None
    count = (remaining + stride - 1) // stride
    return count if count >= 2 else None


def _typed_lvalue(
    ty: str, dims: str | bool, ptr_expr: str, count: int | None = None
) -> str:
    """Return a typed C lvalue (scalar, bounded array, or pointer for open-extent arrays) for ``ptr_expr``."""
    wrapped = f"({ptr_expr})" if " + " in ptr_expr else ptr_expr
    if not dims:
        return f"(*({ty}*){wrapped})"
    if isinstance(dims, str):
        first_end = dims.find("]")
        first = dims[: first_end + 1] if first_end >= 0 else "[]"
        rest = dims[first_end + 1 :] if first_end >= 0 else ""
        if first == "[]":
            if count is not None and count >= 2:
                return f"(*({ty} (*)[{count}]{rest}){wrapped})"
            if rest:
                return f"(({ty} (*){rest}){wrapped})"
            return f"(({ty}*){wrapped})"
        return f"(*({ty} (*){first}{rest}){wrapped})"
    return f"(({ty}*){wrapped})"


def data_macro(name: str, image: str, ty: str, is_array: str | bool) -> str:
    """Return the host expression for a by-address data access routed through ``native_slot_data``."""
    call = f'native_slot_data(0x{name[2:]}u, "{name}", "{image}")'
    if isinstance(is_array, bool):
        return f"(({ty}*){call})" if is_array else f"(*({ty}*){call})"
    return _typed_lvalue(ty, is_array, call)


def _static_init_data_refs(text: str) -> set[str]:
    """Return data symbol names referenced at file scope or inside a file-scope initializer."""
    refs: set[str] = set()
    depth = 0
    in_init = False
    in_func = False
    for m in re.finditer(r"(\b(?:D_[0-9A-F]{8}|g_[A-Za-z_]\w*)\b|[={};])", text):
        tok = m[1]
        if tok == "=":
            if depth == 0:
                in_init = True
        elif tok == ";":
            if depth == 0:
                in_init = False
        elif tok == "{":
            if depth == 0:
                in_func = not in_init
            depth += 1
        elif tok == "}":
            depth = max(0, depth - 1)
            if depth == 0:
                in_func = False
        elif not in_func:
            refs.add(tok)
    return refs


def _c_data_definitions(
    path: Path,
    table_by_name: dict[str, tuple[int, int]],
    data_start: int | None = None,
    rodata_start: int | None = None,
) -> list[DataObj]:
    """Return ``DataObj`` entries for data objects a C file defines whose address is known."""
    if not path.is_file():
        return []
    raw = path.read_text(errors="replace")
    found: list[DataObj] = []
    seen_addrs: set[int] = set()
    data_cur = data_start
    rodata_cur = rodata_start
    for m in DATA_DEF.finditer(raw):
        ty, name, arr = m[1].strip(), m[2], m[3]
        if ty in ("return", "extern", "typedef", "goto", "else", "case"):
            continue
        is_static = bool(re.match(r"^\s*static\b", m[0]))
        is_rodata = bool(re.match(r"^\s*(?:static\s+)?const\b", m[0])) and (
            "*" not in ty or bool(re.search(r"\*\s*const\b", ty))
        )
        is_const = is_rodata or (
            bool(re.match(r"^\s*(?:static\s+)?PORT\(\s*const\s*\)", m[0]))
            and (
                "*" not in ty
                or bool(re.search(r"\*\s*(?:const\b|PORT\(\s*const\s*\))", ty))
            )
        )
        base_ty = re.sub(r"\b(?:const|volatile)\b|PORT\(\s*const\s*\)", "", ty).strip()
        is_ptr = base_ty.endswith("*") or base_ty == "Callback"
        width = 4 if is_ptr else SCALAR_SIZES.get(base_ty)
        is_aligned4 = "ALIGNED(4)" in m[0] or bool(arr) or width is None or width >= 4
        align = 4 if is_aligned4 else width

        addr: int | None = None
        tbl_size = 0
        from_addr_name = False
        if name in table_by_name:
            addr, tbl_size = table_by_name[name]
        elif am := DATA_ADDR_NAME.match(name):
            addr = int(am[1] or am[2], 16)
            from_addr_name = True
        else:
            pos = m.start()
            for _ in range(2):
                prev_nl = raw.rfind("\n", 0, pos)
                if prev_nl < 0:
                    break
                prev_prev = raw.rfind("\n", 0, prev_nl)
                line = raw[prev_prev + 1 : prev_nl].strip()
                if cm := DATA_CRUMB.match(line):
                    addr = int(cm[1], 16)
                    break
                pos = prev_nl
        sec_start = rodata_start if is_rodata else data_start
        if (
            addr is not None
            and from_addr_name
            and is_aligned4
            and (addr & 3) != 0
            and sec_start is not None
            and (addr & ~3) == sec_start
        ):
            addr = addr & ~3
        cur = rodata_cur if is_rodata else data_cur
        if addr is None and cur is not None:
            addr = (cur + align - 1) & ~(align - 1)
        if addr is None:
            if is_rodata:
                rodata_cur = None
            else:
                data_cur = None
            continue
        c_size = 0
        if width is not None:
            dims = re.findall(r"\[([^\]]*)\]", arr)
            total = 1
            for d in dims:
                d = d.strip()
                if d.isdigit():
                    total *= int(d)
                elif d.startswith(("0x", "0X")):
                    try:
                        total *= int(d, 16)
                    except ValueError:
                        total = 0
                else:
                    total = 0
            if total:
                c_size = width * total
        size = max(tbl_size, c_size)
        found.append(
            DataObj(
                addr, size, name, None, is_ptr, is_static, is_const, base_ty, bool(arr)
            )
        )
        seen_addrs.add(addr)
        next_cur = (addr + size) if size else None
        if is_rodata:
            rodata_cur = next_cur
        else:
            data_cur = next_cur
    for m in re.finditer(r"\b((?:pad|s_gap)_([0-9A-F]{8}))\s*=", raw):
        addr = int(m[2], 16)
        if addr not in seen_addrs:
            found.append(DataObj(addr, 1, m[1], None, False, True, False, "u8"))
            seen_addrs.add(addr)
    return found


def data_inventory(
    root: Path, w: World, by_image: dict[str, list[str]]
) -> dict[str, list[DataObj]]:
    """Return, per image, its ``DataObj`` records in address order (for SLUS, only .rodata/.data)."""
    from bof3.resolve.layout import read_splat
    from bof3.resolve.registry import load_target_manifests

    manifests = load_target_manifests(root)
    out: dict[str, list[DataObj]] = {}
    for image in w.images:
        lo, hi = w.ranges[image]
        if image == "exe/slus_004_22":
            lo, hi = 0x8017F000, 0x8018B000
        spans = c_spans(root, image)
        mine = owners(root, w, image)
        tbl_map = {
            e.name: (e.addr, e.size)
            for e in w.tables.get(image, ())
            if not e.alias
            and not e.field
            and e.type != "func"
            and lo <= e.addr < hi
            and mine.get(e.name) == image
        }
        srows = layout_rows(read_splat(root / manifests[image].splat)[1])
        data_starts: dict[str, int] = {}
        rodata_starts: dict[str, int] = {}
        for at, kind, rname in srows[:-1]:
            if kind == ".data" and rname:
                data_starts.setdefault(rname, at)
            elif kind == ".rodata" and rname:
                rodata_starts.setdefault(rname, at)
        entries: dict[int, DataObj] = {}
        for src in by_image.get(image, ()):
            p = root / src
            for obj in _c_data_definitions(
                p, tbl_map, data_starts.get(p.stem), rodata_starts.get(p.stem)
            ):
                if lo <= obj.addr < hi:
                    entries[obj.addr] = obj._replace(source=src)
        for e in w.tables.get(image, ()):
            if (
                e.alias
                or e.field
                or e.type == "func"
                or mine.get(e.name) != image
                or not (lo <= e.addr < hi)
                or _is_sdk_data(image, e.addr)
                or any(start <= e.addr < end for start, end in spans)
                or e.addr in entries
            ):
                continue
            is_ptr = e.type.endswith("*") or e.type == "Callback"
            width = 4 if is_ptr else SCALAR_SIZES.get(e.type, 1)
            entries[e.addr] = DataObj(
                e.addr,
                max(e.size or width, 1),
                e.name,
                None,
                is_ptr,
                False,
                False,
                e.type,
            )
        # Fill unsized C struct definitions from the gap to the next defined object or image end.
        ordered = sorted(entries)
        items: list[DataObj] = []
        for idx, addr in enumerate(ordered):
            obj = entries[addr]
            if not obj.size:
                next_addr = ordered[idx + 1] if idx + 1 < len(ordered) else hi
                obj = obj._replace(size=max(next_addr - addr, 1))
            items.append(obj)
        out[image] = items
    return out


def _area_load_bindings(
    root: Path,
    w: World,
    by_image: dict[str, list[str]],
    spelled: dict[str, dict[str, str]],
) -> tuple[
    tuple[str, str] | None,
    str,
    list[tuple[str, int, int, str, str | None]],
]:
    """Bind ``g_AreaLoads[0..199]`` in ``actor_owner_run_data_2.c`` to each area image's ``g_AreaLoad``."""
    unit = ("exe/slus_004_22", "src/engine/slus/actor_owner_run_data_2.c")
    path = root / unit[1]
    if not path.is_file():
        return None, "", []
    refs = [
        (int(aid), int(addr_hex, 16))
        for aid, addr_hex in re.findall(
            r"\bHOOK_AREA_LOAD_REF\(\s*(\d+)\s*,\s*D_([0-9A-F]{8})\s*\)",
            _text(path),
        )
    ]
    if not refs:
        return None, "", []
    area_def: dict[int, tuple[str, str]] = {}
    for image in w.images:
        m = re.match(r"^emi/world0\d/area(\d{3})/", image)
        if not m:
            continue
        aid = int(m[1])
        for src in by_image.get(image, ()):
            if re.search(
                r"^\s*(?:const\s+)?AreaLoad\s+g_AreaLoad\b", _text(root / src), re.M
            ):
                area_def[aid] = (image, src)
                break
    lines = [
        "",
        "/* AreaLoad table entries bound to each area image's g_AreaLoad export. */",
    ]
    exports: list[tuple[str, int, int, str, str | None]] = []
    for aid, addr in refs:
        if aid not in area_def:
            continue
        area_img, src = area_def[aid]
        sym = spelled.get(area_img, {}).get("g_AreaLoad", "g_AreaLoad")
        lines.append(f"extern AreaLoad {sym};")
        lines.append(f"#define native_area_load_{aid} (&{sym})")
        exports.append((area_img, addr, 0x50, "g_AreaLoad", src))
    lines.append("#undef HOOK_AREA_LOAD_REF")
    lines.append("#define HOOK_AREA_LOAD_REF(id, sym) (native_area_load_##id)")
    return unit, "\n".join(lines) + "\n", exports


def _world_map_bindings(
    root: Path,
    w: World,
    inventory: dict[str, list[DataObj]],
    spelled: dict[str, dict[str, str]],
) -> tuple[
    tuple[str, str] | None,
    str,
    list[tuple[str, int, int, str, str | None]],
]:
    """Bind ``g_WorldMapRegions[11]`` map_points entries in ``game/00/data.c`` to each world-map area."""
    unit = ("emi/etc/game/00", "src/engine/game/00/data.c")
    path = root / unit[1]
    if not path.is_file():
        return None, "", []
    refs = [
        (int(aid), int(addr_hex, 16))
        for aid, addr_hex in re.findall(
            r"\bHOOK_WORLD_MAP_REF\(\s*(\d+)\s*,\s*D_([0-9A-F]{8})\s*\)",
            _text(path),
        )
    ]
    if not refs:
        return None, "", []
    lines = [
        "",
        "/* WorldMapRegion map_points entries bound to each world-map area's table. */",
    ]
    exports: list[tuple[str, int, int, str, str | None]] = []
    declared_syms: set[str] = set()
    for aid, addr in refs:
        area_img = next(
            (i for i in w.images if re.match(rf"^emi/world0\d/area{aid:03d}/", i)),
            None,
        )
        if area_img is None:
            continue
        hit = next(
            (
                obj
                for obj in inventory.get(area_img, ())
                if obj.addr <= addr < obj.addr + obj.size
            ),
            None,
        )
        if hit is None or hit.is_static:
            continue
        sym = spelled.setdefault(area_img, {}).setdefault(
            hit.name, f"{hit.name}{SEPARATOR}{slug(area_img)}"
        )
        off = addr - hit.addr
        if sym not in declared_syms:
            lines.append(f"extern unsigned char {sym}[];")
            declared_syms.add(sym)
        lines.append(
            f"#define native_world_map_{aid} ((WorldMapPoint*)((unsigned char*)&{sym} + 0x{off:X}u))"
        )
        exports.append((area_img, hit.addr, hit.size, hit.name, hit.source))
    lines.append("#undef HOOK_WORLD_MAP_REF")
    lines.append("#define HOOK_WORLD_MAP_REF(id, sym) (native_world_map_##id)")
    return unit, "\n".join(lines) + "\n", exports


def _find_owner_obj(items: list[DataObj], addr: int) -> DataObj | None:
    """Return the exact or enclosing ``DataObj`` at ``addr``, preferring exact matches."""
    best: DataObj | None = None
    for obj in items:
        if obj.addr == addr:
            return obj
        if obj.addr < addr < obj.addr + obj.size:
            if best is None or obj.addr > best.addr:
                best = obj
    return best


HEADER_MACRO = re.compile(
    r"^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)(?:\([^)]*\))?[ \t]+((?:[^\n]*\\\n)*[^\n]*)",
    re.M,
)


@functools.cache
def _header_macros(path: Path) -> tuple[tuple[str, str], ...]:
    return tuple((m[1], m[2]) for m in HEADER_MACRO.finditer(_text(path)))


def _expand_header_macros(txt: str, hdr_files: list[Path]) -> str:
    """Return ``txt`` plus bodies of header ``#define`` macros transitively referenced by ``txt``."""
    macros: dict[str, str] = {}
    for p in hdr_files:
        for k, v in _header_macros(p):
            macros[k] = v
    if not macros:
        return txt
    extra: list[str] = []
    seen: set[str] = set()
    frontier = txt
    for _ in range(4):
        added: list[str] = []
        for ident in set(_IDENT.findall(frontier)):
            if ident in macros and ident not in seen:
                seen.add(ident)
                added.append(macros[ident])
        if not added:
            break
        frontier = "\n".join(added)
        extra.append(frontier)
    return txt + ("\n" + "\n".join(extra) if extra else "")


def slot_data(
    root: Path,
    w: World,
    image: str,
    sources: list[str],
    inventory: dict[str, list[DataObj]],
    spelled: dict[str, dict[str, str]],
    *,
    ptr_typedefs: frozenset[str] = _BUILTIN_PTR_TYPEDEFS,
    struct_sizes: dict[str, int] | None = None,
) -> tuple[
    dict[str, list[tuple[str, str]]],
    dict[str, list[str]],
    set[str],
    list[tuple[str, int, int, str, str | None]],
]:
    """Return per-unit data macros (own/static interior offsets + cross-slot), extra decls,
    units using ``native_slot_data``, and target ``(image, addr, size, name, src)`` exports."""
    if struct_sizes is None:
        struct_sizes = {}
    resident = {r["target"] for r in read_link(root).get("resident", ())}
    lo, hi = w.ranges[image]
    statically = list(link_owners(root, image))
    static_set = set(statically)
    decls = _headers_extern_data_decls(root, tuple(sources))
    own_defs = {obj.name for obj in inventory.get(image, ())} | w.globals.get(
        image, frozenset()
    )
    static_defs = set(own_defs)
    for o in statically:
        if o != image:
            static_defs |= {obj.name for obj in inventory.get(o, ())} | w.globals.get(
                o, frozenset()
            )
    # Named non-func rows of this image that no C unit or generated data.c defines under that name.
    named_addrs: dict[str, int] = {}
    for e in w.tables.get(image, ()):
        if e.type == "func" or e.field:
            continue
        if e.name in static_defs:
            continue
        if e.name in decls:
            named_addrs[e.name] = e.addr
    by_slot: dict[int, list[tuple[str, DataObj]]] = defaultdict(list)
    for other, items in inventory.items():
        if other == image or other in resident:
            continue
        for obj in items:
            by_slot[obj.addr].append((other, obj))

    macros_by_unit: dict[str, list[tuple[str, str]]] = {}
    decls_by_unit: dict[str, list[str]] = {}
    slot_units: set[str] = set()
    exports: list[tuple[str, int, int, str, str | None]] = []

    for src in sources:
        inc = included(root, [src])
        unit_files = [p for p in inc if p.suffix != ".h"]
        hdr_files = [p for p in inc if p.suffix == ".h"]
        raw_txt = "\n".join(_text(p) for p in unit_files)
        txt = _expand_header_macros(raw_txt, hdr_files)
        static_refs = _static_init_data_refs(raw_txt)
        candidates: dict[str, int] = {}
        for addr_hex in sorted(set(DATA_REF.findall(txt))):
            name = f"D_{addr_hex}"
            if name not in own_defs:
                candidates[name] = int(addr_hex, 16)
        idents = set(_IDENT.findall(txt)) if named_addrs else set()
        for name, addr in named_addrs.items():
            if (
                name in idents
                if _IDENT_FULL.fullmatch(name)
                else re.search(rf"\b{re.escape(name)}\b", txt)
            ):
                candidates[name] = addr

        unit_macros: list[tuple[str, str]] = []
        unit_dlines: list[str] = []
        seen_dlines: set[str] = set()
        for name, addr in sorted(candidates.items()):
            # Leave SLUS BSS, scratchpad, and low-RAM arenas to Classes 3 and 4.
            if (
                0x1F800000 <= addr < 0x1F800400
                or 0x80140000 <= addr < 0x8017F000
                or 0x8018B000 <= addr < 0x80198000
                or (0x80010000 <= addr < 0x80096800)
                or (0x800E0000 <= addr < 0x800F0000)
            ):
                continue
            decl = decls.get(name)
            if decl is None:
                continue
            ty, dims = decl

            # 1. Check own image and statically-linked owners (interior offsets & same-addr aliases).
            static_hit: tuple[str, DataObj] | None = None
            for owner_img in [image, *[o for o in statically if o != image]]:
                o_lo, o_hi = w.ranges.get(owner_img, (0, 0))
                if not (o_lo <= addr < o_hi):
                    continue
                obj = _find_owner_obj(inventory.get(owner_img, []), addr)
                if obj is not None:
                    if (
                        obj.name == name
                        and owner_img in static_set
                        and not obj.is_static
                    ):
                        static_hit = None
                        break
                    static_hit = (owner_img, obj)
                    break

            if static_hit is not None:
                owner_img, obj = static_hit
                off = addr - obj.addr
                if off > 0 and obj.c_type in GROWN_STRUCTS:
                    continue
                if name in static_refs:
                    if obj.is_static:
                        continue
                    owner_sym = spelled.get(owner_img, {}).get(obj.name, obj.name)
                    if owner_img == image and obj.name in decls:
                        ref_id = obj.name
                    elif owner_img == image and obj.source == src:
                        ref_id = obj.name
                        qual = "const " if obj.is_const else ""
                        arr_suffix = "[]" if obj.is_array else ""
                        dl = f"extern {qual}{obj.c_type} {ref_id}{arr_suffix};"
                        if dl not in seen_dlines:
                            unit_dlines.append(dl)
                            seen_dlines.add(dl)
                    else:
                        ref_id = owner_sym
                        dl = f"extern unsigned char {owner_sym}[];"
                        if dl not in seen_dlines:
                            unit_dlines.append(dl)
                            seen_dlines.add(dl)
                    if obj.is_ptr and off % 4 == 0:
                        ptr_expr = f"((void**)&{ref_id} + {off // 4})"
                    else:
                        ptr_expr = f"((unsigned char*)&{ref_id} + 0x{off:X}u)"
                else:
                    exp_sym = export_name("data", obj.addr, owner_img)
                    dl = f"extern const void* const {exp_sym};"
                    if dl not in seen_dlines:
                        unit_dlines.append(dl)
                        seen_dlines.add(dl)
                    if obj.is_ptr and off % 4 == 0:
                        ptr_expr = f"((void**)(void*){exp_sym} + {off // 4})"
                    else:
                        ptr_expr = f"((unsigned char*)(void*){exp_sym} + 0x{off:X}u)"
                    exports.append(
                        (owner_img, obj.addr, obj.size, obj.name, obj.source)
                    )
                count: int | None = None
                if dims.startswith("[]"):
                    count = _unsized_array_count(
                        ty, dims[2:], obj.size - off, ptr_typedefs, struct_sizes
                    )
                unit_macros.append((name, _typed_lvalue(ty, dims, ptr_expr, count)))
                continue

            # 2. Cross-slot overlay data routing (skip own-range or static-init refs).
            if name in static_refs or not DATA_REF.fullmatch(name):
                continue
            if image not in resident and lo <= addr < hi:
                continue
            exact = by_slot.get(addr, [])
            if any(
                o in static_set and obj.name == name and obj.source is not None
                for o, obj in exact
            ):
                continue
            hits = [(o, obj) for o, obj in exact]
            if not hits:
                for other, items in inventory.items():
                    if other == image or other in resident:
                        continue
                    o_lo, o_hi = w.ranges[other]
                    if not (o_lo <= addr < o_hi):
                        continue
                    obj = _find_owner_obj(items, addr)
                    if obj is not None:
                        hits.append((other, obj))
            if not hits:
                continue
            slot_units.add(src)
            unit_macros.append((name, data_macro(name, image, ty, dims)))
            for o, obj in hits:
                exports.append((o, obj.addr, obj.size, obj.name, obj.source))

        if unit_macros:
            macros_by_unit[src] = unit_macros
        if unit_dlines:
            decls_by_unit[src] = unit_dlines
    return macros_by_unit, decls_by_unit, slot_units, exports


def slots_header_text() -> str:
    """Return the public header ``native_slots.h`` for the slot runtime and state metadata."""
    return "\n".join(
        [
            "/* Generated by tools/build/native.py: public interface to the native overlay slot runtime. */",
            "#ifndef BOF3_NATIVE_SLOTS_H",
            "#define BOF3_NATIVE_SLOTS_H",
            "#include <stddef.h>",
            "",
            "#ifdef __cplusplus",
            'extern "C" {',
            "#endif",
            "",
            "#define NATIVE_MODULE_ID_NONE 0u",
            "#define NATIVE_OFFSETOF(type, member) ((unsigned long)offsetof(type, member))",
            "",
            "typedef void (*NativeFn)(void);",
            "",
            "typedef struct NativeExport {",
            "    unsigned long      addr;",
            "    unsigned long      size;",
            "    const NativeFn*    fn;",
            "    const void* const* data;",
            "    void (*scene)(void* actor, void* flags);",
            "} NativeExport;",
            "",
            "typedef struct NativeStateRegion {",
            "    void*         ptr;",
            "    unsigned long size;",
            "    const char*   name;",
            "    int           has_init;",
            "} NativeStateRegion;",
            "",
            "typedef struct NativeStateChunk {",
            "    const NativeStateRegion* regions;",
            "    int                      count;",
            "} NativeStateChunk;",
            "",
            "typedef struct NativePointerSpan {",
            "    void*         base;",
            "    unsigned long count;",
            "    unsigned long stride;",
            "    unsigned long field_offset;",
            "} NativePointerSpan;",
            "",
            "typedef struct NativePointerChunk {",
            "    const NativePointerSpan* spans;",
            "    int                      count;",
            "} NativePointerChunk;",
            "",
            "typedef struct NativeImage {",
            "    const char*               id;",
            "    const char*               disc_id;",
            "    unsigned int              module_id;",
            "    int                       slot;",
            "    int                       is_resident;",
            "    int                       emi_slot;",
            "    int                       emi_entry;",
            "    unsigned long             lo;",
            "    unsigned long             hi;",
            "    const NativeExport*       exports;",
            "    int                       count;",
            "    const NativeStateChunk*   state_chunks;",
            "    int                       state_chunk_count;",
            "    const NativePointerChunk* pointer_chunks;",
            "    int                       pointer_chunk_count;",
            "} NativeImage;",
            "",
            "extern const NativeImage native_images[];",
            "extern const int         native_image_count;",
            "extern const int         native_slot_count;",
            "extern int               native_slot_current[];",
            "",
            "void     native_slot_load(int image);",
            "void     native_slot_unload(int image);",
            "void     native_slot_unload_range(unsigned long lo, unsigned long hi);",
            "void     native_slot_reset(void);",
            "void     native_state_capture_init(void);",
            "void     native_image_reset(int image);",
            "void     native_state_reset_all(void);",
            "int         native_find_image_by_emi(int emi_slot, int emi_entry);",
            "const char* native_emi_slot_path(int emi_slot);",
            "int      native_register_override(unsigned long addr, NativeFn fn, void* data, unsigned long size);",
            "void     native_unregister_override(unsigned long addr);",
            "void     native_clear_overrides(void);",
            "NativeFn native_slot_find(unsigned long addr, const char* name, const char* caller);",
            "void*    native_slot_data(unsigned long addr, const char* name, const char* caller);",
            "",
            "#ifdef __cplusplus",
            "}",
            "#endif",
            "",
            "#endif",
            "",
        ]
    )


def slots_text(
    w: World,
    exports_by_image: dict[str, list[SlotExport]],
    state_chunks: dict[str, list[tuple[str, int]]] | None = None,
    ptr_chunks: dict[str, list[tuple[str, int]]] | None = None,
    scene_addresses: set[int] | None = None,
) -> str:
    """Return the slot runtime: per image its exports, mutable state/pointer metadata, slots, and lookup.

    Resident images each hold a dedicated slot never shared with overlays; non-resident overlays
    share a slot per load address ``lo``. ``native_slot_load`` records which image holds its slot;
    ``native_slot_unload_range`` evicts non-resident overlays overlapping a transfer range;
    ``native_slot_reset`` restores resident slots and clears all overlay slots to ``-1``.
    ``native_state_capture_init`` snapshots initial ``.data`` bytes once; ``native_image_reset``
    and ``native_state_reset_all`` restore mutable ``.data`` and zero ``.bss``.
    """
    state_chunks = state_chunks or {}
    ptr_chunks = ptr_chunks or {}
    resident = w.resident or frozenset({"exe/slus_004_22", "emi/etc/game/00"})
    resident_images = [i for i in w.images if i in resident]
    overlay_addrs = sorted({w.ranges[i][0] for i in w.images if i not in resident})
    slot_of_image: dict[str, int] = {}
    initial: list[int] = []
    for idx, image in enumerate(resident_images):
        slot_of_image[image] = idx
        initial.append(w.images.index(image))
    overlay_base = len(resident_images)
    for image in w.images:
        if image not in resident:
            slot_of_image[image] = overlay_base + overlay_addrs.index(
                w.ranges[image][0]
            )
    for _ in overlay_addrs:
        initial.append(-1)
    num_slots = len(initial)
    lines = [
        "/* Generated by tools/build/native.py from config/symbols: the overlay slots. */",
        "#include <stdio.h>",
        "#include <stdlib.h>",
        "#include <string.h>",
        '#include "native_slots.h"',
        "",
    ]
    table = []
    image_index_by_id = {img: idx for idx, img in enumerate(w.images)}
    emi_map_entries: dict[tuple[int, int], int] = {}
    for index, image in enumerate(w.images):
        items = sorted(
            exports_by_image.get(image, []),
            key=lambda ex: (ex.addr, 0 if ex.kind == "func" else 1),
        )
        for ex in items:
            sym = export_name(ex.kind, ex.addr, image)
            if ex.kind == "func":
                lines.append(f"extern const NativeFn {sym};")
                if ex.scene_arity is not None:
                    lines.append(f"extern void {sym}_scene(void*, void*);")
            else:
                lines.append(f"extern const void* const {sym};")
        if items:
            lines.append(f"static const NativeExport native_exports_{index}[] = {{")
            for ex in items:
                sym = export_name(ex.kind, ex.addr, image)
                if ex.kind == "func":
                    scene = f"{sym}_scene" if ex.scene_arity is not None else "0"
                    lines.append(f"    {{0x{ex.addr:08X}u, 0u, &{sym}, 0, {scene}}},")
                else:
                    lines.append(
                        f"    {{0x{ex.addr:08X}u, 0x{ex.size:X}u, 0, &{sym}, 0}},"
                    )
            lines.append("};")
        schunks = state_chunks.get(image, [])
        for sym, cnt in schunks:
            lines.append(f"extern const NativeStateRegion {sym}[{cnt}];")
        if schunks:
            lines.append(
                f"static const NativeStateChunk native_state_chunks_{index}[] = {{"
            )
            for sym, cnt in schunks:
                lines.append(f"    {{{sym}, {cnt}}},")
            lines.append("};")
        pchunks = ptr_chunks.get(image, [])
        for sym, cnt in pchunks:
            lines.append(f"extern const NativePointerSpan {sym}[{cnt}];")
        if pchunks:
            lines.append(
                f"static const NativePointerChunk native_ptr_chunks_{index}[] = {{"
            )
            for sym, cnt in pchunks:
                lines.append(f"    {{{sym}, {cnt}}},")
            lines.append("};")
        lo, hi = w.ranges[image]
        disc_id = w.disc_ids.get(image, "")
        mod_id = w.module_ids.get(image)
        mod_lit = f"0x{mod_id:X}u" if mod_id is not None else "NATIVE_MODULE_ID_NONE"
        is_res = 1 if image in resident else 0
        emi_slot, emi_entry = w.emi_slots.get(image, (-1, -1))
        if emi_slot >= 0 and emi_entry >= 0:
            emi_map_entries[(emi_slot, emi_entry)] = index
        table.append(
            f'    {{"{image}", "{disc_id}", {mod_lit}, {slot_of_image[image]}, {is_res}, '
            f"{emi_slot}, {emi_entry}, "
            f"0x{lo:08X}u, 0x{hi:08X}u, "
            + (f"native_exports_{index}, {len(items)}, " if items else "0, 0, ")
            + (
                f"native_state_chunks_{index}, {len(schunks)}, "
                if schunks
                else "0, 0, "
            )
            + (f"native_ptr_chunks_{index}, {len(pchunks)}" if pchunks else "0, 0")
            + "},"
        )
    for (alias_slot, alias_entry), target_image in w.emi_aliases.items():
        if target_image in image_index_by_id:
            emi_map_entries.setdefault(
                (alias_slot, alias_entry), image_index_by_id[target_image]
            )
    sorted_emi_map = sorted(emi_map_entries.items())
    current = ", ".join(str(x) for x in initial)
    lines += [
        "",
        f"const NativeImage native_images[{len(w.images)}] = {{",
        *table,
        "};",
        f"const int native_image_count = {len(w.images)};",
        f"const int native_slot_count = {num_slots};",
        f"static const int native_slot_initial[{num_slots}] = {{{current}}};",
        f"int native_slot_current[{num_slots}] = {{{current}}};",
        "",
        "static unsigned char* native_init_snapshot = 0;",
        f"static unsigned long  native_image_init_offset[{len(w.images)}];",
        "static int            native_init_captured = 0;",
        "",
        "/* Capture initial bytes of every initialized mutable global once before SYS_Main runs. */",
        "void native_state_capture_init(void) {",
        "    unsigned long total = 0ul;",
        "    unsigned long pos = 0ul;",
        "    int i, c, r;",
        "    if (native_init_captured) {",
        "        return;",
        "    }",
        "    for (i = 0; i < native_image_count; i++) {",
        "        const NativeImage* img = &native_images[i];",
        "        native_image_init_offset[i] = total;",
        "        for (c = 0; c < img->state_chunk_count; c++) {",
        "            const NativeStateChunk* ch = &img->state_chunks[c];",
        "            for (r = 0; r < ch->count; r++) {",
        "                if (ch->regions[r].has_init) {",
        "                    total += ch->regions[r].size;",
        "                }",
        "            }",
        "        }",
        "    }",
        "    if (total > 0ul) {",
        "        native_init_snapshot = (unsigned char*)malloc((size_t)total);",
        "        if (native_init_snapshot == 0) {",
        '            fprintf(stderr, "native: out of memory capturing %lu initial state bytes\\n", total);',
        "            abort();",
        "        }",
        "        for (i = 0; i < native_image_count; i++) {",
        "            const NativeImage* img = &native_images[i];",
        "            for (c = 0; c < img->state_chunk_count; c++) {",
        "                const NativeStateChunk* ch = &img->state_chunks[c];",
        "                for (r = 0; r < ch->count; r++) {",
        "                    const NativeStateRegion* reg = &ch->regions[r];",
        "                    if (reg->has_init && reg->size > 0ul) {",
        "                        memcpy(native_init_snapshot + pos, reg->ptr, (size_t)reg->size);",
        "                        pos += reg->size;",
        "                    }",
        "                }",
        "            }",
        "        }",
        "    }",
        "    native_init_captured = 1;",
        "}",
        "",
        "/* Capture initial .data bytes automatically at startup so lazy resets never snapshot mutated state. */",
        "#if defined(__GNUC__) || defined(__clang__)",
        "__attribute__((constructor))",
        "static void native_state_auto_capture_init(void) {",
        "    native_state_capture_init();",
        "}",
        "#elif defined(_MSC_VER)",
        '#pragma section(".CRT$XCU", read)',
        '__declspec(allocate(".CRT$XCU"))',
        "static void (*native_state_auto_capture_init_ptr)(void) = native_state_capture_init;",
        "#endif",
        "",
        "/* Restore one image's mutable .data to initial bytes and zero its .bss. */",
        "void native_image_reset(int image) {",
        "    const NativeImage* img;",
        "    unsigned long pos;",
        "    int c, r;",
        "    if (image < 0 || image >= native_image_count) {",
        "        return;",
        "    }",
        "    if (!native_init_captured) {",
        "        native_state_capture_init();",
        "    }",
        "    img = &native_images[image];",
        "    pos = native_image_init_offset[image];",
        "    for (c = 0; c < img->state_chunk_count; c++) {",
        "        const NativeStateChunk* ch = &img->state_chunks[c];",
        "        for (r = 0; r < ch->count; r++) {",
        "            const NativeStateRegion* reg = &ch->regions[r];",
        "            if (reg->size == 0ul) {",
        "                continue;",
        "            }",
        "            if (reg->has_init) {",
        "                memcpy(reg->ptr, native_init_snapshot + pos, (size_t)reg->size);",
        "                pos += reg->size;",
        "            } else {",
        "                memset(reg->ptr, 0, (size_t)reg->size);",
        "            }",
        "        }",
        "    }",
        "}",
        "",
        "/* Cold restart: restore all mutable globals across every image and reset slot state. */",
        "void native_state_reset_all(void) {",
        "    int i;",
        "    if (!native_init_captured) {",
        "        native_state_capture_init();",
        "    }",
        "    for (i = 0; i < native_image_count; i++) {",
        "        native_image_reset(i);",
        "    }",
        "    native_slot_reset();",
        "}",
        "",
        "/* The EMI load hook: reset non-resident overlay state and bind the image to its slot. */",
        "void native_slot_load(int image) {",
        "    if (image >= 0 && image < native_image_count) {",
        "        if (!native_images[image].is_resident) {",
        "            native_image_reset(image);",
        "        }",
        "        native_slot_current[native_images[image].slot] = image;",
        "    }",
        "}",
        "",
        "/* Unload a non-resident image if it currently occupies its slot. */",
        "void native_slot_unload(int image) {",
        "    if (image >= 0 && image < native_image_count && !native_images[image].is_resident) {",
        "        int slot = native_images[image].slot;",
        "        if (native_slot_current[slot] == image) {",
        "            native_slot_current[slot] = -1;",
        "        }",
        "    }",
        "}",
        "",
        "/* Evict every non-resident overlay whose [lo, hi) overlaps [lo, hi). */",
        "void native_slot_unload_range(unsigned long lo, unsigned long hi) {",
        "    int slot;",
        "    for (slot = 0; slot < native_slot_count; slot++) {",
        "        int cur = native_slot_current[slot];",
        "        if (cur >= 0 && !native_images[cur].is_resident) {",
        "            if (native_images[cur].lo < hi && native_images[cur].hi > lo) {",
        "                native_slot_current[slot] = -1;",
        "            }",
        "        }",
        "    }",
        "}",
        "",
        "/* Restore resident slots and clear every overlay slot to -1. */",
        "void native_slot_reset(void) {",
        "    int slot;",
        "    for (slot = 0; slot < native_slot_count; slot++) {",
        "        native_slot_current[slot] = native_slot_initial[slot];",
        "    }",
        "}",
        "",
        "typedef struct NativeEmiMap {",
        "    int emi_slot;",
        "    int emi_entry;",
        "    int image;",
        "} NativeEmiMap;",
        "",
        *(
            [
                f"static const NativeEmiMap native_emi_map[{len(sorted_emi_map)}] = {{",
                *[
                    f"    {{{es}, {ee}, {img_idx}}},"
                    for (es, ee), img_idx in sorted_emi_map
                ],
                "};",
                f"static const int native_emi_map_count = {len(sorted_emi_map)};",
            ]
            if sorted_emi_map
            else [
                "static const NativeEmiMap native_emi_map[1] = {{-1, -1, -1}};",
                "static const int native_emi_map_count = 0;",
            ]
        ),
        "",
        "int native_find_image_by_emi(int emi_slot, int emi_entry) {",
        "    int lo = 0;",
        "    int hi = native_emi_map_count;",
        "    if (emi_slot < 0 || emi_entry < 0) {",
        "        return -1;",
        "    }",
        "    while (lo < hi) {",
        "        int mid = lo + (hi - lo) / 2;",
        "        const NativeEmiMap* m = &native_emi_map[mid];",
        "        if (m->emi_slot < emi_slot || (m->emi_slot == emi_slot && m->emi_entry < emi_entry)) {",
        "            lo = mid + 1;",
        "        } else {",
        "            hi = mid;",
        "        }",
        "    }",
        "    if (lo < native_emi_map_count && native_emi_map[lo].emi_slot == emi_slot && native_emi_map[lo].emi_entry == emi_entry) {",
        "        return native_emi_map[lo].image;",
        "    }",
        "    return -1;",
        "}",
        "",
        *(
            [
                f"static const char* const native_emi_slot_paths[{len(w.emi_slot_paths)}] = {{",
                *[f'    "{path}",' for path in w.emi_slot_paths],
                "};",
                f"static const int native_emi_slot_path_count = {len(w.emi_slot_paths)};",
            ]
            if w.emi_slot_paths
            else [
                "static const char* const native_emi_slot_paths[1] = {0};",
                "static const int native_emi_slot_path_count = 0;",
            ]
        ),
        "",
        "const char* native_emi_slot_path(int emi_slot) {",
        "    if (emi_slot < 0 || emi_slot >= native_emi_slot_path_count) {",
        "        return 0;",
        "    }",
        "    return native_emi_slot_paths[emi_slot];",
        "}",
        "",
        "typedef struct NativeOverride {",
        "    unsigned long addr;",
        "    NativeFn      fn;",
        "    void*         data;",
        "    unsigned long size;",
        "} NativeOverride;",
        "",
        "static NativeOverride* native_overrides = 0;",
        "static int             native_override_count = 0;",
        "static int             native_override_cap = 0;",
        "",
        "int native_register_override(unsigned long addr, NativeFn fn, void* data, unsigned long size) {",
        "    int i;",
        "    int is_data = (size != 0ul || data != 0);",
        "    for (i = 0; i < native_override_count; i++) {",
        "        int cur_is_data = (native_overrides[i].size != 0ul || native_overrides[i].data != 0);",
        "        if (native_overrides[i].addr == addr && cur_is_data == is_data) {",
        "            native_overrides[i].fn = fn;",
        "            native_overrides[i].data = data;",
        "            native_overrides[i].size = size;",
        "            return 0;",
        "        }",
        "    }",
        "    if (native_override_count >= native_override_cap) {",
        "        int new_cap = native_override_cap ? native_override_cap * 2 : 32;",
        "        NativeOverride* grown = (NativeOverride*)realloc(native_overrides, (size_t)new_cap * sizeof(NativeOverride));",
        "        if (grown == 0) {",
        "            return -1;",
        "        }",
        "        native_overrides = grown;",
        "        native_override_cap = new_cap;",
        "    }",
        "    native_overrides[native_override_count].addr = addr;",
        "    native_overrides[native_override_count].fn = fn;",
        "    native_overrides[native_override_count].data = data;",
        "    native_overrides[native_override_count].size = size;",
        "    native_override_count++;",
        "    return 0;",
        "}",
        "",
        "void native_unregister_override(unsigned long addr) {",
        "    int i = 0;",
        "    while (i < native_override_count) {",
        "        if (native_overrides[i].addr == addr) {",
        "            native_override_count--;",
        "            native_overrides[i] = native_overrides[native_override_count];",
        "        } else {",
        "            i++;",
        "        }",
        "    }",
        "}",
        "",
        "void native_clear_overrides(void) {",
        "    native_override_count = 0;",
        "}",
        "",
        "static const NativeOverride* native_override_find(unsigned long addr, int is_data) {",
        "    int i;",
        "    for (i = 0; i < native_override_count; i++) {",
        "        const NativeOverride* ov = &native_overrides[i];",
        "        if (!is_data) {",
        "            if (ov->fn != 0 && ov->addr == addr) {",
        "                return ov;",
        "            }",
        "        } else {",
        "            if (ov->data != 0 && ov->addr == addr) {",
        "                return ov;",
        "            }",
        "        }",
        "    }",
        "    if (is_data) {",
        "        for (i = 0; i < native_override_count; i++) {",
        "            const NativeOverride* ov = &native_overrides[i];",
        "            if (ov->data != 0 && ov->size != 0ul && ov->addr <= addr && addr < ov->addr + ov->size) {",
        "                return ov;",
        "            }",
        "        }",
        "    }",
        "    return 0;",
        "}",
        "",
        "static void native_slot_trap(const char* verb, unsigned long addr, const char* name, const char* caller) {",
        "    int slot;",
        '    fprintf(stderr, "native: %s (0x%08lX) %s by %s: no compatible export; loaded:", name, addr, verb, caller);',
        "    for (slot = 0; slot < native_slot_count; slot++) {",
        "        if (native_slot_current[slot] >= 0) {",
        '            fprintf(stderr, " slot %d=%s", slot, native_images[native_slot_current[slot]].id);',
        "        }",
        "    }",
        "    fputc('\\n', stderr);",
        "    abort();",
        "}",
        "",
        "static const NativeExport* native_image_bsearch_exact(const NativeImage* image, unsigned long addr, int is_data) {",
        "    int lo = 0;",
        "    int hi = image->count;",
        "    while (lo < hi) {",
        "        int mid = lo + (hi - lo) / 2;",
        "        if (image->exports[mid].addr < addr) {",
        "            lo = mid + 1;",
        "        } else {",
        "            hi = mid;",
        "        }",
        "    }",
        "    while (lo < image->count && image->exports[lo].addr == addr) {",
        "        const NativeExport* ex = &image->exports[lo];",
        "        if ((ex->size != 0ul) == is_data) {",
        "            return ex;",
        "        }",
        "        lo++;",
        "    }",
        "    return 0;",
        "}",
        "",
        "static const NativeExport* native_image_bsearch_data_range(const NativeImage* image, unsigned long addr) {",
        "    int lo = 0;",
        "    int hi = image->count;",
        "    int k;",
        "    while (lo < hi) {",
        "        int mid = lo + (hi - lo) / 2;",
        "        if (image->exports[mid].addr <= addr) {",
        "            lo = mid + 1;",
        "        } else {",
        "            hi = mid;",
        "        }",
        "    }",
        "    for (k = lo - 1; k >= 0; k--) {",
        "        const NativeExport* ex = &image->exports[k];",
        "        if (ex->size != 0ul && ex->addr <= addr && addr < ex->addr + ex->size) {",
        "            return ex;",
        "        }",
        "    }",
        "    return 0;",
        "}",
        "",
        "static const NativeExport* native_slot_lookup(unsigned long addr, int is_data, const char* name, const char* caller) {",
        "    int slot;",
        "    for (slot = 0; slot < native_slot_count; slot++) {",
        "        const NativeImage* image;",
        "        const NativeExport* ex;",
        "        if (native_slot_current[slot] < 0) {",
        "            continue;",
        "        }",
        "        image = &native_images[native_slot_current[slot]];",
        "        ex = native_image_bsearch_exact(image, addr, is_data);",
        "        if (ex != 0) {",
        "            return ex;",
        "        }",
        "    }",
        "    if (is_data) {",
        "        for (slot = 0; slot < native_slot_count; slot++) {",
        "            const NativeImage* image;",
        "            const NativeExport* ex;",
        "            if (native_slot_current[slot] < 0) {",
        "                continue;",
        "            }",
        "            image = &native_images[native_slot_current[slot]];",
        "            ex = native_image_bsearch_data_range(image, addr);",
        "            if (ex != 0) {",
        "                return ex;",
        "            }",
        "        }",
        "    }",
        '    native_slot_trap(is_data ? "read" : "called", addr, name, caller);',
        "    return 0;",
        "}",
        "",
        "NativeFn native_slot_find(unsigned long addr, const char* name, const char* caller) {",
        "    if (native_override_count > 0) {",
        "        const NativeOverride* ov = native_override_find(addr, 0);",
        "        if (ov != 0 && ov->fn != 0) {",
        "            return ov->fn;",
        "        }",
        "    }",
        "    return *native_slot_lookup(addr, 0, name, caller)->fn;",
        "}",
        "",
        "void* native_slot_data(unsigned long addr, const char* name, const char* caller) {",
        "    const NativeExport* ex;",
        "    if (native_override_count > 0) {",
        "        const NativeOverride* ov = native_override_find(addr, 1);",
        "        if (ov != 0 && ov->data != 0) {",
        "            return (unsigned char*)ov->data + (addr - ov->addr);",
        "        }",
        "    }",
        "    ex = native_slot_lookup(addr, 1, name, caller);",
        "    return (unsigned char*)(*ex->data) + (addr - ex->addr);",
        "}",
        "",
    ]
    if scene_addresses:
        lines += [
            "static void native_slot_scene(unsigned long addr, const char* name, void* actor, void* flags) {",
            "    const NativeExport* ex;",
            "    if (native_override_count > 0) {",
            "        const NativeOverride* ov = native_override_find(addr, 0);",
            "        if (ov != 0 && ov->fn != 0) {",
            "            ((void (*)(void*, void*))ov->fn)(actor, flags);",
            "            return;",
            "        }",
            "    }",
            '    ex = native_slot_lookup(addr, 0, name, "g_SceneObjects");',
            "    if (!ex->scene) {",
            '        native_slot_trap("called as a scene callback", addr, name, "g_SceneObjects");',
            "    }",
            "    ex->scene(actor, flags);",
            "}",
            "",
        ]
        for addr in sorted(scene_addresses):
            lines += [
                f"void native_scene_func_{addr:08X}(void* actor, void* flags) {{",
                f'    native_slot_scene(0x{addr:08X}u, "func_{addr:08X}", actor, flags);',
                "}",
                "",
            ]
    return "\n".join(lines)


def stub_text(root: Path, images: list[str]) -> str:
    """Return the stub platform: an empty function per PsyQ symbol the native images link, and ``main``."""
    names = set()
    for line in (
        (root / "config" / "sdk_units.jsonl").read_text(encoding="utf-8").splitlines()
    ):
        row = json.loads(line) if line.strip() else {}
        name = str(row.get("symbol") or "")
        if (
            row.get("id", "").split("@")[0] in images
            and name.isidentifier()
            and name not in HOSTED
        ):
            names.add(name)
    # PsyQ's ssinit.o exports SsInit alongside _SsInit; libsnd defines the SsFCALL callback table.
    # GCC/PsyQ startup calls __main() before SYS_Main runs.
    if "_SsInit" in names:
        names.add("SsInit")
    names.add("__main")
    # The boot smoke test sees a ready disc and silent voices.
    stubs = {
        "CdInit": "int CdInit(void) { return 1; }",
        "SpuGetKeyStatus": (
            "int SpuGetKeyStatus(unsigned int voices) { return (voices & 0xFFFFFFu) ? 0 : -1; }"
        ),
    }
    return "\n".join(
        [
            "/* Generated by tools/build/native.py from config/sdk_units.jsonl: the stub platform.",
            " * Supplies empty PsyQ stubs, a minimal 2 MiB PS1 RAM + 1 KiB scratchpad backing for",
            " * PSX_ADDR, and runtime hooks so `bof3-native` boots SYS_Main() to the first",
            " * HOOK_FRAME_BOUNDARY() and exits cleanly. A port links `native_game` with its",
            " * own platform instead; the host C library supplies the ISO C functions. */",
            "",
            "#include <stdio.h>",
            "#include <stdlib.h>",
            "#include <string.h>",
            '#include "native_slots.h"',
            "",
            "extern unsigned int g_FrameCount;",
            "extern void SYS_Main(void);",
            "",
            "static unsigned char s_psx_ram[0x200000];",
            "/* 1 KiB scratchpad + margin for 64-bit ScratchPad pointer growth (sizeof == 0x408). */",
            "static unsigned char s_psx_spad[0x440];",
            "",
            "void* native_psx_addr(unsigned int addr) {",
            "    if ((addr & 0xFFFFFC00u) == 0x1F800000u) {",
            "        return s_psx_spad + (addr & 0x3FFu);",
            "    }",
            "    return s_psx_ram + (addr & 0x001FFFFFu);",
            "}",
            "",
            "int native_play_logo_movie(void) {",
            "    return 1;",
            "}",
            "",
            "void native_on_frame_boundary(void) {",
            "    if (g_FrameCount == 0u) {",
            '        fprintf(stderr, "native-smoke: frame boundary reached with g_FrameCount == 0\\n");',
            "        exit(2);",
            "    }",
            '    printf("native-smoke: booted to frame boundary (frame=%u)\\n", g_FrameCount);',
            "    exit(0);",
            "}",
            "",
            "void (*SsFCALL[37])(void);",
            "",
            *(stubs.get(n, f"void {n}(void) {{}}") for n in sorted(names)),
            "",
            "static void dump_spans(void) {",
            "    const char* ref = (const char*)&native_images[0];",
            "    int i, c, k;",
            "    for (i = 0; i < native_image_count; i++) {",
            "        const NativeImage* img = &native_images[i];",
            "        for (c = 0; c < img->state_chunk_count; c++) {",
            "            const NativeStateChunk* sc = &img->state_chunks[c];",
            "            for (k = 0; k < sc->count; k++) {",
            "                const NativeStateRegion* r = &sc->regions[k];",
            '                printf("R %s %s %ld %lu\\n", img->id, r->name, (long)((const char*)r->ptr - ref), r->size);',
            "            }",
            "        }",
            "        for (c = 0; c < img->pointer_chunk_count; c++) {",
            "            const NativePointerChunk* pc = &img->pointer_chunks[c];",
            "            for (k = 0; k < pc->count; k++) {",
            "                const NativePointerSpan* s = &pc->spans[k];",
            '                printf("P %s %ld %lu %lu %lu\\n", img->id, (long)((const char*)s->base - ref), s->count, s->stride, s->field_offset);',
            "            }",
            "        }",
            "    }",
            "}",
            "",
            "int main(int argc, char** argv) {",
            '    if (argc > 1 && strcmp(argv[1], "--dump-spans") == 0) {',
            "        dump_spans();",
            "        return 0;",
            "    }",
            "    /* Exercise initial-state capture and full cold reset across all 427 images. */",
            "    native_state_capture_init();",
            "    native_state_reset_all();",
            "    /* Seed BIOS kernel TCB pointer at 0x0110 (read by SYS_ThreadInit). */",
            "    s_psx_ram[0x110] = 0x00u;",
            "    s_psx_ram[0x111] = 0x10u;",
            "    s_psx_ram[0x112] = 0x00u;",
            "    s_psx_ram[0x113] = 0x80u;",
            "    SYS_Main();",
            '    fprintf(stderr, "native-smoke: SYS_Main returned without reaching frame boundary\\n");',
            "    return 1;",
            "}",
            "",
        ]
    )


def symbol_kinds(tables: dict[str, list[Entry]]) -> dict[str, str]:
    """Return ``func`` or ``data`` for each name of the tables."""
    kinds: dict[str, str] = {}
    for rows in tables.values():
        for e in rows:
            if e.type == "func" or kinds.get(e.name) == "func":
                kinds[e.name] = "func"
            else:
                kinds.setdefault(e.name, "data")
    return kinds


def kind_of(name: str, kinds: dict[str, str], sdk: set[str]) -> str:
    if name.startswith("native_data_export_"):
        return "data"
    if ADDRESS_FUNC.match(name) or name in sdk or name.startswith("native_export_"):
        return "functions"
    if ADDRESS_DATA.match(name):
        return "data"
    return {"func": "functions", "data": "data"}.get(kinds.get(name, ""), "unknown")


def failed_units(log: str) -> dict[str, str]:
    """Return the first compiler error of each object a ``ninja -k 0`` log shows FAILED."""
    failed: dict[str, str] = {}
    current = None
    for line in log.splitlines():
        if m := FAILED.match(line):
            current = m[1]
            failed[current] = ""
        elif current and not failed[current] and (m := ERROR.match(line)):
            failed[current] = m[2]
        elif line.startswith("[") or line.startswith("ninja:"):
            current = None
    return failed


def read_symbols(nm: str, objects: list[str]) -> dict[str, tuple[set[str], set[str]]]:
    """Return each object's (defined, undefined) external names from ``nm -P -g``."""
    out = {}
    for obj in objects:
        text = subprocess.run(
            [nm, "-P", "-g", obj], capture_output=True, text=True, check=True
        ).stdout
        defined, undefined = set(), set()
        for line in text.splitlines():
            parts = line.split()
            if len(parts) < 2:
                continue
            name = parts[0].removeprefix("_") if sys.platform == "darwin" else parts[0]
            (defined if parts[1] in DEFINED_TYPES else undefined).add(name)
        out[obj] = (defined, undefined)
    return out


def owner_of(
    symbol: str, image: str, resolve: dict[str, dict[str, str]]
) -> tuple[str, str]:
    """Return ``(name, owning image)`` of a native symbol referenced from ``image``."""
    name, sep, suffix = symbol.rpartition(SEPARATOR)
    if sep:
        for candidate in resolve:
            if slug(candidate) == suffix:
                return name, candidate
    return symbol, resolve.get(image, {}).get(symbol, image)


def scoreboard(
    root: Path,
    sources: list[tuple[str, str, str]],
    objects: dict[str, str],
    failed: dict[str, str],
    symbols: dict[str, tuple[set[str], set[str]]],
    stub: set[str],
) -> dict[str, object]:
    """Return the report: what blocks the link, counted and grouped by image."""
    images = sorted({image for _, _, image in sources})
    w = world(root, images)
    tables = w.tables
    resolve = {image: owners(root, w, image) for image in images}
    from build.port_manifest import _sdk_names

    sdk = set(_sdk_names(root))
    kinds = symbol_kinds(tables)
    rowed = Counter(e.name for rows in tables.values() for e in rows)
    groups: dict[str, dict[str, list]] = defaultdict(lambda: defaultdict(list))
    for wrapper, error in sorted(failed.items()):
        image = objects.get(wrapper, "")
        groups[image]["compile_errors"].append({"unit": wrapper, "error": error})
    definers: dict[str, list[str]] = defaultdict(list)
    for obj, (held, _) in symbols.items():
        for name in held:
            definers[name].append(objects.get(obj, "stub"))
    for name in stub:
        definers[name].append("stub")
    for name, where in sorted(definers.items()):
        if len(where) > 1:
            base, owner = owner_of(name, where[0], resolve)
            groups[owner]["duplicates"].append(
                {"name": name, "images": sorted(where), "rows": rowed[base]}
            )
    undefined: dict[str, str] = {}
    for obj, (_, refs) in symbols.items():
        for name in refs:
            if name not in definers and name not in HOSTED and not RESERVED.match(name):
                undefined.setdefault(name, objects.get(obj, "stub"))
    for name, image in sorted(undefined.items()):
        base, owner = owner_of(name, image, resolve)
        groups[owner]["undefined_" + kind_of(base, kinds, sdk)].append(name)
    keys = (
        "compile_errors",
        "undefined_data",
        "undefined_functions",
        "undefined_unknown",
        "duplicates",
    )
    totals = {k: sum(len(g[k]) for g in groups.values()) for k in keys}
    return {
        "schema": "bof3.native-report/v1",
        "units": len(sources),
        "totals": totals,
        "images": {
            image: {k: g[k] for k in keys if g[k]}
            for image, g in sorted(groups.items())
        },
    }


def report(root: Path, build: Path, nm: str, cmake: str, output: Path) -> int:
    """Build what compiles, read the objects, write the report, try the link, print the counts."""
    out = build / "native"
    sources = [
        tuple(line.split("\t"))
        for line in (out / "sources.tsv").read_text().splitlines()
    ]
    run = subprocess.run(
        [
            cmake,
            "--build",
            str(build),
            "--target",
            "native_game",
            "native_slots",
            "--",
            "-k",
            "0",
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    unit_of = {(Path(w).parent.name, Path(w).name): image for w, _, image in sources}
    objects_list = [str(build / o) for o in (out / "objects.txt").read_text().split()]
    by_object = {
        obj: unit_of.get((Path(obj).parent.name, Path(obj).stem), "")
        for obj in objects_list
    }
    failed = {
        str(build / rel): error
        for rel, error in failed_units(run.stdout + run.stderr).items()
    }
    good = [o for o in objects_list if o not in failed and Path(o).is_file()]
    stub_objs = [str(build / o) for o in (out / "stub-objects.txt").read_text().split()]
    symbols = read_symbols(nm, good)
    stub = (
        set().union(*(d for d, _ in read_symbols(nm, stub_objs).values()))
        if stub_objs
        else set()
    )
    result = scoreboard(root, sources, by_object, failed, symbols, stub)
    link = subprocess.run(
        [cmake, "--build", str(build), "--target", "native"],
        capture_output=True,
        text=True,
        check=False,
    )
    result["link"] = "ok" if link.returncode == 0 and not failed else "failed"
    write_if_changed(output, json.dumps(result, indent=1, sort_keys=True) + "\n")
    totals = result["totals"]
    print(
        "native: "
        + ", ".join(f"{v} {k.replace('_', ' ')}" for k, v in totals.items())
        + f"; link {result['link']} ({output})"
    )
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter
    )
    verbs = parser.add_subparsers(dest="verb", required=True)
    sub = verbs.add_parser("emit")
    sub.add_argument("--output-dir", type=Path, required=True)
    sub.add_argument(
        "--images-dir", type=Path, help="the emit_images headers (FUNC rows)"
    )
    sub.add_argument(
        "--no-host-sdk",
        action="store_true",
        help="skip emitting build/native/psyq and src/engine/sdk/* units (consumer supplies its own PsyQ)",
    )
    sub = verbs.add_parser("report")
    sub.add_argument("--build-dir", type=Path, required=True)
    sub.add_argument("--nm", default="nm")
    sub.add_argument("--cmake", default="cmake")
    sub.add_argument("--output", type=Path)
    args = parser.parse_args()
    root = repo_layout().root
    if args.verb == "emit":
        return emit(
            root,
            args.output_dir.resolve(),
            args.images_dir,
            host_sdk=not args.no_host_sdk,
        )
    build = args.build_dir.resolve()
    return report(
        root, build, args.nm, args.cmake, args.output or build / "native-report.json"
    )


if __name__ == "__main__":
    raise SystemExit(main())
