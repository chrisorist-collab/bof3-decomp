/* The screen slide and area update shared by the area overlays. */
#include "area174_13.h"

#include "overlays/area/shared/Area_SlideScreenDown16.inc.c"

/* Draws the area174 floor quad twice, once per sprite row: each pass spreads the
 * corners by the row's screen scale, squashes them to the ground, and queues the
 * draw mode, its cell primitive and the quad. */
/* func_801F3958 */
MATCH void Area_Update(void) {
    POLY_FT4*    prim;
    s32          depth;
    s32          flag;
    s32          i;
    s32          edge_x;
    s32          edge_y;
    s16          product;
    s16          offset;
    s16          corner;
    s8           bias;
    volatile u8* scale;

    if (SELF(Actor)->direction != 0) {
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) | 0x40;
    } else {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) | 0x40;
    }

    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = (u16)COORD_INT(SELF(Actor)->pos.z) - SELF(Actor)->screen_x;
    g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = (u16)COORD_INT(SELF(Actor)->pos.z);

    scale = g_AreaMyriaRoomScreenScales;
    for (i = 0; i < 2; i++) {
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -1, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        if (SELF(Actor)->direction != 0) {
            bias                      = (s8)scale[i];
            product                   = SELF(Actor)->screen_y * bias;
            offset                    = product + 0x40;
            edge_x                    = i - 0x80;
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx =
                ((FIX_INT(SELF(Actor)->pos.x.fixed) + edge_x) << 7) - offset;
            bias                      = (s8)scale[i];
            product                   = SELF(Actor)->screen_y * bias;
            offset                    = product - 0x40;
            g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx =
                ((FIX_INT(SELF(Actor)->pos.x.fixed) + edge_x) << 7) - offset;
        } else {
            bias    = (s8)scale[i];
            product = SELF(Actor)->screen_y * bias;
            offset  = product + 0x40;
            edge_y  = i + 0x7F;
            corner  = ((FIX_INT(SELF(Actor)->pos.y.fixed) - edge_y) << 7);
            corner += offset;
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = corner;
            bias                                                  = (s8)scale[i];
            product                                               = SELF(Actor)->screen_y * bias;
            offset                                                = product - 0x40;
            corner                                                = ((FIX_INT(SELF(Actor)->pos.y.fixed) - edge_y) << 7);
            corner += offset;
            g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = corner;
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad((SELF(Actor)->direction << 21) | (SELF(Actor)->gravity + i), prim, 1);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -1, sizeof(POLY_FT4));
    }
}
