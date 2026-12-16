/* func_801D78A8 (bate), func_801D8850 (shisu), func_801DD350 (shop), func_801E0848 (start) */
MATCH void Menu_DrawPanelFrame(s16 x, s16 y, s32 width, s32 height) {
    s16 px;
    s16 py;
    u8  i;
    u8  w;
    u8  h;

    /* The callers pass the extents as s32; the panel uses their low byte. */
    w = width;
    h = height;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 896, 256) & HALF_MASK);

    for (i = 0; i < w; i++) {
        px = x + ((i + 1) * 8);
        UI_SpriteDraw(px, y, MENU_FRAME_SPRITE_TOP, 0);
        UI_SpriteDraw(px, y + ((h + 1) * 8), MENU_FRAME_SPRITE_BOTTOM, 0);
    }
    for (i = 0; i < h; i++) {
        py = y + ((i + 1) * 8);
        UI_SpriteDraw(x, py, MENU_FRAME_SPRITE_LEFT, 0);
        UI_SpriteDraw(x + ((w + 1) * 8), py, MENU_FRAME_SPRITE_RIGHT, 0);
    }
    UI_SpriteDraw(x, y, MENU_FRAME_SPRITE_TOP_LEFT, 0);
    UI_SpriteDraw(x + ((w + 1) * 8), y, MENU_FRAME_SPRITE_TOP_RIGHT, 0);
    UI_SpriteDraw(x, y + ((h + 1) * 8), MENU_FRAME_SPRITE_BOTTOM_LEFT, 0);
    UI_SpriteDraw(x + ((w + 1) * 8), y + ((h + 1) * 8), MENU_FRAME_SPRITE_BOTTOM_RIGHT, 0);
}
