#define AREA_ZUBLO_RING_SCRATCH_BYTES 32

/* Draws one ring segment: four semi-transparent triangles fanned from the centre, 0x100 of angle apart. */
/* func_801F4F0C (area134), func_801F2E04 (area026) */
MATCH static void Area_ZubloRingDrawSegment(s32* center, s32 radius, u16 angle, s32 offset_x, s32 offset_y) {
    s32      point[VEC3_AXIS_COUNT];
    DVECTOR  screen0;
    DVECTOR  screen1;
    POLY_F3* packet;
    s32      i;
    u8       scratch[AREA_ZUBLO_RING_SCRATCH_BYTES]; /* FAKE: unreferenced local pads frame to 0x80. */

    Camera_ProjectPoint(center, &screen0);
    point[0] = center[0] + FIXED_MUL(radius, rcos(angle));
    point[1] = center[1] + FIXED_MUL(radius, rsin(angle));
    point[2] = center[2];
    Camera_ProjectPoint(point, &screen1);

    i = 0;
    do {
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 896, 256) & HALF_MASK, NULL);
        Area_CellAddPrim(center[0] + offset_x, center[1] + offset_y, 0, GFX_PADDED_SIZE(DR_MODE, 0x18));
        packet = GFX_CURSOR(POLY_F3);
        SetPolyF3(packet);
        PSX_SET_SEMI_TRANSPARENT(packet);
        setXY2(packet, (u16)screen0.vx, (u16)screen0.vy, (u16)screen1.vx, (u16)screen1.vy);
        angle += 0x100;
        point[0] = center[0] + FIXED_MUL(radius, rcos(angle));
        point[1] = center[1] + FIXED_MUL(radius, rsin(angle));
        i += 1;
        Camera_ProjectPoint(point, &screen1);
        packet->x2 = (u16)screen1.vx;
        packet->y2 = (u16)screen1.vy;
        PSX_SET_NEUTRAL_RGB(packet);
        Area_CellAddPrim(center[0] + offset_x, center[1] + offset_y, 0, GFX_PADDED_SIZE(POLY_F3, 0x18));
    } while (((i & BYTE_MASK)) < 4u);
}
