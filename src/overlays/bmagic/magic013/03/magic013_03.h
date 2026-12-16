#ifndef OVERLAY_BMAGIC_MAGIC013_03_H
#define OVERLAY_BMAGIC_MAGIC013_03_H

/* The bmagic/magic013/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_SNAP_EFFECT_COUNT     64
#define BMAGIC_SNAP_SPARK_STEP_COUNT 2
#define BMAGIC_SNAP_WAVE_ANGLE_COUNT 4

/* D_801F03C0 */
extern u8           g_BMagicSnapWaveAngles[BMAGIC_SNAP_WAVE_ANGLE_COUNT];
extern Callback     g_BMagicSnapSparkStepHandlers[BMAGIC_SNAP_SPARK_STEP_COUNT];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicSnapEffects[BMAGIC_SNAP_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicSnapEffects
#define BMAGIC_EFFECT_COUNT 64
/* func_800AED5C */
u8 Battle_TryStatChange(s32 stat_index, u32 battler_index);

/* The wave band scratch: the wave height, the facing angle and the band shade, then the quad corners (g_ScratchPadVectors). */
#define WAVE_HEIGHT g_ScratchPad.cells.words[0]
#define WAVE_ANGLE  g_ScratchPad.cells.words[1]
#define WAVE_SHADE  g_ScratchPad.cells.words[2]

/* Draws the wave band of 16 shaded quads around the effect cell, turned by the facing table. */
#define MAGIC013_DRAW_WAVE_BAND(lift)                                                                              \
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);                                                   \
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, tpage, 0);                                                        \
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));          \
    WAVE_SHADE                = SELF(PartyMember)->pick.variant * 12;                                              \
    WAVE_HEIGHT               = FIXED_MUL(rsin(0), 64);                                                            \
    WAVE_ANGLE                = g_BMagicSnapWaveAngles[SELF(PartyMember)->facing] << 7;                            \
    g_ScratchPadVectors[3].vx = (u32)rsin(WAVE_ANGLE) >> 5;                                                        \
    g_ScratchPadVectors[3].vy = (u32)rcos(WAVE_ANGLE) >> 5;                                                        \
    g_ScratchPadVectors[3].vz = FIXED_MUL(rsin(0), WAVE_HEIGHT);                                                   \
    for (i = 1; i <= 16; i++) {                                                                                    \
        prim = (POLY_G4*)g_GfxPrimCursor;                                                                          \
        SetPolyG4(prim);                                                                                           \
        PSX_SET_SEMI_TRANSPARENT(prim);                                                                            \
        WAVE_HEIGHT               = FIXED_MUL(rsin(i << 7), 64);                                                   \
        WAVE_ANGLE                = ((g_BMagicSnapWaveAngles[SELF(PartyMember)->facing] + i) & 0x1F) << 7;         \
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[3].vx;                                                     \
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[3].vy;                                                     \
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[3].vz + (lift);                                            \
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;                                                     \
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;                                                     \
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz;                                                     \
        g_ScratchPadVectors[3].vx = (u32)rsin(WAVE_ANGLE) >> 5;                                                    \
        g_ScratchPadVectors[3].vy = (u32)rcos(WAVE_ANGLE) >> 5;                                                    \
        g_ScratchPadVectors[3].vz = FIXED_MUL(rsin((i & 3) << 10), WAVE_HEIGHT);                                   \
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx;                                                     \
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy;                                                     \
        g_ScratchPadVectors[1].vz = g_ScratchPadVectors[3].vz + (lift);                                            \
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],                   \
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, \
                      &depth, &flag);                                                                              \
        setRGB0(prim, 1, 1, 1);                                                                                    \
        setRGB1(prim, 1, 1, 1);                                                                                    \
        setRGB2(prim, WAVE_SHADE, WAVE_SHADE, WAVE_SHADE);                                                         \
        setRGB3(prim, WAVE_SHADE, WAVE_SHADE, WAVE_SHADE);                                                         \
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G4));      \
    }

void Effect_Pause(void);

void Effect_CountUpWorkByteAndStep(void);
void BMagic_SnapSparkLaunch(void);
/* func_801EFF88 */
void BMagic_SnapSparkFly(void);

#endif
