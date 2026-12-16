/* magic082: code that recurs in other battle magic overlays. */
#include "magic082_03.h"

#define BMAGIC_MAGIC082_VALUE_COUNT 16

/* Draw the magic082 shell as two fans of four flat triangles. */
/* func_801F03E0 */
MATCH void BMagic_BuffSpikeDraw(void) {
    POLY_G3* prim;
    u8*      base;
    s32      depth;
    s32      flag;
    s32      values[BMAGIC_MAGIC082_VALUE_COUNT];
    s32      i;
    s32      tpage;
    s32      x;
    s32      y;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    base = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[1] = 0x50;
        g_ScratchPad.cells.halves[0] = 0x30;
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicSteroidsOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicSteroidsOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicSteroidsOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
        g_ScratchPadVectors[0].vx    = 0;
        g_ScratchPadVectors[0].vy    = 0;
        g_ScratchPadVectors[0].vz    = g_ScratchPad.cells.halves[1];
        g_ScratchPad.cells.halves[2] = (i & 0x1F) << 7;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = 0;
        g_ScratchPad.cells.halves[2] = ((i + 8) & 0x1F) << 7;
        g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vz    = 0;
        prim                         = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        SetSemiTrans(prim, 0);
        values[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, values, base, 4, sizeof(POLY_G3), 2);
    base = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicSteroidsInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicSteroidsInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicSteroidsInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
        g_ScratchPadVectors[0].vx    = 0;
        g_ScratchPadVectors[0].vy    = 0;
        g_ScratchPadVectors[0].vz    = -g_ScratchPad.cells.halves[1];
        g_ScratchPad.cells.halves[2] = (i & 0x1F) << 7;
        g_ScratchPadVectors[1].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[1].vz    = 0;
        g_ScratchPad.cells.halves[2] = ((i + 8) & 0x1F) << 7;
        g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(g_ScratchPad.cells.halves[2]), g_ScratchPad.cells.halves[0]);
        g_ScratchPadVectors[2].vz    = 0;
        prim                         = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        SetSemiTrans(prim, 0);
        values[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, values, base, 4, sizeof(POLY_G3), 2);
}
