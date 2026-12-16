/* The screen slide and area update shared by the area overlays. */
#include "area157_13.h"

#include "overlays/area/shared/Area_SlideScreenDown.inc.c"

/* Draws the area157 floor quad at the work record's cell: the four corner vectors the GTE
 * projects, the tile word of the sprite row, and the cell primitive before and after it. */
/* func_801F3108 */
MATCH void Area_Update(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s8        bias;
    s16       product;
    s16       offset;
    s16       corner;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    if (SELF(Actor)->direction != 0) {
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) | 0x40;
        bias                      = g_AreaCaerXhanLockDoorSpawns[AREA_ROW_SCALE_OFFSET + SELF(Actor)->counter];
        product                   = SELF(Actor)->screen_y * bias;
        offset                    = product - 0x40;
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x7F) << 7) - offset;
        bias                      = g_AreaCaerXhanLockDoorSpawns[AREA_ROW_SCALE_OFFSET + SELF(Actor)->counter];
        product                   = SELF(Actor)->screen_y * bias;
        offset                    = product + 0x40;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) - offset;
    } else {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) | 0x40;
        bias    = g_AreaCaerXhanLockDoorSpawns[AREA_ROW_SCALE_OFFSET + SELF(Actor)->counter];
        product = SELF(Actor)->screen_y * bias;
        offset  = product + 0x40;
        corner  = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x7F) << 7);
        corner += offset;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = corner;
        bias    = g_AreaCaerXhanLockDoorSpawns[AREA_ROW_SCALE_OFFSET + SELF(Actor)->counter];
        product = SELF(Actor)->screen_y * bias;
        offset  = product - 0x40;
        corner  = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7);
        corner += offset;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = corner;
    }
    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = (u16)COORD_INT(SELF(Actor)->pos.z) - 0x140;
    g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = (u16)COORD_INT(SELF(Actor)->pos.z);
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad((0x150 << 16) | 0x117 | (SELF(Actor)->direction << 21) |
                             ((SELF(Actor)->counter ^ (SELF(Actor)->direction == 0)) << 16),
                         prim, 1);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -2, sizeof(POLY_FT4));
}
