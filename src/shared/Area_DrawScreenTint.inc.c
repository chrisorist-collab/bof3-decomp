#include "hooks/viewport.h"

/* Draws a semi-transparent tile over the whole screen in the colour of the task's tint, queued on the prim layer
 * `layer` under the draw-mode texture page `tpage`. */
static inline void GFX_DrawTintLayer(u32 layer, s32 tpage) {
    TILE* tile;
    u8    blue;

    GFX_AddDitheredDrawMode(layer, tpage);
    tile = (TILE*)g_GfxPrimCursor;
    SetTile(tile);
    tile->r0 = SELF(Actor)->tint.rgb.r;
    tile->g0 = SELF(Actor)->tint.rgb.g;
    blue     = SELF(Actor)->tint.rgb.b;
    setXY0(tile, HOOK_VIEWPORT_LEFT(), 0);
    setWH(tile, HOOK_VIEWPORT_WIDTH(), SCREEN_HEIGHT);
    tile->b0 = blue;
    PSX_SET_SEMI_TRANSPARENT(tile);
    SetShadeTex(tile, 0);
    GFX_AddPrim(layer, sizeof(TILE));
}
