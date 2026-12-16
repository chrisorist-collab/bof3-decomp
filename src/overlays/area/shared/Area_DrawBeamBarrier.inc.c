/* Draws a beam-barrier core line, end caps, and glowing sides between two world points. */
#define AREA_DRAW_BEAM_BARRIER_BODY(red_expr, green_expr, blue_expr)                                                  \
    LINE_F2* line;                                                                                                    \
    u16      size[2];                                                                                                 \
    u16      scale[2];                                                                                                \
    MATRIX   camera;                                                                                                  \
    s32      angle;                                                                                                   \
    u16      angle1;                                                                                                  \
    u16      angle2;                                                                                                  \
    s16      radius1;                                                                                                 \
    s16      radius2;                                                                                                 \
    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y)); \
    Camera_SetMatrix(&camera);                                                                                        \
    line = GFX_CURSOR(LINE_F2);                                                                                       \
    SetLineF2(line);                                                                                                  \
    SetSemiTrans(line, 0);                                                                                            \
    Camera_ProjectPoint(first, (DVECTOR*)&line->x0);                                                                  \
    Camera_ProjectPoint(second, (DVECTOR*)&line->x1);                                                                 \
    setRGB0(line, (red_expr), (green_expr), (blue_expr));                                                             \
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(LINE_F2));                                                                   \
    angle   = ratan2(line->y1 - line->y0, line->x1 - line->x0);                                                       \
    size[0] = 64;                                                                                                     \
    size[1] = 0;                                                                                                      \
    Game_ProjectWorldPoint(first, size, scale);                                                                       \
    angle1  = angle + ANGLE_90;                                                                                       \
    radius1 = scale[0] + (g_FrameCount & 1);                                                                          \
    Area_BeamBarrierDrawEnd(line->x0, line->y0, radius1, angle1);                                                     \
    Game_ProjectWorldPoint(second, size, scale);                                                                      \
    angle2  = angle + ANGLE_270;                                                                                      \
    radius2 = scale[0] + (g_FrameCount & 1);                                                                          \
    Area_BeamBarrierDrawEnd(line->x1, line->y1, radius2, angle2);                                                     \
    Area_BeamBarrierDrawSides(line->x0, line->y0, radius1, angle1, line->x1, line->y1, radius2, angle2)

#define AREA_DRAW_BEAM_BARRIER(color_r, color_g, color_b)                                                 \
    AREA_DRAW_BEAM_BARRIER_BODY((color_r)[SELF(Actor)->vars[3] * 3], (color_g)[SELF(Actor)->vars[3] * 3], \
                                (color_b)[SELF(Actor)->vars[3] * 3])

#define AREA_DRAW_BEAM_BARRIER_RGB(colors)                                                          \
    AREA_DRAW_BEAM_BARRIER_BODY((colors)[SELF(Actor)->vars[3]].r, (colors)[SELF(Actor)->vars[3]].g, \
                                (colors)[SELF(Actor)->vars[3]].b)
