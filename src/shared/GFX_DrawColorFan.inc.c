/* Draws a ring of 32 semi-transparent triangles around the projected point: the radius is the point projected at the given size plus the frame parity, and the centre corner takes its colour from the low three bits of the flags (red, green, blue). Every change must verify sce15ef0 and area098. */
/* GFX_DrawColorFan (sce15ef0, area098) */
/* func_801D147C (sce15ef1), func_801D1A20 (sce15ef0), func_801F46EC (area098) */
MATCH void GFX_DrawColorFan(s32* pos, s16 origin, s32 flags) {
    DVECTOR  screen;
    DVECTOR  point;
    DVECTOR  size;
    DVECTOR  scale;
    MATRIX   camera;
    POLY_G3* prim;
    s32      angle;
    s32      i;

    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT_FRONT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x2C0, 0x100));
    Camera_SetMatrix(&camera);
    Camera_ProjectPoint(pos, &screen);
    size.vx = size.vy = origin;
    Game_ProjectWorldPoint(pos, &size, &scale);
    scale.vx += g_FrameCount & 1;
    setVector2(&point, screen.vx + scale.vx, screen.vy);
    angle = 0;
    i     = 0;
    do {
        prim = GFX_BeginPolyG3(1);
        setXY2(prim, screen.vx, screen.vy, point.vx, point.vy);
        angle += 128;
        setVector2(&point, screen.vx + FIXED_MUL((s16)scale.vx, rcos((u16)angle)),
                   screen.vy + FIXED_MUL((s16)scale.vx, rsin((u16)angle)));
        prim->x2 = point.vx;
        prim->y2 = point.vy;
        setRGB0(prim, (flags & 4) << 5, (flags & 2) << 6, (flags & 1) << 7);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G3));
        i += 1;
    } while ((i & BYTE_MASK) < 32U);
}
