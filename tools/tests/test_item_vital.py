"""Verify Item_Add, Item_Remove, and Item_Count handle ITEM_CATEGORY_VITAL safely on native hosts."""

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
#include "engine/party/item/item_count.c"
#include "engine/party/item/item_remove.c"
#include "engine/party/item/item_vital.c"

/* Retail PS1 layout: g_ItemCategoryCounts[ITEM_CATEGORY_VITAL] is NULL. */
u8* g_ItemCategoryIds[ITEM_CATEGORY_COUNT] = {
    g_SaveData.inventory_ids[0],
    g_SaveData.inventory_ids[1],
    g_SaveData.inventory_ids[2],
    g_SaveData.inventory_ids[3],
    g_SaveData.vital_item_ids,
};
u8* g_ItemCategoryCounts[ITEM_CATEGORY_COUNT] = {
    g_SaveData.inventory_counts[0],
    g_SaveData.inventory_counts[1],
    g_SaveData.inventory_counts[2],
    g_SaveData.inventory_counts[3],
    NULL,
};

int main(void) {
    u32 i;

    /* Canary right after vital_item_ids (ability_stock[0..3]) to catch OOB scans/writes. */
    g_SaveData.ability_stock[0] = 0xAA;
    g_SaveData.ability_stock[1] = 0xBB;
    g_SaveData.ability_stock[2] = 0xCC;
    g_SaveData.ability_stock[3] = 0xDD;

    /* Empty vital inventory: count is 0, nothing-id is 0, remove fails cleanly. */
    if (Item_Count(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 0) != 0) return 1;
    if (Item_Count(ITEM_CATEGORY_VITAL, VITAL_ITEM_NOTHING, 0) != 0) return 2;
    if (Item_Count(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1) != 0) return 3;
    if (Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0) != 0) return 4;

    /* McNeil Manor wallet pickup: Scene_RunWalletEvent -> Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0). */
    if (!Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0)) return 5;
    if (g_ScratchPad.cells.bytes[0] != 1) return 6;
    if (!Item_VitalHas(VITAL_ITEM_WALLET)) return 7;
    if (Item_Count(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 0) != 1) return 8;
    if (Item_CountHeld(ITEM_CATEGORY_VITAL) != 1) return 9;

    /* Re-adding an already held vital item succeeds without duplicating slots. */
    if (!Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0)) return 10;
    if (g_ScratchPad.cells.bytes[0] != 0) return 11;
    if (Item_CountHeld(ITEM_CATEGORY_VITAL) != 1) return 12;

    /* Zero id or zero amount are rejected cleanly. */
    if (Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_NOTHING, 1, 0)) return 13;
    if (Item_Add(ITEM_CATEGORY_VITAL, VITAL_ITEM_FLIER, 0, 0)) return 14;
    if (Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_NOTHING, 1, 0) != 0) return 15;
    if (Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 0, 0) != 0) return 16;

    /* McNeil Manor wallet return: Scene_RunWalletEvent -> Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0). */
    if (Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0) != 1) return 17;
    if (Item_VitalHas(VITAL_ITEM_WALLET)) return 18;
    if (Item_Count(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 0) != 0) return 19;
    if (Item_Remove(ITEM_CATEGORY_VITAL, VITAL_ITEM_WALLET, 1, 0) != 0) return 20;

    /* Filling all 32 vital slots stops at INV_VITAL_ITEM_SLOTS and never corrupts following SaveData fields. */
    for (i = 0; i < INV_VITAL_ITEM_SLOTS; i++) {
        if (!Item_Add(ITEM_CATEGORY_VITAL, (u8)(i + 1), 1, 0)) return 21;
    }
    if (Item_Add(ITEM_CATEGORY_VITAL, (u8)(INV_VITAL_ITEM_SLOTS + 1), 1, 0)) return 22;
    if (g_SaveData.ability_stock[0] != 0xAA || g_SaveData.ability_stock[1] != 0xBB ||
        g_SaveData.ability_stock[2] != 0xCC || g_SaveData.ability_stock[3] != 0xDD) {
        return 23;
    }

    /* Unexpected NULL counts row for a non-vital category does not crash. */
    g_ItemCategoryCounts[ITEM_CATEGORY_ACCESSORY] = NULL;
    if (Item_Add(ITEM_CATEGORY_ACCESSORY, ACCESSORY_TITAN_BELT, 1, 0)) return 24;
    if (Item_Remove(ITEM_CATEGORY_ACCESSORY, ACCESSORY_TITAN_BELT, 1, 0) != 0) return 25;
    if (Item_Count(ITEM_CATEGORY_ACCESSORY, ACCESSORY_TITAN_BELT, 0) != 0) return 26;

    /* Normal countable category still adds, stacks, counts, and removes normally. */
    if (!Item_Add(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 3, 0)) return 27;
    if (Item_Count(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 0) != 3) return 28;
    if (!Item_Add(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 2, 0)) return 29;
    if (Item_Count(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 0) != 5) return 30;
    if (Item_Remove(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 5, 0) != 1) return 31;
    if (Item_Count(ITEM_CATEGORY_ITEM, ITEM_HEALING_HERB, 0) != 0) return 32;

    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_item_vital_null_counts_never_crashes(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    binary = tmp_path / "item_vital"
    flags = (
        "-std=gnu90 -funsigned-char -DTARGET_PSX=0 -DLANGUAGE_C -D_LANGUAGE_C "
        "-ffunction-sections -fdata-sections -Wl,--gc-sections -Werror -Isrc -Iinclude"
    )
    subprocess.run(
        [
            "gcc",
            *flags.split(),
            "-isystem",
            sdk,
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
