/* magic125: one source file; the bytes show no boundary inside this image. */
#include "magic125_03.h"

#define BMAGIC_DIVINE_BREATH_BEAM_STEP_COUNT 6

static PORT(const) Callback s_BMagicDivineBreathBeamStepHandlers[BMAGIC_DIVINE_BREATH_BEAM_STEP_COUNT];

static void BMagic_DivineBreathSlotUpdate(void);
static void BMagic_DivineBreathBeamDrawWall(void);
static void BMagic_DivineBreathMoteDrawStar(void);
static void BMagic_DivineBreathMoteDrawRing(void);

static void BMagic_DivineBreathStart(void);

/* func_801EEC04 */
MATCH static void BMagic_DivineBreathTask(void) {
    PartyMember* saved_task;
    PartyMember* saved_battler;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_DivineBreathStart, Effect_MarkDamagedOnZeroTick);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_DivineBreathSlotUpdate);
}

/* func_801EED04 */
MATCH static void BMagic_DivineBreathStart(void) {
    u8 slot;
    u8 i;

    BMAGIC_CLEAR_EFFECTS(i);
    Battle_CenterCamera();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 92);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 1;
    SELF(PartyMember)->param.timer += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 92);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;
    g_BattleEffects[slot].arg.count    = 9;
    SELF(PartyMember)->param.timer += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEEC0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_DivineBreathBeamDrawDisc(void);

/* func_801EEF04 */
MATCH static void BMagic_DivineBreathBeamUpdate(void) {
    SYS_DISPATCH_TASK((g_BMagicEffectModeHandlers + 2), step, g_Self);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        if ((g_FrameCount & 0x1) == 0) {
            SELF(PartyMember)->tint.rgb.r = (RANDOM_MASK(3)) + 4;
            SELF(PartyMember)->tint.rgb.g = (RANDOM_MASK(3)) + 4;
            SELF(PartyMember)->tint.rgb.b = (RANDOM_MASK(3)) + 4;
        }
        Effect_SetActorMatrix();
        BMagic_DivineBreathBeamDrawDisc();
        BMagic_DivineBreathBeamDrawWall();
        PopMatrix();
    }
}

/* func_801EEFF8 */
MATCH static void BMagic_DivineBreathBeamPlace(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed + 0x04000000;
        SELF(PartyMember)->tint.rgb.r  = (RANDOM_MASK(3)) + 4;
        SELF(PartyMember)->tint.rgb.g  = (RANDOM_MASK(3)) + 4;
        SELF(PartyMember)->tint.rgb.b  = (RANDOM_MASK(3)) + 4;
        SELF(PartyMember)->vars[2]     = 0x100;
        SELF(PartyMember)->arg.count   = 0x10;
        SELF(PartyMember)->timer       = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF0F8 */
MATCH static void Effect_Rise(void) {
    PartyMember* work  = SELF(PartyMember);
    u8           timer = work->timer - 1;
    work->timer        = timer;
    work->pos.z.fixed += TO_COORD(-128);
    if (timer == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF148 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RiseUntilTimerZero.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF258 */
MATCH static void BMagic_DivineBreathBeamDrawDisc(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[2];
    g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPad.cells.halves[3] = (s8)SELF(PartyMember)->tint.rgb.r * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[4] = (s8)SELF(PartyMember)->tint.rgb.g * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.b * SELF(PartyMember)->arg.count;
    for (i = 1; i <= 16; i++) {
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(i << 8), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(i << 8), g_ScratchPad.cells.halves[0]), 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        prim                      = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        setRGB1(prim, 0x10, 0x10, 0x10);
        setRGB2(prim, 0x10, 0x10, 0x10);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EF508 */
MATCH static void BMagic_DivineBreathBeamDrawWall(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      x;
    s32      y;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[2];
    g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPad.cells.halves[3] = (s8)SELF(PartyMember)->tint.rgb.r * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[4] = (s8)SELF(PartyMember)->tint.rgb.g * SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.b * SELF(PartyMember)->arg.count;
    for (i = 1; i <= 32; i++) {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vz = -0x300;
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[2].vz = 0;
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz = -0x300;
        g_ScratchPadVectors[3].vx = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[3].vy = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[3].vz = 0;
        x                         = (g_ScratchPadVectors[1].vx << 9) + SELF(PartyMember)->pos.x.fixed;
        y                         = (g_ScratchPadVectors[1].vy << 9) + SELF(PartyMember)->pos.y.fixed;
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
        Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));
    }
}

/* BMagic_DivineBreathBeamWallRun */
/* BMagic_DivineBreathBeamWallRun */
/* func_801EF808 */
MATCH static void BMagic_DivineBreathBeamWallRun(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicDivineBreathBeamStepHandlers, BMagic_DivineBreathBeamDrawWall);
}

/* func_801EF890 */
MATCH static void BMagic_DivineBreathBurstWait(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        SELF(PartyMember)->tint.rgb.r  = 0xF;
        SELF(PartyMember)->tint.rgb.g  = 0xF;
        SELF(PartyMember)->tint.rgb.b  = 0xF;
        SELF(PartyMember)->vars[2]     = 0x100;
        SELF(PartyMember)->vars[5]     = 0x21;
        SELF(PartyMember)->arg.count   = 0x10;
        SELF(PartyMember)->timer       = 30;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF960 */
MATCH static void BMagic_DivineBreathBurstShrink(void) {
    PartyMember* battler;
    s32          speed;
    u8           i;
    u8           slot;

    speed = SELF(PartyMember)->vars[5];
    if (speed != 1) {
        SELF(PartyMember)->vars[5] = speed - 2;
    }
    SELF(PartyMember)->vars[2] -= SELF(PartyMember)->vars[5];
    if (SELF(PartyMember)->vars[2] < 0x30) {
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x01));
        for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {
            slot                                   = BMagic_AllocEffect();
            battler                                = g_BattleEffectBattler;
            BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
            BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
            BMAGIC_EFFECT_SLOTS[slot].target.party = battler;
            BMAGIC_EFFECT_SLOTS[slot].arg.count    = (i / 6) * 8 + RANDOM_MASK(7) + 1;
            g_BattleEffectBattler->param.timer += 1;
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFAB0 */
MATCH static void BMagic_DivineBreathBurstFade(void) {
    s32 level;
    u8  counter;

    level = SELF(PartyMember)->vars[2];
    if (level >= 9) {
        SELF(PartyMember)->vars[2] = level - 1;
    }
    if (g_FrameCount & 0x1) {
        counter                      = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count = counter;
        if (!(counter & BYTE_MASK)) {
            g_BattleEffectBattler->param.timer -= 1;
            Effect_Reset();
        }
    }
}

/* func_801EFB48 */
MATCH static void BMagic_DivineBreathSlotUpdate(void) {
    SYS_DISPATCH_TASK((s_BMagicDivineBreathBeamStepHandlers + 3), mode, g_Self);
}

/* func_801EFB8C */
MATCH static void BMagic_DivineBreathMoteUpdate(void) {
    s32 tpage;

    SYS_DISPATCH_BYTE((s_BMagicDivineBreathBeamStepHandlers + 4), SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        Battle_ProjectRange();
        BMagic_DivineBreathMoteDrawStar();
        BMagic_DivineBreathMoteDrawRing();
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    }
}

/* func_801EFCE4 */
MATCH static void BMagic_DivineBreathMoteLaunch(void) {
    s32 phase;

    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->vars[0]     = 5 * ONE;
        SELF(PartyMember)->vars[3]     = ONE / 8;
        SELF(PartyMember)->vars[2]     = TO_COORD(8);
        SELF(PartyMember)->vars[5]     = TO_COORD(4);
        g_ScratchPad.cells.halves[0]   = SELF(PartyMember)->vars[0];
        phase                          = (SELF(PartyMember)->param.timer & 7) * 8 + SELF(PartyMember)->arg.count;
        g_ScratchPad.cells.halves[2]   = BMAGIC_PHASE_ANGLE(phase);
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed +
                                         FIXED_MUL(rsin((s16)BMAGIC_PHASE_ANGLE(phase)), g_ScratchPad.cells.halves[0]);
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed +
                                         FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        SELF(PartyMember)->tint.rgb.r  = RANDOM_MASK(7) + 5;
        SELF(PartyMember)->tint.rgb.g  = RANDOM_MASK(7) + 5;
        SELF(PartyMember)->tint.rgb.b  = RANDOM_MASK(7) + 5;
        SELF(PartyMember)->arg.count   = 0;
        SELF(PartyMember)->timer       = 24;
        SELF(PartyMember)->header.step += 1;
    }
}

/* Orbits the effect around its battler, the radius shrinking each frame, and releases the battler once the radius is gone. */
/* func_801EFE8C */
MATCH static void BMagic_DivineBreathMoteOrbit(void) {
    s32 phase;

    SELF(PartyMember)->arg.count += 1;
    SELF(PartyMember)->vars[0] -= SELF(PartyMember)->vars[3];
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->vars[0];
    phase                        = (SELF(PartyMember)->param.timer & 7) * 8 + SELF(PartyMember)->arg.count;
    g_ScratchPad.cells.halves[2] = BMAGIC_PHASE_ANGLE(phase);
    SELF(PartyMember)->pos.x.fixed += FIXED_MUL(rsin((s16)BMAGIC_PHASE_ANGLE(phase)), g_ScratchPad.cells.halves[0]);
    SELF(PartyMember)->pos.y.fixed += FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
    SELF(PartyMember)->pos.z.fixed += SELF(PartyMember)->vars[2];
    if (SELF(PartyMember)->vars[0] == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Actor_Clear();
    }
}

/* func_801EFFC8 */
MATCH static void BMagic_DivineBreathMoteDrawStar(void) {
    POLY_G3* prim;
    s32      i;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->timer;
    g_ScratchPadVectors[0].vx    = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[0].vy    = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPad.cells.halves[3] = (s8)SELF(PartyMember)->tint.rgb.r * 16;
    g_ScratchPad.cells.halves[4] = (s8)SELF(PartyMember)->tint.rgb.g * 16;
    g_ScratchPad.cells.halves[5] = (s8)SELF(PartyMember)->tint.rgb.b * 16;
    for (i = 1; i < 9; i++) {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY2(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value, g_ScratchPadVectors[0].vx,
               g_ScratchPadVectors[0].vy);
        g_ScratchPadVectors[0].vx =
            SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]);
        prim->x2 = g_ScratchPadVectors[0].vx;
        g_ScratchPadVectors[0].vy =
            SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]);
        prim->y2 = g_ScratchPadVectors[0].vy;
        setRGB0(prim, 0xF0, 0xF0, 0xF0);
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

/* func_801F020C */
MATCH static void BMagic_DivineBreathMoteDrawRing(void) {
    POLY_G4* prim;
    s32      i;

    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->timer;
    g_ScratchPad.cells.halves[1] = SELF(PartyMember)->timer * 2;
    g_ScratchPadVectors[0].vx    = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[0].vy    = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]);
    g_ScratchPadVectors[1].vx    = SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[1].vy    = SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);
    for (i = 1; i < 9; i++) {
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, g_ScratchPadVectors[0].vx, g_ScratchPadVectors[0].vy);
        prim->x2 = g_ScratchPadVectors[1].vx;
        prim->y2 = g_ScratchPadVectors[1].vy;
        g_ScratchPadVectors[0].vx =
            SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[1]);
        prim->x1 = g_ScratchPadVectors[0].vx;
        g_ScratchPadVectors[0].vy =
            SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[1]);
        prim->y1 = g_ScratchPadVectors[0].vy;
        g_ScratchPadVectors[1].vx =
            SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]);
        prim->x3 = g_ScratchPadVectors[1].vx;
        g_ScratchPadVectors[1].vy =
            SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]);
        prim->y3 = g_ScratchPadVectors[1].vy;
        setRGB0(prim, 1, 1, 1);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5]);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));
    }
}

/* func_801F0524 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0588 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801F05D8 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_DivineBreathBeamUpdate, BMagic_DivineBreathBeamWallRun, BMagic_DivineBreathBeamPlace, Effect_Rise,
    Effect_RiseUntilTimerZero};
/* D_801F05EC */
static PORT(const) Callback s_BMagicDivineBreathBeamStepHandlers[BMAGIC_DIVINE_BREATH_BEAM_STEP_COUNT] = {
    BMagic_DivineBreathBurstWait,  BMagic_DivineBreathBurstShrink, BMagic_DivineBreathBurstFade,
    BMagic_DivineBreathMoteUpdate, BMagic_DivineBreathMoteLaunch,  BMagic_DivineBreathMoteOrbit};

/* D_801F0604 */
BattleEffect g_BMagicDivineBreathEffects[BMAGIC_DIVINE_BREATH_EFFECT_COUNT] = {0};
