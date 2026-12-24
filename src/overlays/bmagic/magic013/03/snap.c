#include "magic013_03.h"

#define BMAGIC_SNAP_WAVE_STEP_COUNT 5
#define BMAGIC_SNAP_SLOT_MODE_COUNT 1

typedef StepHandlers4 BMagicSnapStepHandlers;

static const BMagicSnapStepHandlers s_BMagicSnapStepHandlers;
static PORT(const) Callback s_BMagicSnapWaveStepHandlers[BMAGIC_SNAP_WAVE_STEP_COUNT];

static void BMagic_SnapSlotUpdate(void);
/* func_801EF4F0 */
static void BMagic_SnapUpperMatrix(void);
static void BMagic_SnapWaveDrawRingA(void);
/* func_801EF648 */
static void BMagic_SnapLowerMatrix(void);
static void BMagic_SnapWaveDrawRingB(void);
/* func_801F00A8 */
static void BMagic_SnapSparkMatrix(void);
static void BMagic_SnapSparkDraw(void);

/* func_801EEC14 */
MATCH static void BMagic_SnapTask(void) {
    BMagicSnapStepHandlers handlers = s_BMagicSnapStepHandlers;
    PartyMember*           saved_task;
    PartyMember*           saved_battler;
    u8                     i;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_SnapSlotUpdate);
}

/* func_801EED28 */
MATCH static void BMagic_SnapStart(void) {
    PartyMember* actor;
    PartyMember* task;
    u16*         dest;
    u16*         src;
    u32          effect_index;
    u8           i;

    BMAGIC_CLEAR_EFFECTS(i);
    actor                     = g_BattleSelectedActor;
    SELF(PartyMember)->facing = actor->facing;
    task                      = SELF(PartyMember);
    WorldPos_Copy(&task->pos, &actor->pos);
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    do {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
        i++;
    } while (i < 16);
    g_GfxPalettePending                        = 1;
    effect_index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 41) & BYTE_MASK;
    g_BattleEffects[effect_index].target.party = SELF(PartyMember);
    SELF(PartyMember)->param.timer             = 2;
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_Pause.inc.c"

/* func_801EEEA0 */
MATCH static void BMagic_SnapBuff(void) {
    u8*          selector;
    u32          slot;
    PartyMember* work;

    selector = (u8*)&g_Battle.target_selector;
    if (!(Battle_SlotIsBlocked(*selector) & BYTE_MASK) && (Battle_TryStatChange(1, *selector) & BYTE_MASK)) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72) & BYTE_MASK;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].pick.vars    = 4;
        g_BattleEffects[slot].arg.count    = 0x18;
        g_BattleEffects[slot].timer        = 4;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer += 1;
    }
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEFD0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF014 */
MATCH static void BMagic_SnapWaveUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicSnapWaveStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        BMagic_SnapUpperMatrix();
        BMagic_SnapWaveDrawRingA();
        PopMatrix();
        BMagic_SnapLowerMatrix();
        BMagic_SnapWaveDrawRingB();
        PopMatrix();
    }
}

/* func_801EF0A4 */
MATCH static void BMagic_SnapWaveStart(void) {
    SELF(PartyMember)->facing  = g_BattleEffectBattler->facing;
    SELF(PartyMember)->vars[0] = 0x20000;
    SELF(PartyMember)->vars[1] = 0;
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + TO_COORD(256);
    SELF(PartyMember)->vars[0]     = -0x6000;
    SELF(PartyMember)->vars[1]     = 0;
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pick.vars   = 0;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 16;
    SELF(PartyMember)->timer       = 4;
    SELF(PartyMember)->header.step += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpWorkByteAndStep.inc.c"

/* func_801EF1F0 */
MATCH static void BMagic_SnapWaveBurst(void) {
    s32 i;
    u8  slot;
    u8  timer;

    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    timer                        = SELF(PartyMember)->arg.count - 4;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        for (i = 0; i < 32; i++) {
            slot = BMagic_AllocEffect();
            if (slot != 0xFF) {
                BMAGIC_EFFECT_SLOTS[slot].target.party = SELF(PartyMember);
                BMAGIC_EFFECT_SLOTS[slot].header.flags |= 0x41;
                BMAGIC_EFFECT_SLOTS[slot].param.timer = i;
                BMAGIC_EFFECT_SLOTS[slot].arg.count   = RANDOM_MASK(7) + 1;
                SELF(PartyMember)->param.timer += 1;
            }
        }
        if (SELF(PartyMember)->timer == 4) {
            Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
        }
        SELF(PartyMember)->vars[0] = 0x3000;
        SELF(PartyMember)->vars[1] = 0;
        Effect_RotatePosition(SELF(PartyMember));
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF36C */
MATCH static void BMagic_SnapWaveSwing(void) {
    s32 limit;
    u8  count;

    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    limit                        = SELF(PartyMember)->timer == 1 ? 12 : 16;
    count                        = SELF(PartyMember)->arg.count + 2;
    SELF(PartyMember)->arg.count = count;
    if (count == limit) {
        if (--SELF(PartyMember)->timer == 0) {
            Battle_MarkDamaged(g_Battle.target_selector);
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 1));
            g_BattleEffectBattler->param.timer -= 1;
            SELF(PartyMember)->header.step += 1;
        } else {
            SELF(PartyMember)->vars[0] = -0x6000;
            SELF(PartyMember)->vars[1] = 0;
            Effect_RotatePosition(SELF(PartyMember));
            SELF(PartyMember)->header.step -= 1;
        }
    }
}

/* func_801EF484 */
MATCH static void BMagic_SnapWaveEnd(void) {
    PartyMember* work;
    PartyMember* active;

    work = SELF(PartyMember);
    if (work->param.timer == 0) {
        work->pick.vars = work->pick.vars - 1;
        if (work->pick.vars == 0) {
            active              = g_BattleEffectBattler;
            active->param.timer = active->param.timer - 1;
            Effect_Reset();
        }
    }
}

/* func_801EF4F0 */
MATCH static void BMagic_SnapUpperMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    switch (SELF(PartyMember)->facing) {
        case 0:
            rot.vx = 0;
            rot.vy = ONE - BMAGIC_PHASE_ANGLE(SELF(PartyMember)->arg.count);
            break;
        case 1:
            rot.vx = BMAGIC_PHASE_ANGLE(SELF(PartyMember)->arg.count);
            rot.vy = 0;
            break;
        case 2:
            rot.vx = 0;
            rot.vy = BMAGIC_PHASE_ANGLE(SELF(PartyMember)->arg.count);
            break;
        case 3:
            rot.vx = ONE - BMAGIC_PHASE_ANGLE(SELF(PartyMember)->arg.count);
            rot.vy = 0;
            break;
    }
    rot.vz = 0;
    setVector(&pos, (SELF(PartyMember)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN,
              (SELF(PartyMember)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN,
              -(COORD_INT(SELF(PartyMember)->pos.z) + 0x20) / 2);
    RotTransMatrix(&pos, matrix, &flags);
    Camera_SetModelMatrix(&rot, &matrix);
}

/* func_801EF648 */
MATCH static void BMagic_SnapLowerMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    switch (SELF(PartyMember)->facing) {
        case 0:
            rot.vx = 0;
            rot.vy = BMAGIC_PHASE_ANGLE(SELF(PartyMember)->arg.count);
            break;
        case 1:
            rot.vx = ONE - BMAGIC_PHASE_ANGLE(SELF(PartyMember)->arg.count);
            rot.vy = 0;
            break;
        case 2:
            rot.vx = 0;
            rot.vy = ONE - BMAGIC_PHASE_ANGLE(SELF(PartyMember)->arg.count);
            break;
        case 3:
            rot.vx = BMAGIC_PHASE_ANGLE(SELF(PartyMember)->arg.count);
            rot.vy = 0;
            break;
    }
    rot.vz = 0;
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* func_801EF79C */
MATCH static void BMagic_SnapWaveDrawRingA(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    MAGIC013_DRAW_WAVE_BAND(-80);
}

/* func_801EFAA8 */
MATCH static void BMagic_SnapWaveDrawRingB(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    MAGIC013_DRAW_WAVE_BAND(80);
}

static PORT(const) Callback s_BMagicSnapSlotModeHandlers[BMAGIC_SNAP_SLOT_MODE_COUNT];

/* func_801EFDB4 */
MATCH static void BMagic_SnapSlotUpdate(void) {
    SYS_DISPATCH_TASK(s_BMagicSnapSlotModeHandlers, mode, g_Self);
}

/* func_801EFDF8 */
MATCH static void BMagic_SnapSparkUpdate(void) {
    SYS_DISPATCH_BYTE(g_BMagicSnapSparkStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->arg.count != 0) {
        BMagic_SnapSparkMatrix();
        BMagic_SnapSparkDraw();
        PopMatrix();
    }
}

/* func_801EFE80 */
MATCH void BMagic_SnapSparkLaunch(void) {
    PartyMember* actor;
    s32*         angle_cell;
    u8           count;
    u8           phase;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        phase                          = SELF(PartyMember)->param.timer;
        angle_cell                     = &g_ScratchPad.cells.words[1];
        *angle_cell                    = phase << 7;
        actor                          = g_Battle.selected_actor;
        SELF(PartyMember)->pos.x.fixed = actor->pos.x.fixed + ((rsin(*angle_cell) * 0x100) >> 9);
        SELF(PartyMember)->pos.y.fixed = actor->pos.y.fixed + ((rcos(*angle_cell) * 0x100) >> 9);
        SELF(PartyMember)->pos.z.fixed = actor->pos.z.fixed;
        SELF(PartyMember)->vars[2]     = RANDOM_MASK(7) + 0x80;
        SELF(PartyMember)->vars[5]     = -0xC;
        SELF(PartyMember)->arg.count   = 16;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EFF88 */
MATCH void BMagic_SnapSparkFly(void) {
    s32* angle_cell;

    angle_cell  = &g_ScratchPad.cells.words[1];
    *angle_cell = SELF(PartyMember)->param.timer << 7;
    SELF(PartyMember)->pos.x.fixed += (rsin(*angle_cell) * 0x400) >> 9;
    SELF(PartyMember)->pos.y.fixed += (rcos(*angle_cell) * 0x400) >> 9;
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    COORD_INT(SELF(PartyMember)->pos.z) += SELF(PartyMember)->vars[2];
    if (--SELF(PartyMember)->arg.count == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.flags = 0;
        SELF(PartyMember)->header.mode  = 0;
        SELF(PartyMember)->header.step  = 0;
        SELF(PartyMember)->sub.sub_step = 0;
        SELF(PartyMember)->pick.vars    = 0;
    }
}

/* func_801F00A8 */
MATCH static void BMagic_SnapSparkMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    setVector(&rot, 0, 0, BMAGIC_PHASE_ANGLE(SELF(PartyMember)->arg.count));
    BMAGIC_PROJECT_ACTOR_MATRIX(SELF(PartyMember));
}

/* func_801F0164 */
MATCH static void BMagic_SnapSparkDraw(void) {
    POLY_F3* prim;
    s32      depth;
    s32      flag;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_F3);
    SetPolyF3(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setVector(&g_ScratchPadVectors[0], (u32)rsin(0) >> 8, (u32)rcos(0) >> 8, 0);
    setVector(&g_ScratchPadVectors[1], (u32)rsin(DEG(120)) >> 8, (u32)rcos(DEG(120)) >> 8, 0);
    setVector(&g_ScratchPadVectors[2], (u32)rsin(DEG(240)) >> 8, (u32)rcos(DEG(240)) >> 8, 0);
    RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                  (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
    setRGB0(prim, RANDOM_MASK(0xF) * SELF(PartyMember)->arg.count, RANDOM_MASK(0xF) * SELF(PartyMember)->arg.count,
            RANDOM_MASK(0xF) * SELF(PartyMember)->arg.count);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_F3));
}

/* func_801F0358 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* D_801EEC04 */
static const BMagicSnapStepHandlers s_BMagicSnapStepHandlers = {
    {BMagic_SnapStart, Effect_Pause, BMagic_SnapBuff, Effect_StartOnZeroTick}
};

/* D_801F03BC */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_SnapWaveUpdate};

/* D_801F03C0 */
static PORT(const) Callback s_BMagicSnapWaveStepHandlers[BMAGIC_SNAP_WAVE_STEP_COUNT] = {
    BMagic_SnapWaveStart, Effect_CountUpWorkByteAndStep, BMagic_SnapWaveBurst, BMagic_SnapWaveSwing,
    BMagic_SnapWaveEnd};

/* D_801F03D4 */
u8 g_BMagicSnapWaveAngles[BMAGIC_SNAP_WAVE_ANGLE_COUNT] = {16, 8, 0, 24};

/* D_801F03D8 */
static PORT(const) Callback s_BMagicSnapSlotModeHandlers[BMAGIC_SNAP_SLOT_MODE_COUNT] = {BMagic_SnapSparkUpdate};

/* D_801F03DC */
PORT(const)
Callback g_BMagicSnapSparkStepHandlers[BMAGIC_SNAP_SPARK_STEP_COUNT] = {BMagic_SnapSparkLaunch, BMagic_SnapSparkFly};

/* D_801F03E4 */
BattleEffect g_BMagicSnapEffects[BMAGIC_SNAP_EFFECT_COUNT] = {0};
