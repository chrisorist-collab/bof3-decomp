#ifndef OVERLAY_BMAGIC_MAGIC172_03_H
#define OVERLAY_BMAGIC_MAGIC172_03_H

/* The bmagic/magic172/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_MAGIC_BALL_TRAIL_TINT_COUNT 8

/* Effect_TickOnTimerZero lowers the counter (byte 0x09) by 2 per frame. */
#define EFFECT_TIMER_TICK                  2

/* D_801F0B9C */
extern BMagicTint g_BMagicMagicBallTrailTints[BMAGIC_MAGIC_BALL_TRAIL_TINT_COUNT];

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

/* Draws one jagged line out from the effect cell at ANGLE. */
#define MAGIC172_DRAW_JAGGED_LINE(ANGLE, SPREAD, WOBBLE, FADE, MIN)                                                     \
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);                                                        \
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, tpage, 0);                                                             \
    GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(DR_MODE));                                                           \
    g_ScratchPad.cells.halves[0] = 16;                                                                                  \
    g_ScratchPad.cells.halves[2] = ANGLE;                                                                               \
    x                            = SELF(PartyMember)->screen_x.value;                                                   \
    y                            = SELF(PartyMember)->screen_y.value;                                                   \
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count * 6;                                                    \
    i                            = 1;                                                                                   \
    do {                                                                                                                \
        prim = (LINE_G2*)g_GfxPrimCursor;                                                                               \
        SetLineG2(prim);                                                                                                \
        PSX_SET_SEMI_TRANSPARENT(prim);                                                                                 \
        setXY0(prim, x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]),                   \
               y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]));                        \
        g_ScratchPad.cells.halves[1] = (i & 0x1F) << 7;                                                                 \
        sine                         = rsin(g_ScratchPad.cells.halves[1]);                                              \
        g_ScratchPad.cells.halves[0] += FIXED_MUL(sine, rand() & (s16)SPREAD);                                          \
        g_ScratchPad.cells.halves[2] = (g_ScratchPad.cells.halves[2] + (rand() & WOBBLE)) & ANGLE_MASK;                 \
        prim->x1                     = x + FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]); \
        prim->y1                     = y + FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]); \
        if (SELF(PartyMember)->header.step < 3) {                                                                       \
            g_ScratchPad.cells.halves[3] = (g_ScratchPad.cells.halves[0] - FADE) * 6;                                   \
        }                                                                                                               \
        setRGB0(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 3);    \
        if (SELF(PartyMember)->header.step < 3) {                                                                       \
            g_ScratchPad.cells.halves[3] = (g_ScratchPad.cells.halves[0] - (FADE + 1)) * 6;                             \
        }                                                                                                               \
        setRGB1(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3] / 3);    \
        GFX_AddPrim(BMAGIC_LAYER_OVER_BATTLERS, sizeof(LINE_G2));                                                       \
        i++;                                                                                                            \
    } while (g_ScratchPad.cells.halves[0] >= MIN);

#endif
