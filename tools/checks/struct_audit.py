#!/usr/bin/env python3
"""Baseline-ratcheted checker for struct hygiene, symbol folding, and LP64 hazards.

Audits tracked C headers/sources under ``include/`` and ``src/`` (excluding
``include/platform/psx/psyq/``) together with ``config/symbols/*.toml``.

Rules:
- ``unused-type``: ``typedef struct/union/enum`` or plain ``typedef`` outside
  pure format headers and ``include/platform/`` that is never referenced
  outside its own definition and ``ASSERT_*`` lines (nor in
  ``config/symbols/*.toml``; for enums, also checks enumerator uses).
- ``duplicate-wrapper``: single-field ``Callback[N]`` wrapper struct defined
  outside ``include/common/callback.h`` (reuse or typedef ``StepHandlersN`` /
  ``ModeHandlersN`` / ``CallbackHandlers9``), or a flat struct whose normalized
  field types and names match an earlier struct definition.
- ``single-use-wrapper``: single-field array wrapper ``typedef struct`` outside
  ``include/common/`` (excluding flexible ``[1]`` header structs) referenced in
  only one file and at most twice outside its own definition/``ASSERT_*``.
- ``contiguous-globals``: run of 3+ contiguous (gap <= 3 bytes) named scalar
  globals (``g_*`` / ``s_*``, size <= 4) in ``config/symbols/*.toml`` sharing a
  two-word prefix (excluding aliases, fields, fixed arenas, SDK ranges, and
  ``s_gap_*``), flagging struct-folding candidates.
- ``flat-2d-array``: flat 2D coordinate/tuple array declaration ``T name[N][2]``
  (for fixed-width integer types ``u8/s8/u16/s16/u32/s32``) that is a candidate
  for a typed struct such as ``Vec2U16`` / ``Pos2`` / ``Vec2U8``.
- ``lp64-hazard``: 64-bit pointer/alignment hazards outside seam headers
  (``include/platform/``, ``include/match/``, ``include/hooks/``):
  - ``ASSERT_SIZE`` on a pointer-bearing record (use ``ASSERT_PSX_SIZE``);
  - ``ASSERT_OFFSET`` on a field located after a pointer-bearing member;
  - ``union`` combining a pointer/``Callback`` member with a 32-bit-or-narrower
    integer member;
  - direct cast of an address (``&sym``) to a 32-bit integer type;
  - ``long`` / ``unsigned long`` member inside a game struct/union.

Baseline: ``config/kept/struct_audit.txt`` (one sorted ``rule:...`` line per
remaining occurrence). New occurrences fail; resolved occurrences also fail
until removed from the baseline so the count only shrinks.

Usage:
    python3 tools/checks/struct_audit.py [--list | --summary | --write]
"""

from __future__ import annotations

import argparse
import re
import sys
import tomllib
from collections import Counter, defaultdict
from dataclasses import dataclass
from pathlib import Path

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.paths import ROOT
from bof3.link.symbols import Entry
from bof3.link.symbols import load as load_symbols
from build.native import SLUS_SDK_DATA_RANGE, is_fixed_arena_addr
from harness import cparse

BASELINE_REL = "config/kept/struct_audit.txt"
PSYQ_PREFIX = "include/platform/psx/psyq/"
SEAM_PREFIXES = ("include/platform/", "include/match/", "include/hooks/")

TYPEDEF_AGG_HEAD = re.compile(r"\btypedef\s+(struct|union|enum)\s*(?:(\w+)\s*)?\{")
TYPEDEF_ALIAS = re.compile(
    r"^\s*typedef\s+(?:(?!struct\b|union\b|enum\b)[A-Za-z_][\w\s\*]*?)\s+(\w+)\s*;",
    re.M,
)
ASSERT_LINE = re.compile(r"\bASSERT_(?:PSX_|GUEST_)?(?:SIZE|OFFSET)\s*\([^)]*\)\s*;")
ASSERT_SIZE_RE = re.compile(r"\bASSERT_SIZE\s*\(\s*(\w+)\s*,")
ASSERT_OFFSET_RE = re.compile(r"\bASSERT_OFFSET\s*\(\s*(\w+)\s*,\s*(\w+)\s*,")
SINGLE_CB_FIELD = re.compile(
    r"^\s*Callback\s+[A-Za-z_]\w*\s*\[\s*(?:0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\s*\]\s*$"
)
SINGLE_ARR_FIELD = re.compile(
    r"^\s*(?:const\s+|volatile\s+)*(?:(?:struct|union)\s+)?[A-Za-z_]\w*(?:\s*\*)*"
    r"\s+[A-Za-z_]\w*\s*\[\s*([^\]]+)\s*\]\s*$"
)
FLAT_2D_ARRAY = re.compile(
    r"\b(?:u8|s8|u16|s16|u32|s32)\s+([A-Za-z_]\w*)\s*\[\s*[^\]]*\s*\]\s*\[\s*2\s*\](?!\s*\[)"
)
PTR_TYPEDEFS = re.compile(
    r"\b(?:Callback|uptr|sptr|O_TAG|OT_TYPE|P_TAG|P_CODE|"
    r"POLY_F3|POLY_FT3|POLY_G3|POLY_GT3|POLY_F4|POLY_FT4|POLY_G4|POLY_GT4|"
    r"SPRT|SPRT_8|SPRT_16|TILE|TILE_1|TILE_8|TILE_16|"
    r"LINE_F2|LINE_G2|LINE_F3|LINE_F4|DR_MODE|DR_TPAGE|DR_AREA|DR_OFFSET|"
    r"DR_ENV|DR_MOVE|DRAWENV|DISPENV|CdlCB|"
    r"SpuIRQCallbackProc|SpuTransferCallbackProc)\b"
)
ADDR_TO_I32 = re.compile(
    r"\(\s*(?:u32|s32|int|unsigned(?:\s+int)?)\s*\)\s*&\s*([A-Za-z_]\w*)"
)
LONG_MEMBER = re.compile(r"\b(?:unsigned\s+)?long\b")
NARROW_INT_MEMBER = re.compile(
    r"^\s*(?:const\s+|volatile\s+)*(?:u8|s8|u16|s16|u32|s32|char|short|int)\s+[A-Za-z_]\w*\s*$"
)
IDENT_RE = re.compile(r"\b[A-Za-z_]\w*\b")
PREFIX_RE = re.compile(r"^(g_|s_)([A-Z][a-z0-9]+(?:[A-Z][a-z0-9]+)?)")
SCALAR_TYPE_SIZES: dict[str, int] = {
    "u8": 1,
    "s8": 1,
    "vu8": 1,
    "vs8": 1,
    "bool": 1,
    "u16": 2,
    "s16": 2,
    "vu16": 2,
    "vs16": 2,
    "short": 2,
    "u32": 4,
    "s32": 4,
    "int": 4,
}


@dataclass(frozen=True)
class RecordDef:
    path: str
    kind: str  # struct | union | enum
    tag: str | None
    name: str
    body: str
    start: int
    end: int
    has_nested: bool


def _format_headers(root: Path) -> set[str]:
    layers = root / "config/include_layers.toml"
    if not layers.is_file():
        return set()
    doc = tomllib.loads(layers.read_text(encoding="utf-8"))
    return set(doc.get("format", {}).get("headers", ()))


def _strip_brackets(text: str) -> str:
    return re.sub(r"\[[^\]]*\]", "", text)


def _strip_braces(text: str) -> str:
    out: list[str] = []
    depth = 0
    for ch in text:
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth = max(0, depth - 1)
        elif depth == 0:
            out.append(ch)
    return "".join(out)


def _decl_is_pointer(decl: str, ptr_types: set[str]) -> bool:
    """Return True if a top-level field declaration has pointer width/alignment."""
    cleaned = _strip_brackets(decl)
    if "*" in cleaned or PTR_TYPEDEFS.search(cleaned):
        return True
    if not ptr_types:
        return False
    tokens = IDENT_RE.findall(cleaned)
    return any(tok in ptr_types for tok in tokens[:-1])


def _extract_records(path: str, plain: str) -> list[RecordDef]:
    records: list[RecordDef] = []
    for match in TYPEDEF_AGG_HEAD.finditer(plain):
        open_idx = match.end() - 1
        close_idx = cparse.matching_brace(plain, open_idx)
        if close_idx < 0:
            continue
        tail = re.match(r"\s*([A-Za-z_]\w*)\s*;", plain[close_idx + 1 :])
        if not tail:
            continue
        body = plain[open_idx + 1 : close_idx]
        records.append(
            RecordDef(
                path=path,
                kind=match.group(1),
                tag=match.group(2),
                name=tail.group(1),
                body=body,
                start=match.start(),
                end=close_idx + 1 + tail.end(),
                has_nested="{" in body,
            )
        )
    return records


def _top_level_fields(body: str) -> list[str]:
    """Split a record body into semicolon-terminated top-level member clauses."""
    fields: list[str] = []
    depth = 0
    start = 0
    for idx, ch in enumerate(body):
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
        elif ch == ";" and depth == 0:
            part = re.sub(r"\s+", " ", body[start:idx]).strip()
            if part:
                fields.append(part)
            start = idx + 1
    return fields


def _field_name(decl: str) -> str | None:
    flat = _strip_brackets(_strip_braces(decl))
    fp = re.search(r"\(\s*\*+\s*([A-Za-z_]\w*)\s*\)", flat)
    if fp:
        return fp.group(1)
    m = re.search(r"([A-Za-z_]\w*)\s*$", flat)
    return m.group(1) if m else None


def _enum_members(body: str) -> list[str]:
    names: list[str] = []
    for part in body.split(","):
        m = re.match(r"\s*([A-Za-z_]\w*)", part)
        if m:
            names.append(m.group(1))
    return names


def _symbol_tokens(root: Path) -> set[str]:
    sym_dir = root / "config/symbols"
    if not sym_dir.is_dir():
        return set()
    tokens: set[str] = set()
    for path in sym_dir.glob("*.toml"):
        tokens.update(
            IDENT_RE.findall(path.read_text(encoding="utf-8", errors="replace"))
        )
    return tokens


def scan_contiguous_globals(root: Path) -> list[str]:
    """Flag runs of 3+ contiguous same-prefix named scalar globals in symbols/*.toml."""
    if not (root / "config/symbols").is_dir():
        return []
    tables = load_symbols(root)
    findings: list[str] = []
    for image, rows in sorted(tables.items()):
        data = sorted(
            (
                e
                for e in rows
                if not e.alias
                and not e.field
                and e.type != "func"
                and e.size
                and e.size > 0
                and not is_fixed_arena_addr(e.addr)
                and not (
                    image == "exe/slus_004_22"
                    and SLUS_SDK_DATA_RANGE[0] <= e.addr < SLUS_SDK_DATA_RANGE[1]
                )
            ),
            key=lambda e: e.addr,
        )
        run: list[Entry] = []
        run_prefix: str | None = None

        def flush(img: str, items: list[Entry]) -> None:
            if len(items) >= 3:
                findings.append(
                    f"contiguous-globals:{img}:{items[0].name}:{len(items)}"
                )

        for entry in data:
            ty = (entry.type or "").strip()
            is_scalar = (
                entry.name.startswith(("g_", "s_"))
                and not entry.name.startswith("s_gap_")
                and ty in SCALAR_TYPE_SIZES
                and (entry.size or 0) == SCALAR_TYPE_SIZES[ty]
            )
            m = PREFIX_RE.match(entry.name) if is_scalar else None
            prefix = m.group(0) if m else None
            if not is_scalar or prefix is None:
                flush(image, run)
                run = []
                run_prefix = None
                continue
            if not run:
                run = [entry]
                run_prefix = prefix
                continue
            prev = run[-1]
            prev_end = prev.addr + (prev.size or 0)
            gap = entry.addr - prev_end
            # Inside a C struct, alignment padding before a scalar member is strictly
            # smaller than that scalar's natural alignment/size (0 for u8/s8, <=1 for
            # u16/s16, <=3 for u32/s32). Separate .data/COMMON scalars padded to 4 bytes
            # have gap >= entry.size and cannot come from C struct layout.
            if 0 <= gap < (entry.size or 0) and prefix == run_prefix:
                run.append(entry)
            else:
                flush(image, run)
                run = [entry]
                run_prefix = prefix
        flush(image, run)
    return findings


def scan_texts(
    texts: dict[str, str],
    *,
    format_headers: set[str] | None = None,
    symbol_tokens: set[str] | None = None,
) -> list[str]:
    """Audit an in-memory map of ``repo-relative-path -> C source text``."""
    fmt_hdrs = format_headers or set()
    sym_toks = symbol_tokens or set()

    stripped: dict[str, str] = {}
    masked: dict[str, str] = {}
    pp_text: dict[str, str] = {}
    tok_files: dict[str, set[str]] = defaultdict(set)
    records: list[RecordDef] = []
    aliases: list[tuple[str, str, int, int]] = []

    for rel, raw in sorted(texts.items()):
        if rel.startswith(PSYQ_PREFIX):
            continue
        m_txt = cparse.mask(raw)
        s_txt = cparse.strip_comments(raw)
        masked[rel] = m_txt
        stripped[rel] = s_txt
        pp_text[rel] = "\n".join(
            ln for ln in m_txt.splitlines() if ln.lstrip().startswith("#")
        )
        for tok in set(IDENT_RE.findall(m_txt)):
            tok_files[tok].add(rel)
        records.extend(_extract_records(rel, s_txt))
        for m in TYPEDEF_ALIAS.finditer(s_txt):
            aliases.append((rel, m.group(1), m.start(), m.end()))

    findings: list[str] = []

    # 1. Unused types (typedef struct/union/enum and plain typedef aliases).
    for rec in records:
        if rec.path in fmt_hdrs or rec.path.startswith(SEAM_PREFIXES):
            continue
        if rec.name in sym_toks:
            continue
        other_files = tok_files[rec.name] - {rec.path}
        if other_files:
            continue
        without_self = (
            stripped[rec.path][: rec.start]
            + stripped[rec.path][rec.end :]
            + "\n"
            + pp_text[rec.path]
        )
        without_self = ASSERT_LINE.sub("", without_self)
        if re.search(rf"\b{re.escape(rec.name)}\b", without_self):
            continue
        if rec.kind == "enum":
            members = _enum_members(rec.body)
            if any(
                (tok_files[mem] - {rec.path})
                or re.search(rf"\b{re.escape(mem)}\b", without_self)
                for mem in members
            ):
                continue
        findings.append(f"unused-type:{rec.path}:{rec.name}")

    for rel, name, start, end in aliases:
        if rel in fmt_hdrs or rel.startswith(SEAM_PREFIXES) or name in sym_toks:
            continue
        if tok_files[name] - {rel}:
            continue
        without_self = ASSERT_LINE.sub(
            "",
            stripped[rel][:start] + stripped[rel][end:] + "\n" + pp_text[rel],
        )
        if not re.search(rf"\b{re.escape(name)}\b", without_self):
            findings.append(f"unused-type:{rel}:{name}")

    # 2. Duplicate wrappers and single-use array wrappers.
    seen_layouts: dict[tuple[str, ...], str] = {}
    for rec in records:
        if rec.kind != "struct" or rec.has_nested:
            continue
        fields = _top_level_fields(rec.body)
        if len(fields) == 1:
            cb_m = SINGLE_CB_FIELD.match(fields[0])
            if cb_m and rec.path != "include/common/callback.h":
                bound = re.search(r"\[\s*([^\]]+)\s*\]", fields[0])
                tag = bound.group(1).strip() if bound else "?"
                findings.append(f"duplicate-wrapper:{rec.path}:{rec.name}[{tag}]")
                continue
            arr_m = SINGLE_ARR_FIELD.match(fields[0])
            if (
                arr_m
                and not rec.path.startswith("include/common/")
                and rec.path not in fmt_hdrs
                and arr_m.group(1).strip() != "1"
                and not arr_m.group(1).strip().endswith("_FLEX_COUNT")
            ):
                other_files = tok_files[rec.name] - {rec.path}
                if not other_files:
                    without_self = ASSERT_LINE.sub(
                        "",
                        stripped[rec.path][: rec.start]
                        + stripped[rec.path][rec.end :]
                        + "\n"
                        + pp_text[rec.path],
                    )
                    uses = len(re.findall(rf"\b{re.escape(rec.name)}\b", without_self))
                    if 1 <= uses <= 2:
                        findings.append(f"single-use-wrapper:{rec.path}:{rec.name}")
        elif 2 <= len(fields) <= 8:
            sig = tuple(fields)
            first = seen_layouts.get(sig)
            if first is not None:
                findings.append(f"duplicate-wrapper:{rec.path}:{rec.name}=={first}")
            else:
                seen_layouts[sig] = rec.name

    # 3. Flat 2D [N][2] coordinate/tuple arrays.
    for rel, s_txt in stripped.items():
        if rel.startswith(SEAM_PREFIXES):
            continue
        for m in FLAT_2D_ARRAY.finditer(s_txt):
            findings.append(f"flat-2d-array:{rel}:{m.group(1)}")

    # 4. 64-bit pointer/alignment hazards (fixed-point propagation of pointer-bearing records).
    struct_by_name: dict[str, list[RecordDef]] = defaultdict(list)
    for rec in records:
        if rec.kind in ("struct", "union"):
            struct_by_name[rec.name].append(rec)

    ptr_types: set[str] = set()
    for s_txt in stripped.values():
        for m in re.finditer(
            r"\btypedef\s+[^;{}]*\(\s*\*+\s*([A-Za-z_]\w*)\s*\)\s*\([^;{}]*\)\s*;",
            s_txt,
        ):
            ptr_types.add(m.group(1))
    changed = True
    while changed:
        changed = False
        for name, defs in struct_by_name.items():
            if name in ptr_types:
                continue
            for rec in defs:
                if any(
                    _decl_is_pointer(f, ptr_types) for f in _top_level_fields(rec.body)
                ):
                    ptr_types.add(name)
                    changed = True
                    break

    fields_after_ptr: dict[str, set[str]] = defaultdict(set)
    for rec in records:
        if rec.path.startswith(SEAM_PREFIXES):
            continue
        fields = _top_level_fields(rec.body)
        if rec.kind == "struct":
            seen_ptr = False
            for f in fields:
                fname = _field_name(f)
                if seen_ptr and fname:
                    fields_after_ptr[rec.name].add(fname)
                if _decl_is_pointer(f, ptr_types):
                    seen_ptr = True
                if LONG_MEMBER.search(f):
                    findings.append(f"lp64-hazard:{rec.path}:{rec.name}.long")
        elif rec.kind == "union":
            has_ptr = any(_decl_is_pointer(f, ptr_types) for f in fields)
            has_narrow = any(NARROW_INT_MEMBER.match(f) for f in fields)
            if has_ptr and has_narrow:
                findings.append(f"lp64-hazard:{rec.path}:union-ptr-int:{rec.name}")
            if any(LONG_MEMBER.search(f) for f in fields):
                findings.append(f"lp64-hazard:{rec.path}:{rec.name}.long")

    for rel, m_txt in masked.items():
        if rel.startswith(SEAM_PREFIXES):
            continue
        for m in ASSERT_SIZE_RE.finditer(m_txt):
            if m.group(1) in ptr_types:
                findings.append(f"lp64-hazard:{rel}:ASSERT_SIZE({m.group(1)})")
        for m in ASSERT_OFFSET_RE.finditer(m_txt):
            if m.group(2) in fields_after_ptr.get(m.group(1), ()):
                findings.append(
                    f"lp64-hazard:{rel}:ASSERT_OFFSET({m.group(1)}.{m.group(2)})"
                )
        for m in ADDR_TO_I32.finditer(stripped[rel]):
            findings.append(f"lp64-hazard:{rel}:addr-to-i32(&{m.group(1)})")

    return findings


def scan(root: Path = ROOT) -> Counter[str]:
    """Scan tracked C sources/headers and ``config/symbols/*.toml`` under ``root``."""
    texts = {
        rel: cparse.read(root, rel)
        for rel in cparse.tracked_c(root)
        if not rel.startswith(PSYQ_PREFIX)
    }
    sites: Counter[str] = Counter(
        scan_texts(
            texts,
            format_headers=_format_headers(root),
            symbol_tokens=_symbol_tokens(root),
        )
    )
    sites.update(scan_contiguous_globals(root))
    return sites


def load_baseline(path: Path) -> Counter[str]:
    if not path.is_file():
        return Counter()
    return Counter(
        line.strip()
        for line in path.read_text(encoding="utf-8").splitlines()
        if line.strip() and not line.lstrip().startswith("#")
    )


def format_summary(sites: Counter[str]) -> str:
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
        print(f"struct-audit: wrote {sum(sites.values())} entries to {BASELINE_REL}")
        return 0

    baseline = load_baseline(baseline_path)
    added = sorted((sites - baseline).elements())
    stale = sorted((baseline - sites).elements())
    for entry in added:
        print(f"struct-audit: new violation: {entry}")
    for entry in stale:
        print(f"struct-audit: remove stale baseline entry: {entry}")
    if added or stale:
        print(
            f"struct-audit: {len(added)} new, {len(stale)} stale against {BASELINE_REL}"
        )
        return 1
    print(f"struct-audit: ok ({sum(sites.values())} baselined)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
