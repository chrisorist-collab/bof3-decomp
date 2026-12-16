/* func_801F5418 (area104/14), func_801F595C (area121/14) */
/* Appends one textured torch gauge bar to the primitive cursor. */
/* func_801F5418 (area104), func_801F595C (area121) */
MATCH static void Area_TorchGaugeDrawBar(s32 width, s32 palette) {
    POLY_FT4*       prim;
    TorchGaugeCells cells;

    prim  = (POLY_FT4*)g_GfxPrimCursor;
    cells = g_AreaTorchGaugeCells;
    SetPolyFT4(prim);
    prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    prim->clut  = getClut(cells.rows[(u8)palette].clut, 480);
    prim->x0    = 0xE4;
    prim->x1    = (u8)width + 0xE4;
    prim->y0    = 0x1D;
    prim->y1    = 0x1D;
    prim->x2    = prim->x0;
    prim->x3    = prim->x1;
    prim->y2    = prim->y0 + 0xA;
    prim->y3    = prim->y2;
    prim->u0    = cells.rows[(u8)palette].u;
    prim->u1    = prim->u0 + 4;
    prim->u2    = prim->u0;
    prim->u3    = prim->u1;
    prim->v0    = 0xD8;
    prim->v1    = 0xD8;
    PSX_SET_NEUTRAL_RGB(prim);
    prim->v2 = prim->v0 + 8;
    prim->v3 = prim->v2;
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_FT4));
}

/* func_801F555C (area104/14), func_801F5AA0 (area121/14) */
/* Draws the torch gauge frame sprite for one row. */
/* func_801F555C (area104), func_801F5AA0 (area121) */
MATCH static void Area_TorchGaugeDrawSprite(s16 x, s16 y, u8 row) {
    SPRT* sprite;

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 768, 256));
    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setWH(sprite, 0x50, 0x20);
    sprite->clut = WORLD_SPRITE_CLUT;
    setXY0(sprite, x, y);
    setUV0(sprite, 0, row * 0x20 + 0x78);
    PSX_SET_NEUTRAL_RGB(sprite);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(SPRT));
}
