/* magic063: code that recurs in other battle magic overlays. */
#include "magic063_03.h"

#include "overlays/bmagic/shared/Effect_StartOrbit.inc.c"

/* func_801EF5CC */
MATCH static void BMagic_SuddenDeathBurstClose(void) {
    s32 threshold;

    g_BMagicOrbit->radius -= 2;
    g_BMagicOrbit->pos.x.fixed =
        g_BattleEffectBattler->pos.x.fixed + (rsin((s16)g_BMagicOrbit->angle) * g_BMagicOrbit->radius);
    g_BMagicOrbit->pos.y.fixed =
        g_BattleEffectBattler->pos.y.fixed + (rcos((s16)g_BMagicOrbit->angle) * g_BMagicOrbit->radius);
    g_BMagicOrbit->wedge_phase++;
    if (g_BMagicOrbit->fade_level < 0x10) {
        g_BMagicOrbit->fade_level += 2;
    }
    threshold = ((g_BMagicOrbit->orbit_index >> 5) * 8) + 0x20;
    if (g_BMagicOrbit->radius <= threshold) {
        g_BMagicOrbit->header.step++;
        if (g_BMagicOrbit->orbit_index == 0) {
            Battle_ApplyDamageFlags(g_BattleEffectBattler->pick.battler, 0x10);
        }
    }
}

/* func_801EF704 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepOrbit.inc.c"

/* func_801EF880 */
MATCH static void BMagic_SuddenDeathBurstEnd(void) {
    BMAGIC_ORBIT_BATTLER_AND_CLEAR(BMagic_SuddenDeathOrbitClear);
}

/* func_801EF994 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetOrbitModelMatrix.inc.c"

/* Draws the four sparkle wedges round the orbiting effect. */
/* func_801EFA5C */
MATCH void BMagic_SuddenDeathMoteDraw(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    SVECTOR* vec;
    u8       i;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_CellAddPrim(g_BMagicOrbit->pos.x.fixed, g_BMagicOrbit->pos.y.fixed, 2, sizeof(DR_MODE));
    g_ScratchPad.cells.halves[5] = g_BMagicOrbit->timer_05 * g_BMagicOrbit->fade_level;
    g_ScratchPad.cells.halves[6] = g_BMagicOrbit->timer_06 * g_BMagicOrbit->fade_level;
    g_ScratchPad.cells.halves[7] = g_BMagicOrbit->timer_07 * g_BMagicOrbit->fade_level;
    /* FAKE: the vector base in a local makes the centre vector the register base of the corner writes. */
    vec                          = g_ScratchPadVectors;
    g_ScratchPadVectors[0].vz    = 0;
    g_ScratchPadVectors[0].vy    = 0;
    vec[0].vx                    = 0;
    for (i = 0; i < 4; i++) {
        g_ScratchPad.cells.halves[0] = g_BMagicSuddenDeathWedgeInner[i];
        g_ScratchPad.cells.halves[1] = g_BMagicSuddenDeathWedgeOuter[i];
        g_ScratchPad.cells.halves[2] = g_BMagicSuddenDeathWedgeStartAngles[i];
        g_ScratchPad.cells.halves[3] = g_BMagicSuddenDeathWedgeEndAngles[i];
        g_ScratchPad.cells.halves[4] = ((g_BMagicOrbit->wedge_phase + g_BMagicSuddenDeathWedgePhases[i]) & 0xF) << 8;
        prim                         = GFX_BeginPolyG3(1);
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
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

/* D_801F040C */
PORT(const)
Callback g_BMagicSuddenDeathBurstStepHandlers[BMAGIC_SUDDEN_DEATH_BURST_STEP_COUNT] = {
    Effect_StartOrbit, BMagic_SuddenDeathBurstClose, Effect_StepOrbit, BMagic_SuddenDeathBurstEnd};

/* D_801F041C */
s16 g_BMagicSuddenDeathWedgeInner[BMAGIC_SUDDEN_DEATH_WEDGE_INNER_COUNT] = {96, 48, 96, 48};

/* D_801F0424 */
s16 g_BMagicSuddenDeathWedgeOuter[BMAGIC_SUDDEN_DEATH_WEDGE_OUTER_COUNT] = {48, 128, 48, 128};

/* D_801F042C */
s16 g_BMagicSuddenDeathWedgeStartAngles[BMAGIC_SUDDEN_DEATH_WEDGE_START_ANGLE_COUNT] = {256, 1280, 3840, 2816};

/* D_801F0434 */
s16 g_BMagicSuddenDeathWedgeEndAngles[BMAGIC_SUDDEN_DEATH_WEDGE_END_ANGLE_COUNT] = {1024, 1792, 3072, 2304};

/* D_801F043C */
u8 g_BMagicSuddenDeathWedgePhases[BMAGIC_SUDDEN_DEATH_WEDGE_PHASE_COUNT] = {0, 255, 0, 255};
