/* magic046: one source file; the bytes show no boundary inside this image. */
#include "magic046_03.h"
#include "overlays/bmagic/shared/module.h"

typedef StepHandlers3 BMagicFirebreathMoteStepHandlers;

static const BMagicFirebreathMoteStepHandlers s_BMagicFirebreathMoteStepHandlers;

static void BMagic_FirebreathStart(void);
static void BMagic_FirebreathMoteUpdate(void);
static void BMagic_FirebreathMoteSetMatrix(void);
static void BMagic_FirebreathMoteDrawFlare(void);
static void BMagic_FirebreathMoteDraw(void);

/* func_801EEC28 */
MATCH static void BMagic_FirebreathTask(void) {
    PartyMember* saved_task;
    PartyMember* saved_battler;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_FirebreathStart, Effect_MarkDamagedOnZeroTick);

    BMAGIC_RUN_EFFECT_SLOTS(g_BMagicFirebreathEffects, BMagic_FirebreathMoteUpdate);
}

/* func_801EED28 */
MATCH static void BMagic_FirebreathStart(void) {
    PartyMember* task;
    PartyMember* battler;
    u8           i;
    u8           slot;

    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->facing          = g_BattleEffectBattler->facing;
    battler                            = g_BattleEffectBattler;
    task                               = SELF(PartyMember);
    task->pos.x.fixed                  = battler->pos.x.fixed;
    task->pos.y.fixed                  = battler->pos.y.fixed;
    task->pos.z.fixed                  = battler->pos.z.fixed;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 50);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    if (g_Battle.encounter != BATTLE_ENC_RANDOM && g_BattleCurrentEnemy->voice_bank_offset == 0x29) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 50);
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 1;
    }
    g_GfxPalettePending = 1;
    for (i = 0; i < 16; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i] =
            g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][i] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->param.timer = 1;
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEF70 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEFB4 */
MATCH static void BMagic_FirebreathUpdate(void) {
    /* Retail dispatches a stack copy of the handlers. */
    MagicModuleStepHandlers handlers;

    handlers = g_BMagicModule.steps;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
}

/* func_801EF014 */
MATCH void BMagic_FirebreathPlace(void) {
    PartyMember* work;
    PartyMember* actor;
    s32          z;

    SELF(PartyMember)->facing    = g_BattleEffectBattler->facing;
    work                         = SELF(PartyMember);
    actor                        = g_BattleEffectBattler;
    work->pos.x.fixed            = actor->pos.x.fixed;
    work->pos.y.fixed            = actor->pos.y.fixed;
    z                            = actor->pos.z.fixed;
    work->param.timer            = 0;
    work->pos.z.fixed            = z;
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF090 */
MATCH void BMagic_FirebreathSpawnMotes(void) {
    u8 slot;
    u8 tick;

    if (g_FrameCount & 0x1) {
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

#include "overlays/bmagic/shared/Effect_DispatchStep.inc.c"

/* func_801EF250 */
MATCH void BMagic_FirebreathEnemyStart(void) {
    SELF_SET(g_BattleEffectBattler);
    g_BattleEffectBattler->param.timer = 0;
    SELF(PartyMember)->arg.count       = 0;
    Script_Select(2U);
    SELF(PartyMember)->header.mode = 1;
    SELF(PartyMember)->header.step = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_AddActor.inc.c"

/* func_801EF304 */
MATCH void Effect_End(void) {
    Effect_Reset();
}

/* func_801EF324 */
MATCH static void BMagic_FirebreathMoteUpdate(void) {
    /* Retail dispatches a stack copy of the handlers. */
    BMagicFirebreathMoteStepHandlers handlers;

    handlers = s_BMagicFirebreathMoteStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        BMagic_FirebreathMoteSetMatrix();
        BMagic_FirebreathMoteDrawFlare();
        PopMatrix();
    }
}

/* func_801EF3B8 */
MATCH static void BMagic_FirebreathMoteStart(void) {
    PartyMember* member;
    PartyMember* actor;
    s32          angle;

    Battle_CenterCamera();
    angle                     = ratan2(SELF(PartyMember)->pos.x.fixed - g_BattleEffectBattler->pos.x.fixed,
                                       SELF(PartyMember)->pos.y.fixed - g_BattleEffectBattler->pos.y.fixed);
    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    /* Party members learn Firebreath and use the default offsets. They have no enemy row. */
    switch (PORT(BATTLER_IS_PLAYER(g_Battle.active_battler) ? 0 :) ENEMY_COMBATANT(g_Battle.active_battler)
                .enemy_id.byte.type) {
        /* FAKE: retail compare tree needs a third case above 0x72 on the default body; the bytes keep no value for it. */
        case 0x73:
        default:
            SELF(PartyMember)->vars[0] = 0x6000;
            SELF(PartyMember)->vars[1] = 0;
            SELF(PartyMember)->vars[2] = TO_COORD(64);
            break;
        case 0x10:
            SELF(PartyMember)->vars[0] = 0x10000;
            SELF(PartyMember)->vars[1] = 0;
            SELF(PartyMember)->vars[2] = TO_COORD(128);
            break;
        case 0x72:
            SELF(PartyMember)->vars[0] = 0x1C000;
            SELF(PartyMember)->vars[1] = 0;
            SELF(PartyMember)->vars[2] = TO_COORD(256);
            break;
    }
    Effect_RotatePosition(SELF(PartyMember));
    member              = SELF(PartyMember);
    actor               = g_BattleEffectBattler;
    member->pos.x.fixed = actor->pos.x.fixed + member->vars[0];
    member->pos.y.fixed = actor->pos.y.fixed + member->vars[1];
    member->pos.z.fixed = actor->pos.z.fixed + member->vars[2];
    member->arg.count   = 0;
    member->vars[2]     = angle & ANGLE_MASK;
    SELF(PartyMember)->header.step++;
}

/* func_801EF540 */
MATCH static void BMagic_FirebreathMoteFlow(void) {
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
    BMagic_FirebreathMoteDraw();
    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x10) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF660 */
MATCH static void BMagic_FirebreathMoteFade(void) {
    s32 angle;
    s32 phase;
    u8  timer_next;

    phase                        = (SELF(PartyMember)->arg.count + SELF(PartyMember)->param.timer) & 0x3F;
    g_ScratchPad.cells.halves[1] = BMAGIC_PHASE_ANGLE(phase);
    angle                        = SELF(PartyMember)->vars[2] + FIXED_MUL(rsin((s16)BMAGIC_PHASE_ANGLE(phase)), 0x12C);
    SELF(PartyMember)->vars[0]   = angle;
    SELF(PartyMember)->pos.x.fixed += FIXED_MUL(rsin(angle), 0x7000);
    SELF(PartyMember)->pos.y.fixed += FIXED_MUL(rcos(SELF(PartyMember)->vars[0]), 0x7000);
    Battle_ProjectRange();
    BMagic_FirebreathMoteDraw();
    SELF(PartyMember)->arg.count += 1;
    timer_next               = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer_next;
    if (!(timer_next & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.flags = 0;
        SELF(PartyMember)->header.mode  = 0;
        SELF(PartyMember)->header.step  = 0;
        SELF(PartyMember)->sub.sub_step = 0;
        SELF(PartyMember)->pick.vars    = 0;
    }
}

/* Draw the magic046 glow quad around the effect: the radius grows with byte 0x09, the shade with the timer (byte 0x0A). */
/* func_801EF7E8 */
MATCH static void BMagic_FirebreathMoteDraw(void) {
    POLY_GT4* prim;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_GT4);
    SetPolyGT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    if (SELF(PartyMember)->arg.count < 8) {
        g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->arg.count + 1) * 6;
    } else {
        g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 2 + 0x20;
    }
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer * 20;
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
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 832, 256);
    prim->clut  = GetClut(0, 506);
    setUVWH(prim, 1, 1, 30, 30);
    GFX_SET_RGB_ALL(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4]);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_GT4));
}

/* func_801EFB90 */
MATCH static void BMagic_FirebreathMoteSetMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;
    BMAGIC_PROJECT_ACTOR_MATRIX(g_BattleEffectBattler);
}

/* func_801EFC48 */
MATCH static void BMagic_FirebreathMoteDrawFlare(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->arg.count + 6) * 10;
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer * 6;
    g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);

    for (i = 1; i <= 8; i++) {
        prim                      = GFX_BeginPolyG3(1);
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]), 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EFED0 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* D_801EEC1C */
static const BMagicFirebreathMoteStepHandlers s_BMagicFirebreathMoteStepHandlers = {
    {BMagic_FirebreathMoteStart, BMagic_FirebreathMoteFlow, BMagic_FirebreathMoteFade}
};

/* D_801EFF34 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_FirebreathUpdate, Effect_DispatchStep};

/* D_801EFF3C */
BattleEffect g_BMagicFirebreathEffects[BMAGIC_FIREBREATH_EFFECT_COUNT] = {0};
