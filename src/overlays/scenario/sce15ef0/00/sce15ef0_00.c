#include "sce15ef0_00.h"

/* sce15ef0: one source file; the bytes show no boundary inside this image. */

/* D_801D0C00 */
const u32 g_SceneOverlayHeader = 0X011A;

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

static void Scene_Scenario15FanDrawBeamEnd(s32 x, s32 y, s16 radius, u16 angle);

static void Scene_Scenario15FanDrawTrail(s32* from, s32* to, u8 level);
static void Scene_Scenario15FanDrawPanels(s32 value);
static void Scene_Scenario15FanDrawBeams(s16 amount);
static void Scene_Scenario15FanDrawBeamSides(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2,
                                             u16 angle2);

/* func_801D0C48 */
MATCH void Scene_Scenario15FanStart(void) {
    SELF(Actor)->pos.x.fixed = TO_COORD(48) + COORD_HALF;
    COORD_SET_INT(SELF(Actor)->pos.y, 116);
    SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(SELF(Actor)->pos.x.fixed, TO_COORD(116)));
    SELF(Actor)->vel.x       = 0x308000;
    SELF(Actor)->vel.y       = 0x718000;
    SELF(Actor)->vel.z       = 0xFEC00000;
    SELF(Actor)->screen_x    = 0;
    SELF(Actor)->tint.rgb.r  = 0;
    SELF(Actor)->timer       = 8;
    SELF(Actor)->header.mode += 1;
}

/* func_801D0CEC */
MATCH void Scene_Scenario15FanGrow(void) {
    Actor* work = SELF(Actor);

    work->tint.rgb.r += 8;
    work->screen_x += 0x10;
    Scene_Scenario15FanDrawTrail(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->vel.x, SELF(Actor)->tint.rgb.r);
    GFX_DrawColorFan(&SELF(Actor)->pos.x.fixed, SELF(Actor)->screen_x, 2);

    if (TIMER_EXPIRED(SELF(Actor)->timer)) {
        SELF(Actor)->timer = 60;
        SELF(Actor)->header.mode += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 13));
    }
}

/* func_801D0DB0 */
MATCH void Scene_Scenario15FanHold(void) {
    Scene_Scenario15FanDrawTrail(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->vel.x, SELF(Actor)->tint.rgb.r);
    GFX_DrawColorFan(&SELF(Actor)->pos.x.fixed, SELF(Actor)->screen_x, 2);

    if (TIMER_EXPIRED(SELF(Actor)->timer)) {
        SELF(Actor)->tint.rgb.g = 0;
        SELF(Actor)->timer      = 4;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D0E5C */
MATCH void Scene_Scenario15FanPanelsIn(void) {
    SELF(Actor)->tint.rgb.g += 0x40;
    if ((s8)SELF(Actor)->tint.rgb.g != 0) {
        Scene_Scenario15FanDrawPanels((u8)SELF(Actor)->tint.rgb.g);
    } else {
        Scene_Scenario15FanDrawPanels(0xFF);
    }
    Scene_Scenario15FanDrawTrail(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->vel.x, SELF(Actor)->tint.rgb.r);
    GFX_DrawColorFan(&SELF(Actor)->pos.x.fixed, SELF(Actor)->screen_x, 2);
    if (TIMER_EXPIRED(SELF(Actor)->timer)) {
        SELF(Actor)->timer = 4;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D0F44 */
MATCH void Scene_Scenario15FanPanelsOut(void) {
    SELF(Actor)->tint.rgb.g -= 0x40;
    Scene_Scenario15FanDrawPanels(SELF(Actor)->tint.rgb.g);
    Scene_Scenario15FanDrawTrail(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->vel.x, SELF(Actor)->tint.rgb.r);
    GFX_DrawColorFan(&SELF(Actor)->pos.x.fixed, SELF(Actor)->screen_x, 2);
    Scene_Scenario15FanDrawBeams(64);

    if (TIMER_EXPIRED(SELF(Actor)->timer)) {
        SELF(Actor)->timer = 60;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D101C */
MATCH void Scene_Scenario15FanBeams(void) {
    Scene_Scenario15FanDrawTrail(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->vel.x, SELF(Actor)->tint.rgb.r);
    GFX_DrawColorFan(&SELF(Actor)->pos.x.fixed, SELF(Actor)->screen_x, 2);
    Scene_Scenario15FanDrawBeams(64);

    if (TIMER_EXPIRED(SELF(Actor)->timer)) {
        SELF(Actor)->timer = 60;
        SELF(Actor)->header.mode += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 14));
    }
}

/* func_801D10C4 */
MATCH void Scene_Scenario15FanShrink(void) {
    if ((s16)SELF(Actor)->screen_x > 0) {
        SELF(Actor)->screen_x -= 0x10;
    }
    if ((s8)SELF(Actor)->tint.rgb.r > 0) {
        SELF(Actor)->tint.rgb.r -= 8;
    }
    Scene_Scenario15FanDrawTrail(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->vel.x, SELF(Actor)->tint.rgb.r);
    GFX_DrawColorFan(&SELF(Actor)->pos.x.fixed, SELF(Actor)->screen_x, 2);
    Scene_Scenario15FanDrawBeams(64);

    if (TIMER_EXPIRED(SELF(Actor)->timer)) {
        SELF(Actor)->timer    = 16;
        SELF(Actor)->screen_x = 0x40;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D11B4 */
MATCH void Scene_Scenario15FanFade(void) {
    Scene_Scenario15FanDrawBeams(SELF(Actor)->screen_x -= 4);

    if (TIMER_EXPIRED(SELF(Actor)->timer)) {
        Actor_Clear();
    }
}

/* func_801D1220 */
MATCH static void Scene_Scenario15FanDrawPanels(s32 value) {
    s32      front[VEC3_AXIS_COUNT];
    s32      back[VEC3_AXIS_COUNT];
    POLY_F4* prim;
    POLY_F4* saved_value;
    s32      tpage;
    u8       i;
    /* FAKE: retail reserves 8 more frame bytes than the cell position takes, between the point rows and the saved registers. */
    FAKE_STACK_PADS(u8, 8);

    front[0] = back[0] = TO_COORD(44) + COORD_HALF;
    front[1] = back[1] = TO_COORD(113) + COORD_HALF;
    front[2]           = 0;
    back[2]            = -TO_COORD(768);
    i                  = 0;
    do {
        tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
        {
            Coord cell_x = {front[0]};
            Coord cell_y = {front[1]};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(DR_MODE));
        }
        i++;
        saved_value = GFX_CURSOR(POLY_F4);
        prim        = saved_value;
        SetPolyF4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        Camera_ProjectPoint(front, (DVECTOR*)&prim->x0);
        Camera_ProjectPoint(back, (DVECTOR*)&prim->x1);
        front[0] += TO_COORD(1);
        back[0] += TO_COORD(1);
        Camera_ProjectPoint(front, (DVECTOR*)&prim->x2);
        Camera_ProjectPoint(back, (DVECTOR*)&prim->x3);
        setRGB0(prim, value, value, value);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F4));
    } while (i < 8);
}

/* Draw a red line between two points with a fan at each end. */
/* func_801D1370 */
MATCH static void Scene_Scenario15FanDrawBeam(s32* first, s32* second, s16 width) {
    LINE_F2* line;
    u16      size[VEC2_AXIS_COUNT];
    u16      scale[VEC2_AXIS_COUNT];
    MATRIX   camera;
    s32      angle;
    u16      angle1;
    u16      angle2;
    s16      radius1;
    s16      radius2;

    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Camera_SetMatrix(&camera);
    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    SetSemiTrans(line, 0);
    Camera_ProjectPoint(first, (DVECTOR*)&line->x0);
    Camera_ProjectPoint(second, (DVECTOR*)&line->x1);
    setRGB0(line, 64, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(LINE_F2));
    angle   = ratan2(line->y1 - line->y0, line->x1 - line->x0);
    size[0] = size[1] = width;
    Game_ProjectWorldPoint(first, size, scale);
    angle1  = angle + ANGLE_90;
    radius1 = scale[0] + (g_FrameCount & 1);
    Scene_Scenario15FanDrawBeamEnd(line->x0, line->y0, radius1, angle1);
    Game_ProjectWorldPoint(second, size, scale);
    angle2  = angle + ANGLE_270;
    radius2 = scale[0] + (g_FrameCount & 1);
    Scene_Scenario15FanDrawBeamEnd(line->x1, line->y1, radius2, angle2);
    Scene_Scenario15FanDrawBeamSides(line->x0, line->y0, radius1, angle1, line->x1, line->y1, radius2, angle2);
}

/* func_801D1540 */
MATCH static void Scene_Scenario15FanDrawBeamEnd(s32 x, s32 y, s16 radius, u16 angle) {
    POLY_G3* prim;
    u8       i;

    i = 0;
    do {
        prim = GFX_BeginPolyG3(1);
        setXY2(prim, x, y, x + FIXED_MUL(radius, rcos(angle)), y + FIXED_MUL(radius, rsin(angle)));
        angle += 0x100;
        prim->x2 = x + FIXED_MUL(radius, rcos(angle));
        i += 1;
        prim->y2 = y + FIXED_MUL(radius, rsin(angle));
        setRGB0(prim, 64, 0, 0);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G3));
    } while (i < 8);
}

/* func_801D1690 */
MATCH static void Scene_Scenario15FanDrawBeamSides(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2,
                                                   u16 angle2) {
    POLY_G4* poly;
    poly = GFX_CURSOR(POLY_G4);
    SetPolyG4(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);
    setXY4(poly, x1, y1, x2, y2, x1 + FIXED_MUL(radius1, rcos(angle1)), y1 + FIXED_MUL(radius1, rsin(angle1)),
           x2 + FIXED_MUL(radius2, rcos(angle2 + ANGLE_180)), y2 + FIXED_MUL(radius2, rsin(angle2 + ANGLE_180)));
    setRGB0(poly, 64, 0, 0);
    setRGB1(poly, 64, 0, 0);
    setRGB2(poly, 0, 0, 0);
    setRGB3(poly, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G4));

    poly++;
    memcpy(poly, poly - 1, sizeof(POLY_G4));
    poly->x2 = x1 + FIXED_MUL(radius1, rcos(angle1 + ANGLE_180));
    poly->y2 = y1 + FIXED_MUL(radius1, rsin(angle1 + ANGLE_180));
    poly->x3 = x2 + FIXED_MUL(radius2, rcos(angle2));
    poly->y3 = y2 + FIXED_MUL(radius2, rsin(angle2));
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G4));
}

/* func_801D1914 */
MATCH static void Scene_Scenario15FanDrawBeams(s16 amount) {
    VECTOR start;
    VECTOR end;

    setVector(&start, TO_COORD(48) + COORD_HALF, TO_COORD(113) + COORD_HALF, TO_COORD(-768));
    setVector(&end, TO_COORD(48) + COORD_HALF, TO_COORD(113) + COORD_HALF, TO_COORD(-512));
    Scene_Scenario15FanDrawBeam(&start.vx, &end.vx, amount);

    setVector(&start, TO_COORD(48), TO_COORD(113) + COORD_HALF, TO_COORD(-384));
    Scene_Scenario15FanDrawBeam(&start.vx, &end.vx, amount);

    setVector(&end, TO_COORD(48), TO_COORD(113) + COORD_HALF, TO_COORD(-256));
    Scene_Scenario15FanDrawBeam(&start.vx, &end.vx, amount);

    setVector(&start, TO_COORD(48) + COORD_HALF, TO_COORD(113) + COORD_HALF, TO_COORD(-128));
    Scene_Scenario15FanDrawBeam(&start.vx, &end.vx, amount);

    setVector(&end, TO_COORD(48) + COORD_HALF, TO_COORD(113) + COORD_HALF, 0);
    Scene_Scenario15FanDrawBeam(&start.vx, &end.vx, amount);
}

/* func_801D1A20 */
/* Shared code, placed here for link order. */
#include "shared/GFX_DrawColorFan.inc.c"

/* Two tinted slivers between the work position and its target, then eight stepped segments along the span. */
/* func_801D1C1C */
MATCH static void Scene_Scenario15FanDrawTrail(s32* from, s32* to, u8 level) {
    POLY_G4* prim;
    TILE_1*  segment;
    Vec3S32  current;
    Vec3S32  step;
    DVECTOR  projected;
    s32      phase;
    u8       i;
    u16      tpage;

    tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Camera_ProjectPoint(from, &projected);
    setXY2(prim, projected.vx + 1, projected.vy + 2, projected.vx, projected.vy);
    Camera_ProjectPoint(to, &projected);
    prim->x2 = projected.vx - 1;
    prim->y2 = projected.vy - 2;
    prim->x3 = projected.vx;
    prim->y3 = projected.vy;
    setRGB0(prim, 0, 0, 0);
    setRGB1(prim, level, level, 0);
    setRGB2(prim, 0, 0, 0);
    setRGB3(prim, level, level, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Camera_ProjectPoint(from, &projected);
    setXY2(prim, projected.vx, projected.vy, projected.vx + 1, projected.vy + 2);
    Camera_ProjectPoint(to, &projected);
    prim->x2 = projected.vx;
    prim->y2 = projected.vy;
    prim->x3 = projected.vx - 1;
    prim->y3 = projected.vy - 2;
    setRGB0(prim, 0, level, 0);
    setRGB1(prim, 0, 0, 0);
    setRGB2(prim, 0, level, 0);
    setRGB3(prim, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));

    step.x    = (to[0] - from[0]) >> 6;
    step.y    = (to[1] - from[1]) >> 6;
    step.z    = (to[2] - from[2]) >> 6;
    phase     = g_FrameCount & 7;
    current.x = from[0] + step.x * phase;
    current.y = from[1] + step.y * phase;
    current.z = from[2] + step.z * phase;
    for (i = 0; i < 8; i++) {
        if (current.y < to[1]) {
            break;
        }
        Camera_ProjectPoint(&current.x, &projected);
        segment = GFX_CURSOR(TILE_1);
        SetTile1(segment);
        PSX_SET_SEMI_TRANSPARENT(segment);
        setXY0(segment, projected.vx, projected.vy - 1);
        setRGB0(segment, 0, level, 0);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE_1));
        current.x += step.x * 8;
        current.y += step.y * 8;
        current.z += step.z * 8;
    }
}

/* D_801D1F88 */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] ALIGNED(4) = {
    (Callback)Scene_Scenario15FanStart,    (Callback)Scene_Scenario15FanGrow,      (Callback)Scene_Scenario15FanHold,
    (Callback)Scene_Scenario15FanPanelsIn, (Callback)Scene_Scenario15FanPanelsOut, (Callback)Scene_Scenario15FanBeams,
    (Callback)Scene_Scenario15FanShrink,   (Callback)Scene_Scenario15FanFade};
u8 D_801D1FA8[SCE15EF0_GAP_BYTES] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
