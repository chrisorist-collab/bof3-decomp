"""Exercise native Battle_PickFormationTarget bounds and zero-total guards (D409)."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HARNESS = """\
#include <assert.h>
#include "overlays/battle/battle/03/battle_enemy_ai.c"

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

GameState g_Game;
volatile Ability g_Abilities[ABILITY_COUNT];
BattleState g_Battle;
SaveData g_SaveData;
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];
u8 g_BattleAIActionSlots[36];
EnemyBattler* g_BattleCurrentEnemy;
u8 Battle_CheckInfluenceTarget(u8 slot) { (void)slot; return 1; }
BattlePartialTargetWeights s_BattlePartialPartyTargetWeights[BATTLE_PARTIAL_FORMATION_COUNT] = {
    {{0x09, 0x07}},
    {{0x0C, 0x04}},
    {{0x08, 0x08}},
};
u8 s_BattleFullPartyTargetWeights[6][3] = {
    {0x06, 0x06, 0x04},
    {0x0A, 0x03, 0x03},
    {0x06, 0x05, 0x05},
    {0x08, 0x05, 0x03},
    {0x06, 0x06, 0x04},
    {0x08, 0x05, 0x03},
};

int main(void) {
    int r;

    /* 1. All-blocked zero totals on both 2-member and 3-member return GAME_NONE and cancel at caller. */
    g_Battle.flags = 0;
    g_Battle.living_enemy_count = 1;
    g_BattleEnemyBattlers[0].choice_ai = 0;
    g_BattleAIActionSlots[0] = 0; /* BATTLE_AI_ACTION_ATTACK */
    g_BattleEnemyBattlers[0].event_flags = 0;
    g_BattleEnemyBattlers[0].status = 0;
    g_BattleEnemyBattlers[0].turn.action_flags.value = 0;

    g_Battle.party_count = 2;
    s_blocked_mask = 0x3u;
    for (r = 0; r < 5; r++) {
        g_SaveData.party.formation = (u8)r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == GAME_NONE);
        assert(s_rng_calls == 0);
        g_Battle.target_selector = 0;
        Battle_ChooseEnemyAction(0);
        assert(g_Battle.target_selector == GAME_NONE);
        assert(g_Battle.action_type == BATTLE_ACTION_NONE);
        assert(g_BattleEnemyBattlers[0].turn.command.type == BATTLE_COMMAND_EXAMINE);
    }

    g_Battle.party_count = 3;
    s_blocked_mask = 0x7u;
    for (r = 0; r < 8; r++) {
        g_SaveData.party.formation = (u8)r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == GAME_NONE);
        assert(s_rng_calls == 0);
        g_Battle.target_selector = 0;
        Battle_ChooseEnemyAction(0);
        assert(g_Battle.target_selector == GAME_NONE);
        assert(g_Battle.action_type == BATTLE_ACTION_NONE);
        assert(g_BattleEnemyBattlers[0].turn.command.type == BATTLE_COMMAND_EXAMINE);
    }

    /* 2. 2-member Chain formation (formation 3, OOB for 3x2 table): only living slots picked. */
    g_Battle.party_count = 2;
    g_SaveData.party.formation = 3;
    s_blocked_mask = 0x0u;
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickFormationTarget() == 0 && s_rng_calls == 1);
    s_rng_value = 1;
    s_rng_calls = 0;
    assert(Battle_PickFormationTarget() == 1 && s_rng_calls == 1);

    /* Only slot 1 alive when slot 0 blocked. */
    s_blocked_mask = 0x1u;
    for (r = 0; r < 4; r++) {
        s_rng_value = r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == 1 && s_rng_calls == 1);
    }
    /* Only slot 0 alive when slot 1 blocked. */
    s_blocked_mask = 0x2u;
    for (r = 0; r < 4; r++) {
        s_rng_value = r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == 0 && s_rng_calls == 1);
    }

    /* 3. 3-member OOB formation (6): only living slots when one or two blocked. */
    g_Battle.party_count = 3;
    g_SaveData.party.formation = 6;
    s_blocked_mask = 0x2u; /* slots 0 and 2 alive */
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickFormationTarget() == 0 && s_rng_calls == 1);
    s_rng_value = 1;
    s_rng_calls = 0;
    assert(Battle_PickFormationTarget() == 2 && s_rng_calls == 1);

    /* 4. Valid formations preserve exact retail weights and 1 RNG call per pick. */
    g_Battle.party_count = 2;
    g_SaveData.party.formation = 0; /* weights {9, 7}, total 16 */
    s_blocked_mask = 0x0u;
    for (r = 0; r < 16; r++) {
        s_rng_value = r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == (r < 9 ? 0 : 1));
        assert(s_rng_calls == 1);
    }

    g_Battle.party_count = 3;
    g_SaveData.party.formation = 1; /* weights {10, 3, 3}, total 16 */
    s_blocked_mask = 0x0u;
    for (r = 0; r < 16; r++) {
        s_rng_value = r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == (r < 10 ? 0 : (r < 13 ? 1 : 2)));
        assert(s_rng_calls == 1);
    }

    /* Valid 3-member with middle slot blocked: weights {10, -, 3}, total 13. */
    s_blocked_mask = 0x2u;
    for (r = 0; r < 13; r++) {
        s_rng_value = r;
        s_rng_calls = 0;
        assert(Battle_PickFormationTarget() == (r < 10 ? 0 : 2));
        assert(s_rng_calls == 1);
    }
    return 0;
}
"""


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
def test_battle_pick_formation_target_bounds(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path)
    harness = tmp_path / "harness.c"
    harness.write_text(HARNESS)
    exe = tmp_path / "formation-target"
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
        str(harness),
        "-o",
        str(exe),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([exe], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stderr
