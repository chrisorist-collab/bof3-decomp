#ifndef SHARED_BMAGIC_DOME_H
#define SHARED_BMAGIC_DOME_H

/* Shared dome and shadow-disc effect helpers for magic056 (Sacrifice) and magic103 (Simoon). */

#include "overlays/bmagic/bmagic.h"

/* Copies the first two 16-color rows of arena palette row 26 into the working copy with STP set and color 0 cleared.
 * Plain statement macro (no inner block) so the caller's loop register allocation stays identical. */
#define BMAGIC_COPY_OVR_PALETTE_STP(dest, src, idx)             \
    (dest) = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];      \
    (src)  = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];     \
    for ((idx) = 1; (idx) < 16; (idx)++) {                      \
        (dest)[idx]      = (src)[idx] | PSX_COLOR_STP_BIT;      \
        (dest)[idx + 16] = (src)[idx + 16] | PSX_COLOR_STP_BIT; \
    }                                                           \
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0]  = 0;       \
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][16] = 0;       \
    g_GfxPalettePending                              = 1

/* Expands the dome radius by 28 per frame, triggers damage flags at frame 4, and advances the step at `limit`. */
#define BMAGIC_STEP_DOME_GROW(limit)                                  \
    u8 counter;                                                       \
                                                                      \
    if (SELF(PartyMember)->arg.count == 4) {                          \
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10U);     \
    }                                                                 \
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count * 28; \
    counter                      = SELF(PartyMember)->arg.count + 1;  \
    SELF(PartyMember)->arg.count = counter;                           \
    if ((counter & BYTE_MASK) == (limit)) {                           \
        SELF(PartyMember)->header.step += 1;                          \
    }

/* Holds the dome past `base_radius` until frame 40, then decrements the caster's effect timer and resets the slot. */
#define BMAGIC_STEP_DOME_END(base_radius)                                              \
    u8 count;                                                                          \
                                                                                       \
    g_ScratchPad.cells.halves[0] = (SELF(PartyMember)->arg.count * 4) + (base_radius); \
    SELF(PartyMember)->timer += 1;                                                     \
    count                        = SELF(PartyMember)->arg.count + 1;                   \
    SELF(PartyMember)->arg.count = count;                                              \
    if ((count & BYTE_MASK) == 0x28) {                                                 \
        g_BattleEffectBattler->param.timer -= 1;                                       \
        Effect_Reset();                                                                \
    }

/* Ramps the shadow-disc timer by 2 per frame and advances the step once the frame count reaches `limit`. */
#define BMAGIC_STEP_SHADOW_GROW(limit) \
    PartyMember* work;                 \
                                       \
    work = SELF(PartyMember);          \
    work->timer += 2;                  \
    work = SELF(PartyMember);          \
    work->arg.count++;                 \
    if (work->arg.count == (limit)) {  \
        work = SELF(PartyMember);      \
        work->header.step++;           \
    }

/* Draws the eight-band semi-transparent textured dome (32 GT4 quads per band) with caller-provided V coordinates. */
#define BMAGIC_DRAW_DOME(v_top_expr, v_bot_expr)                                                                       \
    POLY_GT4* prim;                                                                                                    \
    s32       depth;                                                                                                   \
    s32       flag;                                                                                                    \
    s32       tpage;                                                                                                   \
    s32       band;                                                                                                    \
    s32       row;                                                                                                     \
    s32       i;                                                                                                       \
    s32       x;                                                                                                       \
    s32       y;                                                                                                       \
                                                                                                                       \
    for (band = 24, row = 1; band >= 17; band--, row++) {                                                              \
        g_ScratchPad.cells.halves[3] = 0x81;                                                                           \
        g_ScratchPad.cells.halves[4] = 0x81;                                                                           \
        if (row - 1 < SELF(PartyMember)->arg.count - 16) {                                                             \
            g_ScratchPad.cells.halves[3] = SELF(PartyMember)->arg.count - 15 - row;                                    \
            if (g_ScratchPad.cells.halves[3] < 17) {                                                                   \
                g_ScratchPad.cells.halves[3] = 0x81 - g_ScratchPad.cells.halves[3] * 8;                                \
            } else {                                                                                                   \
                g_ScratchPad.cells.halves[3] = 1;                                                                      \
            }                                                                                                          \
        }                                                                                                              \
        if (row < SELF(PartyMember)->arg.count - 16) {                                                                 \
            g_ScratchPad.cells.halves[4] = SELF(PartyMember)->arg.count - 16 - row;                                    \
            if (g_ScratchPad.cells.halves[4] < 17) {                                                                   \
                g_ScratchPad.cells.halves[4] = 0x81 - g_ScratchPad.cells.halves[4] * 8;                                \
            } else {                                                                                                   \
                g_ScratchPad.cells.halves[4] = 1;                                                                      \
            }                                                                                                          \
        }                                                                                                              \
        g_ScratchPad.cells.halves[1] = FIXED_MUL(rcos((band - 1) << 7), g_ScratchPad.cells.halves[0]);                 \
        g_ScratchPad.cells.halves[2] = FIXED_MUL(rcos(band << 7), g_ScratchPad.cells.halves[0]);                       \
        setVector(&g_ScratchPadVectors[1], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[1]),                           \
                  FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[1]),                                                    \
                  g_ScratchPadVectors[0].vz = FIXED_MUL(rsin((band - 1) << 7), g_ScratchPad.cells.halves[0]));         \
        setVector(&g_ScratchPadVectors[3], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[2]),                           \
                  FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[2]),                                                    \
                  g_ScratchPadVectors[2].vz = FIXED_MUL(rsin(band << 7), g_ScratchPad.cells.halves[0]));               \
        for (i = 1; i <= 32; i++) {                                                                                    \
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx;                                                     \
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy;                                                     \
            g_ScratchPadVectors[1].vx = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[1]);                         \
            g_ScratchPadVectors[1].vy = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[1]);                         \
            g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx;                                                     \
            g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy;                                                     \
            g_ScratchPadVectors[3].vx = FIXED_MUL(rsin(i << 7), g_ScratchPad.cells.halves[2]);                         \
            g_ScratchPadVectors[3].vy = FIXED_MUL(rcos(i << 7), g_ScratchPad.cells.halves[2]);                         \
            x                         = (g_ScratchPadVectors[3].vx << 9) + SELF(PartyMember)->pos.x.fixed;             \
            y                         = (g_ScratchPadVectors[3].vy << 9) + SELF(PartyMember)->pos.y.fixed;             \
            tpage                     = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);                           \
            SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);                                                       \
            Area_CellAddPrim(x, y, 2, sizeof(DR_MODE));                                                                \
            prim = GFX_CURSOR(POLY_GT4);                                                                               \
            SetPolyGT4(prim);                                                                                          \
            PSX_SET_SEMI_TRANSPARENT(prim);                                                                            \
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],                   \
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, \
                          &depth, &flag);                                                                              \
            prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x340, 0x100);                                     \
            prim->clut  = GetClut(0, 0x1FA);                                                                           \
            setUV4(prim, i * 8, v_top_expr, i * 8 + 8, v_top_expr, i * 8, v_bot_expr, i * 8 + 8, v_bot_expr);          \
            setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4]);   \
            setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[4]);   \
            setRGB2(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);   \
            setRGB3(prim, g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);   \
            Area_CellAddPrim(x, y, 2, sizeof(POLY_GT4));                                                               \
        }                                                                                                              \
    }

/* Draws the 16-triangle subtractive shadow disc behind the battlers with post-grow `base_radius`. */
#define BMAGIC_DRAW_SHADOW_DISC(base_radius)                                                                           \
    POLY_G3* prim;                                                                                                     \
    s32      depth;                                                                                                    \
    s32      flag;                                                                                                     \
    s32      i;                                                                                                        \
    s32      scale;                                                                                                    \
                                                                                                                       \
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256));     \
    if (SELF(PartyMember)->header.step >= 2) {                                                                         \
        g_ScratchPad.cells.halves[0] = FIXED_MUL((SELF(PartyMember)->arg.count * 4 + (base_radius)), rcos(ANGLE_180)); \
    } else {                                                                                                           \
        scale                        = rcos(ANGLE_180) * 48;                                                           \
        g_ScratchPad.cells.halves[0] = FIXED_MUL(scale, SELF(PartyMember)->arg.count);                                 \
    }                                                                                                                  \
    g_ScratchPad.cells.halves[3] = SELF(PartyMember)->timer * 8;                                                       \
    g_ScratchPad.cells.halves[4] = SELF(PartyMember)->timer * 6;                                                       \
    setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]),                               \
              FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]), 0);                                                    \
    g_ScratchPadVectors[1].vz = 0;                                                                                     \
    g_ScratchPadVectors[0].vz = 0;                                                                                     \
    for (i = 1; i <= 16; i++) {                                                                                        \
        prim = GFX_BeginPolyG3(1);                                                                                     \
        GFX_STEP_TRIANGLE_FAN(i << 8, g_ScratchPad.cells.halves[0]);                                                   \
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[3], g_ScratchPad.cells.halves[3]);       \
        setRGB1(prim, 0, 0, 0);                                                                                        \
        setRGB2(prim, 0, 0, 0);                                                                                        \
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,      \
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);                                                \
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));                                                    \
    }

#endif
