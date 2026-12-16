"""The memory seam (include/platform/mem.h): PSX_ADDR is the only place a PS1 absolute address becomes a pointer."""

from __future__ import annotations

import re
import shutil
import subprocess
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[2]
FLAGS = [
    "gcc",
    "-m32",
    "-std=gnu89",
    "-w",
    "-DTARGET_PSX=0",
    "-DLANGUAGE_C",
    "-D_LANGUAGE_C",
    "-Isrc",
    "-Iinclude",
    "-isystem",
    "include/platform/psx/psyq",
]
TRANSLATE = "-DPSX_ADDR(a)=(test_translate(a))"
LITERAL_CAST = re.compile(r"\(\s*[A-Za-z_][\w\s]*\*+\s*\)\s*\(?\s*0[xX]8[0-9A-Fa-f]{7}")
pytestmark = pytest.mark.skipif(shutil.which("gcc") is None, reason="no host gcc")


def test_each_absolute_macro_goes_through_the_hook(tmp_path: Path) -> None:
    unit = tmp_path / "seam.c"
    unit.write_text(
        '#include "platform/mem.h"\n#include "platform/psx/hw.h"\n'
        "u32 mem(void) { return MEM(u32, 0x800E4000u); }\n"
        "u8* ptr(void) { return MEM_PTR(u8, 0x800E4000u); }\n"
        "u8* kernel(void) { return KERNEL_RAM(0u); }\n"
        "u32 sp(void) { return SP_REF(u32, 0x20u) + *SP_PTR(u32, 0x24u); }\n"
        "u32 hw(void) { return HW_REF(u32, 0x1F801070u); }\n"
    )
    out = subprocess.run(
        [*FLAGS, TRANSLATE, "-E", "-P", str(unit)],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=True,
    ).stdout
    body = {
        m.group(1): m.group(2)
        for m in re.finditer(
            r"\b(\w+)\(\w*(?:\s*\*?\s*\w+)?\)\s*\{(.*?)\}",
            out[out.index("u32 mem") :],
            re.S,
        )
    }
    for name in ("mem", "ptr", "kernel", "sp", "hw"):
        assert "test_translate(" in body[name], name
    assert not LITERAL_CAST.search(out)


def test_native_panel_depth_uses_the_row_even_with_psx_stride(tmp_path: Path) -> None:
    unit = tmp_path / "panel.c"
    unit.write_text(
        '#include "engine/slus/slus.h"\n'
        "s32 read_depth(s32 i) { return PanelSort_GetDepth(i); }\n"
        "void write_depth(s32 i, s32 depth) { PanelSort_SetDepth(i, depth); }\n"
    )
    assembly = subprocess.run(
        [*FLAGS, "-S", str(unit), "-o", "-"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=True,
    ).stdout
    assert "g_PanelSortItems" in assembly
    assert "g_PanelSortDepths" not in assembly
