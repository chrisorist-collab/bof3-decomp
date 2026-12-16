"""Exercise the formation and spell callers against the native stat implementation."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

BATTLE = ROOT / "src/overlays/battle/battle/15"
PROBE = """\
#include "overlays/battle/battle/15/battle_15.h"

GameState g_Game;
BattleState g_Battle;
SaveData g_SaveData;
Stats g_BattleCalcStats[2];
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];
const u8 g_CharSlot[12];

u8 Battle_SlotIsBlocked(u32 slot) { return slot == 1; }
s16 Battle_CalcDamage(u8 slot, u8 target, u16 element) {
    return g_BattleCalcStats[1].power;
}

int main(void) {
    BattleTurn turn = {0};
    Stats* stats = &g_Game.members[0].chr.base;
    Stats* target = &g_BattleCalcStats[1];
    stats->power = 100;
    stats->defense = 96;
    g_SaveData.party.formation = PARTY_FORMATION_ATTACK;
    Battle_ApplyFormationStats();
    if (stats->power != 150 || stats->defense != 72) return 1;

    g_Battle.party_count = 2;
    stats->agility = 120;
    g_SaveData.party.formation = PARTY_FORMATION_DEFENSE;
    Battle_ApplyFormationStats();
    if (stats->agility != 90) return 2;
    g_SaveData.party.formation = PARTY_FORMATION_CHAIN;
    Battle_ApplyFormationStats();
    if (stats->defense != 36) return 3;

    stats->intelligence = 64;
    g_Game.members[1].chr.base.intelligence = 80;
    g_Game.members[2].chr.base.intelligence = 88;
    g_SaveData.party.formation = PARTY_FORMATION_MAGIC;
    Battle_ApplyFormationStats();
    if (stats->intelligence != 48 || g_Game.members[1].chr.base.intelligence != 60 ||
        g_Game.members[2].chr.base.intelligence != 132) return 4;

    g_Battle.target_record = &turn;
    g_SaveData.characters[0].base.power = 12;
    target->power = 99;
    target->defense = 40;
    target->agility = 18;
    Battle_CastCharge();
    if (turn.hp_change != 52 || target->accuracy != 39) return 5;
    target->agility = 180;
    Battle_CastFlyingKick();
    if (turn.hp_change != 192 || target->accuracy != 100) return 6;
    if (target->defense != 40 || target->agility != 180) return 7;

    Char_AddStat(&stats->power, 0x8001);
    if (stats->power != 0) return 8;
    return 0;
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_native_stat_calls(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    binary = tmp_path / "stats"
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
            BATTLE / "battle_party_rescale.c",
            BATTLE / "battle_spell_effects.c",
            "src/engine/party/character/char_stats_add.c",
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
