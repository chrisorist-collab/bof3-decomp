#include "area168_13.h"

/* area168: the overlay's own code, ahead of the first recurring or proven edge. */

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

/* The party-triggered screen slide shared by the area overlays. */

/* func_801F35F8 */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"

/* The screen slide and area update shared by the area overlays. */

#include "overlays/area/shared/Area_SlideScreenDown16.inc.c"

/* Draws the area168 floor quad twice, once per sprite row: the corners start level with the
 * work record's ground, then each pass lifts them to the terrain and queues its cell primitive. */
/* func_801F3914 */
#include "overlays/area/shared/Area_UpdateTerrainPair.inc.c"

/* func_801F3914 */
MATCH void Area_Update(void) {
    AREA_UPDATE_TERRAIN_PAIR(g_MyriaMainHallTerrainScales, g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz =
                                                               (u16)COORD_INT(SELF(Actor)->pos.z) - 0x180;
                             g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz =
                                 (u16)COORD_INT(SELF(Actor)->pos.z));
}

/* area168: code that recurs in other area overlays. */

static void Area_MainHallPanelDraw(s32 index, s32 row);

/* func_801F3D6C */
MATCH static void Area_MainHallPanelUpdate(void) {
    SYS_DISPATCH_BYTE(g_MyriaMainHallPanelStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3DB0 */
MATCH void Area_MainHallPanelStart(void) {
    Actor* scratch;
    Actor* work;

    scratch            = SELF(Actor);
    scratch->direction = FACING_UP;
    /* FAKE: retail splits the re-read across the copy so the row stays in
     * one register. */
    work               = SELF(Actor);
    scratch            = work;
    scratch->header.step++;
    COORD_INT(scratch->pos.z) = 0;
    scratch->gravity          = 0x28709126;
    scratch->screen_y         = 0;
    Area_MainHallPanelDraw(0, 1);
    Area_MainHallPanelDraw(1, 2);
}

/* func_801F3E18 */
MATCH void Area_MainHallPanelWaitParty(void) {
    bool found;
    s32  i;

    found = false;
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_Game.members[i].header.flags == 0) {
            continue;
        }
        if (abs(g_Game.members[i].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y))) > TO_COORD_HALF(1)) {
            continue;
        }
        if (abs(g_Game.members[i].pos.x.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x))) <= TO_COORD(1) ||
            abs(g_Game.members[i].pos.x.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x) + 1)) <= TO_COORD(1)) {
            found = true;
        }
    }
    if (found) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        }
        SELF(Actor)->header.step += 1;
    }
    Area_MainHallPanelDraw(0, 1);
    Area_MainHallPanelDraw(1, 2);
}

/* func_801F3F54 */
MATCH void Area_MainHallPanelOpen(void) {
    Actor* work;

    work = SELF(Actor);
    work->screen_y += 0x10;
    if (work->screen_y >= 0x80) {
        work->header.step++;
    }
    Area_MainHallPanelDraw(0, 0);
    Area_MainHallPanelDraw(1, 3);
}

/* func_801F3FBC */
MATCH void Area_MainHallPanelWaitClear(void) {
    bool found;
    s32  i;

    found = false;
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_Game.members[i].header.flags == 0) {
            continue;
        }
        if (abs(g_Game.members[i].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y))) > TO_COORD_HALF(2)) {
            continue;
        }
        if (abs(g_Game.members[i].pos.x.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x))) <= TO_COORD(2) ||
            abs(g_Game.members[i].pos.x.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x) + 1)) <= TO_COORD(2)) {
            found = true;
        }
    }
    if (!found) {
        SELF(Actor)->header.step += 1;
    }
    Area_MainHallPanelDraw(0, 0);
    Area_MainHallPanelDraw(1, 3);
}

/* func_801F40D8 */
MATCH void Area_MainHallPanelClose(void) {
    Actor* work;

    work = SELF(Actor);
    work->screen_y -= 0x10;
    if (work->screen_y <= 0) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        }
        work              = SELF(Actor);
        work->header.step = 1;
    }
    Area_MainHallPanelDraw(0, 1);
    Area_MainHallPanelDraw(1, 2);
}

/* func_801F4158 */
MATCH static void Area_MainHallPanelDraw(s32 index, s32 row) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       y;
    s32       x;
    s32       y1;
    s32       x1;
    s16       h;
    s32       layer;

    layer                     = row; /* row arrives as the draw layer and is then reused */
    h                         = SELF(Actor)->screen_y * (s8)g_MyriaMainHallPanelSlideDirections[index] + 0x40;
    row                       = index - 0x80;
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) + row) << 7) - h;
    h                         = SELF(Actor)->screen_y * (s8)g_MyriaMainHallPanelSlideDirections[index] - 0x40;
    g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = ((FIX_INT(SELF(Actor)->pos.x.fixed) + row) << 7) - h;
    g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy =
        (FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (s8)layer, sizeof(DR_MODE));
    x                         = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
    y                         = (g_ScratchPadVectors[0].vy + 0x4000) << 9;
    g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2 - COORD_INT(SELF(Actor)->pos.z) - 0x180;
    g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 - COORD_INT(SELF(Actor)->pos.z);
    x1                        = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
    y1                        = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
    g_ScratchPadVectors[1].vz = -Area_HeightSample(x1, y1) / 2 - COORD_INT(SELF(Actor)->pos.z) - 0x180;
    g_ScratchPadVectors[3].vz = -Area_HeightSample(x1, y1) / 2 - COORD_INT(SELF(Actor)->pos.z);
    prim                      = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(SELF(Actor)->gravity + index, prim, 1);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (s8)layer, sizeof(POLY_FT4));
}

/* func_801F44B0 */
MATCH static void Area_MainHallCondLiftUpdate(void) {
    SYS_DISPATCH_BYTE(g_MyriaMainHallCondLiftStepHandlers, SELF(Actor)->header.step);
}

/* func_801F44F4 */
MATCH void Area_MainHallCondLiftPlace(void) {
    s32  entry;
    s32  quad;
    s32* code;

    entry                  = COORD_INT(SELF(Actor)->pos.x);
    SELF(Actor)->direction = COORD_INT(SELF(Actor)->pos.y) == 0;

    COORD_INT(SELF(Actor)->pos.x) = g_MainHallLiftCoords[entry].x;
    COORD_INT(SELF(Actor)->pos.y) = g_MainHallLiftCoords[entry].y;
    COORD_INT(SELF(Actor)->pos.z) =
        -Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) / 2 - g_MainHallLiftHeights[entry];
    quad                     = entry * 4;
    SELF(Actor)->gravity     = g_MainHallLiftGravities[entry];
    SELF(Actor)->screen_y    = 0;
    SELF(Actor)->param.value = AREA_PAYLOAD_FIELD(g_MainHallCondLifts, s32, 0, quad);

    code = &AREA_PAYLOAD_FIELD(g_MainHallCondLifts, s32, 0x14, quad);
    Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), *code);
    Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y) + 1, *code);
    SELF(Actor)->header.step += 1;
    Area_Update();
}

/* func_801F4634 */
MATCH void Area_MainHallCondLiftWait(void) {
    u8* state;

    if (g_AreaSceneMode & SELF(Actor)->param.value) {
        state = &g_GameRequest;
        if (*state != 2) {
            Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), 0xA1);
            Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y) + 1, 0xA1);
            if (*state == 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            }
            SELF(Actor)->header.step++;
        }
    }
    Area_Update();
}

/* func_801F46F8 */
MATCH void Area_AnswerTestKeyCard(void) {
    u16 message;

    AREA168_TEST_KEY_CARD();
}

/* func_801F4764 */
MATCH void Area_MainHallAnswerInnOrPick(void) {
    AREA_ANSWER_INN_OR_PICK_SPEC(g_MyriaMainHallAnswerArgs);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

/* func_801F4848 */
MATCH void Area_MainHallTestKeyCardA(void) {
    u16 message;

    AREA168_TEST_KEY_CARD();
}

/* func_801F48B4 */
MATCH void Area_MainHallTestKeyCardB(void) {
    u16 message;

    if (g_UIMessageChoice == 0) {
        if (Item_VitalHas(VITAL_ITEM_CARD_KEY_B) != 0) {
            g_UIMessageState.request = AREA168_MESSAGE_ID_CHECK_PASSED;
            g_AreaSceneMode |= 2;
            return;
        }
        message = AREA168_MESSAGE_ID_CHECK_FAILED;
    } else {
        message = MESSAGE_NONE;
    }
    g_UIMessageState.request = message;
}

/* Draft matches; adjacent scene globals need a shared type. */
/* func_801F4920 */
MATCH void Area_MainHallAnswerStartEvent3B(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 0) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 143U);
        Scene_StartEvent(0x3B, 0);
    }
}

/* func_801F4980 */
MATCH void Area_StartEvent3BStepA(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x3B, 0xA);
    }
}

/* func_801F49D4 */
MATCH void Area_AnswerNavigatorExplain(void) {
    if (g_UIMessageChoice == 0) {
        g_UIMessageState.request = MSG_AREA168_NAVIGATOR_EXPLAIN;
    } else if (g_UIMessageChoice == 1) {
        g_UIMessageState.request = MSG_AREA168_NAVIGATOR_ALREADY_HAVE;
    } else {
        g_UIMessageState.request = MSG_AREA168_020;
    }
}

/* func_801F4A0C */
MATCH void Area_MainHallRunEvent3B(void) {
    switch (g_SaveData.scene_event.step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_SaveData.scene_event.step = 1;
            }
            break;
        case 1:
            Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, 0xB0000, 0x698000, 0x89);
            g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            break;
        case 10:
            Area_ScrollStartRoute(0);
            g_SaveData.scene_event.step = 11;
            break;
        case 11:
            if (g_ScriptVars[0] == 1) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
                SYS_SetFlag(g_SaveData.scene_event_flags, 145);
                g_SaveData.scene_event.step = 12;
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 2) {
                Game_ClearScriptActive();
                g_ScriptVars[0]             = 0;
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
    }
}
