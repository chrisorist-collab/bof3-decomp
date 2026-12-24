#include "area139_13.h"

/* area139: the overlay's own code, ahead of the first recurring or proven edge. */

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
            COORD_SET_INT(SELF(Actor)->pos.y, (s32)table[(u8)i]);
            index = Game_FindPartyMemberAt(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0);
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
            COORD_SET_INT(SELF(Actor)->pos.x, (s32)table[(u8)i]);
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

/* The screen slide and area update shared by the area overlays. */

#include "overlays/area/shared/Area_SlideScreenUp.inc.c"

#include "overlays/area/shared/Area_FloorQuad.inc.c"

/* Draws the area139 floor quad: the cell primitive, the four corner vectors the GTE projects and
 * the tile words, then the next frame's cell primitive. */
/* func_801F3F84 */
MATCH void Area_Update(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       y;
    s32       x;
    s32       y1;
    s32       x1;
    s32       tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, tpage, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    if (SELF(Actor)->direction != 0) {
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) | 0x40;
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x7F) << 7) - ((u16)SELF(Actor)->screen_y - 0x40);
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) - ((u16)SELF(Actor)->screen_y + 0x40);
    } else {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) | 0x40;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x7F) << 7) + ((u16)SELF(Actor)->screen_y + 0x40);
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) + (s16)(SELF(Actor)->screen_y - 0x40);
    }
    x                         = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
    y                         = (g_ScratchPadVectors[0].vy + 0x4000) << 9;
    g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2 + 0x40;
    g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 + 0x180;
    x1                        = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
    y1                        = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
    g_ScratchPadVectors[1].vz = -Area_HeightSample(x1, y1) / 2 + 0x40;
    g_ScratchPadVectors[3].vz = -Area_HeightSample(x1, y1) / 2 + 0x180;
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad((SELF(Actor)->direction << 21) | AREA_FLOOR_QUAD_PART | (s16)SELF(Actor)->screen_x, prim, 1);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -2, sizeof(POLY_FT4));
}

/* area139: code that recurs in other area overlays. */

#define AREA139_EXITS_BYTES        192
#define AREA139_SETUP_STREAM_BYTES 104
#define AREA139_SCRIPT0_BYTES      8
#define AREA139_SCRIPT_COUNT       1
#define AREA139_AREA_SCRIPT_COUNT  1

/* func_801F42F4 */
MATCH void Area_SetFlagForMomoLeader(void) {
    Actor* work;

    work = g_CurrentActor;
    work->interaction_flags &= 0xFE;
    if (g_Game.members[0].chr.character_id == CHAR_ID_MOMO) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 77);
        Area_CellSetPalette(4, 13);
        SELF(Actor)->header.flags = 0;
    }
}

/* Sets the flag bit of the trigger record that matches the two cell coordinates and queues its cue. */
/* func_801F4364 */
MATCH s32 Area_FactoryOutsideCellHook(s32 x, s32 y) {
    s32 i;
    s32 off;
    u8* mode;

    i = 0;
    x &= BYTE_MASK;
    y &= BYTE_MASK;
    mode = &g_Game.members[0].facing;
    off  = 0;
    for (; i < 2; i++, off += 4) {
        if (x == g_AreaFactoryOutsideCellTriggers[off] && y == g_AreaFactoryOutsideCellTriggers[off + 1] &&
            (g_AreaFactoryOutsideCellTriggers[off + 2] & 0xF) == *mode) {
            break;
        }
    }
    if (i == 2) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, g_AreaFactoryOutsideCellTriggers[i * 4 + 3]);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
    return 1;
}

/* D_801F442C */
RGBU8 g_AreaFactoryOutsideRibbonColors[AREA139_RIBBON_COLOR_COUNT] ALIGNED(4) = {
    {128, 128, 0}
};

/* D_801F4430 */
PORT(const)
Callback g_AreaModeHandlers[AREA139_MODE_HANDLER_COUNT] = {Area_LineEffectStart, Area_LineEffectAlongZ,
                                                           Area_LineEffectAlongX, Area_LineEffectWatch};

/* D_801F4440 */
u8 g_AreaFactoryOutsideDoorRows[AREA139_DOOR_ROW_COUNT] = {10, 11, 12, 13};

/* D_801F4444 */
u8 g_AreaFactoryOutsideDoorColumns[AREA139_DOOR_COLUMN_COUNT] = {62, 63, 64, 65};

/* D_801F4448 */
PORT(const)
Callback g_AreaStepHandlers[AREA139_STEP_HANDLER_COUNT] = {Area_FactoryOutsideDoorStart, Area_ActorAdvanceWhenPartyNear,
                                                           Area_SlideScreenOffBottom, Area_ActorAdvanceWhenPartyAway,
                                                           Area_SlideScreenUp};

/* D_801F445C */
u8 g_AreaFactoryOutsideDoorSpawns[AREA139_DOOR_SPAWNS_BYTES] = {128, 255, 128, 255, 50, 1, 50, 1, 88, 11, 63, 64};

u8 g_AreaExits[AREA139_EXITS_BYTES] = {
    87, 44, 138, 0, 0,   31, 128, 16, 1, 2, 3, 0, 71, 6,  138, 0, 0,   44, 128, 11, 1, 2, 3, 0,
    66, 2,  139, 0, 0,   34, 128, 70, 1, 2, 7, 0, 35, 70, 139, 0, 0,   67, 128, 2,  1, 2, 3, 0,
    46, 9,  139, 0, 0,   96, 128, 16, 1, 2, 7, 0, 97, 16, 139, 0, 0,   47, 128, 9,  1, 2, 3, 0,
    25, 19, 139, 0, 128, 68, 0,   72, 0, 2, 1, 0, 68, 73, 139, 0, 128, 25, 0,   20, 0, 2, 5, 0,
    58, 75, 139, 0, 0,   75, 128, 33, 1, 2, 7, 0, 76, 33, 139, 0, 0,   60, 128, 75, 1, 2, 3, 0,
    4,  13, 139, 0, 0,   13, 128, 72, 1, 2, 7, 0, 14, 72, 139, 0, 0,   5,  128, 13, 1, 2, 3, 0,
    90, 7,  139, 0, 128, 34, 0,   6,  0, 2, 5, 0, 34, 5,  139, 0, 128, 90, 0,   6,  0, 2, 1, 0,
    88, 11, 140, 0, 0,   12, 128, 70, 1, 2, 7, 0, 63, 64, 140, 0, 128, 93, 0,   38, 0, 2, 1, 0};

u8 g_AreaSetupStream[AREA139_SETUP_STREAM_BYTES] = {
    240, 8,   0,   241, 12,  77, 0, 0,  24,  0,   3,  3,  0, 4, 1,  13, 4,   2,   0,  9, 255, 255, 0,   254, 254, 240,
    8,   2,   224, 111, 0,   0,  0, 0,  0,   224, 24, 0,  0, 0, 1,  39, 254, 240, 8,  3, 224, 111, 0,   0,   0,   0,
    0,   224, 24,  0,   1,   0,  0, 39, 254, 144, 0,  79, 0, 0, 40, 0,  76,  120, 14, 0, 0,   1,   144, 0,   75,  0,
    5,   32,  5,   9,   121, 61, 1, 0,  0,   144, 0,  75, 0, 0, 8,  0,  71,  153, 51, 1, 0,   0,   255, 0,   0,   0};

u8 g_AreaScript0[AREA139_SCRIPT0_BYTES] = {244, 1, 0, 0, 202, 0, 255, 0};

u8* g_AreaScripts[AREA139_SCRIPT_COUNT] = {g_AreaScript0};

PORT(const) Callback g_AreaAreaScripts[AREA139_AREA_SCRIPT_COUNT] = {Area_SetFlagForMomoLeader};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       NULL,
                       NULL,
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       15,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F45E4 */
u8 g_AreaFactoryOutsideCellTriggers[AREA139_CELL_TRIGGER_BYTES] = {90, 10, 1, 92, 62, 66, 7, 93};
