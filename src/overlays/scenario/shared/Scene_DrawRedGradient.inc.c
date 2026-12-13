#include "hooks/viewport.h"

/* func_801D19A8 (sce15ef2), func_801D1BAC (sce15ef3) */
MATCH void Scene_DrawRedGradient(s32 red) {
    POLY_G4* prim;

    GFX_AddDitheredDrawMode(GFX_LAYER_BACKDROP, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100) & HALF_MASK);
    prim = (POLY_G4*)g_GfxPrimCursor;
    SetPolyG4(prim);
    SetSemiTrans(prim, 0);
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT(), 0, HOOK_VIEWPORT_LEFT(), 0x78, HOOK_VIEWPORT_RIGHT(),
           0x78);
    setRGB0(prim, 0, 0, 0);
    setRGB1(prim, 0, 0, 0);
    setRGB2(prim, red, 0, 0);
    setRGB3(prim, red, 0, 0);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
    prim = (POLY_G4*)g_GfxPrimCursor;
    SetPolyG4(prim);
    SetSemiTrans(prim, 0);
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0x78, HOOK_VIEWPORT_RIGHT(), 0x78, HOOK_VIEWPORT_LEFT(), 0xF0,
           HOOK_VIEWPORT_RIGHT(), 0xF0);
    setRGB0(prim, red, 0, 0);
    setRGB1(prim, red, 0, 0);
    setRGB2(prim, 0, 0, 0);
    setRGB3(prim, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
}
