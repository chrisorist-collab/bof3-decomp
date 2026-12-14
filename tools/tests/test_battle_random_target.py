"""Exercise native zero-count guards in random battle target pickers."""

from __future__ import annotations

import shutil
import subprocess
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

HARNESS = """\
#include <assert.h>
#include "overlays/battle/battle/15/battle_15.h"
#include "overlays/battle/battle/Battle_PickRandomTarget.h"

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

int main(void) {
    /* 1. Battle_PickRandomTarget: all other enemies blocked -> GAME_NONE, 0 RNG calls. */
    s_blocked_mask = 0x7FFu;
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == GAME_NONE && s_rng_calls == 0);

    /* Only excluded slot 3 is unblocked -> still 0 eligible targets -> GAME_NONE. */
    s_blocked_mask = 0x7FFu & ~(1u << 3);
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == GAME_NONE && s_rng_calls == 0);

    /* Slots 4 and 6 unblocked -> picks among {4, 6} with 1 RNG call. */
    s_blocked_mask = 0x7FFu & ~((1u << 4) | (1u << 6));
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == 4 && s_rng_calls == 1);
    s_rng_value = 1;
    s_rng_calls = 0;
    assert(Battle_PickRandomTarget(3) == 6 && s_rng_calls == 1);

    /* 2. Battle_PickRandomLivingSlot & Battle_PickRandomEnemySlot: zero count -> active_battler. */
    g_Battle.active_battler = 2;
    s_blocked_mask = 0x7FFu;
    s_rng_calls = 0;
    assert(Battle_PickRandomLivingSlot() == 2 && s_rng_calls == 0);
    assert(Battle_PickRandomEnemySlot() == 2 && s_rng_calls == 0);

    /* Valid living party slot 1 and enemy slot 5. */
    s_blocked_mask = 0x7FFu & ~((1u << 1) | (1u << 5));
    s_rng_value = 0;
    s_rng_calls = 0;
    assert(Battle_PickRandomLivingSlot() == 1 && s_rng_calls == 1);
    s_rng_calls = 0;
    assert(Battle_PickRandomEnemySlot() == 5 && s_rng_calls == 1);
    return 0;
}
"""


@pytest.mark.skipif(shutil.which("gcc") is None, reason="no host GCC")
def test_battle_random_target_zero_count_guards(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path)
    harness = tmp_path / "harness.c"
    harness.write_text(HARNESS)
    exe = tmp_path / "random-target"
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
