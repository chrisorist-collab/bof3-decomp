"""Exercise both selection effects through all four native modes."""

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

from bof3.core.paths import ROOT
from build.native import emit_host_psyq_headers

BATTLE = ROOT / "src/overlays/battle/battle/15"
PROBE = """\
#include "game.h"
#undef g_ScratchPad
static ScratchPad g_ScratchPad;
#include "overlays/battle/battle/15/battle_selection_effects.c"

GameState g_Game;
EnemyBattler g_BattleEnemyBattlers[BATTLE_ENEMY_SLOT_COUNT];
PartyMember* g_BattleEffectBattler;
u8* g_GfxPrimCursor;
void Battle_ProjectRange(void) {}
void Effect_Reset(void) {}
void SetDrawMode(DR_MODE* p, int a, int b, int c, RECT* r) {}
void SetPolyFT4(POLY_FT4* p) {}
int GetGraphType(void) { return 0; }
u16 GetClut(int x, int y) { return 0; }
void Battle_CommandGridIconStart(void) {}
void Battle_CommandGridIconUpdate(void) {}
void Battle_EndEffect_800ADF9C(void) {}
u16 GetTPage(int a, int b, int c, int d) { return 0; }
void GFX_AddPrim(u32 layer, u32 size) {}

static int check(Callback run, int x) {
    PartyMember work = {0};
    SELF_SET(&work);
    work.arg.count = 1;
    run();
    if (work.header.mode != 1 || work.pos.x.fixed != x) return 1;
    work.arg.count = 11;
    run();
    if (work.header.mode != 2) return 2;
    work.arg.count = 15;
    run();
    if (work.header.mode != 3) return 3;
    work.arg.count = 27;
    g_BattleEffectBattler->param.timer = 1;
    run();
    return g_BattleEffectBattler->param.timer != 0 ? 4 : 0;
}

int main(void) {
    PartyMember source = {0};
    g_BattleEffectBattler = &source;
    source.pos.x.fixed = 123;
    g_Game.members[0].pos.x.fixed = 456;
    return check(Battle_UpdateStatPopup, 123) | (check(Battle_UpdateSlotStatPopup, 456) << 4);
}
"""


@pytest.mark.skipif(
    sys.platform != "linux" or not shutil.which("gcc"),
    reason="requires GCC and ELF section GC",
)
def test_selection_effect_modes(tmp_path: Path) -> None:
    sdk = emit_host_psyq_headers(ROOT, tmp_path / "psyq")
    binary = tmp_path / "selection"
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
            BATTLE / "battle_effect_dispatch.c",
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
