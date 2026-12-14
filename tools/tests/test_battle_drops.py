"""Exercise native Battle_RollEnemyDrops bounds under unsanitized and UBSan GCC -O3."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HARNESS = """\
#include <assert.h>
#include <string.h>
#include "overlays/battle/battle/03/battle_enemy_events.c"

static int s_rng_calls;

int rand(void) {
    s_rng_calls++;
    return 0;
}

BattleState g_Battle;
GameState g_Game;
EnemyBattler* g_BattleCurrentEnemy;
DropChances g_BattleDropChances = {{0, 255, 255, 255, 255, 255, 255, 255}};

static void SeedDrops(u8 count) {
    u8 k;
    memset(&g_Battle.outcome, 0, sizeof(g_Battle.outcome));
    g_Battle.outcome.drop_count = count;
    for (k = 0; k < count && k < 16; k++) {
        g_Battle.outcome.drops.items[k] = (u16)(100 + k);
        g_Battle.outcome.drops.item_counts[k] = 1;
    }
}

int main(void) {
    EnemyBattler enemy;
    memset(&enemy, 0, sizeof(enemy));
    g_BattleCurrentEnemy = &enemy;

    /* 1. 14 -> 15: new item writes slot 14, advances drop_count to 15. */
    SeedDrops(14);
    enemy.drops[0].item = 200;
    enemy.drops[0].rate = 1;
    enemy.drops[1].item = 0;
    s_rng_calls = 0;
    Battle_RollEnemyDrops();
    assert(s_rng_calls == 1);
    assert(g_Battle.outcome.drop_count == 15);
    assert(g_Battle.outcome.drops.items[14] == 200 && g_Battle.outcome.drops.item_counts[14] == 1);
    assert(enemy.drops[0].item == 0);

    /* 2. At 15: duplicate in slots 0..14 stacks, new item writes unlisted slot 15, count stays 15. */
    SeedDrops(15);
    enemy.drops[0].item = 105; /* duplicate of slot 5 */
    enemy.drops[0].rate = 1;
    enemy.drops[1].item = 201; /* new item -> unlisted slot 15 */
    enemy.drops[1].rate = 1;
    s_rng_calls = 0;
    Battle_RollEnemyDrops();
    assert(s_rng_calls == 2);
    assert(g_Battle.outcome.drop_count == 15);
    assert(g_Battle.outcome.drops.item_counts[5] == 2);
    assert(g_Battle.outcome.drops.items[15] == 201 && g_Battle.outcome.drops.item_counts[15] == 1);
    assert(enemy.drops[0].item == 0 && enemy.drops[1].item == 0);

    /* 3. Invalid drop_count 16 and 255 with drops: clamped to 15 before scan/write, RNG preserved. */
    SeedDrops(16);
    g_Battle.outcome.drop_count = 16;
    enemy.drops[0].item = 202;
    enemy.drops[0].rate = 1;
    enemy.drops[1].item = 0;
    s_rng_calls = 0;
    Battle_RollEnemyDrops();
    assert(s_rng_calls == 1 && g_Battle.outcome.drop_count == 15);
    assert(g_Battle.outcome.drops.items[15] == 202 && g_Battle.outcome.drops.item_counts[15] == 1);
    assert(enemy.drops[0].item == 0);

    /* 4. Invalid drop_count 255 with NO drops: still normalized to 15 for victory/levelup safety. */
    SeedDrops(16);
    g_Battle.outcome.drop_count = 255;
    enemy.drops[0].item = 0;
    enemy.drops[1].item = 0;
    s_rng_calls = 0;
    Battle_RollEnemyDrops();
    assert(s_rng_calls == 0 && g_Battle.outcome.drop_count == 15);
    return 0;
}
"""


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
@pytest.mark.parametrize(
    "extra_flags", [[], ["-fsanitize=bounds", "-fno-sanitize-recover=bounds"]]
)
def test_battle_roll_enemy_drops_o3_bounds(
    tmp_path: Path, extra_flags: list[str]
) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path)
    harness = tmp_path / "harness.c"
    harness.write_text(HARNESS)
    exe = tmp_path / "battle-drops"
    cmd = [
        "gcc",
        "-std=gnu89",
        "-O3",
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
        str(harness),
        "-o",
        str(exe),
    ]
    build = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, check=False)
    assert build.returncode == 0, build.stderr
    run = subprocess.run([exe], capture_output=True, text=True, check=False)
    assert run.returncode == 0, run.stderr
