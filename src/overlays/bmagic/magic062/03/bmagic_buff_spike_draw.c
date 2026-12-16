/* magic062: code that recurs in other battle magic overlays. */
#include "magic062_03.h"

#define BMAGIC_MAGIC062_DEPTH_COUNT 16

/* func_801F026C */
MATCH void BMagic_BuffSpikeDraw(void) {
    POLY_G3* prim;
    u8*      first;
    s32      x;
    s32      y;
    s32      depths[BMAGIC_MAGIC062_DEPTH_COUNT];
    s32      p;
    s32      flag;
    s32      tpage;
    s32      i;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
    first = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[1] = 0x50;
        g_ScratchPad.cells.halves[0] = 0x30;
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicCelerityOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicCelerityOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicCelerityOuterColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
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
        depths[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &p, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, depths, first, 4, sizeof(POLY_G3), 2);
    first = g_GfxPrimCursor;
    for (i = SELF(PartyMember)->arg.count; i < SELF(PartyMember)->arg.count + 32; i += 8) {
        g_ScratchPad.cells.halves[7] = (i - SELF(PartyMember)->arg.count) / 8;
        g_ScratchPad.cells.halves[4] =
            g_BMagicCelerityInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][0];
        g_ScratchPad.cells.halves[5] =
            g_BMagicCelerityInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][1];
        g_ScratchPad.cells.halves[6] =
            g_BMagicCelerityInnerColors[SELF(PartyMember)->pick.variant][g_ScratchPad.cells.halves[7]][2];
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
        depths[(i - SELF(PartyMember)->arg.count) / 8] =
            RotAverage3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                        (s32*)&prim->x1, (s32*)&prim->x2, &p, &flag);
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB2(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        g_GfxPrimCursor += sizeof(POLY_G3);
    }
    x = SELF(PartyMember)->pos.x.fixed;
    y = SELF(PartyMember)->pos.y.fixed;
    Battle_CellAddPrims(x, y, depths, first, 4, sizeof(POLY_G3), 2);
}

/* func_801F0910 */
MATCH void BMagic_BuffSpikeDrawGlow(s32 shade) {
    POLY_G3* prim;
    s32      i;
    s32      tpage;

    g_ScratchPad.cells.halves[0] = shade;
    g_ScratchPad.cells.halves[4] = g_BMagicCelerityGlowColors[SELF(PartyMember)->pick.variant][0];
    g_ScratchPad.cells.halves[5] = g_BMagicCelerityGlowColors[SELF(PartyMember)->pick.variant][1];
    g_ScratchPad.cells.halves[6] = g_BMagicCelerityGlowColors[SELF(PartyMember)->pick.variant][2];
    for (i = 0; i < 8; i++) {
        tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY3(prim, SELF(PartyMember)->screen_x.value, SELF(PartyMember)->screen_y.value,
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_x.value + FIXED_MUL(rsin((i + 1) << 9), g_ScratchPad.cells.halves[0]),
               SELF(PartyMember)->screen_y.value + FIXED_MUL(rcos((i + 1) << 9), g_ScratchPad.cells.halves[0]));
        setRGB0(prim, g_ScratchPad.cells.halves[4], g_ScratchPad.cells.halves[5], g_ScratchPad.cells.halves[6]);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        Area_CellAddPrim(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed, 2, sizeof(POLY_G3));
    }
}

/* D_801F0BA4 */
u8 g_BMagicCelerityOuterColors[BMAGIC_CELERITY_OUTER_COLOR_SET_COUNT][BMAGIC_CELERITY_OUTER_COLOR_STOP_COUNT]
                              [BMAGIC_RGB_CHANNELS] = {
                                  {{96, 192, 96},  {80, 160, 80},  {96, 192, 96},  {80, 160, 80} },
                                  {{96, 96, 192},  {80, 80, 160},  {96, 96, 192},  {80, 80, 160} },
                                  {{192, 64, 64},  {160, 48, 48},  {192, 64, 64},  {160, 48, 48} },
                                  {{192, 192, 96}, {160, 160, 80}, {192, 192, 96}, {160, 160, 80}}
};

/* D_801F0BD4 */
u8 g_BMagicCelerityInnerColors[BMAGIC_CELERITY_INNER_COLOR_SET_COUNT][BMAGIC_CELERITY_INNER_COLOR_STOP_COUNT]
                              [BMAGIC_RGB_CHANNELS] = {
                                  {{80, 160, 80},  {64, 128, 64},  {80, 160, 80},  {64, 128, 64} },
                                  {{80, 80, 160},  {64, 64, 128},  {80, 80, 160},  {64, 64, 128} },
                                  {{160, 48, 48},  {128, 32, 32},  {160, 48, 48},  {128, 32, 32} },
                                  {{160, 160, 80}, {128, 128, 64}, {160, 160, 80}, {128, 128, 64}}
};

/* D_801F0C04 */
u8 g_BMagicCelerityGlowColors[BMAGIC_CELERITY_GLOW_COLOR_COUNT][BMAGIC_RGB_CHANNELS] = {
    {48, 96, 48},
    {48, 48, 96},
    {96, 48, 48},
    {96, 96, 48}
};
