#include "hooks/viewport.h"

/* Draws a full-screen semi-transparent quad, its grey following the effect tick, with a draw mode on each side, in ordering-table slot LAYER. A statement macro. */
/* func_801F030C (magic131), func_801EF970 (magic111) */
#define EFFECT_DRAW_FULL_SCREEN_QUAD(LAYER)                                                         \
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);                                    \
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, tpage, 0);                                         \
    GFX_AddPrim(LAYER, sizeof(DR_MODE));                                                            \
    prim = (POLY_F4*)g_GfxPrimCursor;                                                               \
    SetPolyF4(prim);                                                                                \
    PSX_SET_SEMI_TRANSPARENT(prim);                                                                 \
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT() - 1, 0, HOOK_VIEWPORT_LEFT(), 0xEF, \
           HOOK_VIEWPORT_RIGHT() - 1, 0xEF);                                                        \
    shade = SELF(PartyMember)->arg.count * 15;                                                      \
    setRGB0(prim, shade, shade, shade);                                                             \
    GFX_AddPrim(LAYER, sizeof(POLY_F4));                                                            \
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);                                   \
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 1, tpage, 0);                                         \
    GFX_AddPrim(LAYER, sizeof(DR_MODE))
