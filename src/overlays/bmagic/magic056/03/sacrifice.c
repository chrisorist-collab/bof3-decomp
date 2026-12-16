/* magic056: one source file; the bytes show no boundary inside this image. */
#include "magic056_03.h"

#define BMAGIC_SACRIFICE_DOME_STEP_COUNT   3
#define BMAGIC_SACRIFICE_SHADOW_STEP_COUNT 4

typedef StepHandlers9 BMagicSacrificeCloneStepHandlers;

static const BMagicSacrificeCloneStepHandlers s_BMagicSacrificeCloneStepHandlers;
static Callback                               s_BMagicSacrificeDomeStepHandlers[BMAGIC_SACRIFICE_DOME_STEP_COUNT];
static Callback                               s_BMagicSacrificeShadowStepHandlers[BMAGIC_SACRIFICE_SHADOW_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* Starts the effect: centres the camera, queues a copy of the acting battler as effect 0x55 in mode 3, sets STP on colours 1 to 15 of the first two palettes of work row 26 and clears their colour 0, then fills bytes 0x24, 0x27 and 0x28 of the effect from the effect battler and marks the battler busy. */
/* func_801EEC94 */
MATCH void BMagic_SacrificeInit(void) {
    PartyMember* work;
    u16*         dest;
    u16*         src;
    u32          i;
    u32          index;
    u8           active;
    Battler*     slot;
    Battler*     image;
    u32          enemy;
    PartyMember* member;

    Battle_CenterCamera();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(8, 0);
    index  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SACRIFICE) & BYTE_MASK;
    active = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(active)) {
        slot   = (Battler*)&g_BattleEffects[index];
        member = &g_Game.members[active];
        *slot  = *(Battler*)member;
    } else {
        slot  = (Battler*)&g_BattleEffects[index];
        enemy = active - BATTLE_PARTY_CHARACTERS_COUNT;
        image = (Battler*)&g_BattleEnemyBattlers[enemy];
        *slot = *image;
    }
    work                                = SELF(PartyMember);
    g_BattleEffects[index].header.mode  = BMAGIC_SACRIFICE_EFFECT_CLONE;
    g_BattleEffects[index].slot_mode    = 1;
    g_BattleEffects[index].header.step  = 0;
    g_BattleEffects[index].effect_type  = BMAGIC_EFFECT_SACRIFICE;
    g_BattleEffects[index].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
    for (i = 1; i < 16; i++) {
        dest[i]      = src[i] | PSX_COLOR_STP_BIT;
        dest[i + 16] = src[i + 16] | PSX_COLOR_STP_BIT;
    }
    *g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW]    = 0;
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][16] = 0;
    g_GfxPalettePending                              = 1;
    SELF(PartyMember)->clut_select                   = Battle_CopyCellPalette(g_BattleEffectBattler);
    SELF(PartyMember)->palette_8bit                  = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->active_flags                  = g_BattleEffectBattler->active_flags;
    Battle_SetCellPaletteStp(SELF(PartyMember));
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
}

/* func_801EEF3C */
MATCH void BMagic_SacrificeEnd(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        Battle_CopyPalette();
        Battle_SelectActiveBattlerScript(0x1C, 0);
        Battle_MarkDamaged(g_Battle.target_selector);
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            g_Game.members[g_Battle.active_battler].header.mode = 6;
            g_Game.members[g_Battle.active_battler].header.step = 4;
            g_Game.members[g_Battle.active_battler].chr.hp      = 0;
            g_Game.members[g_Battle.active_battler].chr.status  = STATUS_KO;
            GFX_PaletteFreeFadeTarget(&g_Game.members[g_Battle.active_battler]);
        } else {
            ENEMY_COMBATANT(g_Battle.active_battler).header.mode = 6;
            ENEMY_COMBATANT(g_Battle.active_battler).header.step = 4;
            ENEMY_COMBATANT(g_Battle.active_battler).hp          = 0;
            ENEMY_COMBATANT(g_Battle.active_battler).status      = STATUS_KO;
            GFX_PaletteFreeFadeTarget(&ENEMY_COMBATANT(g_Battle.active_battler));
        }
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

/* func_801EF1B0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_SacrificeDrawDome(void);
static void BMagic_SacrificeDrawShadow(void);

/* func_801EF1F4 */
MATCH static void BMagic_SacrificeDomeUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicSacrificeDomeStepHandlers, BMagic_SacrificeDrawDome);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CopyBattlerCoords.inc.c"

/* func_801EF2DC */
MATCH static void BMagic_SacrificeDomeExpand(void) {
    u8 counter;

    if (SELF(PartyMember)->arg.count == 4) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10U);
    }
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 28;
    counter                      = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = counter;
    if ((counter & BYTE_MASK) == 0xC) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF37C */
MATCH static void BMagic_SacrificeDomeEnd(void) {
    u8 count;

    g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->arg.count * 4) + 0x120;
    SELF(PartyMember)->timer += 1;
    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x28) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF4C0 */
MATCH static void BMagic_SacrificeDrawDome(void) {
    POLY_GT4* prim;
    s32       depth;
    s32       flag;
    s32       tpage;
    s32       band;
    s32       row;
    s32       i;
    s32       x;
    s32       y;

    for (band = 24, row = 1; band >= 17; band--, row++) {
        g_ScratchPad.cells.halves[3] = 0x81;
        g_ScratchPad.cells.halves[4] = 0x81;
        if (row - 1 < SELF(PartyMember)->arg.count - 16) {
            g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count - 15 - row;
            if (g_ScratchPad.cells.halves[3] < 17) {
                g_ScratchPad.cells.halves[3] = 0x81 - g_ScratchPad.cells.halves[3] * 8;
            } else {
                g_ScratchPad.cells.halves[3] = 1;
            }
        }
        if (row < SELF(PartyMember)->arg.count - 16) {
            g_ScratchPad.cells.halves[4] = SELF(PartyMember)->arg.count - 16 - row;
            if (g_ScratchPad.cells.halves[4] < 17) {
                g_ScratchPad.cells.halves[4] = 0x81 - g_ScratchPad.cells.halves[4] * 8;
            } else {
                g_ScratchPad.cells.halves[4] = 1;
            }
        }
        g_ScratchPad.cells.halves[1] = FIXED_MUL(rcos((band - 1) << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPad.cells.halves[2] = FIXED_MUL(rcos(band << 7), g_ScratchPad.cells.halves[0]);
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]),
                  FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]),
                  g_ScratchPadVectors[0].vz = FIXED_MUL(rsin((band - 1) << 7), g_ScratchPad.cells.halves[0]));
        setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[2]),
                  FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[2]),
                  g_ScratchPadVectors[2].vz = FIXED_MUL(rsin(band << 7), g_ScratchPad.cells.halves[0]));
        for (i = 1; i <= 32; i++) {
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[1]);
            g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[1]);
            g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[2]);
            g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[2]);
            x                         = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
            y                         = (g_ScratchPadVectors[3].vy << 9) + SELF(PartyMember)->pos.y.fixed;
            tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, 2, sizeof(DR_MODE));
            prim = GFX_CURSOR(POLY_GT4);
            SetPolyGT4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x340, 0x100);
            prim->clut  = GetClut(0, 0x1FA);
            setUV4(prim, i * 8, (band - 16) * 8 + 0x20, i * 8 + 8, (band - 16) * 8 + 0x20, i * 8,
                   (band - 16) * 8 + 0x28, i * 8 + 8, (band - 16) * 8 + 0x28);
            setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4]);
            setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4]);
            setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
            setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
            Area_CellAddPrim(x, y, 2, sizeof(POLY_GT4));
        }
    }
}

/* func_801EFA50 */
MATCH static void BMagic_SacrificeShadowUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicSacrificeShadowStepHandlers, BMagic_SacrificeDrawShadow);
}

/* func_801EFAD8 */
MATCH static void BMagic_SacrificeCopyCoords(void) {
    BMAGIC_COPY_BATTLER_COORDS();
}

/* func_801EFB38 */
MATCH static void BMagic_SacrificeShadowGrow(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->timer += 2;
    work = SELF(PartyMember);
    work->arg.count++;
    if (work->arg.count == 12) {
        work = SELF(PartyMember);
        work->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TimerSteps.inc.c"

/* Draws the shadow disc of sixteen subtractive triangles behind the battlers round the effect point. */
/* func_801EFC74 */
MATCH static void BMagic_SacrificeDrawShadow(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      scale;

    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256));
    if (SELF(PartyMember)->header.step >= 2) {
        g_ScratchPad.cells.halves[0] = FIXED_MUL((SELF(PartyMember)->arg.count * 4 + 0x210), rcos(ANGLE_180));
    } else {
        scale                        = rcos(ANGLE_180) * 48;
        g_ScratchPad.cells.halves[0] = FIXED_MUL(scale, SELF(PartyMember)->arg.count);
    }
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->timer * 8;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer * 6;
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]), 0);
    g_ScratchPadVectors[1].vz = 0;
    g_ScratchPadVectors[0].vz = 0;
    for (i = 1; i <= 16; i++) {
        prim = GFX_BeginPolyG3(1);
        GFX_STEP_TRIANGLE_FAN(i << 8, g_ScratchPad.cells.halves[0]);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
}

/* func_801EFF28 */
MATCH static void BMagic_SacrificeCloneUpdate(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_RUNNING(BMagicSacrificeCloneStepHandlers, s_BMagicSacrificeCloneStepHandlers)}

/* func_801EFFE8 */
MATCH static void BMagic_SacrificeCloneStart(void) {
    SELF(PartyMember)->clut_select = g_BattleEffectBattler->clut_select;
    SELF(PartyMember)->header.step++;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PrimeTintOnScriptReady.inc.c"

/* func_801F00C8 */
MATCH static void BMagic_SacrificeCloneHide(void) {
    PartyMember* work;
    PartyMember* source;

    SELF(PartyMember)->tint.rgb.r -= 16;
    SELF(PartyMember)->tint.rgb.g -= 16;
    SELF(PartyMember)->tint.rgb.b -= 16;
    if ((s8)SELF(PartyMember)->tint.rgb.r == -128) {
        work   = SELF(PartyMember);
        source = g_BattleEffectBattler;
        WorldPos_Copy(&work->pos, &source->pos);
        work->header.step += 1;
    }
}

/* func_801F0178 */
MATCH static void BMagic_SacrificeCloneShow(void) {
    SELF(PartyMember)->tint.rgb.r += 0x10;
    SELF(PartyMember)->tint.rgb.g += 0x10;
    SELF(PartyMember)->tint.rgb.b += 0x10;
    if ((s8)SELF(PartyMember)->tint.rgb.r == 0) {
        SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.rgb.flags = 0;
        SELF(PartyMember)->arg.count      = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F023C */
MATCH static void BMagic_SacrificeCloneCast(void) {
    PartyMember* saved;
    PartyMember* task;
    u8           slot;
    u8           count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SACRIFICE);
        g_BattleEffects[slot].target.party = g_BattleEffectBattler;
        g_BattleEffects[slot].header.mode  = BMAGIC_SACRIFICE_EFFECT_DOME;
        g_BattleEffectBattler->param.timer += 1;
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SACRIFICE);
        g_BattleEffects[slot].target.party = g_BattleEffectBattler;
        g_BattleEffects[slot].header.mode  = BMAGIC_SACRIFICE_EFFECT_SHADOW;
        g_BattleEffectBattler->param.timer += 1;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            saved       = g_GameState;
            g_GameState = &g_Game.members[g_Battle.active_battler];
            Battle_PlayEffectSE(0);
            g_GameState = saved;
        }
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            task = SELF(PartyMember);
            SELF_SET(&g_Game.members[g_Battle.active_battler]);
            Script_Select(SELF(PartyMember)->facing + 16);
            SELF_SET(task);
            Script_Select(task->facing + 16);
        } else {
            Battle_RequestScriptForEnemy(g_Battle.active_battler, 4);
        }
        SELF(PartyMember)->arg.count = 30;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F042C */
MATCH static void BMagic_SacrificeCloneHold(void) {
    u8 count;

    Script_AnimStepLoop();
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.rgb.flags = 1;
        SELF(PartyMember)->tint.rgb.r     = 0;
        SELF(PartyMember)->tint.rgb.g     = 0;
        SELF(PartyMember)->tint.rgb.b     = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F04EC */
MATCH static void BMagic_SacrificeCloneVanish(void) {
    PartyMember* member;
    PartyMember* work;

    Script_AnimStepLoop();
    SELF(PartyMember)->tint.rgb.r -= 0x10;
    SELF(PartyMember)->tint.rgb.g -= 0x10;
    SELF(PartyMember)->tint.rgb.b -= 0x10;
    if ((s8)SELF(PartyMember)->tint.rgb.r == -0x80) {
        work              = SELF(PartyMember);
        work->pos.x.fixed = g_BattleActiveActor->pos.x.fixed;
        /* FAKE: retail re-reads the party cell for the next copy. */
        FAKE_BARRIER();
        work->pos.y.fixed = g_BattleActiveActor->pos.y.fixed;
        /* FAKE: retail re-reads the party cell for the next copy. */
        FAKE_BARRIER();
        work->pos.z.fixed = g_BattleActiveActor->pos.z.fixed;
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            member = &g_Game.members[g_Battle.active_battler];
            SELF_SET(member);
            Script_Select(member->facing + 0x1C);
            SELF_SET(work);
            Script_Select(work->facing + 0x1C);
        } else {
            Battle_RequestScriptForEnemy(g_Battle.active_battler, 4);
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0658 */
MATCH static void BMagic_SacrificeCloneReturn(void) {
    if (g_BattleEffectBattler->param.timer == 1) {
        SELF(PartyMember)->tint.rgb.r += 0x10;
        SELF(PartyMember)->tint.rgb.g += 0x10;
        SELF(PartyMember)->tint.rgb.b += 0x10;
        if ((s8)SELF(PartyMember)->tint.rgb.r == 0) {
            g_BattleEffectBattler->param.timer -= 1;
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* func_801F0724 */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* D_801EEC10 */
static const BMagicSacrificeCloneStepHandlers s_BMagicSacrificeCloneStepHandlers = {
    {BMagic_SacrificeCloneStart, Effect_PrimeTintOnScriptReady, BMagic_SacrificeCloneHide, BMagic_SacrificeCloneShow,
     BMagic_SacrificeCloneCast, BMagic_SacrificeCloneHold, BMagic_SacrificeCloneVanish, BMagic_SacrificeCloneReturn,
     Effect_End}
};

/* D_801F0744 */
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_SacrificeDomeUpdate, BMagic_SacrificeDomeUpdate, BMagic_SacrificeShadowUpdate, BMagic_SacrificeCloneUpdate};

/* D_801F0754 */
static Callback s_BMagicSacrificeDomeStepHandlers[BMAGIC_SACRIFICE_DOME_STEP_COUNT] = {
    Effect_CopyBattlerCoords, BMagic_SacrificeDomeExpand, BMagic_SacrificeDomeEnd};

/* D_801F0760 */
static Callback s_BMagicSacrificeShadowStepHandlers[BMAGIC_SACRIFICE_SHADOW_STEP_COUNT] = {
    BMagic_SacrificeCopyCoords, BMagic_SacrificeShadowGrow, Effect_HoldShadowStep, Effect_CountDownTimerCapped};
