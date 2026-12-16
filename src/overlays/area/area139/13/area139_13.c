/* area139: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area139_13.h"

static void Area_LineEffectDrawSegment(s32* first, s32* second);

static void Area_LineEffectDrawRibbon(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2, u16 angle2);

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C04 */
#include "overlays/area/shared/Area_RunMode.inc.c"

static void Area_LineEffectPushParty(s32 mode);
static void Area_LineEffectNoOp(s32* first, s32* second);

/* func_801F2C48 */
MATCH void Area_LineEffectStart(void) {
    Actor* work;
    u8     step;

    if (g_GameArea.cell_type == 2 && !SYS_TestFlag(g_SaveData.scene_event_flags, 92)) {
        work = SELF(Actor);
        step = 1;
    } else if (g_GameArea.cell_type == 3 && SYS_TestFlag(g_SaveData.scene_event_flags, 93)) {
        work = SELF(Actor);
        step = 2;
    } else {
        work = SELF(Actor);
        step = 3;
    }
    work->header.mode = step;
}

/* Sets the platform actor's start height and sweeps it up two steps, then raises the scene flag. */
/* func_801F2CE0 */
MATCH void Area_LineEffectAlongZ(void) {
    u8 i;

    SELF(Actor)->vars[3] = 0;
    SELF(Actor)->vel.x   = TO_COORD(92);
    SELF(Actor)->args[0] = TO_COORD(92);
    SELF(Actor)->vel.y   = TO_COORD_HALF(9);
    COORD_INT(SELF(Actor)->pos.z) =
        Area_HeightSample(SELF(Actor)->vel.x, (SELF(Actor)->args[1] + SELF(Actor)->vel.y) / 2);
    Area_LineEffectPushParty(0);

    for (i = 0; i < 2; i++) {
        SELF(Actor)->args[1]     = SELF(Actor)->vel.y + TO_COORD(2);
        SELF(Actor)->pos.x.fixed = SELF(Actor)->vel.x;
        SELF(Actor)->gravity     = TO_COORD(COORD_INT(SELF(Actor)->pos.z) + 256);
        SELF(Actor)->vel.z       = SELF(Actor)->gravity;
        SELF(Actor)->pos.y.fixed = (SELF(Actor)->vel.y + SELF(Actor)->args[1]) / 2;
        Area_LineEffectDrawSegment(&SELF(Actor)->vel.x, &SELF(Actor)->args[0]);

        SELF(Actor)->gravity = TO_COORD(COORD_INT(SELF(Actor)->pos.z) + 512);
        SELF(Actor)->vel.z   = SELF(Actor)->gravity;
        Area_LineEffectDrawSegment(&SELF(Actor)->vel.x, &SELF(Actor)->args[0]);
        Area_LineEffectNoOp(&SELF(Actor)->vel.x, &SELF(Actor)->args[0]);

        SELF(Actor)->vel.y = SELF(Actor)->args[1];
        SELF(Actor)->args[1] += TO_COORD(2);
    }

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x5C) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        SELF(Actor)->header.mode = 3;
    }
}

/* Sweeps the platform actor two steps from its start cell and raises the scene flag. */
/* func_801F2E68 */
MATCH void Area_LineEffectAlongX(void) {
    u8 i;

    SELF(Actor)->vars[3] = 0;
    SELF(Actor)->vel.x   = TO_COORD_HALF(61);
    SELF(Actor)->args[1] = TO_COORD(68);
    SELF(Actor)->vel.y   = TO_COORD(68);
    COORD_INT(SELF(Actor)->pos.z) =
        Area_HeightSample((SELF(Actor)->vel.x + SELF(Actor)->args[0]) / 2, SELF(Actor)->vel.y);
    Area_LineEffectPushParty(1);

    for (i = 0; i < 2; i++) {
        SELF(Actor)->args[0]     = SELF(Actor)->vel.x + TO_COORD(2);
        SELF(Actor)->pos.x.fixed = (SELF(Actor)->vel.x + SELF(Actor)->args[0]) / 2;
        SELF(Actor)->pos.y.fixed = SELF(Actor)->vel.y;
        SELF(Actor)->gravity     = TO_COORD(COORD_INT(SELF(Actor)->pos.z) + 256);
        SELF(Actor)->vel.z       = SELF(Actor)->gravity;
        Area_LineEffectDrawSegment(&SELF(Actor)->vel.x, &SELF(Actor)->args[0]);

        SELF(Actor)->gravity = TO_COORD(COORD_INT(SELF(Actor)->pos.z) + 512);
        SELF(Actor)->vel.z   = SELF(Actor)->gravity;
        Area_LineEffectDrawSegment(&SELF(Actor)->vel.x, &SELF(Actor)->args[0]);
        Area_LineEffectNoOp(&SELF(Actor)->vel.x, &SELF(Actor)->args[0]);

        SELF(Actor)->vel.x = SELF(Actor)->args[0];
        SELF(Actor)->args[0] += TO_COORD(2);
    }

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x5D) == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        SELF(Actor)->header.mode = 3;
    }
}

/* func_801F2FF0 */
MATCH void Area_LineEffectWatch(void) {
    if (g_GameArea.cell_type == 2 && !SYS_TestFlag(g_SaveData.scene_event_flags, 92)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x06));
        SELF(Actor)->header.mode = 0;
    }
    if (g_GameArea.cell_type == 3 && SYS_TestFlag(g_SaveData.scene_event_flags, 93)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x06));
        SELF(Actor)->header.mode = 0;
    }
}

/* func_801F308C */
MATCH static void Area_LineEffectPushParty(s32 mode) {
    s32 i;
    u8  index;
    u8* table;

    mode &= BYTE_MASK;
    if (mode == 0) {
        i     = 0;
        table = g_AreaFactoryOutsideDoorRows;
        do {
            SELF(Actor)->pos.x.fixed = 0x5C0000;
            SELF(Actor)->pos.y.fixed = TO_COORD((s32)table[(u8)i]);
            index                    = Game_FindPartyMemberAt(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0);
            if (index != GAME_NONE &&
                (g_Game.walk_flags & (AREA_WALK_TRANSITION | AREA_WALK_LEADER_SWITCH_ACTIVE)) == 0 &&
                g_GameRequest == GAME_REQUEST_IDLE) {
                if (SELF(Actor)->pos.x.fixed - g_Game.members[index].pos.x.fixed > 0) {
                    g_Game.members[index].facing = FACING_RIGHT;
                } else {
                    g_Game.members[index].facing = FACING_LEFT;
                }
                Actor_StartMemberFloorDamage(index, 2);
            }
            i++;
        } while ((u8)i < 4);
    } else if (mode == 1) {
        i     = 0;
        table = g_AreaFactoryOutsideDoorColumns;
        do {
            SELF(Actor)->pos.x.fixed = TO_COORD((s32)table[(u8)i]);
            SELF(Actor)->pos.y.fixed = 0x440000;
            index                    = Game_FindPartyMemberAt(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0);
            if (index != GAME_NONE &&
                (g_Game.walk_flags & (AREA_WALK_TRANSITION | AREA_WALK_LEADER_SWITCH_ACTIVE)) == 0 &&
                g_GameRequest == GAME_REQUEST_IDLE) {
                if (SELF(Actor)->pos.y.fixed - g_Game.members[index].pos.y.fixed > 0) {
                    g_Game.members[index].facing = FACING_DOWN;
                } else {
                    g_Game.members[index].facing = FACING_UP;
                }
                Actor_StartMemberFloorDamage(index, 2);
            }
            i++;
        } while ((u8)i < 4);
    }
}

/* func_801F3288 */
MATCH static void Area_LineEffectDrawSegment(s32* first, s32* second) {
    LINE_F2* line;
    u16      size[VEC2_AXIS_COUNT];
    u16      scale[VEC2_AXIS_COUNT];
    MATRIX   camera;
    s32      angle;
    u16      radius1;
    u16      radius2;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y), NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
    Camera_SetMatrix(&camera);
    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    SetSemiTrans(line, 0);
    Camera_ProjectPoint(first, (DVECTOR*)&line->x0);
    Camera_ProjectPoint(second, (DVECTOR*)&line->x1);
    setRGB0(line, g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].r,
            g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].g,
            g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].b);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(LINE_F2));
    angle   = ratan2(line->y1 - line->y0, line->x1 - line->x0);
    size[0] = 64;
    size[1] = 0;
    Game_ProjectWorldPoint(first, size, scale);
    radius1 = scale[0] + (g_FrameCount & 1);
    Game_ProjectWorldPoint(second, size, scale);
    radius2 = scale[0] + (g_FrameCount & 1);
    Area_LineEffectDrawRibbon(line->x0, line->y0, radius1, angle + ANGLE_90, line->x1, line->y1, radius2,
                              angle + ANGLE_270);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y), NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
}

/* func_801F3504 */
MATCH static void Area_LineEffectDrawEndFan(s32 x, s32 y, s16 radius, u16 angle) {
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
        setRGB0(prim, g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].r,
                g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].g,
                g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].b);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_G3));
    } while (i < 8);
}

/* Draws the two-quad ring segment between two circles in the task colour row. */
/* func_801F36DC */
MATCH static void Area_LineEffectDrawRibbon(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2,
                                            u16 angle2) {
    POLY_G4* poly;

    poly = GFX_CURSOR(POLY_G4);
    SetPolyG4(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);
    setXY4(poly, x1, y1, x2, y2, x1 + FIXED_MUL(radius1, rcos(angle1)), y1 + FIXED_MUL(radius1, rsin(angle1)),
           x2 + FIXED_MUL(radius2, rcos(angle2 + ANGLE_180)), y2 + FIXED_MUL(radius2, rsin(angle2 + ANGLE_180)));
    setRGB0(poly, g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].r,
            g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].g,
            g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].b);
    setRGB1(poly, g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].r,
            g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].g,
            g_AreaFactoryOutsideRibbonColors[SELF(Actor)->vars[3]].b);
    setRGB2(poly, 0, 0, 0);
    setRGB3(poly, 0, 0, 0);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_G4));

    poly++;
    memcpy(poly, poly - 1, sizeof(POLY_G4));
    poly->x2 = x1 + FIXED_MUL(radius1, rcos(angle1 + ANGLE_180));
    poly->y2 = y1 + FIXED_MUL(radius1, rsin(angle1 + ANGLE_180));
    poly->x3 = x2 + FIXED_MUL(radius2, rcos(angle2));
    poly->y3 = y2 + FIXED_MUL(radius2, rsin(angle2));
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_G4));
}

/* func_801F3A7C */
MATCH static void Area_LineEffectNoOp(s32* first, s32* second) {
    /* FAKE: retail reserves 0x10 unused frame bytes. */
    FAKE_STACK_PADS(u8, 0x10);
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3A8C */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F3AD0 */
MATCH void Area_FactoryOutsideDoorStart(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;

    work                   = SELF(Actor);
    entry                  = COORD_INT(work->pos.x);
    pair                   = entry * 2;
    work->direction        = COORD_INT(work->pos.y) == 0;
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.x) = AREA_PAYLOAD_FIELD(g_AreaFactoryOutsideDoorSpawns, u8, 0x08, pair);
    COORD_INT(cell->pos.y) = AREA_PAYLOAD_FIELD(g_AreaFactoryOutsideDoorSpawns, u8, 0x09, pair);
    COORD_INT(cell->pos.z) = AREA_PAYLOAD_FIELD(g_AreaFactoryOutsideDoorSpawns, u16, 0x00, pair);
    cell->screen_x         = AREA_PAYLOAD_FIELD(g_AreaFactoryOutsideDoorSpawns, u16, 0x04, pair);
    cell->screen_y         = 0;
    cell->header.step += 1;
    AREA_ENTRY_CELL_AWAY_STEP(-0x100, 1)
    Area_Update();
}

/* func_801F3C68 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

/* func_801F3DA8 */
MATCH void Area_SlideScreenOffBottom(void) {
    Actor* work;

    work           = SELF(Actor);
    work->screen_y = work->screen_y - 0x20;
    if (work->screen_y < -0xFF) {
        work->header.step++;
    }
    Area_Update();
}

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"
