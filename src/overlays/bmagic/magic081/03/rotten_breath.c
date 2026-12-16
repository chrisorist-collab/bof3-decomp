/* magic081: one source file; the bytes show no boundary inside this image. */
#include "magic081_03.h"

static void BMagic_RottenBreathMoteUpdate(void);

typedef StepHandlers4 BMagicRottenBreathStepHandlers;

typedef StepHandlers3 BMagicRottenBreathCloudStepHandlers;

static const BMagicRottenBreathStepHandlers      s_BMagicRottenBreathStepHandlers;
static const BMagicRottenBreathCloudStepHandlers s_BMagicRottenBreathCloudStepHandlers;
static const BMagicRottenBreathStepHandlers      s_BMagicRottenBreathMoteStepHandlers;

/* func_801EEC30 */
MATCH void BMagic_UpdateRottenBreath(void) {
    BMagicRottenBreathStepHandlers handlers = s_BMagicRottenBreathStepHandlers;
    PartyMember*                   saved_task;
    PartyMember*                   saved_battler;
    u8                             i;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_RottenBreathMoteUpdate);
}

/* func_801EED44 */
MATCH static void BMagic_RottenBreathStart(void) {
    PartyMember*  actor;
    PartyMember*  work;
    BattleEffect* effect;
    PartyMember*  saved;
    u8            index;
    u16           pose;

    for (index = 0; index < BMAGIC_EFFECT_COUNT; index++) {
        BMAGIC_EFFECT_SLOTS[index].header.flags = 0;
        BMAGIC_EFFECT_SLOTS[index].header.mode  = 0;
        BMAGIC_EFFECT_SLOTS[index].header.step  = 0;
    }

    actor                  = g_BattleEffectBattler;
    work                   = SELF(PartyMember);
    work->pos.x.fixed      = actor->pos.x.fixed;
    work->pos.y.fixed      = actor->pos.y.fixed;
    pose                   = COORD_INT(actor->pos.z);
    g_GfxPalettePending    = 1;
    COORD_INT(work->pos.z) = pose;

    for (index = 0; index < 16; index++) {
        g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][index] =
            g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][index] | PSX_COLOR_STP_BIT;
    }

    effect                                          = g_BattleActiveEffect;
    saved                                           = SELF(PartyMember);
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    SELF_SET(Effect_GetTarget(effect));
    Script_Select(1);
    SELF_SET(saved);
    saved->header.mode++;
}

/* func_801EEE74 */
MATCH static void BMagic_RottenBreathWaitScript(void) {
    PartyMember* saved;

    saved = SELF(PartyMember);
    SELF_SET(g_BattleActiveEffect->target.party);
    if (Script_AnimStepOnce() & BYTE_MASK) {
        saved->header.mode++;
    }
    SELF_SET(saved);
}

/* func_801EEEDC */
MATCH static void BMagic_RottenBreathCloudSpawn(void) {
    PartyMember* published;
    PartyMember* saved;
    u8           index;

    index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 66);
    published                           = SELF(PartyMember);
    g_BattleEffects[index].header.mode  = 0;
    saved                               = SELF(PartyMember);
    g_BattleEffects[index].target.party = published;
    SELF_SET(g_BattleActiveEffect->target.party);
    Script_AnimStepOnce();
    SELF_SET(saved);
    saved->param.timer = 1;
    SELF(PartyMember)->header.mode++;
}

/* func_801EEF88 */
MATCH static void BMagic_RottenBreathEnd(void) {
    PartyMember* saved_work;

    saved_work = SELF(PartyMember);
    SELF_SET(g_BattleActiveEffect->target.party);
    Script_AnimStepOnce();
    SELF_SET(saved_work);
    if (saved_work->param.timer == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_801EF014 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF058 */
MATCH static void BMagic_RottenBreathCloudUpdate(void) {
    BMagicRottenBreathCloudStepHandlers handlers;

    handlers = s_BMagicRottenBreathCloudStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
}

/* func_801EF0B8 */
MATCH static void BMagic_RottenBreathCloudStart(void) {
    u32          slot;
    u8           effect_index;
    PartyMember* task;

    SELF(PartyMember)->pos.x.fixed             = g_BattleEffectBattler->pos.x.fixed + TO_COORD(2);
    SELF(PartyMember)->pos.y.fixed             = g_BattleEffectBattler->pos.y.fixed;
    COORD_INT(SELF(PartyMember)->pos.z)        = COORD_INT(g_BattleEffectBattler->pos.z);
    slot                                       = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 66);
    effect_index                               = slot & BYTE_MASK;
    task                                       = SELF(PartyMember);
    g_BattleEffects[effect_index].header.mode  = 1;
    g_BattleEffects[effect_index].target.party = task;
    SELF(PartyMember)->timer                   = slot;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF18C */
MATCH static void BMagic_RottenBreathCloudSpawnMotes(void) {
    u8 slot;
    u8 tick;

    if ((g_FrameCount & 0x3) == 0x3) {
        slot                                   = BMagic_AllocEffect();
        BMAGIC_EFFECT_SLOTS[slot].target.party = SELF(PartyMember);
        BMAGIC_EFFECT_SLOTS[slot].param.timer  = SELF(PartyMember)->arg.count;
        tick                                   = SELF(PartyMember)->arg.count;
        if (tick < 100) {
            BMAGIC_EFFECT_SLOTS[slot].timer = 8;
        } else {
            BMAGIC_EFFECT_SLOTS[slot].timer = 8 - (tick - 100) / 4;
        }
        SELF(PartyMember)->param.timer += 1;
    }
    tick                         = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = tick;
    if (tick >= 129U) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnZeroTick.inc.c"

static void BMagic_RottenBreathMoteDraw(void);

/* func_801EF2F0 */
MATCH static void BMagic_RottenBreathAimRun(void) {
    if (g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) {
        Effect_Reset();
    } else {
        Battle_CenterCamera();
    }
}

/* func_801EF330 */
MATCH static void BMagic_RottenBreathMoteUpdate(void) {
    BMagicRottenBreathStepHandlers handlers;

    handlers = s_BMagicRottenBreathMoteStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
}

/* func_801EF39C */
MATCH static void BMagic_RottenBreathMoteStart(void) {
    u8 effect_slot;

    SELF(PartyMember)->pos.x.fixed      = g_BattleEffectBattler->pos.x.fixed + TO_COORD(1) / 8;
    SELF(PartyMember)->pos.y.fixed      = g_BattleEffectBattler->pos.y.fixed;
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(g_BattleEffectBattler->pos.z) + 256;
    effect_slot                         = g_BattleEffectBattler->timer;
    SELF(PartyMember)->vars[2]   = ratan2(g_BattleEffects[effect_slot].pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                          g_BattleEffects[effect_slot].pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF44C */
MATCH static void BMagic_RottenBreathMoteSwirl(void) {
    s32 angle;
    s32 phase;
    u8  count;

    phase                        = (SELF(PartyMember)->arg.count + SELF(PartyMember)->param.timer) & 0x3F;
    g_ScratchPad.cells.halves[1] = BMAGIC_PHASE_ANGLE(phase);
    angle                        = SELF(PartyMember)->vars[2] + FIXED_MUL(rsin((s16)BMAGIC_PHASE_ANGLE(phase)), 0x12C);
    SELF(PartyMember)->vars[0]   = angle;
    SELF(PartyMember)->pos.x.fixed += FIXED_MUL(rsin(angle), 0x7000);
    SELF(PartyMember)->pos.y.fixed += FIXED_MUL(rcos(SELF(PartyMember)->vars[0]), 0x7000);
    Battle_ProjectRange();
    BMagic_RottenBreathMoteDraw();
    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x10) {
        SELF(PartyMember)->timer = 64;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF57C */
MATCH static void BMagic_RottenBreathMoteFly(void) {
    u8 timer;
    Battle_MoveRangeToward((BattleRange*)&g_BattleEffects[g_BattleEffectBattler->timer], 3);
    Battle_ProjectRange();
    BMagic_RottenBreathMoteDraw();
    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF614 */
MATCH static void BMagic_RottenBreathMoteEnd(void) {
    Battle_ProjectRange();
    BMagic_RottenBreathMoteDraw();
    g_BattleEffectBattler->param.timer -= 1;
    SELF(PartyMember)->header.flags = 0;
    SELF(PartyMember)->header.mode  = 0;
    SELF(PartyMember)->header.step  = 0;
    SELF(PartyMember)->sub.sub_step = 0;
    SELF(PartyMember)->pick.vars    = 0;
}

/* Draws the effect glow as one textured quad around its screen point; the radius grows with the timer up to 0x40. */
/* func_801EF6A0 */
MATCH static void BMagic_RottenBreathMoteDraw(void) {
    POLY_GT4* prim;
    s16*      shade;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_GT4);
    SetPolyGT4(prim);
    if (SELF(PartyMember)->arg.count < 8) {
        g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->arg.count + 1) * 8;
    } else {
        g_ScratchPad.cells.halves[0] = 0x40;
    }
    shade                        = &g_ScratchPad.cells.halves[4];
    *shade                       = 0x80;
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->screen_x.value;
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->screen_y.value;
    setXY4(prim, g_ScratchPad.cells.halves[2] + FIXED_MUL(rsin(ANGLE_270), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[3] + FIXED_MUL(rcos(ANGLE_270), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[2] + FIXED_MUL(rsin(ANGLE_180), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[3] + FIXED_MUL(rcos(ANGLE_180), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[2] + FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[3] + FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[2] + FIXED_MUL(rsin(ANGLE_90), g_ScratchPad.cells.halves[0]),
           g_ScratchPad.cells.halves[3] + FIXED_MUL(rcos(ANGLE_90), g_ScratchPad.cells.halves[0]));
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 832, 256);
    prim->clut  = GetClut(0, 506);
    setUVWH(prim, 1, 1, 30, 30);
    GFX_SET_RGB_ALL(prim, *shade, *shade, *shade);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_GT4));
}

/* func_801EFA20 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* D_801EEC04 */
static const BMagicRottenBreathStepHandlers s_BMagicRottenBreathStepHandlers = {
    {BMagic_RottenBreathStart, BMagic_RottenBreathWaitScript, BMagic_RottenBreathCloudSpawn, BMagic_RottenBreathEnd}
};
/* D_801EEC14 */
static const BMagicRottenBreathCloudStepHandlers s_BMagicRottenBreathCloudStepHandlers = {
    {BMagic_RottenBreathCloudStart, BMagic_RottenBreathCloudSpawnMotes, Effect_TickOnZeroTick}
};

/* D_801EEC20 */
static const BMagicRottenBreathStepHandlers s_BMagicRottenBreathMoteStepHandlers = {
    {BMagic_RottenBreathMoteStart, BMagic_RottenBreathMoteSwirl, BMagic_RottenBreathMoteFly,
     BMagic_RottenBreathMoteEnd}
};

/* D_801EFA84 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_RottenBreathCloudUpdate,
                                                                 BMagic_RottenBreathAimRun};

/* D_801EFA8C */
BattleEffect g_BMagicRottenBreathEffects[BMAGIC_ROTTEN_BREATH_EFFECT_COUNT] = {0};
