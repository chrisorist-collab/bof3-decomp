/* magic086: one source file; the bytes show no boundary inside this image. */
#include "magic086_03.h"

#define BMAGIC_BARRIER_DISC_STEP_COUNT  3
#define BMAGIC_BARRIER_RING_STEP_COUNT  6
#define BMAGIC_BARRIER_SPARK_STEP_COUNT 3

static PORT(const) Callback s_BMagicBarrierDiscStepHandlers[BMAGIC_BARRIER_DISC_STEP_COUNT];
static PORT(const) Callback s_BMagicBarrierRingStepHandlers[BMAGIC_BARRIER_RING_STEP_COUNT];
static PORT(const) Callback s_BMagicBarrierSparkStepHandlers[BMAGIC_BARRIER_SPARK_STEP_COUNT];

#include "overlays/bmagic/shared/Effect_DispatchMode.inc.c"

/* func_801EEC94 */
MATCH void BMagic_BarrierStart(void) {
    PartyMember* actor;
    PartyMember* task;
    u8           slot;

    actor                                  = g_Battle.selected_actor;
    task                                   = SELF(PartyMember);
    task->pos.x.fixed                      = actor->pos.x.fixed;
    task->pos.y.fixed                      = actor->pos.y.fixed;
    task->pos.z.fixed                      = actor->pos.z.fixed;
    slot                                   = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 29);
    g_BattleEffects[slot].target.party     = SELF(PartyMember);
    g_BattleEffects[slot].header.mode      = 0;
    g_BattleEffects[slot].arg.count        = 0;
    g_BattleEffects[slot].timer            = 0;
    g_BattleEffects[slot].pos.x            = SELF(PartyMember)->pos.x;
    g_BattleEffects[slot].pos.y            = SELF(PartyMember)->pos.y;
    COORD_INT(g_BattleEffects[slot].pos.z) = COORD_INT(SELF(PartyMember)->pos.z);
    slot                                   = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 29);
    g_BattleEffects[slot].target.party     = SELF(PartyMember);
    g_BattleEffects[slot].header.mode      = 1;
    g_BattleEffects[slot].param.timer      = 48;
    g_BattleEffects[slot].arg.count        = 0;
    g_BattleEffects[slot].timer            = 0;
    g_BattleEffects[slot].pos.x            = SELF(PartyMember)->pos.x;
    g_BattleEffects[slot].pos.y            = SELF(PartyMember)->pos.y;
    COORD_INT(g_BattleEffects[slot].pos.z) = COORD_INT(SELF(PartyMember)->pos.z);
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEE44 */
MATCH void BMagic_BarrierTint(void) {
    PartyMember* battler;

    battler = g_Battle.selected_actor;
    if (SELF(PartyMember)->param.timer == 1) {
        GFX_PaletteFreeFadeTarget(battler);
        SELF(PartyMember)->timer     = GFX_PaletteAllocFade(battler, 1, 1, 1, 0);
        SELF(PartyMember)->arg.count = 0x10;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_BrightenPalette.inc.c"

/* func_801EEFF0 */
MATCH void BMagic_BarrierWaitRings(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    if (work->param.timer == 2) {
        work->header.mode = (work->header.mode + 1);
    }
}

/* func_801EF024 */
MATCH void BMagic_BarrierFade(void) {
    PartyMember* battler;

    battler = g_Battle.selected_actor;
    g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r == 0) {
        GFX_PaletteFreeFadeTarget(battler);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        SELF(PartyMember)->header.mode++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PlayOnIdleTick.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF278 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_BarrierDiscDraw(void);
static void BMagic_BarrierRingDraw(void);
static void BMagic_BarrierSparkDraw(void);

/* func_801EF2BC */
MATCH static void BMagic_BarrierDiscUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicBarrierDiscStepHandlers, SELF(PartyMember)->header.step);
    BMAGIC_DRAW_IF_ALIVE(BMagic_BarrierDiscDraw);
}

/* func_801EF334 */
MATCH static void BMagic_BarrierDiscGrow(void) {
    SELF(PartyMember)->arg.count += 1;
    SELF(PartyMember)->timer += 1;
    if (SELF(PartyMember)->arg.count == 0x10) {
        BMagic_NextStep();
    }
}

/* func_801EF3A0 */
MATCH static void BMagic_BarrierDiscWait(void) {
    PartyMember* active;
    PartyMember* work;

    active = g_BattleEffectBattler;
    if (active->param.timer == 2) {
        work              = SELF(PartyMember);
        work->header.step = work->header.step + 1;
    }
}

/* func_801EF3E0 */
MATCH static void BMagic_BarrierDiscEnd(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        Effect_Reset();
    }
}

/* func_801EF424 */
MATCH static void BMagic_BarrierDiscDraw(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    SPAD_WORDS[0]             = SELF(PartyMember)->timer * 12;
    g_ScratchPadVectors[2].vx = FIXED_MUL(rsin(0), SPAD_WORDS[0]);
    g_ScratchPadVectors[2].vy = FIXED_MUL(rcos(0), SPAD_WORDS[0]);

    for (i = 1; i <= 32; i++) {
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(i << 7), SPAD_WORDS[0]),
                  FIXED_MUL(rcos(i << 7), SPAD_WORDS[0]), 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        prim                      = GFX_BeginPolyG3(1);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, SELF(PartyMember)->arg.count * 6, SELF(PartyMember)->arg.count * 6,
                SELF(PartyMember)->arg.count * 4);
        setRGB1(prim, SELF(PartyMember)->arg.count * 4, SELF(PartyMember)->arg.count * 4,
                SELF(PartyMember)->arg.count * 2);
        setRGB2(prim, prim->r1, prim->g1, prim->b1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801EF70C */
MATCH static void BMagic_BarrierRingUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicBarrierRingStepHandlers, SELF(PartyMember)->header.step);
    BMAGIC_DRAW_IF_ALIVE(BMagic_BarrierRingDraw);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpAndStep.inc.c"

/* func_801EF7D4 */
MATCH static void BMagic_BarrierRingGrow(void) {
    u8 count;

    SELF(PartyMember)->timer += 1;
    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) == 0x18) {
        g_BattleEffectBattler->param.timer = 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF850 */
MATCH static void BMagic_BarrierRingHold(void) {
    u8 timer;

    BMAGIC_STEP_TIMER(timer, 1, 22);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownTickerAndStep.inc.c"

/* func_801EF8EC */
MATCH static void BMagic_BarrierRingShrink(void) {
    SELF(PartyMember)->arg.count -= 1;
    SELF(PartyMember)->timer -= 1;
    if (SELF(PartyMember)->arg.count == 0x10) {
        g_BattleEffectBattler->param.timer = 2;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF974 */
MATCH static void BMagic_BarrierRingEnd(void) {
    u8 count;
    u8 timer_next;

    count = SELF(PartyMember)->arg.count;
    if (count != 0) {
        SELF(PartyMember)->arg.count = count - 1;
    }
    timer_next               = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer_next;
    if (!(timer_next & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer = 0xFF;
        Effect_Reset();
    }
}

/* Draws a ring of 64 semi-transparent Gouraud quads between the radii in scratch words 0 and 1. */
/* func_801EF9E0 */
MATCH static void BMagic_BarrierRingDraw(void) {
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      tpage;
    s32      i;
    s32      spark;
    s32      next;
    s32      x;
    s32      y;
    s32      wave;

    /* The ring uses these only on the same branch across RotTransPers4. */
    PORT(x = y = 0);

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    if (SELF(PartyMember)->header.step != 0) {
        SPAD_WORDS[0] = 0xC0;
    } else {
        SPAD_WORDS[0] = SELF(PartyMember)->arg.count * 12;
    }
    SPAD_WORDS[1] = SELF(PartyMember)->arg.count * 14;
    SPAD_WORDS[3] = SELF(PartyMember)->timer << 4;
    spark         = g_FrameCount & 7;
    next          = (g_FrameCount + 1) & 7;
    setVector(&g_ScratchPadVectors[3], FIXED_MUL(rcos(0), SPAD_WORDS[0]), FIXED_MUL(rsin(0), SPAD_WORDS[0]), 0);
    for (i = 1; i <= 64; i++) {
        if ((i & 7) == spark || (i & 7) == next || SELF(PartyMember)->header.step == 0) {
            g_ScratchPadVectors[0].vx = FIXED_MUL(rcos((i - 1) << 6), SPAD_WORDS[1]);
            g_ScratchPadVectors[0].vy = FIXED_MUL(rsin((i - 1) << 6), SPAD_WORDS[1]);
            g_ScratchPadVectors[0].vz = 0;
            setVector(&g_ScratchPadVectors[1], FIXED_MUL(rcos(i << 6), SPAD_WORDS[1]),
                      FIXED_MUL(rsin(i << 6), SPAD_WORDS[1]), 0);
            setVector(&g_ScratchPadVectors[2], g_ScratchPadVectors[3].vx, g_ScratchPadVectors[3].vy, 0);
            setVector(&g_ScratchPadVectors[3], FIXED_MUL(rcos(i << 6), SPAD_WORDS[0]),
                      FIXED_MUL(rsin(i << 6), SPAD_WORDS[0]), 0);
        } else {
            wave                      = ((i + g_FrameCount) & 0x1F) << 7;
            g_ScratchPadVectors[0].vx = FIXED_MUL(rcos((i - 1) << 6), SPAD_WORDS[0]);
            g_ScratchPadVectors[0].vy = FIXED_MUL(rsin((i - 1) << 6), SPAD_WORDS[0]);
            g_ScratchPadVectors[0].vz = -(SPAD_WORDS[3] + FIXED_MUL(rsin(wave), 32));
            g_ScratchPadVectors[1].vx = FIXED_MUL(rcos(i << 6), SPAD_WORDS[0]);
            g_ScratchPadVectors[1].vy = FIXED_MUL(rsin(i << 6), SPAD_WORDS[0]);
            g_ScratchPadVectors[1].vz = -(SPAD_WORDS[3] + FIXED_MUL(rsin(wave), 32));
            g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;
            g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;
            g_ScratchPadVectors[2].vz = 0;
            g_ScratchPadVectors[3].vx = g_ScratchPadVectors[1].vx;
            g_ScratchPadVectors[3].vy = g_ScratchPadVectors[1].vy;
            g_ScratchPadVectors[3].vz = 0;
            x                         = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;
            y                         = (g_ScratchPadVectors[3].vy << 9) + SELF(PartyMember)->pos.y.fixed;
            tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
            Area_CellAddPrim(x, y, 0, sizeof(DR_MODE));
        }
        prim = GFX_CURSOR(POLY_G4);
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        if ((i & 7) == spark || (i & 7) == next || SELF(PartyMember)->header.step == 0) {
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, 1, 1, 1);
            setRGB2(prim, SELF(PartyMember)->arg.count * 2, SELF(PartyMember)->arg.count * 2,
                    SELF(PartyMember)->arg.count);
            setRGB3(prim, SELF(PartyMember)->arg.count * 2, SELF(PartyMember)->arg.count * 2,
                    SELF(PartyMember)->arg.count);
            GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G4));
        } else {
            setRGB0(prim, 1, 1, 1);
            setRGB1(prim, 1, 1, 1);
            setRGB2(prim, 0x20, 0xC0, 0x20);
            setRGB3(prim, 0x20, 0xC0, 0x20);
            Area_CellAddPrim(x, y, 0, sizeof(POLY_G4));
        }
    }
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}

/* func_801F0038 */
MATCH static void BMagic_BarrierSparkRun(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicBarrierSparkStepHandlers, BMagic_BarrierSparkDraw);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_NextStepOnLastTick.inc.c"

/* func_801F0100 */
MATCH static void BMagic_BarrierSparkWait(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->vars[2] = 0x20;
        SELF(PartyMember)->vars[5] = -1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0154 */
MATCH static void BMagic_BarrierSparkFall(void) {
    s32 dz;

    dz                                  = SELF(PartyMember)->vars[2] + SELF(PartyMember)->vars[5];
    SELF(PartyMember)->vars[2]          = dz;
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(SELF(PartyMember)->pos.z) + dz;
    if (SELF(PartyMember)->vars[2] < -0x10) {
        Effect_Reset();
    }
}

/* func_801F01A8 */
MATCH static void BMagic_BarrierSparkDraw(void) {
    LINE_G3* prim;
    s32      tpage;
    s32      depth;
    s32      flag;

    setVector(&g_ScratchPadVectors[0],
              g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = rsin(SELF(PartyMember)->param.timer << 9) >> 5,
              g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = rcos(SELF(PartyMember)->param.timer << 9) >> 5,
              32);
    g_ScratchPadVectors[1].vz = 24;
    g_ScratchPadVectors[2].vz = 0;
    tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    prim = GFX_CURSOR(LINE_G3);
    SetLineG3(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                  (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
    setRGB0(prim, 0x40, 0x40, 0x40);
    setRGB1(prim, 0xC0, 0x80, 0x80);
    setRGB2(prim, 1, 1, 1);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(LINE_G3));
}

/* D_801F0354 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_BarrierDiscUpdate, BMagic_BarrierRingUpdate,
                                                                 BMagic_BarrierSparkRun};

/* D_801F0360 */
static PORT(const) Callback s_BMagicBarrierDiscStepHandlers[BMAGIC_BARRIER_DISC_STEP_COUNT] = {
    BMagic_BarrierDiscGrow, BMagic_BarrierDiscWait, BMagic_BarrierDiscEnd};
/* D_801F036C */
static PORT(const) Callback s_BMagicBarrierRingStepHandlers[BMAGIC_BARRIER_RING_STEP_COUNT] = {
    Effect_CountUpAndStep,         BMagic_BarrierRingGrow,   BMagic_BarrierRingHold,
    Effect_CountDownTickerAndStep, BMagic_BarrierRingShrink, BMagic_BarrierRingEnd};
/* D_801F0384 */
static PORT(const) Callback s_BMagicBarrierSparkStepHandlers[BMAGIC_BARRIER_SPARK_STEP_COUNT] = {
    Effect_NextStepOnLastTick, BMagic_BarrierSparkWait, BMagic_BarrierSparkFall};
