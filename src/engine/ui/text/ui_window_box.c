/* The panel box and the box outline. */
#include "engine/slus/slus.h"

/* func_80159B9C */
MATCH void UI_WindowDrawPanelBox(s16 x, s16 y, u8 w, u8 h) {
    s16       right;
    s16       bottom;
    s32       tile_w;
    s32       tile_h;
    u16       width;
    u16       height;
    TILE*     tile;
    POLY_GT4* poly;
    LINE_F4*  line;
    RECT*     rect;

    GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    width  = w;
    tile_w = (s16)width + 1;
    setXY0(tile, x, y);
    height = h;
    tile_h = (s16)height + 1;
    setWH(tile, tile_w, tile_h);
    setRGB0(tile, 0, 0, 0);
    PSX_SET_SEMI_TRANSPARENT(tile);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));

    rect = GFX_CURSOR(RECT);
    g_GfxPrimCursor += 8;
    rect->y = UI_TEXWIN_Y;
    rect->x = 0;
    rect->w = rect->h = 16;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y),
                rect);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));

    poly = GFX_CURSOR(POLY_GT4);
    SetPolyGT4(poly);
    poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    poly->clut  = GetClut(((s8)g_SaveData.window_style << 5) | 0x10, STAGE_PALETTE_Y + 1);
    GFX_SET_RGB_ALL(poly, 255, 255, 255);
    setXY4(poly, x, y, x + tile_w, y, x, y + tile_h, x + tile_w, y + tile_h);
    setUV4(poly, 0, 0, w, 0, 0, h, w, h);
    PSX_SET_SEMI_TRANSPARENT(poly);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_GT4));

    rect = GFX_CURSOR(RECT);
    g_GfxPrimCursor += 8;
    rect->y = 0;
    rect->x = 0;
    rect->w = rect->h = 256;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, AREA_TPAGE_X, 0), rect);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));

    line = GFX_CURSOR(LINE_F4);
    SetLineF4(line);
    setRGB0(line, 200, 200, 200);
    right  = x + width;
    bottom = y + height;
    setXY4(line, x - 1, y - 1, right + 1, y - 1, right + 1, bottom + 1, x - 1, bottom + 1);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F4));

    UI_WindowDrawLine(x - 1, y - 1, x - 1, bottom + 1, 200);
    UI_WindowDrawLine(x - 2, y, x - 2, bottom, 140);
    UI_WindowDrawLine(right + 2, y, right + 2, bottom, 140);
    UI_WindowDrawLine(x, y - 2, right, y - 2, 140);
    UI_WindowDrawLine(x, bottom + 2, right, bottom + 2, 140);
}

/* func_80159FA0 */
MATCH void UI_WindowDrawBoxOutline(s32 x, s32 y, u8 width, u8 height) {
    LINE_F4* line;
    s32      x0;
    s32      y0;
    s32      x1;
    s32      y1;

    line = GFX_CURSOR(LINE_F4);
    SetLineF4(line);
    x0 = x - 1;
    y0 = y - 1;
    x1 = x + width + 1;
    y1 = y + height + 1;
    setRGB0(line, 120, 120, 120);
    setXY4(line, x0, y0, x1, y0, x1, y1, x0, y1);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F4));
    UI_WindowDrawLine(x0, y0, x0, y1, 0x78);
}
