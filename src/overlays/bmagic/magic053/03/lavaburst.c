#include "magic053_03.h"

static void Effect_SetActiveActorMatrix(void);

typedef StepHandlers3 BMagicLavaburstStepHandlers;

static const BMagicLavaburstStepHandlers s_BMagicLavaburstStepHandlers;

/* func_801EEC10 */
MATCH static void BMagic_LavaburstTask(void) {
    BMagicLavaburstStepHandlers handlers = s_BMagicLavaburstStepHandlers;
    PartyMember*                saved_task;
    PartyMember*                saved_battler;
    u8                          i;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);

    BMAGIC_RUN_EFFECT_SLOTS(g_BMagicLavaburstEffects, BMagic_LavaburstSlotUpdate);
}

/* func_801EED18 */
MATCH static void BMagic_LavaburstStart(void) {
    PartyMember* owner;
    s32          i;
    u8           slot;

    BMAGIC_CLEAR_EFFECTS(i);
    Battle_CenterCamera();
    Battle_ProjectRange();
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        if (!BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing;
        } else {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 2;
        }
    } else {
        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing;
        } else {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 2;
        }
    }
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 16;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < 8; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 94);
        owner                              = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].target.party = owner;
        g_BattleEffects[slot].pick.vars    = g_BMagicLavaburstSlotDelays[i] >> 4;
        g_BattleEffects[slot].param.timer  = i;
        g_BattleEffects[slot].arg.count    = g_BMagicLavaburstSlotDelays[i] + 1;
        SELF(PartyMember)->param.timer += 1;
    }
    for (i = 0; i < AREA_PALETTE_COLORS; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i] =
            g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][i] | PSX_COLOR_STP_BIT;
    }
    for (i = 0; i < 16; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][i] = g_AreaPaletteArena[2][i] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][0]   = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][0];
    g_GfxPalettePending                             = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RequestTargetOnTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF064 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF0A8 */
MATCH void BMagic_LavaburstChildUpdate(void) {
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(g_BMagicLavaburstChildStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags & 0x1) {
        if (SELF(PartyMember)->header.step != 0) {
            if (SELF(PartyMember)->header.step < 4) {
                Battle_ProjectRange();
                Area_AddGridActor();
                Effect_SetActiveActorMatrix();
                Effect_DrawShadedDisc();
                BMagic_DrawDarkRing();
                PopMatrix();
            }
        }
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF174 */
MATCH void BMagic_LavaburstChildLaunch(void) {
    PartyMember* work;
    PartyMember* sprite;
    s16*         angle;
    u8           count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        angle                        = &g_ScratchPad.cells.halves[2];
        *angle                       = SELF(PartyMember)->param.timer << 9;
        g_ScratchPad.cells.halves[0] = (RANDOM_MASK(0x10)) + 0x18;
        SELF(PartyMember)->pos.x.fixed =
            g_BattleEffectBattler->pos.x.fixed + rsin(*angle) * g_ScratchPad.cells.halves[0];
        SELF(PartyMember)->pos.y.fixed =
            g_BattleEffectBattler->pos.y.fixed + rcos(*angle) * g_ScratchPad.cells.halves[0];
        SELF(PartyMember)->facing  = g_BattleEffectBattler->facing;
        SELF(PartyMember)->vars[0] = 0x20000;
        SELF(PartyMember)->vars[1] = 0;
        SELF(PartyMember)->vars[2] = TO_COORD(1536);
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + SELF(PartyMember)->vars[2];
        SELF(PartyMember)->vars[0]     = -0x2000;
        SELF(PartyMember)->vars[1]     = 0;
        SELF(PartyMember)->vars[5]     = 0x600000;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->sheet_page     = 0x1D;
        SELF(PartyMember)->sheet_row      = 0;
        SELF(PartyMember)->clut_select    = 0x1A;
        SELF(PartyMember)->palette_8bit   = 1;
        work                              = SELF(PartyMember);
        work->scale_flag                  = 2;
        work->scale.x                     = 0x10000;
        work->scale.y                     = 0x10000;
        SELF(PartyMember)->tint.rgb.r     = 0;
        SELF(PartyMember)->tint.rgb.g     = 0;
        SELF(PartyMember)->tint.rgb.b     = 0;
        SELF(PartyMember)->tint.rgb.flags = 0;
        SELF(PartyMember)->mirror         = 0;
        SELF(PartyMember)->draw_layer     = 4;
        sprite                            = SELF(PartyMember);
        sprite->rotation                  = 1;
        sprite->script_section.value      = 0;
        SELF(PartyMember)->active_flags   = 0;
        Script_Select(0);
        SELF(PartyMember)->param.timer = 0;
        SELF(PartyMember)->arg.count   = 16;
        SELF(PartyMember)->timer       = 16;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF420 */
MATCH void BMagic_LavaburstChildRise(void) {
    PartyMember* member;
    PartyMember* owner;
    u8           count;
    u8           i;
    u8           slot;

    member = SELF(PartyMember);
    member->pos.x.fixed += member->vars[0];
    member->pos.y.fixed += member->vars[1];
    member->vars[2] -= member->vars[5];
    member->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + member->vars[2];
    member->param.timer += 8;
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        if (SELF(PartyMember)->pick.vars & 1) {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x01));
        } else {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
        }
        SELF(PartyMember)->pick.vars = 0;
        for (i = 0; i < 8; i++) {
            slot = BMagic_AllocEffect();
            if (slot != GAME_NONE) {
                owner                                  = SELF(PartyMember);
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
                BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
                BMAGIC_EFFECT_SLOTS[slot].target.party = owner;
                SELF(PartyMember)->pick.vars++;
            }
        }
        Script_Select(1);
        g_AreaCameraAngle.vx += 0x14;
        SELF(PartyMember)->arg.count = 4;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF5C0 */
MATCH void BMagic_LavaburstChildQuake(void) {
    s16* state;
    u16  angle;
    u8   timer;

    Script_AnimStepOnce();
    if (SELF(PartyMember)->arg.count & 0x1) {
        state = &g_AreaCameraAngle.vx;
        angle = *state + 0x14;
    } else {
        state = &g_AreaCameraAngle.vx;
        angle = *state - 0x14;
    }
    *state                       = angle;
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        g_AreaCameraAngle.vx = -0x2AA;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF674 */
MATCH void BMagic_LavaburstChildSettle(void) {
    u8 timer;

    timer = SELF(PartyMember)->timer;
    if (timer != 0) {
        SELF(PartyMember)->timer = timer - 2;
    }
    if (Script_AnimStepOnce() & BYTE_MASK) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF6D8 */
MATCH void BMagic_LavaburstChildEnd(void) {
    PartyMember* work;

    if (SELF(PartyMember)->pick.vars == 0) {
        work              = (PartyMember*)g_BattleEffectBattler;
        work->param.timer = work->param.timer - 1;
        Effect_Reset();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActiveActorMatrix.inc.c"

/* D_801EEC04 */
static const BMagicLavaburstStepHandlers s_BMagicLavaburstStepHandlers = {
    {BMagic_LavaburstStart, Effect_RequestTargetOnTimerZero, Effect_MarkDamagedOnZeroTick}
};

/* func_801EF7E0 */
#include "overlays/bmagic/shared/BMagic_DrawDiscs.inc.c"

/* func_801EFD50 */
MATCH void BMagic_LavaburstSlotUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicLavaburstSlotModeHandlers, mode, g_Self);
}

/* BMagic_LavaburstRecordRun */
/* BMagic_LavaburstRecordRun */
/* func_801EFD94 */
MATCH void BMagic_LavaburstRecordRun(void) {
    BMAGIC_DISPATCH_AND_DRAW(g_BMagicLavaburstSparkStepHandlers, BMagic_LavaburstRecordDraw);
}

#include "overlays/bmagic/shared/BMagic_FireSparkPlace.inc.c"

#include "overlays/bmagic/shared/BMagic_FireSparkExpand.inc.c"
#include "overlays/bmagic/shared/BMagic_FireSparkFade.inc.c"

/* func_801EFF24 */
MATCH void BMagic_LavaburstSparkExpand(void) {
    BMAGIC_FIRE_SPARK_EXPAND(2);
}

/* func_801F0018 */
MATCH void BMagic_LavaburstSparkFade(void) {
    BMAGIC_FIRE_SPARK_FADE(g_BattleEffectBattler->pick.vars, Actor_Clear);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801F01C0 */
MATCH void BMagic_LavaburstRecordDraw(void) {
    POLY_FT4* prim;
    u16*      clut;
    s32       depth;
    s32       flag;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    g_ScratchPad.cells.halves[0] = 0x100;
    g_ScratchPadHalf5            = SELF(PartyMember)->timer * 6;
    setVector(&g_ScratchPadVectors[0], FIXED_MUL(rcos(ANGLE_45), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(ANGLE_45), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(1536), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(1536), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rcos(3584), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(3584), g_ScratchPad.cells.halves[0]), 0);
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rcos(2560), g_ScratchPad.cells.halves[0]),
              FIXED_MUL(rsin(2560), g_ScratchPad.cells.halves[0]), 0);
    setTPage(prim, TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    clut  = &prim->clut;
    *clut = GetClut(0, 482);
    setUVWH(prim, 0, 128, 32, 32);
    setRGB0(prim, g_ScratchPadHalf5, g_ScratchPadHalf5, g_ScratchPadHalf5);
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_FT4));
}

/* func_801F0494 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F04F8 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801F0548 */
u8 g_BMagicLavaburstSlotDelays[BMAGIC_LAVABURST_SLOT_DELAY_COUNT] = {0x10, 0x50, 0x30, 0x00, 0x40, 0x70, 0x20, 0x60};

/* D_801F0550 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_LavaburstChildUpdate};

/* D_801F0554 */
PORT(const)
Callback g_BMagicLavaburstChildStepHandlers[BMAGIC_LAVABURST_CHILD_STEP_COUNT] = {
    BMagic_LavaburstChildLaunch, BMagic_LavaburstChildRise, BMagic_LavaburstChildQuake, BMagic_LavaburstChildSettle,
    BMagic_LavaburstChildEnd};

/* D_801F0568 */
Callback g_BMagicLavaburstSlotModeHandlers[BMAGIC_LAVABURST_SLOT_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_LavaburstRecordRun};

/* D_801F056C */
PORT(const)
Callback g_BMagicLavaburstSparkStepHandlers[BMAGIC_LAVABURST_SPARK_STEP_COUNT] = {
    BMagic_FireSparkPlace, BMagic_LavaburstSparkExpand, BMagic_LavaburstSparkFade};

/* D_801F0578 */
BattleEffect g_BMagicLavaburstEffects[BMAGIC_LAVABURST_EFFECT_COUNT] ALIGNED(4) = {{0}};
