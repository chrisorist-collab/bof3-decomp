/* Draws one shaded ring of 16 triangles around pos, rotated by angle_b. */
/* func_801F2F50 (area082), func_801D1FF8 (sce15ef3) */
static inline void GFX_DrawRingFan(Vec3S32* pos, s16 radius_a, s16 radius_b, u16 angle_b, u8 shade_a, u8 shade_b) {
    DVECTOR  screen;
    DVECTOR  size;
    DVECTOR  scale;
    DVECTOR  rot;
    MATRIX   camera;
    POLY_G3* prim;
    u16      angle;
    u8       phase;
    u8       i;

    Camera_SetMatrix(&camera);
    Camera_ProjectPoint((s32*)pos, &screen);
    setVector2(&size, radius_a, radius_b);
    Game_ProjectWorldPoint(pos, &size, &scale);
    phase = g_FrameCount & 1;
    scale.vx += phase;
    scale.vy += phase;
    angle = 0;
    i     = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, screen.vx, screen.vy);
        setVector2(&rot, FIXED_MUL(scale.vx, rcos(angle)), FIXED_MUL(scale.vy, rsin(angle)));
        prim->x1 = screen.vx + ((rot.vx * rcos(angle_b) - rot.vy * rsin(angle_b)) >> 12);
        prim->y1 = screen.vy + ((rot.vx * rsin(angle_b) + rot.vy * rcos(angle_b)) >> 12);
        angle += ONE / 16;
        setVector2(&rot, FIXED_MUL(scale.vx, rcos(angle)), FIXED_MUL(scale.vy, rsin(angle)));
        prim->x2 = screen.vx + ((rot.vx * rcos(angle_b) - rot.vy * rsin(angle_b)) >> 12);
        prim->y2 = screen.vy + ((rot.vx * rsin(angle_b) + rot.vy * rcos(angle_b)) >> 12);
        setRGB0(prim, shade_a, shade_a, phase ? shade_a : 0);
        setRGB1(prim, shade_b, shade_b, phase ? shade_b : 0);
        setRGB2(prim, shade_b, shade_b, phase ? shade_b : 0);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        i++;
    } while (i < 16);
}
