"""Exercise Party_MemberRemove and Game_GatherStepFollow native bounds under GCC -O3."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

PARTY_HARNESS = r"""
#include <assert.h>
#include <string.h>
#include "engine/game/00/game_00.h"

GameState g_Game;
SaveData g_SaveData;
Actor* g_CurrentActor;
const u8 g_CharSlot[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
static unsigned char s_scratchpad[1024];
__UINTPTR_TYPE__ TestAddress(unsigned long address) {
    return (__UINTPTR_TYPE__)(s_scratchpad + (address & 0x3FFUL));
}

static s32 s_clear_calls;
static u8 s_last_clear_slot;

void Char_ClearBattleAbilityCursors(void) {}
void Party_BattlersClearState(s32 slot) {
    s_clear_calls++;
    s_last_clear_slot = (u8)slot;
}
void Party_MemberLoadSprite(s32 id, s32 slot) {
    (void)id;
    (void)slot;
}

static void setup_three_member_party(void) {
    s32 i;
    memset((u8*)&g_Game, 0, sizeof(g_Game));
    memset((u8*)&g_SaveData, 0, sizeof(g_SaveData));
    s_clear_calls = 0;
    s_last_clear_slot = 0xFF;

    g_PartySize = 3;
    /* Deliberately differing battle and field orders. */
    g_SaveData.party.order[PARTY_ORDER_BATTLE][0] = CHAR_ID_RYU_ADULT;
    g_SaveData.party.order[PARTY_ORDER_BATTLE][1] = CHAR_ID_NINA_ADULT;
    g_SaveData.party.order[PARTY_ORDER_BATTLE][2] = CHAR_ID_GARR;

    g_SaveData.party.order[PARTY_ORDER_FIELD][0] = CHAR_ID_GARR;
    g_SaveData.party.order[PARTY_ORDER_FIELD][1] = CHAR_ID_RYU_ADULT;
    g_SaveData.party.order[PARTY_ORDER_FIELD][2] = CHAR_ID_NINA_ADULT;

    for (i = 0; i < 3; i++) {
        g_Game.members[i].header.flags = PARTY_MEMBER_FLAG_OCCUPIED;
        g_Game.members[i].chr.character_id = g_SaveData.party.order[PARTY_ORDER_FIELD][i];
        g_Game.members[i].character_index = g_CharSlot[g_Game.members[i].chr.character_id];
        g_Game.members[i].slot = (u8)i;
        g_Game.members[i].sheet_row = (u16)(i * 0x50);
        g_Game.members[i].clut_select = (u16)(i + 0x78);
        g_Game.members[i].script_record = 42;
    }
    g_SaveData.party.formation = 4;
}

int main(void) {
    /* 1. Empty party: absent ID is a no-op. */
    memset((u8*)&g_Game, 0, sizeof(g_Game));
    memset((u8*)&g_SaveData, 0, sizeof(g_SaveData));
    g_PartySize = 0;
    Party_MemberRemove(CHAR_ID_RYU_ADULT);
    assert(g_PartySize == 0);
    assert(s_clear_calls == 0);

    /* 2. Oversized party_size (> PARTY_SLOT_COUNT): no-op, no OOB. */
    setup_three_member_party();
    g_PartySize = 4;
    Party_MemberRemove(CHAR_ID_RYU_ADULT);
    assert(g_PartySize == 4);
    assert(s_clear_calls == 0);

    g_PartySize = 255;
    Party_MemberRemove(CHAR_ID_RYU_ADULT);
    assert(g_PartySize == 255);
    assert(s_clear_calls == 0);

    /* 3. Absent ID in full party: no-op, neither order mutated. */
    setup_three_member_party();
    Party_MemberRemove(CHAR_ID_MOMO);
    assert(g_PartySize == 3);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == CHAR_ID_RYU_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_GARR);
    assert(s_clear_calls == 0);

    /* 4. Mismatched orders (in battle only, or in field only): no half update. */
    setup_three_member_party();
    g_SaveData.party.order[PARTY_ORDER_FIELD][1] = CHAR_ID_MOMO;
    Party_MemberRemove(CHAR_ID_RYU_ADULT);
    assert(g_PartySize == 3);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == CHAR_ID_RYU_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][1] == CHAR_ID_MOMO);
    assert(s_clear_calls == 0);

    Party_MemberRemove(CHAR_ID_MOMO);
    assert(g_PartySize == 3);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][1] == CHAR_ID_MOMO);
    assert(s_clear_calls == 0);

    /* 5. Valid differing orders: sequential 3 -> 2 -> 1 -> 0 with actor/formation checks. */
    setup_three_member_party();
    /* Remove GARR (battle[2], field[0]): shifts field[1..2] -> [0..1], resets formation 4 -> 0. */
    Party_MemberRemove(CHAR_ID_GARR);
    assert(g_PartySize == 2);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == CHAR_ID_RYU_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][1] == CHAR_ID_NINA_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][2] == GAME_NONE);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][1] == CHAR_ID_NINA_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][2] == GAME_NONE);
    assert(g_Game.members[0].chr.character_id == CHAR_ID_RYU_ADULT);
    assert(g_Game.members[0].slot == 0);
    assert(g_Game.members[0].sheet_row == 0);
    assert(g_Game.members[0].clut_select == 0x78);
    assert(g_Game.members[0].script_record == GAME_NONE);
    assert(g_Game.members[0].character_index == g_CharSlot[CHAR_ID_RYU_ADULT]);
    assert(g_Game.members[1].chr.character_id == CHAR_ID_NINA_ADULT);
    assert(g_Game.members[1].slot == 1);
    assert(g_Game.members[1].sheet_row == 0x50);
    assert(g_Game.members[1].clut_select == 0x79);
    assert(g_Game.members[1].script_record == GAME_NONE);
    assert(g_Game.members[2].header.flags == 0);
    assert(s_clear_calls == 1 && s_last_clear_slot == 2);
    assert(g_SaveData.party.formation == 0);

    /* Remove NINA_ADULT (2 -> 1): formation resets to 0. */
    g_SaveData.party.formation = 2;
    Party_MemberRemove(CHAR_ID_NINA_ADULT);
    assert(g_PartySize == 1);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == CHAR_ID_RYU_ADULT);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_ADULT);
    assert(g_Game.members[1].header.flags == 0);
    assert(s_clear_calls == 2 && s_last_clear_slot == 1);
    assert(g_SaveData.party.formation == 0);

    /* Caller pattern like Party_KeepOnlyRyuAdult on <3 party: stale slot 2 ID is ignored. */
    Party_MemberRemove(g_Game.members[2].chr.character_id);
    assert(g_PartySize == 1);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == CHAR_ID_RYU_ADULT);

    /* Remove RYU_ADULT (1 -> 0). */
    Party_MemberRemove(CHAR_ID_RYU_ADULT);
    assert(g_PartySize == 0);
    assert(g_SaveData.party.order[PARTY_ORDER_BATTLE][0] == GAME_NONE);
    assert(g_SaveData.party.order[PARTY_ORDER_FIELD][0] == GAME_NONE);
    assert(g_Game.members[0].header.flags == 0);
    assert(s_clear_calls == 3 && s_last_clear_slot == 0);

    /* 3 -> 2 preserves formation < 3. */
    setup_three_member_party();
    g_SaveData.party.formation = 2;
    Party_MemberRemove(CHAR_ID_NINA_ADULT);
    assert(g_PartySize == 2);
    assert(g_SaveData.party.formation == 2);
    return 0;
}
"""

GATHER_HARNESS = r"""
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include "engine/game/00/game_00.h"

GameState g_Game;
SaveData g_SaveData;
Actor* g_CurrentActor;
static unsigned char s_scratchpad[1024];
__UINTPTR_TYPE__ TestAddress(unsigned long address) {
    return (__UINTPTR_TYPE__)(s_scratchpad + (address & 0x3FFUL));
}

static s32 s_battler_clear_calls;
static s32 s_palette_clear_calls;
static s32 s_last_pal_x;
static s32 s_last_pal_y;

void Party_BattlersClearState(s32 slot) {
    (void)slot;
    s_battler_clear_calls++;
}
u8 Area_CellClearPalette(s32 x, s32 y) {
    s_palette_clear_calls++;
    s_last_pal_x = x;
    s_last_pal_y = y;
    return 0;
}

static void reset_gather(s32 party_size) {
    s32 i;
    memset((u8*)&g_Game, 0, sizeof(g_Game));
    memset((u8*)&g_SaveData, 0, sizeof(g_SaveData));
    s_battler_clear_calls = 0;
    s_palette_clear_calls = 0;
    s_last_pal_x = -1;
    s_last_pal_y = -1;

    g_Game.party_size = party_size;
    g_PartyGatherActive = 1;
    g_PartyGatherMemberIndex = 0;
    g_PartyGatherOriginX = 0;
    g_PartyGatherOriginCellX = 7;
    g_PartyGatherOriginY = 0;
    g_PartyGatherOriginCellY = 9;
    g_Game.walk_flags = AREA_WALK_ACCEPT_LOCK | BIT(1) | BIT(2);
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        g_Game.members[i].header.flags = 0xFF;
        g_Game.members[i].status.field.flags.unsigned_value = 0xFF;
        g_Game.members[i].sub.sub_step = 5;
        g_Game.members[i].pick.vars = 99;
    }
}

int main(void) {
    /* 1. Party size 1: single call clears member 0, palette, gather active, and walk lock. */
    reset_gather(1);
    Game_GatherStepFollow();
    assert((g_Game.members[0].header.flags & 0x40) == 0);
    assert((g_Game.members[0].status.field.flags.unsigned_value & 0x02) == 0);
    assert(s_battler_clear_calls == 1);
    assert(g_PartyGatherMemberIndex == 1);
    assert(s_palette_clear_calls == 1 && s_last_pal_x == 7 && s_last_pal_y == 9);
    assert(g_PartyGatherActive == 0);
    assert((g_Game.walk_flags & AREA_WALK_ACCEPT_LOCK) == 0);

    /* 2. Party size 2: step 0 then leader move > 0xFFFF updates member 1 and completes gather. */
    reset_gather(2);
    Game_GatherStepFollow();
    assert(g_PartyGatherMemberIndex == 1);
    assert(s_palette_clear_calls == 0);
    assert(g_PartyGatherActive == 1);

    g_Game.members[0].pos.x.fixed = 0x20000;
    Game_GatherStepFollow();
    assert((g_Game.members[1].header.flags & 0x40) == 0);
    assert(g_Game.members[1].header.mode == 2 && g_Game.members[1].header.step == 2);
    assert(g_Game.members[1].sub.sub_step == 0 && g_Game.members[1].pick.vars == 0);
    assert((g_Game.walk_flags & BIT(1)) == 0);
    assert((g_Game.walk_flags & BIT(2)) != 0);
    assert(g_PartyGatherMemberIndex == 2);
    assert(s_palette_clear_calls == 1);
    assert(g_PartyGatherActive == 0);
    assert((g_Game.walk_flags & AREA_WALK_ACCEPT_LOCK) == 0);

    /* 3. Party size 3: updates members 1 and 2, respecting g_GameFlags mask on slot 1. */
    reset_gather(3);
    g_GameFlags = BIT(1);
    Game_GatherStepFollow();
    assert(g_PartyGatherMemberIndex == 1 && s_palette_clear_calls == 0);

    g_Game.members[0].pos.y.fixed = 0x20000;
    Game_GatherStepFollow();
    assert((g_Game.members[1].header.flags & 0x40) != 0);
    assert((g_Game.walk_flags & BIT(1)) != 0);
    assert((g_Game.members[2].header.flags & 0x40) == 0);
    assert(g_Game.members[2].header.mode == 2 && g_Game.members[2].header.step == 2);
    assert((g_Game.walk_flags & BIT(2)) == 0);
    assert(g_PartyGatherMemberIndex == 3);
    assert(s_palette_clear_calls == 1);
    assert(g_PartyGatherActive == 0);

    /* 4. Oversized party_size > 3: stops before members[3] without OOB. */
    reset_gather(4);
    g_PartyGatherMemberIndex = 1;
    g_Game.members[0].pos.x.fixed = 0x20000;
    Game_GatherStepFollow();
    assert((g_Game.members[1].header.flags & 0x40) == 0);
    assert((g_Game.members[2].header.flags & 0x40) == 0);
    assert(g_PartyGatherMemberIndex == 3);
    assert(s_palette_clear_calls == 0);

    /* 5. Corrupted counter >= 16: breaks before shift UB. */
    reset_gather(3);
    g_PartyGatherMemberIndex = 16;
    g_Game.members[0].pos.x.fixed = 0x20000;
    Game_GatherStepFollow();
    assert(g_PartyGatherMemberIndex == 16);
    assert((g_Game.members[1].header.flags & 0x40) != 0);

    reset_gather(3);
    g_PartyGatherMemberIndex = 255;
    g_Game.members[0].pos.x.fixed = 0x20000;
    Game_GatherStepFollow();
    assert(g_PartyGatherMemberIndex == 255);
    return 0;
}
"""


def _build_and_run(
    tmp_path: Path, name: str, harness: str, src_rel: str, extra_flags: list[str]
) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path)
    prelude = tmp_path / "scratch.h"
    prelude.write_text(
        "extern __UINTPTR_TYPE__ TestAddress(unsigned long);\n#define PSX_ADDR(address) TestAddress(address)\n",
        encoding="utf-8",
    )
    src = tmp_path / f"{name}.c"
    src.write_text(harness, encoding="utf-8")
    exe = tmp_path / name
    cmd = [
        "gcc",
        "-std=gnu89",
        "-O3",
        "-fno-strict-aliasing",
        "-Werror=stringop-overflow",
        "-DTARGET_PSX=0",
        "-D_LANGUAGE_C",
        "-DLANGUAGE_C",
        "-funsigned-char",
        "-ffunction-sections",
        "-fdata-sections",
        "-Wl,--gc-sections",
        *extra_flags,
        "-Isrc",
        "-Iinclude",
        "-isystem",
        str(sdk),
        "-include",
        str(prelude),
        src_rel,
        str(src),
        "-o",
        str(exe),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([str(exe)], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stdout + run.stderr


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
@pytest.mark.parametrize(
    "extra_flags",
    [
        [],
        ["-fsanitize=undefined", "-fno-sanitize-recover=bounds,shift"],
    ],
)
def test_party_and_gather_bounds_o3(tmp_path: Path, extra_flags: list[str]) -> None:
    _build_and_run(
        tmp_path,
        "party",
        PARTY_HARNESS,
        "src/engine/party/party/party_join.c",
        extra_flags,
    )
    _build_and_run(
        tmp_path,
        "gather",
        GATHER_HARNESS,
        "src/engine/state/battle/game_battle_start.c",
        extra_flags,
    )
