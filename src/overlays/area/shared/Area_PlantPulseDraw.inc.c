#include "hooks/viewport.h"

/* Draws the full-screen pulse tint, stepping its shade every eighth frame. */
/* func_801F3404 (area169), func_801F33D8 (area171) */
MATCH void Area_PlantPulseDraw(void) {
    POLY_F4* prim;
    s32      mode;

    mode = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT, mode);
    prim = GFX_CURSOR(POLY_F4);
    SetPolyF4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT(), 0, HOOK_VIEWPORT_LEFT(), SCREEN_HEIGHT,
           HOOK_VIEWPORT_RIGHT(), SCREEN_HEIGHT);
    setRGB0(prim, 0, 0x30, g_AreaPlantPulseShades[SELF(Actor)->header.step] * 8);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_F4));
    if ((g_FrameCount & 7) == 0) {
        SELF(Actor)->header.step = (SELF(Actor)->header.step + 1) & 3;
    }
}
