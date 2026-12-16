/* The window, icon, frame and outline drawing. */
#include "engine/game/00/game_00.h"

/* A window colour (D_80033A08 = g_AreaPaletteArena[1][4]): retail adds the style byte offset. */
#define UI_WINDOW_COLOR(offset) (*(u16*)((u8*)&g_AreaPaletteArena[1][4] + (offset)))

/* func_801AE3F0 */
MATCH void UI_WindowDraw(u16 x, u16 y, u16 width, u16 height, s32 frame_flags, u8 palette) {
    RECT*     texture_window;
    POLY_FT4* prim;
    s32       color;
    s32       style;
    s32       clut_y;
    s32       clut_x;
    u8        flags;

    flags = frame_flags;
    style = frame_flags & 0xF;
    color = (style == 1) ? 0x48 : 0xAC;

    texture_window    = GFX_CURSOR(RECT);
    g_GfxPrimCursor   = (u8*)(texture_window + 1);
    texture_window->y = UI_TEXWIN_Y;
    texture_window->x = 0;
    setWH(texture_window, 16, 16);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y),
                texture_window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    if (style == 2) {
        clut_x = (palette << 5) | 0x10;
        clut_y = STAGE_PALETTE_Y + 1;
        PSX_SET_SEMI_TRANSPARENT(prim);
    } else {
        clut_x = palette << 5;
        clut_y = 0x1E1;
    }
    prim->b0 = color;
    prim->g0 = color;
    prim->r0 = color;
    setXY4(prim, x, y, x + 4, y, x, y + height, x + 4, y + height);
    setUV4(prim, x, y, x + 4, y, x, y + height, x + 4, y + height);
    if (flags & 0x80) {
        prim->y0 += 4;
        prim->v0 += 4;
    }
    if (flags & 0x20) {
        prim->y2 -= 4;
        prim->v2 -= 4;
    }
    setClut(prim, clut_x, clut_y);
    prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
    prim++;
    if (width < 256) {
        *prim = prim[-1];
        setXY4(prim, x + 4, y, x - 4 + width, y, x + 4, y + height, x - 4 + width, y + height);
        setUV4(prim, 0, 0, width - 8, 0, 0, height, width - 8, height);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
    } else {
        *prim = prim[-1];
        setXY4(prim, x + 4, y, x + (width >> 1), y, x + 4, y + height, x + (width >> 1), y + height);
        setUV4(prim, 0, 0, (width >> 1) - 4, 0, 0, height, (width >> 1) - 4, height);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
        prim++;
        *prim = prim[-1];
        setXY4(prim, x + (width >> 1), y, (x + (width >> 1)) + ((width >> 1) - 4), y, x + (width >> 1), y + height,
               (x + (width >> 1)) + ((width >> 1) - 4), y + height);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
    }
    prim++;
    *prim = prim[-1];

    setXY4(prim, x + width - 4, y, x + width, y, x + width - 4, y + height, x + width, y + height);
    setUV4(prim, x + width - 4, y, x + width, y, x + width - 4, y + height, x + width, y + height);
    if (flags & 0x40) {
        prim->y1 += 4;
        prim->v1 += 4;
    }
    if (flags & 0x10) {
        prim->y3 -= 4;
        prim->v3 -= 4;
    }
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));

    texture_window    = GFX_CURSOR(RECT);
    g_GfxPrimCursor   = (u8*)(texture_window + 1);
    texture_window->x = 0;
    texture_window->y = 0;
    texture_window->h = 256;
    texture_window->w = 256;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y),
                texture_window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
}

/* func_801AE984 */
MATCH void UI_GlyphDraw(s32 sprite_x, s32 sprite_y, s32 texture_index, s32 dimmed) {
    SPRT_8* sprite;

    GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    sprite = GFX_CURSOR(SPRT_8);
    SetSprt8(sprite);
    if ((dimmed & BYTE_MASK) == 0) {
        setRGB0(sprite, 127, 127, 127);
    } else {
        setRGB0(sprite, 40, 40, 40);
    }

    setXY0(sprite, (sprite_x + 1), sprite_y);
    setUV0(sprite, (((texture_index & BYTE_MASK) * 8) - 56), 248);
    setClut(sprite, 192, STAGE_PALETTE_Y);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT_8));
}

/* func_801AEA80 */
/* Draws one 8x8 icon sprite at a screen position. */
/* func_801AEA80 */
MATCH void UI_IconDraw(s32 sprite_x, s32 sprite_y, s32 icon_id, s32 dimmed) {
    SPRT_8* sprite;
    s16     clut;

    GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    sprite = GFX_CURSOR(SPRT_8);
    SetSprt8(sprite);
    if ((dimmed & BYTE_MASK) == 0) {
        PSX_SET_NEUTRAL_RGB(sprite);
    } else {
        setRGB0(sprite, 64, 64, 64);
    }

    setXY0(sprite, sprite_x, sprite_y);
    setUV0(sprite, (((icon_id & BYTE_MASK) * 8) + 56), 248);
    switch (icon_id & BYTE_MASK) {
        case 1:
        case 3:
        case 0xF:
            clut = getClut(224, 480);
            break;
        default:
            clut = getClut(192, 480);
            break;
    }
    sprite->clut = clut;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT_8));
}

/* func_801AEBA0 */
/* Draws the border lines of a window frame in the window style color. */
/* func_801AEBA0 */
MATCH void UI_WindowDrawFrame(s16 frame_x, s16 frame_y, s16 frame_width, s16 frame_height, s32 mode_pair_flag) {
    s16 x;
    s16 far_x;
    u16 color;
    u8  r;
    u8  g;
    u8  b;
    u8  mode_a;
    u8  mode_b;

    mode_a = 2;
    if ((mode_pair_flag & 0x1) == 0) {
        mode_a = 1;
    }
    mode_b = 1;
    if ((mode_pair_flag & 0x1) == 0) {
        mode_b = 2;
    }

    x     = frame_x;
    far_x = frame_y + frame_height;

    color = UI_WINDOW_COLOR(((GAME_WINDOW_STYLE << 6) | 0x20));
    r     = PSX_COLOR_R(color) << 3;
    g     = PSX_COLOR_G(color) << 3;
    b     = PSX_COLOR_B(color) << 3;

    GFX_DrawLine(x, frame_y, x, far_x - 1, r, g, b, mode_a);
    GFX_DrawLine(x, far_x, x + frame_width - 1, far_x, r, g, b, mode_b);
    GFX_DrawLine(x + frame_width, far_x, x + frame_width, frame_y + 1, r, g, b, mode_b);
    GFX_DrawLine(x + frame_width, frame_y, x + 1, frame_y, r, g, b, mode_a);
}

/* Draws the four edges and the cut corners of the rectangle at (x, y) in the colour row of the window style; the high nibble of the flag byte cuts the corners. */
/* func_801AED54 */
MATCH void UI_WindowDrawOutline(s32 frame_x, s32 frame_y, s32 frame_width, s32 height, s32 flags) {
    u16 corner[QUAD_VERTEX_COUNT];
    s16 left;
    s16 top;
    u16 color;
    s32 bottom;
    s32 right;
    u8  r;
    u8  g;
    u8  b;
    u8  mode_a;
    u8  mode_b;
    s32 i;
    s32 bit;
    s32 frame_height;
    u8  bits;
    s32 color_offset;
    s32 x;
    s32 y;
    s32 width;

    x            = frame_x;
    y            = frame_y;
    width        = frame_width;
    mode_a       = 2;
    color_offset = (GAME_WINDOW_STYLE << 6) | 0x20;
    color        = UI_WINDOW_COLOR(color_offset);
    frame_height = height;
    r            = PSX_COLOR_R(color) << 3;
    g            = PSX_COLOR_G(color) << 3;
    b            = PSX_COLOR_B(color) << 3;
    bits         = flags;
    if (!(flags & 1)) {
        mode_a = 1;
    }
    mode_b = 1;
    if (!(flags & 1)) {
        mode_b = 2;
    }
    bit = 1;
    i   = 0;
    do {
        if (bit & (bits >> 4)) {
            corner[i & BYTE_MASK] = 3;
        } else {
            corner[i & BYTE_MASK] = 0;
        }
        i++;
        bit *= 2;
    } while ((i & BYTE_MASK) < 4U);
    left   = x;
    bottom = y + frame_height;
    {
        s32 start_y;

        start_y = y + corner[0];
        GFX_DrawLine(left, start_y, left, bottom - (corner[2] + 1), r, g, b, mode_a);
    }
    if ((s16)corner[0] != 0) {
        GFX_DrawLine(left, bottom - (corner[2] + 1), left + corner[2], bottom, r, g, b, mode_b);
    }
    right = x + width;
    {
        s32 start_x;

        start_x = x + corner[2];
        GFX_DrawLine(start_x, bottom, right - (corner[3] + 1), bottom, r, g, b, mode_b);
    }
    if ((s16)corner[1] != 0) {
        GFX_DrawLine(right - (corner[3] + 1), bottom, right, bottom - corner[3], r, g, b, mode_b);
    }
    GFX_DrawLine(right, bottom - corner[3], right, y + (corner[1] + 1), r, g, b, mode_b);
    if ((s16)corner[2] != 0) {
        GFX_DrawLine(right, y + (corner[1] + 1), right - corner[1], y, r, g, b, mode_a);
    }
    top = y;
    GFX_DrawLine(right - corner[1], top, x + (corner[0] + 1), top, r, g, b, mode_a);
    if ((s16)corner[3] != 0) {
        GFX_DrawLine(x + (corner[0] + 1), top, left, top + corner[0], r, g, b, mode_a);
    }
}
