"""Exercise native zero-count and multi-target bounds guards in battle target pickers."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HARNESS_OVERLAY15 = """\
#include <assert.h>
#include "overlays/battle/battle/15/battle_actions.c"

static unsigned int s_blocked_mask;
static int s_rng_calls;
static int s_rng_value;

int rand(void) {
    s_rng_calls++;
    return s_rng_value;
}

u8 Battle_SlotIsBlocked(u32 slot) {
    return (u8)((s_blocked_mask & (1u << slot)) != 0u);
}

BattleState g_Battle;
GameState g_Game;
volatile Ability g_Abilities[ABILITY_COUNT];
u16 D_800B50EC[2][7];
Weapon g_Weapons[WEAPON_COUNT];

u32 Battle_TargetNext(u32 slot) { return slot; }
void Battle_PickTopLevelEnemy(void) {}
u32 Item_GetFlags(u32 cat, u32 id) { (void)cat; (void)id; return 0; }
void SND_SEPlay(u16 id) { (void)id; }

int main(void) {
    /* 1. Battle_PickRandomTarget: all other enemies blocked -> GAME_NONE, 0 RNG calls. */
    s_blocked_mask = 0x7FFu;
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == GAME_NONE && s_rng_calls == 0);

    s_blocked_mask = 0x7FFu & ~(1u << 3);
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == GAME_NONE && s_rng_calls == 0);

    s_blocked_mask = 0x7FFu & ~((1u << 4) | (1u << 6));
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == 4 && s_rng_calls == 1);
    s_rng_value = 1;
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == 6 && s_rng_calls == 1);

    /* 2. Battle_PickRandomPartySlot: all other party slots blocked -> excluded_slot, 0 RNG calls. */
    s_blocked_mask = 0x7FFu;
    s_rng_calls = 0;
    assert(Battle_PickRandomPartySlot(1) == 1 && s_rng_calls == 0);

    s_blocked_mask = 0x7FFu & ~(1u << 1);
    s_rng_calls = 0;
    assert(Battle_PickRandomPartySlot(1) == 1 && s_rng_calls == 0);

    s_blocked_mask = 0x7FFu & ~((1u << 0) | (1u << 2));
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickRandomPartySlot(1) == 0 && s_rng_calls == 1);
    s_rng_value = 1;
    s_rng_calls = 0;
    assert(Battle_PickRandomPartySlot(1) == 2 && s_rng_calls == 1);

    /* 3. Battle_PickRandomLivingSlot & Battle_PickRandomEnemySlot: zero count -> GAME_NONE. */
    s_blocked_mask = 0x7FFu;
    s_rng_calls = 0;
    assert(Battle_PickRandomLivingSlot() == GAME_NONE && s_rng_calls == 0);
    assert(Battle_PickRandomEnemySlot() == GAME_NONE && s_rng_calls == 0);

    s_blocked_mask = 0x7FFu & ~((1u << 1) | (1u << 5));
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickRandomLivingSlot() == 1 && s_rng_calls == 1);
    s_rng_calls = 0;
    assert(Battle_PickRandomEnemySlot() == 5 && s_rng_calls == 1);
    return 0;
}
"""

HARNESS_OVERLAY03 = """\
#include <assert.h>
#include "overlays/battle/battle/03/battle_ability_select.c"

static unsigned int s_blocked_mask;
static int s_rng_value;
static int s_effect_loads;
static int s_cancel_calls;
static u8 s_last_cancelled;

int rand(void) { return s_rng_value; }
u8 Battle_SlotIsBlocked(u32 slot) { return (u8)((s_blocked_mask & (1u << slot)) != 0u); }

BattleState g_Battle;
GameState g_Game;
EnemyBattler g_BattleEnemyBattlers[8];
volatile Ability g_Abilities[ABILITY_COUNT];
volatile u8 g_BattleRecallAbilities[32];
volatile u8 g_BattleMagicShuffleAbilities[32];
BattleAction s_action;
Offset2S8 g_BattlePanelOffsets[COMBATANT_COUNT][4];

void Battle_SetSlotPending(u32 slot) { g_Battle.pending_slot_flags |= (u16)(1u << slot); }
void Battle_ClearSlotPending(u32 slot) { g_Battle.pending_slot_flags &= (u16)~(1u << slot); }
void Battle_CancelTurn(u8 slot) { s_cancel_calls++; s_last_cancelled = slot; }
void Battle_LoadSelectionEffect(s32 id) { (void)id; s_effect_loads++; }

int main(void) {
    /* 1. Player caster opponent-only with no targets cancels cleanly and does not stall. */
    g_BattleActiveActor = &g_Game.members[0];
    g_Battle.action = &s_action;
    g_Battle.active_battler = 0;
    g_Battle.pending_slot_flags = 0;
    g_Battle.flags = 0x20;
    g_Battle.action_id = ABILITY_RECALL;
    g_Battle.phase.mode = BATTLE_MODE_TURNS;
    g_Battle.phase.step = 1;
    g_Battle.phase.sub_step = 1;
    g_Battle.ui_step = 1;
    g_BattleRecallAbilities[0] = 5;
    g_Abilities[5].targeting_flags = ABILITY_TARGET_FLAG_SELECT | ABILITY_TARGET_FLAG_OPPONENT;
    s_blocked_mask = 0x7FFu;
    s_rng_value = 0;
    s_effect_loads = 0;
    s_cancel_calls = 0;
    Battle_TurnAbilityLoad();
    assert(g_Battle.target_selector == GAME_NONE);
    assert(s_effect_loads == 0 && s_cancel_calls == 1 && s_last_cancelled == 0);
    assert(g_Battle.pending_slot_flags == 0);
    assert(g_BattleActiveActor->header.mode == 2 && g_BattleActiveActor->header.step == 0);
    assert(g_Battle.phase.mode == BATTLE_MODE_TURNS && g_Battle.phase.step == 0 &&
           g_Battle.phase.sub_step == 0 && g_Battle.ui_step == 0);
    /* Next tick does not re-enter load or stall. */
    Battle_TurnAbilityLoad();
    assert(s_effect_loads == 0 && s_cancel_calls == 1 && g_Battle.ui_step == 0);

    /* 2. Enemy caster opponent-only with no targets cancels cleanly. */
    g_BattleActiveActor = (PartyMember*)&g_BattleEnemyBattlers[0];
    g_Battle.active_battler = 3;
    g_Battle.pending_slot_flags = 0;
    g_Battle.flags = 0x20;
    g_Battle.action_id = ABILITY_RECALL;
    g_Battle.phase.step = 1;
    g_Battle.phase.sub_step = 1;
    g_Battle.ui_step = 1;
    s_effect_loads = 0;
    s_cancel_calls = 0;
    Battle_TurnAbilityLoad();
    assert(g_Battle.target_selector == GAME_NONE);
    assert(s_effect_loads == 0 && s_cancel_calls == 1 && s_last_cancelled == 3);
    assert(g_Battle.pending_slot_flags == 0);
    assert(g_BattleActiveActor->header.mode == 1 && g_BattleActiveActor->header.step == 0);
    assert(g_Battle.phase.step == 0 && g_Battle.phase.sub_step == 0 && g_Battle.ui_step == 0);

    /* 3. Multi-target masks (0x40/0x80/0xC0) skip OOB ENEMY_COMBATANT indexing. */
    g_BattleActiveActor = &g_Game.members[0];
    g_Battle.active_battler = 0;
    g_Battle.flags = 0x20;
    g_Battle.action_id = ABILITY_RECALL;
    g_Battle.ui_step = 1;
    g_Abilities[5].targeting_flags = ABILITY_TARGET_FLAG_ALL | ABILITY_TARGET_FLAG_OPPONENT;
    s_effect_loads = 0;
    Battle_TurnAbilityLoad();
    assert(g_Battle.target_selector == 0x40u);
    assert(s_effect_loads == 1 && g_Battle.ui_step == 2);

    g_Battle.flags = 0x20;
    g_Battle.action_id = ABILITY_RECALL;
    g_Battle.ui_step = 1;
    g_Abilities[5].targeting_flags = ABILITY_TARGET_FLAG_ALL | ABILITY_TARGET_FLAG_BOTH_SIDES;
    s_effect_loads = 0;
    Battle_TurnAbilityLoad();
    assert(g_Battle.target_selector == 0xC0u);
    assert(s_effect_loads == 1 && g_Battle.ui_step == 2);
    return 0;
}
"""


def _build_and_run(tmp_path: Path, name: str, source: str) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / f"sdk-{name}")
    harness = tmp_path / f"{name}.c"
    harness.write_text(source)
    exe = tmp_path / name
    cmd = [
        "gcc",
        "-std=gnu89",
        "-DTARGET_PSX=0",
        "-D_LANGUAGE_C",
        "-DLANGUAGE_C",
        "-funsigned-char",
        "-ffunction-sections",
        "-fdata-sections",
        "-Wl,--gc-sections",
        "-fsanitize=bounds",
        "-fno-sanitize-recover=bounds",
        "-Isrc",
        "-Iinclude",
        "-isystem",
        str(sdk),
        "src/overlays/battle/battle/15/battle_hit_results.c",
        str(harness),
        "-o",
        str(exe),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([exe], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stderr


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
def test_battle_random_target_zero_count_guards(tmp_path: Path) -> None:
    _build_and_run(tmp_path, "overlay15", HARNESS_OVERLAY15)
    _build_and_run(tmp_path, "overlay03", HARNESS_OVERLAY03)
