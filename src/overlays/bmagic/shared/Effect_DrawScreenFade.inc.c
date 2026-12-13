#include "hooks/viewport.h"

/* func_801EF348 (magic021), func_801EF6E0 (magic004), func_801F0BBC (magic008) */
MATCH static void Effect_DrawScreenFade(void) {
    s8       shade;
    POLY_G4* prim;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    prim  = (POLY_G4*)g_GfxPrimCursor;
    shade = SELF(PartyMember)->arg.count * 0x10;
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT() - 1, 0, HOOK_VIEWPORT_LEFT(), 0x78,
           HOOK_VIEWPORT_RIGHT() - 1, 0x78);
    PSX_SET_NEUTRAL_RGB(prim);
    setRGB1(prim, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    setRGB2(prim, shade, shade, shade);
    setRGB3(prim, shade, shade, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    prim = (POLY_G4*)g_GfxPrimCursor;
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0x78, HOOK_VIEWPORT_RIGHT() - 1, 0x78, HOOK_VIEWPORT_LEFT(), 0x167,
           HOOK_VIEWPORT_RIGHT() - 1, 0x167);
    setRGB0(prim, shade, shade, shade);
    setRGB1(prim, shade, shade, shade);
    setRGB2(prim, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    setRGB3(prim, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    GFX_AddDitheredDrawMode(GFX_LAYER_UI, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256));
}
