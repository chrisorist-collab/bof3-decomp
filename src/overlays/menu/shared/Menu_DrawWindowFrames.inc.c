/* Each image binds the entry, index and 4-byte cell tables in its table in config/symbols/<image>.toml and the image header declares them. */
/* func_801D627C (bate), func_801D7224 (shisu), func_801DBD24 (shop), func_801DF21C (start/08) */
MATCH void Menu_DrawClutStrip(u8 clut_index) {
    u16     cluts[4];
    u16*    clut;
    SPRT*   prim;
    u8*     entry;
    UvRect* desc;
    s16     x;
    s16     y;
    s32     index;
    /* FAKE: retail keeps the constant shade byte in s5. */
    FAKE_REG(u8, shade, "s5");
    u8 h;
    u8 row;
    u8 pair;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256));
    cluts[0] = GetClut(48, STAGE_PALETTE_Y + 2);
    cluts[1] = GetClut(80, STAGE_PALETTE_Y + 2);
    cluts[2] = GetClut(64, STAGE_PALETTE_Y + 2);
    cluts[3] = GetClut(96, STAGE_PALETTE_Y + 2);
    index    = clut_index & BYTE_MASK;
    PORT(if (clut_index >= ARRAY_COUNT(cluts)) { return; })
    clut = (u16*)((index << 1) + (uptr)cluts);
    x    = 0;
    for (row = 0; row < 5; row++) {
        entry = &g_MenuClutStripEntries[g_MenuClutStripPalettes[index]];
        for (pair = 0; pair < 2; pair++, x += 32) {
            y     = 0;
            shade = GFX_COLOR_NEUTRAL;
            do {
                prim = (SPRT*)g_GfxPrimCursor;
                SetSprt(prim);
                SetSemiTrans(prim, 0);
                setXY0(prim, x, y);
                prim->clut = *clut;
                desc       = &g_MenuClutStripCells[*entry];
                setUV0(prim, desc->u, desc->v);
                prim->w = desc->w;
                h       = desc->h;
                setRGB0(prim, shade, shade, shade);
                prim->h = h;
                GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
                y += desc->h;
                entry++;
            } while (y < 240);
        }
    }
}

/* func_801D6470 (bate), func_801DBF18 (shop), func_801D7418 (shisu), func_801DF410 (start) */
MATCH void Menu_DrawFilledPanel(s16 x, s16 y, s16 width, s32 height) {
    u8 i;

    UI_WindowDraw((x + 3) & HALF_MASK, (y + 3) & HALF_MASK, (u8)width * 8 + 45, (u8)height * 8 + 24,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256) & HALF_MASK);

    UI_SpriteDraw(x, y, 0, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < (u8)width; i++) {
        UI_SpriteDraw(x + (i + 4) * 8, y, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(x + ((u8)width + 4) * 8, y, 2, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(x + ((u8)width + 6) * 8, y, 3, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < (u8)width + 5; i++) {
        UI_SpriteDraw(x + (i + 1) * 8, y + ((u8)height + 3) * 8, UI_SPRITE_FRAME_BOTTOM_EDGE, UI_SPRITE_ALT_PAGE);
    }
    for (i = 0; i < (u8)height; i++) {
        UI_SpriteDraw(x, y + (i + 3) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw(x + ((u8)width + 6) * 8, y + (i + 3) * 8, 8, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(x, y + ((u8)height + 3) * 8, UI_SPRITE_FRAME_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(x + ((u8)width + 6) * 8, y + ((u8)height + 3) * 8, 7, UI_SPRITE_ALT_PAGE);
}

/* The 8-pixel window frame of the camp, battle-camp, master and shop menus. */
/* func_801DF6EC (start), func_801D674C (bate), func_801D76F4 (shisu), func_801DC1F4 (shop) */
MATCH void Menu_DrawWindowFrame(s16 x, s16 y, u8 width, u8 height) {
    RECT  window;
    RECT  unused_window; /* Unused 8-byte slot after the window rectangle. */
    SPRT* sprite;
    s16   columns;
    s16   rows;

    window.x = 112;
    window.y = 152;
    window.h = 8;
    window.w = 8;
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
    sprite = (SPRT*)g_GfxPrimCursor;
    SetSprt(sprite);
    setXY0(sprite, x + 16, y);
    setUV0(sprite, 0, 0);
    setWH(sprite, (width - 4) * 8, 8);
    setClut(sprite, 176, STAGE_PALETTE_Y + 1);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    window.x = 152;
    window.y = 160;
    window.h = 8;
    window.w = 8;
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
    sprite = (SPRT*)g_GfxPrimCursor;
    SetSprt(sprite);
    setXY0(sprite, x + 16, y + (height - 1) * 8);
    setUV0(sprite, 0, 0);
    setWH(sprite, (width - 4) * 8, 8);
    setClut(sprite, 176, STAGE_PALETTE_Y + 1);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    window.x = 176;
    window.y = 152;
    window.h = 8;
    window.w = 8;
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
    sprite = (SPRT*)g_GfxPrimCursor;
    SetSprt(sprite);
    setXY0(sprite, x, y + 16);
    setUV0(sprite, 0, 0);
    setWH(sprite, 8, (height - 4) * 8);
    setClut(sprite, 176, STAGE_PALETTE_Y + 1);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    window.x = 176;
    window.y = 160;
    window.h = 8;
    window.w = 8;
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
    sprite = (SPRT*)g_GfxPrimCursor;
    SetSprt(sprite);
    setXY0(sprite, x + (width - 1) * 8, y + 16);
    setUV0(sprite, 0, 0);
    setWH(sprite, 8, (height - 4) * 8);
    setClut(sprite, 176, STAGE_PALETTE_Y + 1);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    window.x = 112;
    window.y = 160;
    window.h = 8;
    window.w = 8;
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));
    sprite = (SPRT*)g_GfxPrimCursor;
    SetSprt(sprite);
    setXY0(sprite, x + 8, y + 8);
    setUV0(sprite, 0, 0);
    setWH(sprite, (width - 2) * 8, (height - 2) * 8);
    setClut(sprite, 176, STAGE_PALETTE_Y + 1);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));

    window.y = 0;
    window.x = 0;
    window.h = 256;
    window.w = 256;
    SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256), &window);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(DR_MODE));

    UI_SpriteDraw(x, y, UI_SPRITE_BOX_TOP_LEFT, UI_SPRITE_ALT_PAGE);
    columns = width - 2;
    UI_SpriteDraw(x + columns * 8, y, UI_SPRITE_BOX_TOP_RIGHT, UI_SPRITE_ALT_PAGE);
    rows = height - 2;
    UI_SpriteDraw(x, y + rows * 8, UI_SPRITE_BOX_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(x + columns * 8, y + rows * 8, UI_SPRITE_BOX_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
}
