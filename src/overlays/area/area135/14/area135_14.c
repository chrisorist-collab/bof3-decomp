/* area135: one source file; the bytes show no boundary inside this image. */
#include "area135_14.h"
#include "platform/seams.h"

#define AREA135_ORIGIN_COUNT 3
#define AREA135_POS_COUNT    3

static void Area_BlackShipSetCameraTarget(s32 value);
static void Area_BlackShipOpenMessage(s32 message);

/* func_801F3004 */
static void Area_BlackShipSetTexWindow(s32 x, s32 y, s32 width, s32 height);
static void Area_BlackShipMarkersPlace(s32 value);
static void Area_BlackShipMarkersDrawCross(s32 x, s32 y, s32 z, s32 semitrans);
static void Area_BlackShipPanelMessage(void);
static void Area_BlackShipPanelDrawPiece(s32 texture, s32 cell);
static void Area_BlackShipGateDraw(void);
static u8   Area_BlackShipFindActorAtCell(s32 x, s32 y);
/* func_801F5BCC */
static s32  Area_BlackShipSetVerticalSpeed(s16 height);
static void Area_BlackShipBlockCells(void);
static void Area_BlackShipFreeCells(void);
static u8   Area_BlackShipFindFreeRow(void);
static s32  Area_BlackShipIsInRange(s32 x, s32 y);
static bool Area_BlackShipTestPartyInZone(void);

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C8C */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipBeamModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2CD0 */
MATCH void Area_BlackShipBeamStart(void) {
    Actor* actor;
    uptr   value;

    actor                    = SELF(Actor);
    value                    = g_PartyActors[actor->args[0]].range_54.raw;
    actor->timer             = 0;
    actor->range_54.raw      = value;
    SELF(Actor)->header.mode = 1;
}

/* func_801F2D20 */
MATCH void Area_BlackShipBeamDraw(void) {
    Actor*    work;
    Actor*    adopted;
    POLY_FT4* poly;
    s32       origin[AREA135_ORIGIN_COUNT];
    SVECTOR   projection;
    s32       depth;
    s32       flag;
    s16       left;
    s16       right;
    s16       clut;
    s16       shade;

    work    = SELF(Actor);
    adopted = &g_PartyActors[work->args[0]];

    work->pos.x.fixed = adopted->pos.x.fixed;
    work->pos.y.fixed = adopted->pos.y.fixed;
    work->pos.z.fixed = adopted->pos.z.fixed;
    SELF_SET(adopted);
    if (adopted->timer != 0) {
        if (adopted->vel.z < 0) {
            work->timer--;
        } else {
            work->timer++;
        }
    }
    Area_BlackShipSetTexWindow(0, 240, 16, 16);

    poly = (POLY_FT4*)g_GfxPrimCursor;
    SetPolyFT4(poly);

    Area_GetRoutePointOffset(origin, work->args[1]);

    setVector(&projection, ((origin[0] + SELF(Actor)->pos.x.fixed) >> 9) - AREA_CELL_ORIGIN,
              ((origin[1] + SELF(Actor)->pos.y.fixed) >> 9) - AREA_CELL_ORIGIN,
              -(origin[2] + COORD_INT(SELF(Actor)->pos.z)) / 2);

    work->screen_depth = RotTransPers(&projection, (s32*)&poly->x3, &depth, &flag);

    left     = poly->x3;
    poly->y0 = 0;
    right    = poly->x3;
    poly->y1 = 0;
    left -= 8;
    right += 8;
    poly->x1 = right;
    poly->x3 = right;
    poly->x0 = left;
    poly->x2 = left;
    if (poly->y3 >= SCREEN_HEIGHT) {
        poly->y3 = 240;
        poly->y2 = 240;
    } else {
        poly->y2 = poly->y3;
    }
    SELF_SET(work);
    clut        = GetClut(0, STAGE_PALETTE_Y + 3);
    poly->clut  = clut;
    poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);

    setUV4(poly, 0, SELF(Actor)->timer & 0x15, 16, SELF(Actor)->timer & 0x15, 0, (SELF(Actor)->timer & 0x15) + poly->y2,
           16, (SELF(Actor)->timer & 0x15) + poly->y2);

    SetShadeTex(poly, 0);

    if (SELF(Actor)->screen_depth >= 0x221) {
        PSX_SET_NEUTRAL_RGB(poly);
        SetSemiTrans(poly, 0);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0, sizeof(POLY_FT4));
    } else if (SELF(Actor)->screen_depth >= 0x1E1) {
        shade = ((SELF(Actor)->screen_depth & BYTE_MASK) - 0x1E0) << 1;
        setRGB0(poly, shade, shade, shade);
        PSX_SET_SEMI_TRANSPARENT(poly);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0, sizeof(POLY_FT4));
    }
    Area_BlackShipSetTexWindow(0, 0, 256, 256);
}

/* func_801F3004 */
MATCH static void Area_BlackShipSetTexWindow(s32 x, s32 y, s32 width, s32 height) {
    s16*   rect;
    s16*   next;
    Actor* work;

    rect            = GFX_CURSOR(s16);
    rect[0]         = x;
    rect[1]         = y;
    next            = rect + 4;
    g_GfxPrimCursor = (u8*)next;
    rect[2]         = width;
    rect[3]         = height;
    SetTexWindow((DR_TWIN*)next, (RECT*)rect);
    work = SELF(Actor);
    Area_CellAddPrim(work->pos.x.fixed, work->pos.y.fixed, 0, sizeof(DR_TWIN));
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3064 */
MATCH static void Area_BlackShipMarkersUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipMarkersModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F30A8 */
MATCH void Area_BlackShipMarkersPlaceFirst(void) {
    Area_BlackShipMarkersPlace(0);
    SELF(Actor)->timer       = 0;
    SELF(Actor)->header.mode = 1;
}

/* func_801F30E4 */
MATCH void Area_BlackShipMarkersWait(void) {
    if (g_ScriptVars[3] == 0xA) {
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F3110 */
MATCH void Area_BlackShipMarkersStart(void) {
    SELF(Actor)->header.mode = 3;
}

/* Draws the tint curtain at the task: a line cross every 256 units from the task z down to its
 * vz, the frame cycle offsetting them. The tint red steps 42 a line, wraps to -128 and ends at -1. */
/* func_801F3124 */
MATCH void Area_BlackShipMarkersDraw(void) {
    u16 tpage;
    s32 height;
    s32 jitter;

    tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 0x140, 0);
    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT, tpage);
    Area_BlackShipMarkersPlace(0);
    jitter                  = (g_FrameCount & 0xF) << 20;
    SELF(Actor)->tint.rgb.r = 0;
    height                  = SELF(Actor)->pos.z.fixed - jitter;
    while (SELF(Actor)->vel.z < height) {
        Area_BlackShipMarkersDrawCross(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, height, 1);
        SELF(Actor)->tint.rgb.r += 0x2A;
        if (SELF(Actor)->tint.rgb.r > 0x80) {
            SELF(Actor)->tint.delta.r = -0x80;
        }
        height -= TO_COORD(256);
    }
    SELF(Actor)->tint.delta.r = -1;
    Area_BlackShipMarkersDrawCross(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->vel.z, 0);
    if (g_ScriptVars[3] == 0xE) {
        SELF(Actor)->header.mode = 1;
    }
}

/* func_801F32A0 */
MATCH static void Area_BlackShipMarkersPlace(s32 value) {
    Actor* work;
    s32    x;
    /* FAKE: pin the focus z copy to a2. */
    FAKE_REG(s32, z, "a2");

    work                      = SELF(Actor);
    work->pos.x.fixed         = g_PartyActors[0].pos.x.fixed;
    work->pos.y.fixed         = g_AreaFocus.y.fixed;
    x                         = work->pos.x.fixed;
    z                         = g_PartyActors[0].pos.z.fixed;
    work->pos.z.fixed         = z;
    g_AreaHeightOffsetEnabled = 1;
    SELF(Actor)->vel.z        = TO_COORD(Area_HeightRead(x, work->pos.y.fixed));
}

/* func_801F3308 */
MATCH static void Area_BlackShipMarkersDrawCross(s32 x, s32 y, s32 z, s32 semitrans) {
    LINE_F2* p;
    s32      pos[AREA135_POS_COUNT];

    p = GFX_CURSOR(LINE_F2);
    SetLineF2(p);
    pos[0] = x + 0x4000;
    pos[1] = y;
    pos[2] = z;
    Camera_ProjectPoint(pos, (DVECTOR*)&p->x0);
    pos[0] = x - 0x4000;
    pos[1] = y;
    pos[2] = z;
    Camera_ProjectPoint(pos, (DVECTOR*)&p->x1);
    setRGB0(p, SELF(Actor)->tint.rgb.r, 0, 0);
    SetSemiTrans(p, semitrans & BYTE_MASK);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(LINE_F2));

    p = GFX_CURSOR(LINE_F2);
    SetLineF2(p);
    pos[0] = x;
    pos[1] = y + 0x4000;
    pos[2] = z;
    Camera_ProjectPoint(pos, (DVECTOR*)&p->x0);
    pos[0] = x;
    pos[1] = y - 0x4000;
    pos[2] = z;
    Camera_ProjectPoint(pos, (DVECTOR*)&p->x1);
    setRGB0(p, SELF(Actor)->tint.rgb.r, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(LINE_F2));
    SetSemiTrans(p, semitrans & BYTE_MASK);
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F344C */
MATCH static void Area_BlackShipPanelUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipPanelModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F3490 */
MATCH void Area_BlackShipPanelStart(void) {
    MESSAGE_REQUEST_CLEAR();
    SELF(Actor)->timer       = 0;
    SELF(Actor)->header.mode = 1;
}

/* func_801F34BC */
MATCH void Area_BlackShipPanelOpen(void) {
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);
    s32 sample_w;
    s32 sample_h;
    s16 x;
    s16 y;
    u8  step;

    SELF(Actor)->timer++;
    if (SELF(Actor)->vars[3] != 0) {
        step     = SELF(Actor)->timer;
        sample_w = step * 25;
        x        = g_BlackShipEarlyPanelBox.x + ((0xC8 - sample_w) / 2);
        sample_h = step * 6;
        y        = g_BlackShipEarlyPanelBox.y + ((0x30 - sample_h) >> 1);
        UI_WindowDrawBoxOutline(x, y, sample_w, sample_h);
    }
    if (SELF(Actor)->timer == 8) {
        SELF(Actor)->header.mode = 2;
    }
}

/* func_801F358C */
MATCH void Area_DrawBlackShipPanel(void) {
    if (SELF(Actor)->vars[3] != 0) {
        UI_WindowDrawPanelBox(g_BlackShipEarlyPanelBox.x, g_BlackShipEarlyPanelBox.y, g_BlackShipEarlyPanelBox.w,
                              g_BlackShipEarlyPanelBox.h);
        Area_BlackShipPanelMessage();
    }
    Area_BlackShipPanelDrawPiece(0, 0);
    Area_BlackShipPanelDrawPiece(2, 1);
}

/* func_801F3604 */
MATCH void Area_BlackShipPanelDrawAlt(void) {
    if (SELF(Actor)->vars[3] != 0) {
        UI_WindowDrawPanelBox(g_BlackShipEarlyPanelBox.x, g_BlackShipEarlyPanelBox.y, g_BlackShipEarlyPanelBox.w,
                              g_BlackShipEarlyPanelBox.h);
        Area_BlackShipPanelMessage();
    }
    Area_BlackShipPanelDrawPiece(1, 0);
    Area_BlackShipPanelDrawPiece(2, 2);
}

/* func_801F367C */
MATCH void Area_BlackShipPanelDraw(void) {
    if (SELF(Actor)->vars[3] != 0) {
        UI_WindowDrawPanelBox(g_BlackShipEarlyPanelBox.x, g_BlackShipEarlyPanelBox.y, g_BlackShipEarlyPanelBox.w,
                              g_BlackShipEarlyPanelBox.h);
        Area_BlackShipPanelMessage();
    }
    Area_BlackShipPanelDrawPiece(0, 0);
    Area_BlackShipPanelDrawPiece(2, 1);
    Area_BlackShipPanelDrawPiece(3, 1);
}

/* func_801F3700 */
MATCH void Area_BlackShipPanelClose(void) {
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);
    s32 sample_w;
    s32 sample_h;
    s16 x;
    s16 y;
    u8  step;
    u8  next;

    if (SELF(Actor)->vars[3] != 0) {
        step     = SELF(Actor)->timer;
        sample_w = step * 25;
        x        = g_BlackShipEarlyPanelBox.x + ((0xC8 - sample_w) / 2);
        sample_h = step * 6;
        y        = g_BlackShipEarlyPanelBox.y + ((0x30 - sample_h) >> 1);
        UI_WindowDrawBoxOutline(x, y, sample_w, sample_h);
    }
    next = SELF(Actor)->timer;
    if (next == 0) {
        Actor_Clear();
        return;
    }
    SELF(Actor)->timer = next - 1;
}

/* The message state byte and timer sit before the request halfword. */
/* func_801F37C4 */
MATCH static void Area_BlackShipPanelMessage(void) {
    u8* message;

    message = (u8*)&g_UIMessageState.request;
    /* FAKE: opaque base keeps one register for the state bytes across the layout call. */
    FAKE_OPAQUE(message);
    if (*(u16*)message != MESSAGE_NONE) {
        UI_MessageUpdateLayout();
        if (message[-8] == 2) {
            message[-8] = 7;
        }
        if (message[-8] == 7) {
            message[-2] = 10;
        }
    }
}

/* Draws one sprite cell: texture picks its texture cell, cell its screen rectangle. */
/* func_801F3830 */
MATCH static void Area_BlackShipPanelDrawPiece(s32 texture, s32 cell) {
    POLY_FT4* prim;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    setXY4(prim, g_BlackShipEarlyPanelPieceRects[(u8)cell].x, g_BlackShipEarlyPanelPieceRects[(u8)cell].y,
           g_BlackShipEarlyPanelPieceRects[(u8)cell].x + g_BlackShipEarlyPanelPieceRects[(u8)cell].w,
           g_BlackShipEarlyPanelPieceRects[(u8)cell].y, g_BlackShipEarlyPanelPieceRects[(u8)cell].x,
           g_BlackShipEarlyPanelPieceRects[(u8)cell].y + g_BlackShipEarlyPanelPieceRects[(u8)cell].h,
           g_BlackShipEarlyPanelPieceRects[(u8)cell].x + g_BlackShipEarlyPanelPieceRects[(u8)cell].w,
           g_BlackShipEarlyPanelPieceRects[(u8)cell].y + g_BlackShipEarlyPanelPieceRects[(u8)cell].h);
    setUVWH(prim, g_BlackShipEarlyPanelPieceUVs[(u8)texture][0], g_BlackShipEarlyPanelPieceUVs[(u8)texture][1],
            g_BlackShipEarlyPanelPieceUVs[(u8)texture][2], g_BlackShipEarlyPanelPieceUVs[(u8)texture][3]);
    PSX_SET_NEUTRAL_RGB(prim);
    prim->clut  = GetClut(0, 0x1E8);
    prim->tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 0x240, 0x100);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3A78 */
MATCH static void Area_BlackShipGateUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipGateStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3ABC */
MATCH void Area_BlackShipGateStart(void) {
    if (SYS_TestFlag(&g_SaveData.scene_event_flags, 42)) {
        SELF(Actor)->pos.z.fixed = -0x180;
        SELF(Actor)->header.step = 3;
    } else {
        SELF(Actor)->pos.z.fixed = -0x90;
        SELF(Actor)->header.step++;
    }
    Area_BlackShipGateDraw();
}

/* func_801F3B28 */
MATCH void Area_BlackShipGateWaitOpen(void) {
    g_AreaSceneMode = 1;
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 42) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        SELF(Actor)->header.step++;
    }
}

/* func_801F3B88 */
MATCH void Area_BlackShipGateLower(void) {
    Actor* work;
    s32    value;

    work              = SELF(Actor);
    value             = work->pos.z.fixed - 8;
    g_AreaSceneMode   = 0;
    work->pos.z.fixed = value;
    if (value < -0x17F) {
        Area_CellSetPalette(39, 47);
        SELF(Actor)->header.step++;
    }
    Area_BlackShipGateDraw();
}

/* func_801F3BF4 */
MATCH void Area_BlackShipGateWaitClose(void) {
    g_AreaSceneMode = 2;
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 42) == 0) {
        Area_CellSetPalette(39, 47);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        SELF(Actor)->header.step++;
    }
}

/* func_801F3C5C */
MATCH void Area_BlackShipGateRaise(void) {
    Actor* work;
    s32    value;

    work            = SELF(Actor);
    value           = work->pos.z.fixed;
    g_AreaSceneMode = 0;
    value += 8;
    work->pos.z.fixed = value;
    if (value >= -0x90) {
        SELF(Actor)->header.step = 1;
    }
    Area_BlackShipGateDraw();
}

/* Draws the four floor cells of the strip and the wall face under each. */
/* func_801F3CA8 */
MATCH static void Area_BlackShipGateDraw(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       y_bottom;
    s32       y_top;

    for (i = 0; i < 4; i++) {
        y_top    = i * 0x100 - 0x2740;
        y_bottom = i * 0x100 - 0x2840;
        prim     = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx =
            -0x2940;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = y_top;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = y_bottom;
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = COORD_FRAC(SELF(Actor)->pos.z);
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = FIX_FRAC(SELF(Actor)->pos.z.fixed + 0x100);
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad(AREA135_FLOOR_PART_WORD, prim, 1);
        Area_CellAddPrim(TO_COORD(44), TO_COORD(48 + i * 2), 0, sizeof(POLY_FT4));

        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = -0x2A40;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = COORD_FRAC(SELF(Actor)->pos.z);
        RotTransPers4(&g_ScratchPadVectors[3], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[0], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad(AREA135_WALL_PART_WORD, prim, 1);
        Area_CellAddPrim(TO_COORD(44), TO_COORD(48 + i * 2), 0, sizeof(POLY_FT4));
    }
}

/* func_801F3ED8 */
MATCH void Area_StartEvent12(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x12, 0);
    }
}

/* func_801F3F28 */
MATCH void Area_ShowPlatformActivated(void) {
    g_UIMessageState.request         = MSG_AREA135_PLATFORM_ACTIVATED;
    g_SaveData.scene_event.selection = g_UIMessageChoice + 1;
    TEXT_Format(g_TextVariables[0], g_AreaDecimalFormat, g_SaveData.scene_event.selection & BYTE_MASK);
    g_PartyActors[3].script_index = g_UIMessageChoice + 4;
}

/* func_801F3F90 */
MATCH void Area_BlackShipAnswerChoice(void) {
    u8 answer;

    if (g_UIMessageChoice != 0) {
        if (g_UIMessageChoice == 1) {
            answer = 1;
        } else {
            g_UIMessageState.request = MESSAGE_NONE;
            return;
        }
    } else {
        answer = 0;
    }

    Game_SetScriptActive();
    g_SaveData.scene_event.mode = 0x12;
    g_SaveData.scene_event.step = 0x14;
    g_SceneActorSlot            = Actor_FindFreeSpawned();
    if (g_SceneActorSlot != GAME_NONE) {
        g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[g_SceneActorSlot].type         = 0x66;
        g_SpawnedActors[g_SceneActorSlot].area_slot    = answer;
    }
    g_UIMessageState.request = MESSAGE_NONE;
}

/* func_801F409C */
MATCH void Area_BlackShipFlagFromMenu(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 55);
    } else {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 55);
    }
}

/* func_801F40F8 */
MATCH void Area_BlackShipResetSelection(void) {
    SYS_ClearFlag(g_SaveData.scene_event_flags, 12);
    g_SaveData.scene_event.selection = 0;
}

/* func_801F4128 */
MATCH void Area_BlackShipRiseInZone(void) {
    Actor* work;

    if (g_GameCellType == 4) {
        work                   = SELF(Actor);
        COORD_INT(work->pos.z) = (COORD_INT(work->pos.z) + work->vel.z);
        g_ScriptState->cursor  = (g_ScriptState->cursor - 2);
    }
}

/* func_801F4178 */
MATCH void Area_BlackShipRiseOutsideZone(void) {
    Actor* work;

    if (g_GameCellType != 4) {
        work                   = SELF(Actor);
        COORD_INT(work->pos.z) = (COORD_INT(work->pos.z) + work->vel.z);
        g_ScriptState->cursor  = (g_ScriptState->cursor - 2);
    }
}

/* func_801F41C8 */
MATCH void Area_BlackShipTakeExit(void) {
    s32 index;
    u8  entry_x;
    u8  entry_y;
    u8* flags;

    index = g_ScriptState->script_index - 6;
    if (g_GameCellType == 4) {
        entry_x = g_BlackShipEarlyEntryCells[(u8)index].x;
        entry_y = g_BlackShipEarlyEntryCells[(u8)index].y;
        Game_RequestAreaChange(AREA_ID_BLACK_SHIP_EARLY, TO_COORD(entry_x), TO_COORD(entry_y),
                               AREA_ENTRY_MAP_LOADING | FACING_UP);
    } else {
        entry_x = g_BlackShipEarlyAltEntryCells[(u8)index].x;
        entry_y = g_BlackShipEarlyAltEntryCells[(u8)index].y;
        Game_RequestAreaChange(AREA_ID_BLACK_SHIP_EARLY, TO_COORD(entry_x), TO_COORD(entry_y),
                               AREA_ENTRY_MAP_LOADING | FACING_UP);
    }
    flags = &g_ScrollActor.script_state.flags;
    *flags |= 8;
}

/* func_801F4270 */
MATCH void Area_BlackShipRouteFromMarker(void) {
    Actor* work;
    u8     index;
    s32    x;
    s32    y;

    work = &g_PartyActors[3];
    for (index = 0; index < 16; index++) {
        if (COORD_INT(work->pos.x) == g_BlackShipEarlyCameraPans[index].x &&
            COORD_INT(work->pos.y) == g_BlackShipEarlyCameraPans[index].y) {
            if (g_BlackShipEarlyCameraPans[index].target_x != GAME_NONE &&
                g_BlackShipEarlyCameraPans[index].target_y != GAME_NONE) {
                x = TO_COORD(g_BlackShipEarlyCameraPans[index].target_x) |
                    (g_BlackShipEarlyCameraPans[index].x_half ? COORD_HALF : 0);
                y = TO_COORD(g_BlackShipEarlyCameraPans[index].target_y) |
                    (g_BlackShipEarlyCameraPans[index].y_half ? COORD_HALF : 0);
                SELF(Actor)->active_flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
                SELF(Actor)->header.step = 0;
                Area_StartActorWalkTo(x, y, 16, g_ScriptState);
                g_ScriptState->steps   = 1;
                SELF(Actor)->direction = g_BlackShipEarlyCameraPans[index].direction;
                if (SELF(u8) == (u8*)&g_Game) {
                    g_AreaCamera.scroll_x.fixed = x;
                    g_AreaCamera.scroll_y.fixed = y;
                    g_AreaCameraSpeed           = 0x20;
                }
            } else {
                g_ScriptState->cursor -= 4;
                if (SELF(u8) == (u8*)&g_Game) {
                    g_ScriptVars[3] = 8;
                }
            }
        }
    }
}

/* func_801F4464 */
MATCH void Area_BlackShipFollowMarker(void) {
    if (SELF(ScrollActor) != &g_ScrollActor) {
        SELF(Actor)->pos.x.fixed = g_PartyActors[3].pos.x.fixed;
        SELF(Actor)->pos.y.fixed = g_PartyActors[3].pos.y.fixed;
        SELF(Actor)->pos.z.fixed = g_PartyActors[3].pos.z.fixed;
    } else {
        g_AreaCameraSpeed   = 0x20;
        g_AreaScrollTargetX = g_PartyActors[3].pos.x.fixed;
        g_AreaScrollTargetY = g_PartyActors[3].pos.y.fixed;
    }
}

/* func_801F44E0 */
MATCH void Area_BlackShipFaceLeader(void) {
    u8 slot = g_GameState - g_Game.members;

    if (slot != 0) {
        SELF(Actor)->direction = g_Game.members[0].facing;
        Script_Select(SELF(Actor)->direction);
    }
}

/* func_801F456C */
MATCH void Area_BlackShipHeldMoveUp(void) {
    if (COORD_INT(SELF(Actor)->pos.y) >= 7 && (g_PadStates[0].held & PADRdown)) {
        SELF(Actor)->direction = FACING_UP;
        g_ScriptState->steps   = 2;
        Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
        SELF(Actor)->vel.z = 0;
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F460C */
MATCH void Area_BlackShipHeldMoveLeft(void) {
    if (COORD_INT(SELF(Actor)->pos.x) >= 6 && (g_PadStates[0].held & PADRdown)) {
        SELF(Actor)->direction = FACING_LEFT;
        g_ScriptState->steps   = 2;
        Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
        SELF(Actor)->vel.z = 0;
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F46AC */
MATCH void Area_BlackShipFallToFloor(void) {
    s16 height;
    s16 highest;
    s32 x;
    s32 hi;
    s32 y;
    u8  col;
    u8  row;
    u8  selection;

    highest = -0x8000;
    y       = SELF(Actor)->pos.y.fixed - COORD_HALF;
    row     = 0;
    do {
        x   = SELF(Actor)->pos.x.fixed + 0xFFFE8000;
        col = 0;
        do {
            g_AreaHeightOffsetEnabled = 1;
            height                    = Area_HeightRead(x, y);
            CLAMP_MIN(highest, height);
            col++;
            hi = FIX_INT(x);
            x &= 65535;
            x |= TO_COORD(hi + 1);
        } while (col < 4);
        row++;
        hi = FIX_INT(y);
        y &= 65535;
        y |= (hi + 1) << 16;
    } while (row < 2);
    selection = Area_BlackShipFindActorAtCell(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    g_SaveData.scene_event.selection = selection;
    if (selection != 0xFF) {
        Area_BlackShipSetVerticalSpeed(Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) + 0x280);
    } else {
        Area_BlackShipSetVerticalSpeed(highest + 0x180);
    }
}

/* func_801F4828 */
MATCH void Area_BlackShipFallDeep(void) {
    Area_BlackShipSetVerticalSpeed(0x780);
}

/* func_801F4848 */
MATCH void Area_BlackShipBlockCellsOp(void) {
    Area_BlackShipBlockCells();
}

/* func_801F4868 */
MATCH void Area_BlackShipFreeCellsOp(void) {
    Area_BlackShipFreeCells();
}

/* func_801F4888 */
MATCH void Area_BlackShipFreeCellsOnLeave(void) {
    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        Area_BlackShipFreeCells();
    } else {
        g_ScriptState->cursor = (g_ScriptState->cursor - 2);
    }
}

/* func_801F48DC */
MATCH void Area_BlackShipBranchOnOccupied(void) {
    u8  i;
    u8  none = 0xFF;
    s32 x;
    s32 y;

    for (i = 0; i < 4; i++) {
        x = TO_COORD(g_BlackShipEarlyOccupiedCells[i].x) | COORD_HALF;
        y = (g_BlackShipEarlyOccupiedCells[i].y << 16) | COORD_HALF;
        if (SELF(Actor)->pos.x.fixed == x && SELF(Actor)->pos.y.fixed == y &&
            Area_BlackShipFindActorAtCell(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) != none) {
            break;
        }
    }
    g_ScriptState->cursor += i * 3;
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F49A8 */
MATCH void Area_BlackShipQueueUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipQueueHandlers, SELF(Actor)->vars[1]);
}

/* Steps the actor up or down toward the row from Area_BlackShipFindFreeRow and repeats the script step until it arrives. */
/* func_801F49EC */
MATCH void Area_BlackShipQueueMoveY(void) {
    Actor* actor;
    u8     count;
    s32    delta;
    u32    magnitude;
    s32    y_offset;

    count    = Area_BlackShipFindFreeRow();
    y_offset = -TO_COORD_HALF(12);
    /* FAKE: retail forms the fixed-point offset before the task read. */
    FAKE_ORDER_FENCE();
    SELF(Actor)->direction = FACING_DOWN;
    delta                  = SELF(Actor)->pos.y.fixed + y_offset;
    g_ScriptState->steps   = ((s32)((count << 17) - delta) >> 0xF);
    if ((s8)g_ScriptState->steps < 0) {
        magnitude            = (u8)g_ScriptState->steps;
        g_ScriptState->steps = -magnitude;
        SELF(Actor)->direction ^= 4;
    }
    if (g_ScriptState->steps != 0) {
        Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
        SELF(Actor)->vel.z = 0;
    }
    actor = SELF(Actor);
    actor->vars[1] += 1;
    g_ScriptState->cursor -= 2;
}

/* func_801F4B0C */
MATCH void Area_BlackShipQueueMoveX(void) {
    u8 target;

    target = Area_BlackShipFindFreeRow();
    if (target != 4) {
        SELF(Actor)->direction = FACING_RIGHT;
        g_ScriptState->steps =
            ((TO_COORD(g_BlackShipEarlyQueueTargetXs[target]) | COORD_HALF) - SELF(Actor)->pos.x.fixed) >> 15;
        if (g_ScriptState->steps != 0) {
            Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
            SELF(Actor)->vel.z = 0;
        }
        SELF(Actor)->vars[1] = 0;
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4BD4 */
MATCH void Area_BlackShipWalkUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipWalkHandlers, SELF(Actor)->vars[1]);
}

/* func_801F4C18 */
MATCH void Area_BlackShipWalkToCenterX(void) {
    Actor* actor;

    SELF(Actor)->direction = FACING_LEFT;
    g_ScriptState->steps   = ((s32)(SELF(Actor)->pos.x.fixed + 0xFFE38000) >> 0xF);
    if ((s8)g_ScriptState->steps < 0) {
        SELF(Actor)->direction ^= 4;
        g_ScriptState->steps = -g_ScriptState->steps;
    }
    Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
    actor = SELF(Actor);
    actor->vars[1] += 1;
    actor->vel.z = 0;
    g_ScriptState->cursor -= 2;
}

/* func_801F4D0C */
MATCH void Area_BlackShipWalkToY20(void) {
    SELF(Actor)->direction = FACING_DOWN;
    g_ScriptState->steps   = (TO_COORD(20) + COORD_HALF - SELF(Actor)->pos.y.fixed) >> 0xF;
    Area_MoveActorRoute(g_ScriptState, SELF(Actor)->direction);
    SELF(Actor)->vel.z   = 0;
    SELF(Actor)->vars[1] = 0;
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4D88 */
MATCH void Area_BlackShipLiftUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipLiftHandlers, SELF(Actor)->vars[1]);
}

/* func_801F4DCC */
MATCH void Area_BlackShipLiftRise(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraHeight += 4;
    SELF(Actor)->vars[1]++;
    g_ScriptState->cursor = (g_ScriptState->cursor - 2);
}

/* func_801F4E24 */
MATCH void Area_BlackShipCameraLowerStep(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraHeight -= 4;
    SELF(Actor)->vars[1]++;
    g_ScriptState->cursor = (g_ScriptState->cursor - 2);
}

/* func_801F4E7C */
MATCH void Area_BlackShipLiftCheckOrigin(void) {
    Actor* work;

    work = SELF(Actor);
    if (work->pos.x.fixed == TO_COORD(22) + COORD_HALF && work->pos.y.fixed == TO_COORD(18) + COORD_HALF) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 1);
    }
    SELF(Actor)->vars[1] = 0;
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4ED4 */
MATCH void Area_BlackShipSpawnUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaBlackShipSpawnHandlers, SELF(Actor)->vars[1]);
}

/* func_801F4F18 */
MATCH void Area_BlackShipSpawnSearchSpot(void) {
    Actor* work;
    Actor* next;
    s16    slot;

    g_ScriptState->cursor -= 2;
    slot                         = Actor_FindFreeField();
    g_ScratchPad.cells.halves[0] = slot;
    if (slot == GAME_NONE) {
        return;
    }
    Area_BlackShipFreeCells();
    work = SELF(Actor);
    Actor_SpawnSearchSpot(g_BlackShipEarlySearchSpotSpawns[g_SaveData.scene_event.selection]);
    next              = SELF(Actor);
    next->pos.x.fixed = work->pos.x.fixed;
    next->pos.y.fixed = work->pos.y.fixed;
    next->pos.z.fixed = work->pos.z.fixed;
    SELF_SET(work);
    Actor_ShatterStart();
    SELF(Actor)->counter = SELF(Actor)->timer;
    SELF(Actor)->timer   = 0;
    SELF(Actor)->vars[1]++;
}

/* func_801F5020 */
MATCH void Area_BlackShipShatterStep(void) {
    Actor* work;
    u8     count;

    g_ScriptState->cursor -= 2;
    work          = SELF(Actor);
    count         = work->counter;
    work->counter = count + 0xFF;
    if (count == 0) {
        SELF(Actor)->header.flags = 0;
        SELF(Actor)->vars[1]      = 0;
    } else {
        SELF(Actor)->timer = SELF(Actor)->counter;
        Actor_ShatterRun(work);
        SELF(Actor)->timer = 0;
    }
}

/* func_801F50B0 */
MATCH void Area_BlackShipSpawnAtLeader(void) {
    Actor* work;
    u8     index;
    s16    y;
    s16    x;
    u8     selection;
    s32    result;

    SELF_SET((u8*)g_Game.members);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][1];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = g_BlackShipEarlySpawnExits[index];
    result    = Actor_ClaimSlot(1, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(Actor);
        work->param.value = result;
    }
}

/* func_801F5130 */
MATCH static u8 Area_BlackShipCellTrigger(u8 x, u8 y) {
    AREA_START_SCENE_TRIGGER(g_BlackShipEarlyTriggers, 2, 0x12);
}

/* func_801F5208 */
MATCH s32 Area_BlackShipStepTrigger(s32 x, s32 y) {
    u8 state;

    state = g_GameCellType;
    if (state != 4 && (u8)(state - 6) >= 2) {
        return 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0xC) == 0) {
        return 0;
    }
    if ((u8)Area_BlackShipIsInRange(x, y) == 0) {
        return 0;
    }
    Scene_SetupParty(0);
    return 1;
}

/* func_801F529C */
MATCH void Area_BlackShipRunSceneEvent(void) {
    u8*  game_state;
    u8*  selection;
    u8   xa_idle;
    u8   at_cell;
    u8   flag_bits;
    u16  countdown;
    u16* timer;

    switch (g_SaveData.scene_event.step) {
        case 0:
            game_state = &g_GameRequest;
            if (*game_state != GAME_REQUEST_MESSAGE) {
                Item_VitalAdd(VITAL_ITEM_ID_CARD);
                UI_MessageStartArea(MSG_AREA135_FOUND_ID_CARD);
                *game_state = GAME_REQUEST_MESSAGE;
                SND_BGMPause(g_SaveData.snd_bgm_id);
                SND_XAStartStream(2, 1);
                g_SaveData.scene_event.step = 1;
            }
            break;
        case 1:
            xa_idle = SND_XAIsIdle();
            if (xa_idle != 0 && g_GameRequest != GAME_REQUEST_MESSAGE) {
                SND_BGMResume(g_SaveData.snd_bgm_id);
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 5:
            at_cell = Area_BlackShipTestPartyInZone();
            if (at_cell != 0) {
                UI_MessageStartArea(MSG_AREA135_CATWALK_WARNING);
                goto message_request;
            } else {
                SYS_ToggleFlag(g_SaveData.scene_event_flags, 42);
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
                g_SaveData.scene_event_timer = 10;
                g_SaveData.scene_event.step  = 6;
            }
            break;
        case 6:
            timer     = &g_SaveData.scene_event_timer;
            countdown = *timer;
            if (countdown == 0) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            } else {
                *timer = countdown - 1;
            }
            break;
        case 10:
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 12)) {
                TEXT_Format(g_TextVariables[0], g_AreaDecimalFormat, g_SaveData.scene_event.selection);
                UI_MessageStartArea(MSG_AREA135_PLATFORM_ACTIVATED);
            } else {
                UI_MessageStartArea(MSG_AREA135_PLATFORM_PROGRAM_NOTICE);
                SYS_SetFlag(g_SaveData.scene_event_flags, 12);
            }
        message_request:
            g_GameRequest               = GAME_REQUEST_MESSAGE;
            g_SaveData.scene_event.step = 11;
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 20:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Area_BlackShipSetCameraTarget(g_RouteSpeedScale[3] << 3);
                g_AreaCameraHeightDelta     = 0;
                g_SaveData.scene_event.step = 21;
            }
            break;
        case 21:
            if (g_AreaCameraMoving == 0) {
                Area_BlackShipOpenMessage(139);
                g_SpawnedActors[g_SceneActorSlot].header.mode = 2;
                g_SaveData.scene_event.step                   = 22;
                g_AreaCameraSpeed                             = g_RouteSpeedScale[3] << 3;
            }
            break;
        case 22:
            if (g_PadStates[0].held & PADRdown) {
                Area_BlackShipOpenMessage(140);
                g_SpawnedActors[g_SceneActorSlot].header.mode = 3;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
                g_ScriptVars[3]             = 10;
                g_SaveData.scene_event.step = 23;
            }
            break;
        case 23:
            Area_BlackShipSetCameraTarget(0);
            if (g_ScriptVars[3] == 11) {
                Area_BlackShipOpenMessage(141);
                g_SpawnedActors[g_SceneActorSlot].header.mode = 2;
                g_SaveData.scene_event.step                   = 24;
            }
            break;
        case 24:
            if (g_PadStates[0].pressed & PADRdown) {
                g_SaveData.scene_event.step = 25;
            }
            break;
        case 25:
            if (g_PadStates[0].held & PADRdown) {
                Area_BlackShipOpenMessage(142);
                g_SpawnedActors[g_SceneActorSlot].header.mode = 3;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
                g_ScriptVars[3]             = 12;
                g_SaveData.scene_event.step = 26;
            }
            break;
        case 26:
            Area_BlackShipSetCameraTarget(0);
            if (g_ScriptVars[3] == 13) {
                g_SpawnedActors[g_SceneActorSlot].header.mode = 4;
                g_SaveData.scene_event.step                   = 27;
            }
            break;
        case 27:
            Area_BlackShipSetCameraTarget(0);
            if (g_ScriptVars[3] == 16) {
                selection = &g_SaveData.scene_event.selection;
                if (*selection != GAME_NONE) {
                    /* FAKE: each actor write reloads the selection byte; plain C measures 474 of 490 instructions. */
                    g_Actors[*selection].header.mode = 7;
                    g_Actors[*selection].args[0]     = 0;
                    FAKE_BARRIER();
                    g_Actors[*selection].args[1] = 5;
                    FAKE_BARRIER();
                    g_Actors[*selection].script_cursor += 3;
                    g_SaveData.scene_event.step = 28;
                } else {
                    Area_BlackShipOpenMessage(143);
                    g_SaveData.scene_event.step = 30;
                }
            }
            break;
        case 28:
            if (g_ScriptVars[3] == 17) {
                u8* flags                   = &g_BlackShipEarlyDefRows[0].flags;
                flag_bits                   = *flags;
                g_SaveData.scene_event.step = 29;
                *flags                      = flag_bits | 0x10;
            }
            break;
        case 29:
            Area_BlackShipSetCameraTarget(0);
            if (g_ScriptVars[3] == 18) {
                u8* flags                        = &g_BlackShipEarlyDefRows[0].flags;
                selection                        = &g_SaveData.scene_event.selection;
                g_Actors[*selection].header.mode = 4;
                g_Actors[*selection].active_flags &= ~0x20;
                g_Actors[*selection].script_cursor += 1;
                *flags &= ~0x10;
                Area_BlackShipOpenMessage(143);
                g_SaveData.scene_event.step = 30;
            }
            break;
        case 30:
            Area_BlackShipSetCameraTarget(0);
            if (g_ScriptVars[3] == 21) {
                g_AreaScrollTargetX                           = g_Game.members[0].pos.x.fixed;
                g_AreaScrollTargetY                           = g_Game.members[0].pos.y.fixed;
                g_AreaCameraSpeed                             = g_RouteSpeedScale[3] << 3;
                g_SpawnedActors[g_SceneActorSlot].header.mode = 5;
                g_SaveData.scene_event.step                   = 31;
            }
            break;
        case 31:
            if (g_AreaCameraMoving == 0) {
                Game_ClearScriptActive();
                g_ScriptVars[3]                  = 0;
                g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step      = 0;
                g_SaveData.scene_event.selection = 0;
            }
            break;
    }
}

/* func_801F5A44 */
MATCH void Area_BlackShipInit(void) {
    if (g_GameCellType == 4) {
        if (g_GameLastCellType == 1) {
            Actor_SpawnPartyFromDefRow(g_AreaBlackShipMarkerSpawn);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0xC);
            g_SaveData.scene_event.selection = 0;
        }
        g_ActorTurnRamps[3].flags |= 1;
    }
    if (g_GameCellType == 4 || (u8)(g_GameCellType - 6) < 2) {
        PORT(if (g_PartyActors[3].range_54.table == NULL) Actor_SpawnPartyFromDefRow(g_AreaBlackShipMarkerSpawn);)
        g_PartyActors[3].header.flags = ACTOR_FLAG_IN_USE;
    }
    if (g_GameCellType == 0) {
        g_ScriptVars[3] = Actor_FindFreeSpawned();
        if (g_ScriptVars[3] != GAME_NONE) {
            g_SpawnedActors[g_ScriptVars[3]].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScriptVars[3]].type         = 0x53;
            g_SpawnedActors[g_ScriptVars[3]].counter_18   = 0;
            g_SpawnedActors[g_ScriptVars[3]].counter_1C   = 6;
        }
        g_ScriptVars[3] = 0;
    }
}

/* Sets the work record's vertical speed for a move to height and returns it;
 * the step count scales with the distance. */
/* func_801F5BCC */
MATCH static s32 Area_BlackShipSetVerticalSpeed(s16 height) {
    s16 dy;
    s32 step;

    dy                 = height - COORD_INT(SELF(Actor)->pos.z);
    step               = dy / 0x80;
    SELF(Actor)->timer = ABS(step) * 0x10;
    SELF(Actor)->vel.y = 0;
    SELF(Actor)->vel.x = 0;
    Psx_ReturnZeroIfZeroTimer(SELF(Actor)->timer, &SELF(Actor)->vel.z);
    SELF(Actor)->vel.z = dy / SELF(Actor)->timer;
    return SELF(Actor)->vel.z;
}

/* func_801F5C60 */
MATCH static u8 Area_BlackShipFindActorAtCell(s32 x, s32 y) {
    u8 i;

    for (i = 0; i < ACTOR_COUNT; i++) {
        if ((g_Actors[i].header.flags & ACTOR_FLAG_IN_USE) && &g_Actors[i] != SELF(Actor) &&
            g_Actors[i].vars[3] == 0xA && g_Actors[i].pos.x.fixed == x && g_Actors[i].pos.y.fixed == y) {
            return i;
        }
    }
    return 0xFF;
}

/* func_801F5D1C */
MATCH static u8 Area_BlackShipFindFreeRow(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (Area_BlackShipFindActorAtCell(2129920, (i << 17) + 0xC8000) == 0xFF) {
            break;
        }
    }
    return i;
}

/* Saves the cell codes of the two-by-two block under the actor in its gravity word, a byte per cell, and blocks the four cells. */
/* func_801F5D98 */
MATCH static void Area_BlackShipBlockCells(void) {
    s32 column;
    s32 row;
    s32 cell;
    u8  i;

    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        g_ScriptState->cursor -= 2;
        return;
    }
    column               = FIX_INT(SELF(Actor)->pos.x.fixed - COORD_HALF);
    SELF(Actor)->gravity = 0;
    row                  = FIX_INT(SELF(Actor)->pos.y.fixed - COORD_HALF);
    i                    = 0;
    do {
        cell = (s16)(i + row);
        Area_HeightSet((s16)column, cell, 0x10);
        SELF(Actor)->gravity |= (u8)Area_CellGetCode((s16)column, cell) << (i * 8);
        Area_CellSetCode((s16)column, (s16)row + i, 0x11);
        Area_HeightSet((s16)((s16)column + 1), cell, 0x10);
        SELF(Actor)->gravity |= (u8)Area_CellGetCode((s16)((s16)column + 1), cell) << ((i + 2) * 8);
        Area_CellSetCode((s16)column + 1, (s16)row + i, 0x11);
        i++;
    } while (i < 2);
}

/* Clears the height and stamps the cell codes of the two-by-two block of cells under the actor, one code byte of its gravity word per cell. */
/* func_801F5F28 */
MATCH static void Area_BlackShipFreeCells(void) {
    s32 x;
    s32 y;
    u8  i;

    x = COORD_INT(SELF(Actor)->pos.x);
    y = COORD_INT(SELF(Actor)->pos.y);
    for (i = 0; i < 2; i++) {
        Area_HeightSet((s16)x, (s16)(i + y), 0);
        Area_CellSetCode((s16)x, (s16)y + i, (u8)(SELF(Actor)->gravity >> (i * 8)));
        Area_HeightSet((s16)((s16)x + 1), (s16)(i + y), 0);
        Area_CellSetCode((s16)x + 1, (s16)y + i, (u8)(SELF(Actor)->gravity >> ((i + 2) * 8)));
    }
}

/* Actor_IsInRange without the height test, on the party row's record and the task's reach. */
/* func_801F603C */
MATCH static s32 Area_BlackShipIsInRange(s32 x, s32 y) {
    u8  timer;
    s32 step_x;
    s32 step_y;
    s32 dx;
    s32 dy;
    s32 range;

    timer  = g_PartyActors[3].timer;
    step_x = g_PartyActors[3].vel.x * timer;
    step_y = g_PartyActors[3].vel.y * timer;
    dx     = abs(x - (g_PartyActors[3].pos.x.fixed + step_x));
    dy     = y - (g_PartyActors[3].pos.y.fixed + step_y);
    range  = (SELF(Actor)->voice_flags.scene_flag + g_PartyActors[3].voice_flags.scene_flag + 2) << 15;
    if (dx < range) {
        if (abs(dy) < range) {
            return 1;
        }
    }
    return 0;
}

/* func_801F60E0 */
MATCH static bool Area_BlackShipTestPartyInZone(void) {
    u8 i;

    for (i = 0; i < g_Game.party_size; i++) {
        if ((u16)(COORD_INT(g_Game.members[i].pos.x) - 0x2C) < 2 &&
            (u16)(COORD_INT(g_Game.members[i].pos.y) - 0x30) < 8) {
            return 1;
        }
    }
    return 0;
}

/* func_801F6168 */
MATCH static void Area_BlackShipSetCameraTarget(s32 value) {
    u16 seed;

    seed = value;
    /* The shift keeps only the low half; the camera seed is that half. */
    if (((value) << 16) != 0) {
        g_AreaCameraSpeed = seed;
    }
    g_AreaScrollTargetX = g_PartyActors[0].pos.x.fixed;
    g_AreaScrollTargetY = g_AreaFocus.y.fixed;
}

/* func_801F61A8 */
MATCH static void Area_BlackShipOpenMessage(s32 message) {
    UI_MessageStartArea(message & BYTE_MASK);
    g_UIPanelCurrent = g_UIPanelTasks;
    UI_PanelClear();
    g_UIPanelTasks[0].pos.vx = 0x3C0;
    g_UIPanelTasks[0].pos.vy = 0xAA0;
}
