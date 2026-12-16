/* area168: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area168_13.h"

#define AREA168_SIZE_COUNT  2
#define AREA168_SCALE_COUNT 2

static void Area_MainHallDrawBeamSegment(s32* first, s32* second);
static void Area_MainHallDrawBeamRibbon(s16 x0, s16 y0, s16 radius0, u16 angle0, s16 x1, s16 y1, s16 radius1,
                                        u16 angle1);

/* func_801F2C38 */
MATCH void Fishing_ShowLocation(void) {
    SYS_DISPATCH_BYTE(g_AreaMainHallBeamModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C7C */
MATCH void Area_MainHallBeamBlock(void) {
    u8 i;

    for (i = 0; i < AREA168_BLOCKED_CELL_COUNT; i++) {
        Area_CellSetCode(16, g_AreaMainHallBlockedCellsY[i], 0x89);
    }
    SELF(Actor)->header.mode = 1;
}

/* func_801F2CE0 */
MATCH void Area_MainHallBeamDraw(void) {
    Actor* actor;
    u8     i;
    s32    z;

    SELF(Actor)->vars[3] = 0;
    actor                = SELF(Actor);
    actor->args[0]       = TO_COORD(16);
    actor->vel.x         = TO_COORD(16);
    actor->pos.z.fixed   = 0;
    for (i = 0; i < 3; i++) {
        Actor* work   = SELF(Actor);
        work->vel.y   = g_AreaMainHallBeamSpans[i].from;
        work->args[1] = g_AreaMainHallBeamSpans[i].to;
        z             = TO_COORD(COORD_INT(work->pos.z) + 128);
        work->gravity = z;
        work->vel.z   = z;
        Area_MainHallDrawBeamSegment(&work->vel.x, &work->args[0]);
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 145) != 0) {
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F2DB4 */
MATCH void Area_MainHallBeamUnblock(void) {
    u8 i;

    for (i = 0; i < AREA168_BLOCKED_CELL_COUNT; i++) {
        Area_CellSetCode(16, g_AreaMainHallBlockedCellsY[i], 0);
    }
    Actor_Clear();
}

/* func_801F2E10 */
MATCH static void Area_MainHallDrawBeamSegment(s32* first, s32* second) {
    LINE_F2* line;
    u16      size[AREA168_SIZE_COUNT];
    u16      scale[AREA168_SCALE_COUNT];
    MATRIX   camera;
    s32      angle;
    u16      radius1;
    u16      radius2;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y), NULL);
    Area_CellAddPrim(SELF(Actor)->vel.x, SELF(Actor)->vel.y, 1, sizeof(DR_MODE));
    Camera_SetMatrix(&camera);
    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    SetSemiTrans(line, 0);
    Camera_ProjectPoint(first, (DVECTOR*)&line->x0);
    Camera_ProjectPoint(second, (DVECTOR*)&line->x1);
    setRGB0(line, g_AreaMainHallBeamColors[SELF(Actor)->vars[3]].r, g_AreaMainHallBeamColors[SELF(Actor)->vars[3]].g,
            g_AreaMainHallBeamColors[SELF(Actor)->vars[3]].b);
    Area_CellAddPrim(SELF(Actor)->vel.x, SELF(Actor)->vel.y, 1, sizeof(LINE_F2));
    angle   = ratan2(line->y1 - line->y0, line->x1 - line->x0);
    size[0] = 64;
    size[1] = 0;
    Game_ProjectWorldPoint(first, size, scale);
    radius1 = scale[0] + (g_FrameCount & 1);
    Game_ProjectWorldPoint(second, size, scale);
    radius2 = scale[0] + (g_FrameCount & 1);
    Area_MainHallDrawBeamRibbon(line->x0, line->y0, radius1, angle + ANGLE_90, line->x1, line->y1, radius2,
                                angle + ANGLE_270);
}

/* Draws the two-quad ring segment between two circles in the task colour row. */
/* func_801F3040 */
MATCH static void Area_MainHallDrawBeamRibbon(s16 x0, s16 y0, s16 radius0, u16 angle0, s16 x1, s16 y1, s16 radius1,
                                              u16 angle1) {
    POLY_G4* prim;

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, x0, y0, x1, y1, x0 + FIXED_MUL(radius0, rcos(angle0)), y0 + FIXED_MUL(radius0, rsin(angle0)),
           x1 + FIXED_MUL(radius1, rcos(angle1 + ANGLE_180)), y1 + FIXED_MUL(radius1, rsin(angle1 + ANGLE_180)));
    setRGB0(prim, g_AreaMainHallBeamColors[SELF(Actor)->vars[3]].r, g_AreaMainHallBeamColors[SELF(Actor)->vars[3]].g,
            g_AreaMainHallBeamColors[SELF(Actor)->vars[3]].b);
    setRGB1(prim, g_AreaMainHallBeamColors[(s16)SELF(Actor)->vars[3]].r,
            g_AreaMainHallBeamColors[(s16)SELF(Actor)->vars[3]].g,
            g_AreaMainHallBeamColors[(s16)SELF(Actor)->vars[3]].b);
    setRGB2(prim, 0, 0, 0);
    setRGB3(prim, 0, 0, 0);
    Area_CellAddPrim(SELF(Actor)->vel.x, SELF(Actor)->vel.y, 1, sizeof(POLY_G4));
    prim++;
    memcpy(prim, prim - 1, sizeof(POLY_G4));
    prim->x2 = x0 + FIXED_MUL(radius0, rcos(angle0 + ANGLE_180));
    prim->y2 = y0 + FIXED_MUL(radius0, rsin(angle0 + ANGLE_180));
    prim->x3 = x1 + FIXED_MUL(radius1, rcos(angle1));
    prim->y3 = y1 + FIXED_MUL(radius1, rsin(angle1));
    Area_CellAddPrim(SELF(Actor)->vel.x, SELF(Actor)->vel.y, 1, sizeof(POLY_G4));
}

/* func_801F33E0 */
MATCH static void Area_MainHallCellLiftUpdate(void) {
    SYS_DISPATCH_BYTE(g_MyriaMainHallCellLiftStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F3424 */
MATCH void Area_MainHallCellLiftPlace(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s16    screen_y;
    s32    height;
    work                          = SELF(Actor);
    entry                         = COORD_INT(work->pos.x);
    work->direction               = COORD_INT(work->pos.y) == 0;
    cell                          = SELF(Actor);
    COORD_INT(cell->pos.x)        = g_MainHallLiftCoords[entry].x;
    COORD_INT(cell->pos.y)        = g_MainHallLiftCoords[entry].y;
    height                        = Area_HeightSample(cell->pos.x.fixed, cell->pos.y.fixed);
    COORD_INT(SELF(Actor)->pos.z) = -height / 2 - g_MainHallLiftHeights[entry];
    SELF(Actor)->gravity          = g_MainHallLiftGravities[entry];
    SELF(Actor)->screen_y         = 0;
    SELF(Actor)->header.step += 1;
    AREA_ENTRY_CELL_AWAY_STEP(0x80, 1)
    Area_Update();
}
