/* magic101: one source file; the bytes show no boundary inside this image. */
#include "magic101_03.h"

#define BMAGIC_TYPHOON_RING_SEED_COUNT    16
#define BMAGIC_TYPHOON_FACING_PHASE_COUNT 4
#define BMAGIC_TYPHOON_SPIRAL_STEP_COUNT  5

typedef StepHandlers5 BMagicTyphoonStepHandlers;

static const BMagicTyphoonStepHandlers s_BMagicTyphoonStepHandlers;
static u16                             s_BMagicTyphoonRingSeeds[BMAGIC_TYPHOON_RING_SEED_COUNT];
static u16                             s_BMagicTyphoonFacingPhases[BMAGIC_TYPHOON_FACING_PHASE_COUNT];
static PORT(const) Callback s_BMagicTyphoonSpiralStepHandlers[BMAGIC_TYPHOON_SPIRAL_STEP_COUNT];

static void BMagic_TyphoonDrawFan(void);
static void BMagic_TyphoonSpiralDraw(void);

/* func_801EEC18 */
MATCH static void BMagic_TyphoonTask(void) {
    BMagicTyphoonStepHandlers handlers;

    handlers = s_BMagicTyphoonStepHandlers;
    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);
    if (SELF(PartyMember)->timer != 0 && SELF(PartyMember)->header.flags != 0) {
        BMAGIC_DRAW_IN_ACTOR_MATRIX(BMagic_TyphoonDrawFan);
    }
}

/* func_801EECCC */
MATCH static void BMagic_TyphoonStart(void) {
    u32 slot;
    u32 counter;

    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 0x2;
        } else {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing;
        }
    } else {
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing;
        } else {
            SELF(PartyMember)->facing = g_BattleActiveActor->facing ^ 0x2;
        }
    }
    Battle_CenterCamera();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0x30;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.mode += 1;
    counter = 0;
    do {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 27) & BYTE_MASK;
        g_BattleEffects[slot].target.party = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = 0;
        g_BattleEffects[slot].pick.variant = counter;
        g_BattleEffects[slot].arg.count    = (((counter >> 2) * 3) << 2) + 1;
        SELF(PartyMember)->param.timer += 1;
        counter += 1;
    } while (counter < 0x10);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEE68 */
MATCH static void BMagic_TyphoonHit(void) {
    u8 timer;

    timer                    = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 16) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTimerNextStep.inc.c"

/* func_801EEF20 */
MATCH static void BMagic_TyphoonWait(void) {
    u8 timer;

    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF07C */
MATCH static void BMagic_TyphoonDrawFan(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = FIXED_MUL(rsin((g_FrameCount & 0x1F) << 7), 0x10) + 0x80;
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

/* func_801EF310 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_TyphoonSpiralSetMatrix(void);

/* BMagic_TyphoonSpiralRun */
/* BMagic_TyphoonSpiralRun */
/* func_801EF354 */
MATCH static void BMagic_TyphoonSpiralRun(void) {
    BMAGIC_DISPATCH_AND_DRAW_IN_OWN_MATRIX(s_BMagicTyphoonSpiralStepHandlers, BMagic_TyphoonSpiralSetMatrix,
                                           BMagic_TyphoonSpiralDraw);
}

/* func_801EF3DC */
MATCH static void BMagic_TyphoonSpiralStart(void) {
    PartyMember* member;
    u8           counter;
    s32          value;

    counter                      = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = counter;
    if (counter == 0) {
        SELF(PartyMember)->facing      = g_BattleEffectBattler->facing;
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + 0x01800000;
        SELF(PartyMember)->param.timer = SELF(PartyMember)->pick.variant * 0x4 & 0x3F;
        member                         = SELF(PartyMember);
        value                          = s_BMagicTyphoonRingSeeds[member->pick.variant];
        member->vars[1]                = 0x60;
        member->vars[2]                = 0x20;
        member->arg.count              = member->pick.variant * 4 + 1;
        member->vars[0]                = value << 8;
        SELF(PartyMember)->timer       = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF4DC */
MATCH static void BMagic_TyphoonSpiralGrow(void) {
    PartyMember* effect;
    s32          wave;
    u8           timer;

    SELF(PartyMember)->param.timer += 8;
    wave                     = ((rsin((g_FrameCount & 0x1F) << 7) << 5) >> 12) + 384;
    effect                   = SELF(PartyMember);
    COORD_INT(effect->pos.z) = (u16)COORD_INT(g_BattleEffectBattler->pos.z) + wave;
    timer                    = effect->timer + 2;
    effect->timer            = timer;
    if (timer == 16) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF580 */
MATCH static void BMagic_TyphoonSpiralHold(void) {
    PartyMember* effect;
    PartyMember* effect_for_facing;
    PartyMember* effect_for_setup;
    s32          wave;
    u8           ticks_remaining;

    SELF(PartyMember)->param.timer += 8;
    wave                     = ((rsin((g_FrameCount & 0x1F) << 7) << 5) >> 12) + 384;
    effect                   = SELF(PartyMember);
    COORD_INT(effect->pos.z) = (u16)COORD_INT(g_BattleEffectBattler->pos.z) + wave;
    ticks_remaining          = effect->arg.count - 1;
    effect->arg.count        = ticks_remaining;
    if (ticks_remaining != 0) {
        return;
    }
    if (SELF(PartyMember)->pick.variant == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    effect_for_facing              = SELF(PartyMember);
    effect_for_facing->param.timer = s_BMagicTyphoonFacingPhases[effect_for_facing->facing];
    effect_for_setup               = SELF(PartyMember);
    effect_for_setup->vars[1]      = 128;
    effect_for_setup->vars[2]      = 128;
    effect_for_setup->arg.count    = 16;
    effect_for_setup->vars[4]      = 24;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF690 */
MATCH static void BMagic_TyphoonSpiralSpin(void) {
    u8           counter;
    PartyMember* member;

    SELF(PartyMember)->param.timer += 4;
    member = SELF(PartyMember);
    member->vars[1] += member->vars[4];
    counter           = member->arg.count - 1;
    member->arg.count = counter;
    if (!(counter & BYTE_MASK)) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF700 */
MATCH static void BMagic_TyphoonSpiralFade(void) {
    u8           counter;
    s32          value;
    PartyMember* member;

    SELF(PartyMember)->param.timer += SELF(PartyMember)->timer >> 1;
    member          = SELF(PartyMember);
    counter         = member->timer - 1;
    value           = member->vars[4] - 2;
    member->timer   = counter;
    member->vars[4] = value;
    member->vars[1] += value;
    if (!(counter & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801EF78C */
MATCH static void BMagic_TyphoonSpiralSetMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    if (g_BattleEffectBattler->facing & 0x1) {
        setVector(&rot, 0, SELF(PartyMember)->vars[0], 0);
    } else {
        setVector(&rot, SELF(PartyMember)->vars[0], 0, 0);
    }
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* func_801EF88C */
MATCH static void BMagic_TyphoonSpiralDraw(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[1] + FIXED_MUL(rsin(0), SELF(PartyMember)->vars[2]);
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->vars[1];
    g_ScratchPad.cells.halves[2] = SELF(PartyMember)->param.timer;
    g_ScratchPad.cells.halves[3] = (g_ScratchPad.cells.halves[2] & 0x3F) << 6;
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[1]);
    for (i = 1; i < 32; i++) {
        g_ScratchPad.cells.halves[3] = ((i + g_ScratchPad.cells.halves[2]) & 0x3F) * 64;
        g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[1] + FIXED_MUL(rsin(i << 6), SELF(PartyMember)->vars[2]);
        g_ScratchPadVectors[0].vx    = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy    = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz    = 0;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = 0;
        g_ScratchPadVectors[2].vx    = g_ScratchPadVectors[3].vx;
        g_ScratchPadVectors[2].vy    = g_ScratchPadVectors[3].vy;
        g_ScratchPadVectors[2].vz    = 0;
        g_ScratchPadVectors[3].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[3].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[3].vz    = 0;
        prim                         = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        if (i < 8) {
            g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer * i;
            g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer;
        } else {
            g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer << 3;
            g_ScratchPad.cells.halves[5] = SELF(PartyMember)->timer;
        }
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4]);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5]);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
    }
}

/* D_801EEC04 */
static const BMagicTyphoonStepHandlers s_BMagicTyphoonStepHandlers = {
    {BMagic_TyphoonStart, BMagic_TyphoonHit, Effect_CountDownTimerNextStep, BMagic_TyphoonWait,
     Effect_MarkDamagedOnZeroTick}
};

/* D_801EFCBC */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_TyphoonSpiralRun};

/* D_801EFCC0 */
static u16 s_BMagicTyphoonRingSeeds[BMAGIC_TYPHOON_RING_SEED_COUNT] = {0x0002, 0x0006, 0x000D, 0x000B, 0x0000, 0x0008,
                                                                       0x0004, 0x000C, 0x0001, 0x0007, 0x0003, 0x0005,
                                                                       0x000E, 0x000A, 0x0009, 0x000F};

/* D_801EFCE0 */
static u16 s_BMagicTyphoonFacingPhases[BMAGIC_TYPHOON_FACING_PHASE_COUNT] = {0x000F, 0x0000, 0x001F, 0x002F};

/* D_801EFCE8 */
static PORT(const) Callback s_BMagicTyphoonSpiralStepHandlers[BMAGIC_TYPHOON_SPIRAL_STEP_COUNT] = {
    BMagic_TyphoonSpiralStart, BMagic_TyphoonSpiralGrow, BMagic_TyphoonSpiralHold, BMagic_TyphoonSpiralSpin,
    BMagic_TyphoonSpiralFade};
