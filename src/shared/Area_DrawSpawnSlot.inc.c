/* Draws one spawn slot as a 32-segment fan of semi-transparent Gouraud triangles around the projected slot
 * position; the slot's radius shrinks every frame and its centre and rim shades colour the fan. Every change must
 * keep all three members matching. */
/* Area_DrawSpawnSlot (sce15ef1, area098, area188) */
/* func_801D1B10 (sce15ef1), func_801F3F30 (area188), func_801F53BC (area098) */
MATCH void Area_DrawSpawnSlot(AreaSpawnSlot* slot) {
    u16      size[VEC2_AXIS_COUNT];
    u16      scale[VEC2_AXIS_COUNT];
    DVECTOR  screen;
    POLY_G3* prim;
    s16      radius;
    u16      angle;
    u8       core;
    u8       rim;

    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT_FRONT,
                            GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    size[0] = slot->radius;
    Game_ProjectWorldPoint(&slot->pos, size, scale);
    Camera_ProjectPoint(&slot->pos.x.fixed, &screen);
    radius = scale[0] + (g_FrameCount & 1);
    angle  = 0;
    do {
        prim = GFX_BeginPolyG3(1);
        setXY2(prim, screen.vx, screen.vy, screen.vx + FIXED_MUL(radius, rcos((u16)angle)),
               screen.vy + FIXED_MUL(radius, rsin((u16)angle)));
        angle += 128;
        prim->x2 = screen.vx + FIXED_MUL(radius, rcos((u16)angle));
        prim->y2 = screen.vy + FIXED_MUL(radius, rsin((u16)angle));
        core     = slot->core_shade;
        prim->b0 = 0;
        prim->g0 = core;
        prim->r0 = core;
        rim      = slot->rim_shade;
        prim->b2 = 0;
        prim->b1 = 0;
        prim->g2 = rim;
        prim->r2 = rim;
        prim->g1 = rim;
        prim->r1 = rim;
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G3));
    } while ((u16)angle < ONE);
}
