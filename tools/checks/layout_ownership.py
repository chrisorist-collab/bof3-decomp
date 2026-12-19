#!/usr/bin/env python3
"""Verify data and BSS layout ownership across all 428 targets.

For every target image, checks that:
1. Every non-alias own-range data/BSS row (outside fixed PS1 arenas and PsyQ SDK spans) has a non-zero ``size``.
2. No two non-alias own-range data/BSS rows overlap.
3. Within every explicit full-ownership section (``exe/slus_004_22`` ``bss1``/``bss2_game`` and
   ``emi/etc/game/00`` ``rodata``/``data_bss``), no gap between a row's end and the next row's start exceeds
   natural alignment padding for the next row (``gap < align`` with ``next.addr % align == 0``). Unreferenced
   gaps must be explicit ``s_gap_<ADDR>`` padding rows; real gaps must extend the owning object or declare the
   object living there.

Usage: python3 tools/checks/layout_ownership.py [--report]
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path
from typing import NamedTuple

_TOOLS = str(Path(__file__).resolve().parents[1])
if _TOOLS not in sys.path:
    sys.path.insert(0, _TOOLS)

from bof3.core.paths import ROOT
from bof3.link.symbols import Entry, load
from bof3.resolve.layout import read_splat
from bof3.resolve.registry import load_target_manifests
from build.emit_images import layout_rows
from build.native import _is_sdk_data, is_fixed_arena_addr

#: Gated images and their owned contiguous (section_name, lo, hi, forced_common_align_or_None) spans.
GATED_SECTIONS: dict[str, tuple[tuple[str, int, int, int | None], ...]] = {
    "exe/slus_004_22": (
        ("bss1", 0x8012C000, 0x80149800, None),
        ("bss2_game", 0x8018B2B8, 0x8018B4B4, 4),
    ),
    "emi/etc/game/00": (
        ("rodata", 0x80195800, 0x8019601C, None),
        ("data_bss", 0x801C7AC0, 0x801CD958, None),
    ),
}

#: Own-range bounds per gated image (for checking missing ``size`` on non-BSS data rows too).
IMAGE_OWN_RANGES: dict[str, tuple[int, int]] = {
    "exe/slus_004_22": (0x80096800, 0x80190C60),
    "emi/etc/game/00": (0x80195800, 0x801CD958),
}

_ONE_BYTE_TYPES = frozenset({"u8", "s8", "vu8", "vs8", "char"})
_TWO_BYTE_TYPES = frozenset({"u16", "s16", "vu16", "vs16"})


class GapFinding(NamedTuple):
    image: str
    section: str
    kind: str  # "gap" | "overlap" | "nosize"
    size: int
    start: int
    end: int
    after: str
    before: str


def _row_alignment(e: Entry, forced_align: int | None) -> int:
    if forced_align is not None:
        return forced_align
    ty = (e.type or "").strip()
    sz = e.size or 0
    if ty in _ONE_BYTE_TYPES and sz == 1:
        return 1
    if ty in _TWO_BYTE_TYPES and sz == 2:
        return 2
    if ty in _ONE_BYTE_TYPES and sz < 4:
        return 1
    if ty in _TWO_BYTE_TYPES and sz < 4:
        return 2
    return 4


def check_image(
    image: str,
    rows: list[Entry],
    own_range: tuple[int, int] | None = None,
) -> tuple[list[GapFinding], int]:
    """Check one gated image; returns ``(findings, checked_row_count)``."""
    own_lo, own_hi = own_range if own_range is not None else IMAGE_OWN_RANGES[image]
    findings: list[GapFinding] = []

    own_data = [
        e
        for e in sorted(rows, key=lambda x: x.addr)
        if not e.alias
        and not e.field
        and e.type != "func"
        and own_lo <= e.addr < own_hi
        and not is_fixed_arena_addr(e.addr)
        and not _is_sdk_data(image, e.addr)
    ]
    for e in own_data:
        if not e.size:
            findings.append(
                GapFinding(image, "own_data", "nosize", 0, e.addr, e.addr, e.name, "")
            )

    if image in GATED_SECTIONS:
        checked = 0
        for sec_name, lo, hi, forced_align in GATED_SECTIONS[image]:
            sec_rows = [e for e in own_data if lo <= e.addr < hi]
            checked += len(sec_rows)
            for a, b in zip(sec_rows, sec_rows[1:], strict=False):
                a_end = a.addr + (a.size or 0)
                diff = b.addr - a_end
                if diff < 0:
                    findings.append(
                        GapFinding(
                            image,
                            sec_name,
                            "overlap",
                            -diff,
                            b.addr,
                            a_end,
                            a.name,
                            b.name,
                        )
                    )
                elif diff > 0:
                    align = _row_alignment(b, forced_align)
                    is_align_pad = (b.addr % align == 0) and (diff < align)
                    if not is_align_pad:
                        findings.append(
                            GapFinding(
                                image,
                                sec_name,
                                "gap",
                                diff,
                                a_end,
                                b.addr,
                                a.name,
                                b.name,
                            )
                        )
        return findings, checked

    # Overlay image: C-compiled .rodata/.data verified by retail SHA1; enforce zero missing sizes & zero overlaps.
    for a, b in zip(own_data, own_data[1:], strict=False):
        a_end = a.addr + (a.size or 0)
        if a_end > b.addr:
            findings.append(
                GapFinding(
                    image,
                    "own_data",
                    "overlap",
                    a_end - b.addr,
                    b.addr,
                    a_end,
                    a.name,
                    b.name,
                )
            )
    return findings, len(own_data)


def check_all(root: Path) -> tuple[list[GapFinding], dict[str, int]]:
    tables = load(root)
    manifests = load_target_manifests(root)
    all_findings: list[GapFinding] = []
    counts: dict[str, int] = {}
    for image in GATED_SECTIONS:
        findings, checked = check_image(image, tables.get(image, []))
        all_findings.extend(findings)
        counts[image] = checked
    for image in sorted(manifests):
        if image in GATED_SECTIONS:
            continue
        srows = layout_rows(read_splat(root / manifests[image].splat)[1])
        own_range = (srows[0][0], srows[-1][0])
        findings, checked = check_image(image, tables.get(image, []), own_range)
        all_findings.extend(findings)
        counts[image] = checked
    return all_findings, counts


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--report",
        action="store_true",
        help="print all gaps/overlaps sorted by size",
    )
    parser.parse_args()
    findings, counts = check_all(ROOT)
    if findings:
        ordered = sorted(findings, key=lambda f: (-f.size, f.image, f.start))
        for f in ordered:
            if f.kind == "nosize":
                print(
                    f"layout-ownership: {f.image} {f.after} (0x{f.start:08X}): missing size",
                    file=sys.stderr,
                )
            elif f.kind == "overlap":
                print(
                    f"layout-ownership: {f.image} [{f.section}] overlap {f.size}B "
                    f"at 0x{f.start:08X}..0x{f.end:08X}: {f.after} overlaps {f.before}",
                    file=sys.stderr,
                )
            else:
                print(
                    f"layout-ownership: {f.image} [{f.section}] unowned gap 0x{f.size:X} ({f.size}B) "
                    f"at 0x{f.start:08X}..0x{f.end:08X} after {f.after} -> {f.before}",
                    file=sys.stderr,
                )
        n_gaps = sum(1 for f in findings if f.kind == "gap")
        n_ov = sum(1 for f in findings if f.kind == "overlap")
        n_ns = sum(1 for f in findings if f.kind == "nosize")
        print(
            f"layout-ownership: {n_gaps} unowned gap(s), {n_ov} overlap(s), {n_ns} missing-size row(s) "
            f"across {len(counts)} image(s)",
            file=sys.stderr,
        )
        return 1
    total_rows = sum(counts.values())
    print(
        f"layout-ownership: 0 unowned gaps, 0 overlaps, 0 missing-size across {len(counts)} image(s) ({total_rows} rows)"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
