/* magic068: one source file; the bytes show no boundary inside this image. */
#include "magic068_03.h"

#include "overlays/bmagic/shared/BMagic_UpdateTaskSteps.inc.c"

static void BMagic_ForetellDrawTiles(void);

/* func_801EEC88 */
MATCH void BMagic_ForetellStart(void) {
    u32          slot;
    PartyMember* task;

    SELF(PartyMember)->facing          = g_BattleEffectBattler->facing;
    SELF(PartyMember)->pos.x.fixed     = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed     = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed     = g_BattleEffectBattler->pos.z.fixed;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 28) & BYTE_MASK;
    task                               = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].target.party = task;
    SELF(PartyMember)->param.timer     = 1;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EED50 */
MATCH void BMagic_ForetellRead(void) {
    s32 i;
    s32 percent;
    s32 adjust;
    s16 score;
    s16 party_count;
    s16 party_levels;
    s16 enemy_count;
    s16 enemy_levels;
    s16 level_gap;

    adjust = 0;
    score  = 0;
    if (SELF(PartyMember)->param.timer == 0) {
        party_count  = 0;
        party_levels = 0;
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            if (g_Game.members[i].header.flags) {
                if (g_Game.members[i].chr.status & STATUS_KO) {
                    score -= 24;
                } else {
                    percent = g_Game.members[i].chr.hp * PERCENT_FULL / g_Game.members[i].chr.stats.max_hp;
                    party_count++;
                    party_levels += g_Game.members[i].chr.level;
                    if (percent == 0) {
                        adjust = -24;
                    }
                    if (percent > 0) {
                        adjust = -21;
                    }
                    if (percent > 10) {
                        adjust = -18;
                    }
                    if (percent > 20) {
                        adjust = -15;
                    }
                    if (percent > 30) {
                        adjust = -12;
                    }
                    if (percent > 40) {
                        adjust = -9;
                    }
                    if (percent > 50) {
                        adjust = -6;
                    }
                    if (percent > 60) {
                        adjust = -3;
                    }
                    if (percent > 70) {
                        adjust = 0;
                    }
                    score += adjust;
                }
            }
        }
        enemy_count  = 0;
        enemy_levels = 0;
        for (i = 0; i < 8; i++) {
            if (Battle_SlotIsBlocked((u8)(i + 3)) == 0) {
                percent = g_BattleEnemyBattlers[i].hp * PERCENT_FULL / g_BattleEnemyBattlers[i].stats.max_hp;
                enemy_count++;
                enemy_levels += g_BattleEnemyBattlers[i].level;
                if (percent == 0) {
                    adjust = 24;
                }
                if (percent > 0) {
                    adjust = 21;
                }
                if (percent > 10) {
                    adjust = 18;
                }
                if (percent > 20) {
                    adjust = 15;
                }
                if (percent > 30) {
                    adjust = 12;
                }
                if (percent > 40) {
                    adjust = 9;
                }
                if (percent > 50) {
                    adjust = 8;
                }
                if (percent > 60) {
                    adjust = 3;
                }
                if (percent > 70) {
                    adjust = 0;
                }
                score += adjust;
            }
        }
        score += (g_Battle.enemy_count - enemy_count) * 8;
        level_gap = party_levels / party_count - enemy_levels / enemy_count;
        adjust    = 130;
        if (level_gap < 21) {
            adjust = 120;
        }
        if (level_gap < 16) {
            adjust = 110;
        }
        if (level_gap < 11) {
            adjust = 100;
        }
        if (level_gap < 8) {
            adjust = 95;
        }
        if (level_gap < 6) {
            adjust = 90;
        }
        if (level_gap < 4) {
            adjust = 85;
        }
        if (level_gap < 2) {
            adjust = 80;
        }
        if (level_gap < 0) {
            adjust = 70;
        }
        if (level_gap < -2) {
            adjust = 60;
        }
        if (level_gap < -4) {
            adjust = 45;
        }
        if (level_gap < -6) {
            adjust = 30;
        }
        if (level_gap < -9) {
            adjust = 20;
        }
        if (level_gap < -14) {
            adjust = 10;
        }
        if (level_gap < -19) {
            adjust = 5;
        }
        score += adjust;
        score += g_BMagicForetellBiases[FORETELL_EVEN_INDEX + (party_count - enemy_count)];
        CLAMP_MIN(score, 0);
        if (score > 100) {
            score = 100;
        }
        if (score > 90 && score <= 100) {
            Battle_AddMessage(1, 60, UI_MessageGetText(0x3C));
        }
        if (score > 70 && score <= 90) {
            Battle_AddMessage(1, 60, UI_MessageGetText(0x3D));
        }
        if (score > 50 && score <= 70) {
            Battle_AddMessage(1, 60, UI_MessageGetText(0x3E));
        }
        if (score > 30 && score <= 50) {
            Battle_AddMessage(1, 60, UI_MessageGetText(0x3F));
        }
        if (score <= 30) {
            Battle_AddMessage(1, 60, UI_MessageGetText(0x40));
        }
        for (i = 0; i < 8; i++) {
            if (Battle_SlotIsBlocked((u8)(i + 3)) == 0) {
                if (g_BattleEnemyBattlers[i].stats.resistances[RES_INDEX_FIRE] < 2) {
                    SELF(PartyMember)->param.timer |= 1;
                }
                if (g_BattleEnemyBattlers[i].stats.resistances[RES_INDEX_FROST] < 2) {
                    SELF(PartyMember)->param.timer |= 2;
                }
                if (g_BattleEnemyBattlers[i].stats.resistances[RES_INDEX_ELECTRIC] < 2) {
                    SELF(PartyMember)->param.timer |= 4;
                }
                if (g_BattleEnemyBattlers[i].stats.resistances[RES_INDEX_WIND] < 2) {
                    SELF(PartyMember)->param.timer |= 8;
                }
                if (g_BattleEnemyBattlers[i].stats.resistances[RES_INDEX_EARTH] < 2) {
                    SELF(PartyMember)->param.timer |= 0x10;
                }
                if (g_BattleEnemyBattlers[i].stats.resistances[RES_INDEX_HOLY] < 4) {
                    SELF(PartyMember)->param.timer |= 0x20;
                }
            }
        }
        SELF(PartyMember)->arg.count = 22;
        SELF(PartyMember)->timer     = 4;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF44C */
MATCH void BMagic_ForetellReadWait(void) {
    u8 timer;

    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 0) {
        SELF(PartyMember)->timer       = 62;
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* func_801EF4A8 */
MATCH void BMagic_ForetellShow(void) {
    BMagic_ForetellDrawTiles();
    if (g_PadStates[0].pressed != 0) {
        SELF(PartyMember)->header.mode = 4;
    }
}

/* func_801EF4EC */
MATCH void BMagic_ForetellEnd(void) {
    s8 val;

    if (D_801EC2E4 == 0) {
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
        return;
    }
    val = SELF(PartyMember)->arg.count;
    if (val > 0) {
        SELF(PartyMember)->arg.count = val - 8;
        BMagic_ForetellDrawTiles();
    }
}

/* func_801EF55C */
MATCH static void BMagic_ForetellDrawTiles(void) {
    TILE* prim;
    s32   tpage;
    s32   i;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_TOP, tpage);
    g_ScratchPad.cells.words[0] = 0xE8;
    g_ScratchPad.cells.words[1] = SELF(PartyMember)->arg.count;
    for (i = 0; i < 6; i++) {
        if ((SELF(PartyMember)->param.timer >> i) & 1) {
            prim = (TILE*)g_GfxPrimCursor;
            SetTile(prim);
            setXY0(prim, g_ScratchPad.cells.words[0], g_ScratchPad.cells.words[1]);
            g_ScratchPad.cells.words[0] += 10;
            setWH(prim, 8, 12);
            setRGB0(prim, g_BMagicForetellElementColors[i][0], g_BMagicForetellElementColors[i][1],
                    g_BMagicForetellElementColors[i][2]);
            GFX_AddPrim(GFX_LAYER_TOP, sizeof(TILE));
        }
    }
    if (SELF(PartyMember)->param.timer == 0) {
        prim = (TILE*)g_GfxPrimCursor;
        SetTile(prim);
        setXY0(prim, g_ScratchPad.cells.words[0], g_ScratchPad.cells.words[1]);
        setWH(prim, 8, 12);
        setRGB0(prim, 0x60, 0x60, 0x60);
        GFX_AddPrim(GFX_LAYER_TOP, sizeof(TILE));
    }
}

/* func_801EF73C */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_ForetellOrbDraw(void);

/* func_801EF780 */
MATCH void BMagic_ForetellOrbUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicForetellOrbStepHandlers, step, g_Self);
}

/* func_801EF7C4 */
MATCH void BMagic_ForetellOrbStart(void) {
    SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + 0x02000000;
    Battle_ProjectRange();
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0xF;
    SELF(PartyMember)->timer       = 3;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF884 */
MATCH void BMagic_ForetellOrbGrow(void) {
    u8 count;

    BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_ForetellOrbDraw);
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->arg.count = 0xF;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF908 */
MATCH void BMagic_ForetellOrbCount(void) {
    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->arg.count = 0xF;
        if (--SELF(PartyMember)->timer != 0) {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
            SELF(PartyMember)->header.step -= 1;
        } else {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
            SELF(PartyMember)->param.timer = 12;
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* func_801EF9D0 */
MATCH void BMagic_ForetellOrbEnd(void) {
    u8 timer;

    BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_ForetellOrbDraw);
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        BMAGIC_TICK_EFFECT_WORK();
        Effect_Reset();
    }
}

/* func_801EFA48 */
MATCH static void BMagic_ForetellOrbDraw(void) {
    POLY_FT4* prim;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_FOREGROUND, tpage);
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    setXY4(prim, SELF(PartyMember)->screen_x.value - 12, SELF(PartyMember)->screen_y.value - 12,
           SELF(PartyMember)->screen_x.value + 12, SELF(PartyMember)->screen_y.value - 12,
           SELF(PartyMember)->screen_x.value - 12, SELF(PartyMember)->screen_y.value + 12,
           SELF(PartyMember)->screen_x.value + 12, SELF(PartyMember)->screen_y.value + 12);
    PSX_SET_NEUTRAL_RGB(prim);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    prim->clut  = GetClut(0, 480);
    setUV4(prim, SELF(PartyMember)->param.timer, 36, SELF(PartyMember)->param.timer + 11, 36,
           SELF(PartyMember)->param.timer, 46, SELF(PartyMember)->param.timer + 11, 46);
    GFX_AddPrim(BMAGIC_LAYER_FOREGROUND, sizeof(POLY_FT4));
}

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"
