/* magic079: one source file; the bytes show no boundary inside this image. */
#include "magic079_03.h"

#define BMAGIC_DRAIN_ORB_A_STEP_COUNT       5
#define BMAGIC_DRAIN_ORB_B_STEP_COUNT       5
#define BMAGIC_DRAIN_ORB_BRIGHT_PULSE_COUNT 16
#define BMAGIC_DRAIN_ORB_DIM_PULSE_COUNT    16
#define BMAGIC_DRAIN_ORB_C_STEP_COUNT       4
#define BMAGIC_DRAIN_ORB_DISC_STEP_COUNT    4
#define BMAGIC_DRAIN_DISC_SHADE_COUNT       16

static PORT(const) Callback s_BMagicDrainOrbAStepHandlers[BMAGIC_DRAIN_ORB_A_STEP_COUNT];
static PORT(const) Callback s_BMagicDrainOrbBStepHandlers[BMAGIC_DRAIN_ORB_B_STEP_COUNT];
static s32 s_BMagicDrainOrbBrightPulse[BMAGIC_DRAIN_ORB_BRIGHT_PULSE_COUNT];
static s32 s_BMagicDrainOrbDimPulse[BMAGIC_DRAIN_ORB_DIM_PULSE_COUNT];
static PORT(const) Callback s_BMagicDrainOrbCStepHandlers[BMAGIC_DRAIN_ORB_C_STEP_COUNT];
static PORT(const) Callback s_BMagicDrainOrbDiscStepHandlers[BMAGIC_DRAIN_ORB_DISC_STEP_COUNT];
static s32 s_BMagicDrainDiscShades[BMAGIC_DRAIN_DISC_SHADE_COUNT];

static void BMagic_DrainStart(void);

/* func_801EEC04 */
MATCH static void BMagic_DrainTask(void) {
    ACTOR_RUN_MODE_HANDLER(BMagic_DrainStart, Effect_MarkDamagedOnZeroTick);
}

/* func_801EEC5C */
MATCH static void BMagic_DrainStart(void) {
    u8           i;
    u32          slot;
    PartyMember* work;

    SELF(PartyMember)->param.timer = 0;
    for (i = 0; i < 4; i++) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 43) & BYTE_MASK;
        work                               = SELF(PartyMember);
        g_BattleEffects[slot].header.mode  = i;
        g_BattleEffects[slot].header.step  = 0;
        g_BattleEffects[slot].arg.count    = 0x10;
        g_BattleEffects[slot].target.party = work;
        SELF(PartyMember)->param.timer     = SELF(PartyMember)->param.timer + 1;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode + 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EED98 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_DrainOrbDraw(void);
static void BMagic_DrainOrbDrawDisc(void);

/* func_801EEDDC */
MATCH static void BMagic_DrainOrbATask(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicDrainOrbAStepHandlers, BMagic_DrainOrbDraw);
}

/* func_801EEE64 */
MATCH static void BMagic_DrainOrbAPlace(void) {
    SELF(PartyMember)->pos.x.fixed = g_BattleSelectedActor->pos.x.fixed - 0x4000;
    SELF(PartyMember)->pos.y.fixed = g_BattleSelectedActor->pos.y.fixed - 0x4000;
    SELF(PartyMember)->pos.z.fixed = g_BattleSelectedActor->pos.z.fixed + 0x04000000;
    SELF(PartyMember)->param.timer = 16;
    SELF(PartyMember)->arg.count   = 0x10;
    SELF(PartyMember)->timer       = 176;
    SELF(PartyMember)->header.step++;
}

/* func_801EEEE4 */
MATCH static void BMagic_DrainOrbASink(void) {
    PartyMember* work = SELF(PartyMember);
    u8           timer;

    COORD_INT(work->pos.z) -= 0x40;

    timer           = work->arg.count - 1;
    work->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EEF34 */
MATCH static void BMagic_DrainOrbARun(void) {
    u8 count;
    u8 timer;

    count = SELF(PartyMember)->arg.count;
    if ((count & BYTE_MASK) != 0x20) {
        SELF(PartyMember)->arg.count = count + 1;
    }
    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if ((timer & BYTE_MASK) == 0x30) {
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EEFB8 */
MATCH static void BMagic_DrainOrbASignal(void) {
    u8 count;
    u8 timer_next;

    count = SELF(PartyMember)->arg.count;
    if ((count & BYTE_MASK) != 0x20) {
        SELF(PartyMember)->arg.count = count + 1;
    }
    timer_next               = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer_next;
    if ((timer_next & BYTE_MASK) == 16) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF048 */
MATCH static void BMagic_DrainOrbAEnd(void) {
    PartyMember* work;

    work              = SELF(PartyMember);
    work->timer       = work->timer - 1;
    work              = SELF(PartyMember);
    work->param.timer = work->param.timer - 1;
    if (work->param.timer == 0) {
        Effect_Reset();
    }
}

/* func_801EF0A8 */
MATCH static void BMagic_DrainOrbRun(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicDrainOrbBStepHandlers, BMagic_DrainOrbDraw);
}

/* func_801EF130 */
MATCH static void BMagic_DrainOrbBPlace(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->pos.x.fixed = g_BattleActiveActor->pos.x.fixed - 0x4000;
        SELF(PartyMember)->pos.y.fixed = g_BattleActiveActor->pos.y.fixed - 0x4000;
        SELF(PartyMember)->pos.z.fixed = g_BattleActiveActor->pos.z.fixed + 0x04000000;
        SELF(PartyMember)->param.timer = 16;
        SELF(PartyMember)->arg.count   = 0x10;
        SELF(PartyMember)->timer       = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF1DC */
MATCH static void BMagic_DrainOrbBDrop(void) {
    PartyMember* work;
    u8           timer;

    work  = SELF(PartyMember);
    timer = work->arg.count - 1;
    COORD_INT(work->pos.z) -= 64;
    work->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->arg.count   = 0x20;
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF23C */
MATCH static void BMagic_DrainOrbBRun(void) {
    u8 count;
    u8 timer;

    count = SELF(PartyMember)->arg.count;
    if (count != 0) {
        SELF(PartyMember)->arg.count = count - 1;
    }
    timer                    = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = timer;
    if ((timer & BYTE_MASK) == 0x80) {
        SELF(PartyMember)->arg.count = 0x20;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF2BC */
MATCH static void BMagic_DrainOrbBWait(void) {
    u8 count;
    u8 timer_next;

    count = SELF(PartyMember)->arg.count;
    if (count != 0) {
        SELF(PartyMember)->arg.count = count - 1;
    }
    timer_next               = SELF(PartyMember)->timer + 1;
    SELF(PartyMember)->timer = timer_next;
    if ((timer_next & BYTE_MASK) == 160) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF348 */
MATCH static void BMagic_DrainOrbBEnd(void) {
    PartyMember* work;

    work              = SELF(PartyMember);
    work->timer       = work->timer + 1;
    work              = SELF(PartyMember);
    work->param.timer = work->param.timer - 1;
    if (work->param.timer == 0) {
        Effect_Reset();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* Draws the effect's spiral. */
/* func_801EF458 */
MATCH static void BMagic_DrainOrbDraw(void) {
    POLY_G4* prim;
    SVECTOR  sway;
    SVECTOR  sway2;
    s32      p;
    s32      flag;
    s32      ring;
    s32      step;
    s32      hit;
    s32      swing;
    s16*     angle;
    s32      tick;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256), NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(DR_MODE));
    angle                        = &g_ScratchPad.cells.halves[7];
    tick                         = SELF(PartyMember)->param.timer << 1;
    g_ScratchPad.cells.halves[2] = 0;
    *angle                       = tick;
    sway.vx                      = FIXED_MUL(3, rsin((g_FrameCount & 0x3F) << 6));
    g_ScratchPad.cells.halves[6] = SELF(PartyMember)->timer & 0xF;
    if (SELF(PartyMember)->header.step >= 2) {
        g_ScratchPad.cells.halves[4] = s_BMagicDrainOrbBrightPulse[g_ScratchPad.cells.halves[6]];
        g_ScratchPad.cells.halves[0] = *angle + ((rsin(g_ScratchPad.cells.halves[6] << 8) << 2) >> 12);
        if (SELF(PartyMember)->header.mode != 0 && SELF(PartyMember)->arg.count != 0) {
            g_ScratchPad.cells.halves[4] = s_BMagicDrainOrbDimPulse[g_ScratchPad.cells.halves[6]];
            g_ScratchPad.cells.halves[0] = *angle + ((rsin(g_ScratchPad.cells.halves[6] << 8) << 2) >> 12);
        }
    } else {
        g_ScratchPad.cells.halves[4] = s_BMagicDrainOrbDimPulse[g_ScratchPad.cells.halves[6]];
        g_ScratchPad.cells.halves[0] = *angle + ((rsin(g_ScratchPad.cells.halves[6] << 8) << 2) >> 12);
    }
    for (ring = 1; ring < 25; ring++) {
        g_ScratchPad.cells.halves[3] = g_ScratchPad.cells.halves[2];
        g_ScratchPad.cells.halves[2] = -(ring * 40);
        sway2.vx                     = sway.vx;
        swing                        = 3 * rsin(((g_FrameCount + ring) & 0x3F) << 6);
        sway.vx                      = FIXED_MUL(swing, ring);
        g_ScratchPad.cells.halves[1] = g_ScratchPad.cells.halves[0];
        g_ScratchPad.cells.halves[5] = g_ScratchPad.cells.halves[4];
        g_ScratchPad.cells.halves[6] = (SELF(PartyMember)->timer + ring) & 0xF;
        switch (SELF(PartyMember)->header.step) {
            case 2:
                g_ScratchPad.cells.halves[4] = s_BMagicDrainOrbBrightPulse[g_ScratchPad.cells.halves[6]];
                if (g_ScratchPad.cells.halves[6] < 8) {
                    g_ScratchPad.cells.halves[0] =
                        g_ScratchPad.cells.halves[7] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[6] << 8), ring * 3 + 4);
                } else {
                    g_ScratchPad.cells.halves[0] =
                        g_ScratchPad.cells.halves[7] + ((rsin(g_ScratchPad.cells.halves[6] << 8) << 2) >> 12);
                }
                /* FAKE: a volatile read keeps this arm apart from case 3's equal arm, which cross-jumping merges; best pure C 2 opcode hunks. */
                hit = SELF(PartyMember)->header.mode != 0 ? ring < FAKE_VOLATILE(u8, SELF(PartyMember)->arg.count)
                                                          : SELF(PartyMember)->arg.count < ring;
                if (hit) {
                    g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[7];
                    g_ScratchPad.cells.halves[4] = s_BMagicDrainOrbDimPulse[g_ScratchPad.cells.halves[6]];
                }
                break;
            case 3:
                g_ScratchPad.cells.halves[4] = s_BMagicDrainOrbBrightPulse[g_ScratchPad.cells.halves[6]];
                if (g_ScratchPad.cells.halves[6] < 8) {
                    g_ScratchPad.cells.halves[0] =
                        g_ScratchPad.cells.halves[7] + FIXED_MUL(rsin(g_ScratchPad.cells.halves[6] << 8), ring * 3 + 4);
                } else {
                    g_ScratchPad.cells.halves[0] =
                        g_ScratchPad.cells.halves[7] + ((rsin(g_ScratchPad.cells.halves[6] << 8) << 2) >> 12);
                }
                hit = SELF(PartyMember)->header.mode == 0 ? ring < SELF(PartyMember)->arg.count
                                                          : SELF(PartyMember)->arg.count < ring;
                if (hit) {
                    g_ScratchPad.cells.halves[0] = g_ScratchPad.cells.halves[7];
                    g_ScratchPad.cells.halves[4] = s_BMagicDrainOrbDimPulse[g_ScratchPad.cells.halves[6]];
                }
                break;
            default:
                g_ScratchPad.cells.halves[4] = s_BMagicDrainOrbDimPulse[g_ScratchPad.cells.halves[6]];
                g_ScratchPad.cells.halves[0] =
                    g_ScratchPad.cells.halves[7] + ((rsin(g_ScratchPad.cells.halves[6] << 8) << 2) >> 12);
                break;
        }
        g_ScratchPadVectors[1].vx = sway.vx + FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz = g_ScratchPad.cells.halves[2];
        g_ScratchPadVectors[3].vx = sway2.vx + FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[3].vy = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
        g_ScratchPadVectors[3].vz = g_ScratchPad.cells.halves[3];
        for (step = 1; step < 9; step++) {
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz;
            g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz;
            g_ScratchPadVectors[1].vx = sway.vx + FIXED_MUL(rcos(step << 9), g_ScratchPad.cells.halves[0]);
            g_ScratchPadVectors[1].vy = FIXED_MUL(rsin(step << 9), g_ScratchPad.cells.halves[0]);
            g_ScratchPadVectors[1].vz = g_ScratchPad.cells.halves[2];
            g_ScratchPadVectors[3].vx = sway2.vx + FIXED_MUL(rcos(step << 9), g_ScratchPad.cells.halves[1]);
            g_ScratchPadVectors[3].vy = FIXED_MUL(rsin(step << 9), g_ScratchPad.cells.halves[1]);
            g_ScratchPadVectors[3].vz = g_ScratchPad.cells.halves[3];
            prim                      = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4] / 3,
                    g_ScratchPad.cells.halves[4] / 2);
            setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4] / 3,
                    g_ScratchPad.cells.halves[4] / 2);
            setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5] / 3,
                    g_ScratchPad.cells.halves[5] / 2);
            setRGB3(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[5] / 3,
                    g_ScratchPad.cells.halves[5] / 2);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &p, &flag);
            Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 0, sizeof(POLY_G4));
        }
    }
}

/* BMagic_DrainOrbDiscRun */
/* BMagic_DrainOrbDiscRun */
/* func_801EFBEC */
MATCH static void BMagic_DrainOrbDiscRun(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicDrainOrbCStepHandlers, BMagic_DrainOrbDrawDisc);
}

/* func_801EFC74 */
MATCH static void BMagic_DrainOrbCPlace(void) {
    PartyMember* src;

    src                            = g_Battle.selected_actor;
    SELF(PartyMember)->pos.x.fixed = src->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = src->pos.y.fixed;
    SELF(PartyMember)->pos.z       = src->pos.z;
    SELF(PartyMember)->arg.count   = 4;
    SELF(PartyMember)->timer       = 176;
    SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

/* func_801EFD2C */
MATCH static void BMagic_DrainOrbCWait(void) {
    SELF(PartyMember)->timer -= 1;
    if (g_BattleEffectBattler->param.timer == SELF(PartyMember)->header.mode) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFD84 */
MATCH static void BMagic_DrainOrbCEnd(void) {
    PartyMember* work;
    PartyMember* active;

    work            = SELF(PartyMember);
    work->timer     = work->timer - 1;
    work            = SELF(PartyMember);
    work->arg.count = work->arg.count - 1;
    if (work->arg.count == 4) {
        active              = g_BattleEffectBattler;
        active->param.timer = active->param.timer - 1;
        Effect_Reset();
    }
}

/* BMagic_DrainOrbDiscUpdate */
/* BMagic_DrainOrbDiscUpdate */
/* func_801EFE00 */
MATCH static void BMagic_DrainOrbDiscUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicDrainOrbDiscStepHandlers, BMagic_DrainOrbDrawDisc);
}

/* func_801EFE88 */
MATCH static void BMagic_DrainOrbDiscPlace(void) {
    PartyMember* src;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        src                            = g_BattleActiveActor;
        SELF(PartyMember)->pos.x.fixed = src->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = src->pos.y.fixed;
        SELF(PartyMember)->pos.z       = src->pos.z;
        SELF(PartyMember)->arg.count   = 4;
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EFF08 */
MATCH static void BMagic_DrainOrbCountUp(void) {
    BMAGIC_COUNT_UP_AND_STEP();
}

/* func_801EFF58 */
MATCH static void BMagic_DrainOrbDiscWait(void) {
    SELF(PartyMember)->timer += 1;
    if (g_BattleEffectBattler->param.timer == SELF(PartyMember)->header.mode) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFFB0 */
MATCH static void BMagic_DrainOrbDiscEnd(void) {
    PartyMember* work;
    PartyMember* active;

    work            = SELF(PartyMember);
    work->timer     = work->timer + 1;
    work            = SELF(PartyMember);
    work->arg.count = work->arg.count - 1;
    if (work->arg.count == 4) {
        active              = g_BattleEffectBattler;
        active->param.timer = active->param.timer - 1;
        Effect_Reset();
    }
}

/* func_801F002C */
MATCH static void BMagic_DrainOrbDrawDisc(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;
    s32      shade;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count << 4;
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
        shade                        = s_BMagicDrainDiscShades[SELF(PartyMember)->timer & 0xF];
        g_ScratchPad.cells.halves[4] = shade;
        setRGB0(prim, shade, 240, 240);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* D_801F02A4 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_DrainOrbATask, BMagic_DrainOrbRun,
                                                                 BMagic_DrainOrbDiscRun, BMagic_DrainOrbDiscUpdate};

/* D_801F02B4 */
static PORT(const) Callback s_BMagicDrainOrbAStepHandlers[BMAGIC_DRAIN_ORB_A_STEP_COUNT] = {
    BMagic_DrainOrbAPlace, BMagic_DrainOrbASink, BMagic_DrainOrbARun, BMagic_DrainOrbASignal, BMagic_DrainOrbAEnd};

/* D_801F02C8 */
static PORT(const) Callback s_BMagicDrainOrbBStepHandlers[BMAGIC_DRAIN_ORB_B_STEP_COUNT] = {
    BMagic_DrainOrbBPlace, BMagic_DrainOrbBDrop, BMagic_DrainOrbBRun, BMagic_DrainOrbBWait, BMagic_DrainOrbBEnd};

/* D_801F02DC */
static s32 s_BMagicDrainOrbBrightPulse[BMAGIC_DRAIN_ORB_BRIGHT_PULSE_COUNT] = {96, 128, 160, 192, 192, 160, 128, 96,
                                                                               64, 32,  16,  8,   8,   16,  32,  64};

/* D_801F031C */
static s32 s_BMagicDrainOrbDimPulse[BMAGIC_DRAIN_ORB_DIM_PULSE_COUNT] = {64, 32, 16, 8, 8, 16, 32, 64,
                                                                         64, 32, 16, 8, 8, 16, 32, 64};

/* D_801F035C */
static PORT(const) Callback s_BMagicDrainOrbCStepHandlers[BMAGIC_DRAIN_ORB_C_STEP_COUNT] = {
    BMagic_DrainOrbCPlace, Effect_CountUpAndStep, BMagic_DrainOrbCWait, BMagic_DrainOrbCEnd};

/* D_801F036C */
static PORT(const) Callback s_BMagicDrainOrbDiscStepHandlers[BMAGIC_DRAIN_ORB_DISC_STEP_COUNT] = {
    BMagic_DrainOrbDiscPlace, BMagic_DrainOrbCountUp, BMagic_DrainOrbDiscWait, BMagic_DrainOrbDiscEnd};

/* D_801F037C */
static s32 s_BMagicDrainDiscShades[BMAGIC_DRAIN_DISC_SHADE_COUNT] = {96,  64,  32,  16,  16,  32,  64,  96,
                                                                     128, 160, 192, 224, 224, 192, 160, 128};
