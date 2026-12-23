#include "magic106_03.h"

static void BMagic_DeathUpdateMode(void);
static void BMagic_DeathStart(void);

/* func_801EEC04 */
MATCH static void BMagic_DeathTask(void) {
    PartyMember* saved;
    PartyMember* swap;
    s32          count;

    BMagic_DispatchTaskPair(BMagic_DeathStart, Effect_MarkDamagedOnZeroTick);
    count = 0;
    do {
        if (g_BMagicDeathOrbits[(u8)count].orbit.header.flags & 0x1) {
            saved                 = g_BattleEffectBattler;
            swap                  = g_BMagicDeathOrbits[(u8)count].owner;
            g_BMagicOrbit         = &g_BMagicDeathOrbits[(u8)count].orbit;
            g_BattleEffectBattler = swap;
            BMagic_DeathUpdateMode();
            g_BattleEffectBattler = saved;
        }
        count += 1;
    } while ((u8)count < BMAGIC_ORBIT_ROW_COUNT);
}

/* func_801EECE4 */
MATCH static void BMagic_DeathStart(void) {
    PartyMember* work;
    u8           i;
    u8           growth;
    u8           slot;

    for (i = 0; i < BMAGIC_ORBIT_ROW_COUNT; i++) {
        g_BMagicDeathOrbits[i].orbit.header.flags = 0;
        g_BMagicDeathOrbits[i].orbit.header.mode  = 0;
        g_BMagicDeathOrbits[i].orbit.header.step  = 0;
    }
    work                         = SELF(PartyMember);
    work->pos.x.fixed            = g_Battle.selected_actor->pos.x.fixed;
    work->pos.y.fixed            = g_Battle.selected_actor->pos.y.fixed;
    work->pos.z.fixed            = g_Battle.selected_actor->pos.z.fixed + TO_COORD(256);
    work->param.timer            = 0;
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.mode += 1;
    for (i = 0; i < BMAGIC_ORBIT_ROW_COUNT; i++) {
        slot                                        = BMagic_DeathSparkAlloc();
        g_BMagicDeathOrbits[slot].owner             = SELF(PartyMember);
        g_BMagicDeathOrbits[slot].orbit.header.mode = 0;
        g_BMagicDeathOrbits[slot].orbit.orbit_index = i;
        growth                                      = ((i >> 1) & 0x70) + RANDOM_MASK(0xF) + 1;
        g_BMagicDeathOrbits[slot].orbit.step.delay  = growth;
        g_BMagicDeathOrbits[slot].orbit.frames_left = 64 - growth;
        SELF(PartyMember)->param.timer += 1;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EEEE0 */
MATCH static void BMagic_DeathUpdateMode(void) {
    BMagicOrbit* work;

    work = g_BMagicOrbit;
    g_BMagicDeathModeHandlers[work->header.mode]();
}

/* func_801EEF24 */
MATCH void BMagic_DeathUpdateStep(void) {
    SYS_DISPATCH_BYTE(g_BMagicDeathSparkStepHandlers, g_BMagicOrbit->header.step);
    if (g_BMagicOrbit->header.flags != 0 && g_BMagicOrbit->header.step != 0) {
        Effect_SetOrbitModelMatrix();
        BMagic_DeathDrawSpark();
        PopMatrix();
    }
}

/* func_801EEFAC */
#include "overlays/bmagic/shared/Effect_StartOrbit.inc.c"

/* func_801EF16C */
MATCH static void BMagic_DeathSparkConverge(void) {
    s32 threshold;

    g_BMagicOrbit->radius -= 2;
    g_BMagicOrbit->pos.x.fixed =
        g_BattleEffectBattler->pos.x.fixed + rsin((s16)g_BMagicOrbit->angle) * g_BMagicOrbit->radius;
    g_BMagicOrbit->pos.y.fixed =
        g_BattleEffectBattler->pos.y.fixed + rcos((s16)g_BMagicOrbit->angle) * g_BMagicOrbit->radius;
    g_BMagicOrbit->wedge_phase++;
    if (g_BMagicOrbit->fade_level < 16) {
        g_BMagicOrbit->fade_level += 2;
    }
    threshold = ((g_BMagicOrbit->orbit_index >> 5) * 8) + 0x20;
    if (g_BMagicOrbit->radius <= threshold) {
        g_BMagicOrbit->header.step++;
        if (g_BMagicOrbit->orbit_index == 0) {
            Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10);
        }
    }
}

/* func_801EF29C */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepOrbit.inc.c"

static void BMagic_DeathSparkClear(void);

/* func_801EF418 */
MATCH static void BMagic_DeathSparkRun(void) {
    BMAGIC_ORBIT_BATTLER_AND_CLEAR(BMagic_DeathSparkClear);
}

/* func_801EF52C */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetOrbitModelMatrix.inc.c"

/* func_801EF5F4 */
MATCH void BMagic_DeathDrawSpark(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    u8       i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(g_BMagicOrbit->pos.x.fixed, g_BMagicOrbit->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[5] = g_BMagicOrbit->timer_05 * g_BMagicOrbit->fade_level;
    g_ScratchPad.cells.halves[6] = g_BMagicOrbit->timer_06 * g_BMagicOrbit->fade_level;
    g_ScratchPad.cells.halves[7] = g_BMagicOrbit->timer_07 * g_BMagicOrbit->fade_level;
    /* FAKE: retail stores vz and vy of the first corner through the scratch view, and only vx through g_ScratchPadVectors. */
    g_ScratchPad.vectors[0].vz   = 0;
    g_ScratchPad.vectors[0].vy   = 0;
    g_ScratchPadVectors[0].vx    = 0;
    for (i = 0; i < 4; i++) {
        g_ScratchPad.cells.halves[0] = g_BMagicDeathWedgeInner[i];
        g_ScratchPad.cells.halves[1] = g_BMagicDeathWedgeOuter[i];
        g_ScratchPad.cells.halves[2] = g_BMagicDeathWedgeStartAngles[i];
        g_ScratchPad.cells.halves[3] = g_BMagicDeathWedgeEndAngles[i];
        g_ScratchPad.cells.halves[4] = ((g_BMagicOrbit->wedge_phase + g_BMagicDeathWedgePhases[i]) & 0xF) << 8;
        prim                         = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[1]),
                  FIXED_MUL(rcos(g_ScratchPad.cells.halves[3]), g_ScratchPad.cells.halves[1]),
                  g_ScratchPadVectors[1].vz = (u32)rsin(g_ScratchPad.cells.halves[4]) >> 7);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[7], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[5]);
        setRGB1(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        setRGB2(prim, g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6], g_ScratchPad.cells.halves[7]);
        Area_CellAddPrim(g_BMagicOrbit->pos.x.fixed, g_BMagicOrbit->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

/* func_801EF914 */
MATCH u32 BMagic_DeathSparkAlloc(void) {
    u8 index;

    for (index = 0u; index < BMAGIC_ORBIT_ROW_COUNT; index++) {
        if ((g_BMagicDeathOrbits[index].orbit.header.flags & 0x1) == 0) {
            g_BMagicDeathOrbits[index].orbit.header.flags |= 1;
            return index;
        }
    }
    return 0xFFu;
}

/* func_801EF970 */
MATCH static void BMagic_DeathSparkClear(void) {
    BMAGIC_CLEAR_ORBIT(g_BMagicOrbit);
}

void (*g_BMagicDeathModeHandlers[BMAGIC_DEATH_MODE_COUNT])(void) ALIGNED(4) = {(void (*)(void))BMagic_DeathUpdateStep};

/* D_801EF9C4 */
PORT(const)
Callback g_BMagicDeathSparkStepHandlers[BMAGIC_DEATH_SPARK_STEP_COUNT] = {Effect_StartOrbit, BMagic_DeathSparkConverge,
                                                                          Effect_StepOrbit, BMagic_DeathSparkRun};

/* D_801EF9D4 */
s16 g_BMagicDeathWedgeInner[BMAGIC_DEATH_WEDGE_INNER_COUNT] = {96, 48, 96, 48};

/* D_801EF9DC */
s16 g_BMagicDeathWedgeOuter[BMAGIC_DEATH_WEDGE_OUTER_COUNT] = {48, 128, 48, 128};

/* D_801EF9E4 */
s16 g_BMagicDeathWedgeStartAngles[BMAGIC_DEATH_WEDGE_START_ANGLE_COUNT] = {256, 1280, 3840, 2816};

/* D_801EF9EC */
s16 g_BMagicDeathWedgeEndAngles[BMAGIC_DEATH_WEDGE_END_ANGLE_COUNT] = {1024, 1792, 3072, 2304};

/* D_801EF9F4 */
u8 g_BMagicDeathWedgePhases[BMAGIC_DEATH_WEDGE_PHASE_COUNT] = {0x00, 0xFF, 0x00, 0xFF};

/* D_801EF9F8 */
BMagicOrbitRow g_BMagicDeathOrbits[BMAGIC_ORBIT_ROW_COUNT] = {{{{0}}}};

/* D_801F05F8 */
BMagicOrbit* g_BMagicOrbit ALIGNED(4) = NULL;
