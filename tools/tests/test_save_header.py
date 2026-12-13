"""Check the save overlay's fixed-width card title with a fortified native build."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

PROBE = r"""
#include <string.h>
#include "overlays/menu/start/09/start_09.h"

static SaveHeader header;
#undef g_SaveHeader
#define g_SaveHeader header

u8 D_801EFE68[TIM_CLUT_BLOCK_SIZE + sizeof(SaveIcon)];
u8 D_801EFE94[sizeof(SaveIcon)];
u8 D_801EFF54[sizeof(SaveIcon)];
u8 D_801F0014[sizeof(SaveIcon)];

#include "overlays/menu/start/09/save_card.c"

int main(void) {
    char title[SAVE_TITLE_SIZE + 1];
    unsigned i;

    memset(title, 'A', SAVE_TITLE_SIZE);
    title[SAVE_TITLE_SIZE - 1] = 'Z';
    title[SAVE_TITLE_SIZE] = 0;
    memset(&header, 0x55, sizeof(header));
    SAVE_BuildFileHeader(1, 0x13, title);
    if (sizeof(header.title) != 64 || memcmp(header.title, title, 64)) return 1;
    for (i = 0; i < SAVE_RESERVE_SIZE; ++i) {
        if (header.reserve[i] != 0) return 2;
    }

    SAVE_BuildFileHeader(1, 0x13, "Ryu");
    if (memcmp(header.title, "Ryu", 3)) return 3;
    for (i = 3; i < SAVE_TITLE_SIZE; ++i) {
        if (header.title[i] != 0) return 4;
    }
    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_native_save_header(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    # The desktop port uses libc for these operations, including its bounds checks.
    for name in ("memory.h", "string.h", "strings.h"):
        (sdk / name).unlink()
    binary = tmp_path / "save-header"
    flags = (
        "-std=gnu90 -O2 -D_FORTIFY_SOURCE=2 -funsigned-char -DTARGET_PSX=0 -DLANGUAGE_C -D_LANGUAGE_C "
        "-ffunction-sections -fdata-sections -Wl,--gc-sections -Werror -Isrc -Iinclude"
    )
    subprocess.run(
        ["gcc", *flags.split(), "-isystem", sdk, "-o", binary, "-xc", "-"],
        input=PROBE,
        text=True,
        cwd=ROOT,
        check=True,
    )
    subprocess.run([binary], check=True)
