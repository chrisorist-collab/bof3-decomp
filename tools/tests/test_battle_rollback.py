"""Reproduce an armor row being reused before a battle command is cancelled."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

PROBE = r"""
#include "engine/slus/slus.h"

#undef g_ScratchPad
static ScratchPad g_ScratchPad;
SaveData g_SaveData;

#include "engine/party/item/item_add.c"
#include "engine/party/item/item_remove.c"
#include "engine/party/item/item_vital.c"

u8 Battle_RestoreItem(u32 counter_index, u32 packed_value);

static u8 ids[INV_SLOTS_PER_CATEGORY];
static u8 counts[INV_SLOTS_PER_CATEGORY];
u8* g_ItemCategoryIds[] = {[ITEM_CATEGORY_ARMOR] = ids};
u8* g_ItemCategoryCounts[] = {[ITEM_CATEGORY_ARMOR] = counts};

int main(void) {
    u32 robe = (ITEM_CATEGORY_ARMOR << 8) | ARMOR_ROBE_OF_WIND;

    /* Unchanged rows restore in place and still respect the stack limit. */
    if (Battle_RestoreItem(3, robe) || ids[3] != ARMOR_ROBE_OF_WIND || counts[3] != 1) return 1;
    if (Battle_RestoreItem(3, robe) || counts[3] != 2) return 2;
    counts[3] = ITEM_STACK_MAX;
    if (!Battle_RestoreItem(3, robe) || counts[3] != ITEM_STACK_MAX) return 3;
    ids[3] = counts[3] = 0;

    /* Queue the only robe, then unequip Clothing into the vacant first row. */
    if (!Item_Add(ITEM_CATEGORY_ARMOR, ARMOR_ROBE_OF_WIND, 1, 0)) return 4;
    if (!Item_Remove(ITEM_CATEGORY_ARMOR, ARMOR_ROBE_OF_WIND, 1, 0)) return 5;
    if (!Item_Add(ITEM_CATEGORY_ARMOR, ARMOR_CLOTHING, 1, 0)) return 6;
    if (ids[0] != ARMOR_CLOTHING || counts[0] != 1) return 7;
    if (Battle_RestoreItem(0, robe)) return 8;
    if (!EXPECT_FIX) {
        if (ids[0] != ARMOR_ROBE_OF_WIND || counts[0] != 2 || counts[1]) return 9;
        return 0;
    }
    if (ids[0] != ARMOR_CLOTHING || counts[0] != 1) return 10;
    if (ids[1] != ARMOR_ROBE_OF_WIND || counts[1] != 1) return 11;

    /* A second rollback must find the existing stack, even if Clothing is full. */
    counts[0] = ITEM_STACK_MAX;
    if (Battle_RestoreItem(0, robe) || counts[1] != 2 || counts[2]) return 12;
    if (ids[0] != ARMOR_CLOTHING || counts[0] != ITEM_STACK_MAX) return 13;
    counts[1] = ITEM_STACK_MAX;
    if (!Battle_RestoreItem(0, robe) || counts[1] != ITEM_STACK_MAX || counts[2]) return 14;
    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
@pytest.mark.parametrize("enabled", [False, True])
def test_battle_item_rollback(tmp_path: Path, enabled: bool) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    binary = tmp_path / "rollback"
    flags = (
        "-std=gnu90 -funsigned-char -DTARGET_PSX=0 -DLANGUAGE_C -D_LANGUAGE_C "
        "-ffunction-sections -fdata-sections -Wl,--gc-sections -Werror -Isrc -Iinclude"
    )
    hook = ["-DHOOK_FIX_BATTLE_ITEM_ROLLBACK()=1"] if enabled else []
    subprocess.run(
        [
            "gcc",
            *flags.split(),
            *hook,
            f"-DEXPECT_FIX={int(enabled)}",
            "-isystem",
            sdk,
            "src/overlays/battle/battle/03/battle_end.c",
            "-o",
            binary,
            "-xc",
            "-",
        ],
        input=PROBE,
        text=True,
        cwd=ROOT,
        check=True,
    )
    subprocess.run([binary], check=True)
