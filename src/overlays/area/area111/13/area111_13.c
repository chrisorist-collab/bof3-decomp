/* area111: one source file; the bytes show no boundary inside this image. */
#include "area111_13.h"
#include "platform/seams.h"

static void Area_RingGrowDraw(void* position, s32 radius1, s32 radius2);

/* func_801F2C64 */
#include "overlays/area/shared/Area_RunMode.inc.c"

static void Area_RelayPlatformDrawSlide(void);
static void Area_RelayPlatformArmEvent(s32 direction);

/* func_801F2CA8 */
MATCH static void Area_RingGrowStart(void) {
    Actor* work = SELF(Actor);

    work->timer    = 40;
    work->screen_x = 0;
    work->screen_y = 256;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x06));
}

/* func_801F2CFC */
MATCH static void Area_RingGrowRun(void) {
    u8     remaining;
    Actor* actor;

    Area_RingGrowDraw(&SELF(Actor)->pos.x, (s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y);
    actor     = SELF(Actor);
    remaining = --actor->timer;
    actor->screen_x += 0x40;
    actor->screen_y += 0x40;
    if (remaining == 0) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2D80 */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

/* Draws a band of 32 semi-transparent Gouraud quads between the rings of the
 * two radii around the position, alternating the shade at the two edges. */
/* func_801F2DA0 */
MATCH static void Area_RingGrowDraw(void* position, s32 radius1, s32 radius2) {
    VECTOR   point;
    VECTOR   last;
    DVECTOR  inner;
    DVECTOR  outer;
    MATRIX   camera;
    POLY_G4* prim;
    s32*     pos;
    s32      turn;
    u8       i;
    u16      angle;

    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Camera_SetMatrix(&camera);
    pos = position;
    setVector(&point, pos[0], pos[1] + (((s16)radius1 * rcos(0)) >> 4), pos[2] + (((s16)radius1 * rsin(0)) << 4));
    Camera_ProjectPoint((s32*)&point, &inner);
    point.vy = pos[1] + (((s16)radius2 * rcos(0)) >> 4);
    point.vz = pos[2] + (((s16)radius2 * rsin(0)) << 4);
    Camera_ProjectPoint((s32*)&point, &outer);
    turn = 0;

    for (i = 0; i < 32; i++) {
        last = point;
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100), NULL);
        {
            Coord x = {last.vx};
            Coord y = {last.vy};

            Area_CellAddPrim(x.fixed, y.fixed, 0, sizeof(DR_MODE));
        }
        prim = GFX_BeginPolyG4(1);
        setXY2(prim, inner.vx, inner.vy, outer.vx, outer.vy);
        turn += ONE / 32;
        angle = turn;
        setVector(&point, pos[0], pos[1] + (((s16)radius1 * rcos(angle)) >> 4),
                  pos[2] + (((s16)radius1 * rsin(angle)) << 4));
        Camera_ProjectPoint((s32*)&point, &inner);
        point.vy = pos[1] + (((s16)radius2 * rcos(angle)) >> 4);
        point.vz = pos[2] + (((s16)radius2 * rsin(angle)) << 4);
        Camera_ProjectPoint((s32*)&point, &outer);
        prim->x2 = inner.vx;
        prim->y2 = inner.vy;
        prim->x3 = outer.vx;
        prim->y3 = outer.vy;
        PSX_SET_NEUTRAL_RGB(prim);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL);
        setRGB3(prim, 0, 0, 0);
        {
            Coord x = {last.vx};
            Coord y = {last.vy};

            Area_CellAddPrim(x.fixed, y.fixed, 0, sizeof(POLY_G4));
        }
    }
}

/* func_801F30EC */
MATCH static void Area_RelayPlatformSlideUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaRelayPlatformSlideStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3130 */
MATCH void Area_RelayPlatformSlideStart(void) {
    SELF(Actor)->screen_y = 0;
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 40) != 0) {
        Actor_Clear();
        return;
    }
    SELF(Actor)->header.step++;
    Area_RelayPlatformDrawSlide();
}

/* func_801F319C */
MATCH void Area_RelayPlatformSlideWaitFlag(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 40)) {
        SELF(Actor)->header.step++;
    }
    Area_RelayPlatformDrawSlide();
}

/* func_801F31F0 */
MATCH void Area_RelayPlatformSlideMove(void) {
    SELF(Actor)->screen_y += 4;
    if (SELF(Actor)->screen_y >= 0x100) {
        Actor_Clear();
    }
    Area_RelayPlatformDrawSlide();
}

/* Draw the Tidal Caves entrance trail: one textured quad over the actor's cell, queued with its
 * draw mode. */
/* func_801F3244 */
MATCH static void Area_RelayPlatformDrawSlide(void) {
    POLY_FT4* prim;
    SVECTOR*  quad;
    SVECTOR*  corner1;
    SVECTOR*  corner2;
    SVECTOR*  corner3;
    s32       depth;
    s32       flag;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0, sizeof(DR_MODE));

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);

    quad     = g_ScratchPadVectors;
    corner1  = quad + 1;
    corner2  = quad + 2;
    corner3  = quad + 3;
    quad->vx = corner2->vx = SELF(Actor)->screen_y - 0x37C0;
    corner1->vx = corner3->vx = SELF(Actor)->screen_y - 0x36C0;
    quad->vy = corner1->vy = corner2->vy = corner3->vy = 0x16C0;
    quad->vz = corner1->vz = 0x140;
    corner2->vz = corner3->vz = 0x280;

    RotTransPers4(quad, corner1, corner2, corner3, (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                  &depth, &flag);

    Area_ApplyTileToQuad((0x2378u << 16) | 0x013Du, prim, 1);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 0, sizeof(POLY_FT4));
}

/* func_801F33D0 */
MATCH void UI_MessageAnswerSelect(void) {
    WORLD_SELECT_ANSWER_MESSAGE(3, 2);
}

/* func_801F33F8 */
MATCH void Area_RelayPlatformConfirmEntry(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 5;
        g_ScenarioState.sub_step = 0;
    }
}

/* func_801F3448 */
MATCH void Area_RelayPlatformSyncLeaderAngle(void) {
    g_PartyActors[0].angle.z = g_PartyActors[1].angle.z;
}

/* Walks the cell grid from the actor along its facing while the cells are empty and sets the script step count from the cells crossed. */
/* func_801F3460 */
MATCH void Area_RelayPlatformMarkCell(void) {
    s16 x;
    s16 y;
    s8  offset;
    s32 facing;
    u8  value;

    offset = 0;
    x      = (COORD_INT(SELF(Actor)->pos.x) - 11) >> 1;
    y      = (COORD_INT(SELF(Actor)->pos.y) - 177) >> 1;
    Area_RelayPlatformSetCellBlock(x, y, 0x10);
    facing = SELF(Actor)->direction & 7;
    for (;;) {
        if ((u16)(x += g_FacingCellSteps[facing].x) >= 7) {
            goto done;
        }
        if ((u16)(y += g_FacingCellSteps[facing].y) >= 7) {
            goto done;
        }
        if (x & 1) {
            value = g_AreaRelayPlatformLiveGridNibbles[y][x / 2] & 0xF;
        } else {
            value = g_AreaRelayPlatformLiveGridNibbles[y][x / 2] >> 4;
        }
        if (value != 0) {
            goto done;
        }
        offset += 4;
    }
done:
    if (offset != 0) {
        g_ScriptState->steps = offset + 1;
    }
    SELF(Actor)->vel.z = 0;
    Area_RelayPlatformSetCellBlock(x, y, 0);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
}

/* Reads the cell the lead party member stands on and turns the lead's facing to
 * the direction the cell's event record asks for. */
/* func_801F35F4 */
MATCH void Area_RelayPlatformAttachAtLeader(void) {
    u8  col;
    u8  row;
    u8  cell;
    u8  actor_index;
    u8  slot;
    u16 cursor;

    col = (COORD_INT(g_Game.members[0].pos.x) - 11) / 2;
    row = (COORD_INT(g_Game.members[0].pos.y) - 177) / 2;
    if ((col & 1) != 0) {
        cell = g_AreaRelayPlatformLiveGridNibbles[row][col / 2] & 0xF;
    } else {
        cell = g_AreaRelayPlatformLiveGridNibbles[row][col / 2] >> 4;
    }
    actor_index = cell - 1;
    if (actor_index != 0xFF) {
        PORT(if (actor_index >= PARTY_ACTOR_COUNT) { return; })
        slot   = (u8)(g_GameState - g_Game.members + 1);
        cursor = g_ScriptState->cursor;
        Area_SetActorMode(g_ScriptState, 7, actor_index, slot, 16);
        g_ScriptState->cursor        = cursor;
        cell                         = g_PartyActors[actor_index].direction & 7;
        SELF(Actor)->direction       = cell;
        g_ScrollActor.base.direction = cell;
    }
}

/* func_801F3768 */
MATCH void Area_RelayPlatformSetMemberBit(void) {
    Actor* state;

    state           = SELF(Actor);
    g_ScriptVars[3] = 0x10 << (u32)state->args[0];
}

/* func_801F3790 */
MATCH void Area_RelayPlatformWaitMemberBit(void) {
    u32 slot = Seam_TurnRampSlotU32(((u32)((g_CurrentActor - g_PartyActors) * 8)) >> 3, PARTY_ACTOR_COUNT + 1);

    if (g_ScriptVars[3] != (16 << slot)) {
        g_ScriptState->cursor -= 2;
    }
}

/* Place the current member on the grid: clear its old cell, then mark the cell under the task. */
/* func_801F3808 */
MATCH void Area_RelayPlatformPlaceMember(void) {
    s16 x;
    s16 y;
    u8  index;
    u8  row;
    u8  col;

    index = (g_CurrentActor - g_PartyActors) + 1;
    x     = (COORD_INT(SELF(Actor)->pos.x) - 11) / 2;
    y     = (COORD_INT(SELF(Actor)->pos.y) - 177) / 2;
    Area_RelayPlatformSetCellBlock(x, y, 0);
    for (row = 0; row < 7; row++) {
        for (col = 0; col < 7; col++) {
            if ((g_AreaRelayPlatformLiveGridNibbles[row][col / 2] & 0xF) == index) {
                g_AreaRelayPlatformLiveGridNibbles[row][col / 2] &= 0xF0;
            } else if ((g_AreaRelayPlatformLiveGridNibbles[row][col / 2] >> 4) == index) {
                g_AreaRelayPlatformLiveGridNibbles[row][col / 2] &= 0xF;
            }
        }
    }
    if (x & 1) {
        g_AreaRelayPlatformLiveGridNibbles[y][x / 2] |= index;
    } else {
        g_AreaRelayPlatformLiveGridNibbles[y][x / 2] |= index << 4;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
}

/* func_801F39E0 */
MATCH void Area_RelayPlatformAttachAhead(void) {
    u8  x;
    u8  y;
    u8  facing;
    u8  selection;
    u8  party;
    u16 cursor;

    y = (COORD_INT(g_PartyActors[Seam_PartyActorSlot(LOBU(SELF(Actor)->args[0]), PARTY_ACTOR_COUNT)].pos.y) - 177) / 2;
    x = (COORD_INT(g_PartyActors[Seam_PartyActorSlot(LOBU(SELF(Actor)->args[0]), PARTY_ACTOR_COUNT)].pos.x) - 11) / 2;
    facing = SELF(Actor)->direction & 7;
    x += g_FacingCellSteps[facing].x;
    y += g_FacingCellSteps[facing].y;
    if (x >= 7) {
        return;
    }
    if (y >= 7) {
        return;
    }
    if (x & 1) {
        selection = g_AreaRelayPlatformLiveGridNibbles[y][x >> 1] & 0xF;
    } else {
        selection = g_AreaRelayPlatformLiveGridNibbles[y][x >> 1] >> 4;
    }
    selection -= 1;
    if (selection >= 4) {
        return;
    }
    cursor = g_ScriptState->cursor;
    party  = (g_GameState - g_Game.members) + 1;
    Area_SetActorMode(g_ScriptState, 7, selection, party, 0xC);
    g_ScriptState->cursor              = cursor;
    g_PartyActors[selection].direction = SELF(Actor)->direction & 7;
    g_ScriptState->cursor -= 6;
}

/* Reads the grid cell at a column and row: two cells a byte, the even column in the high nibble. */
static inline s8 Area_SlideCell(s8 x, s8 y) {
    if (x & 1) {
        return g_AreaRelayPlatformLiveGridNibbles[y][x / 2] & 0xF;
    }
    return g_AreaRelayPlatformLiveGridNibbles[y][x / 2] >> 4;
}

/* Walks the cell grid from the actor along its facing up to a wall cell and starts the slide over the cells crossed. */
/* func_801F3BC0 */
MATCH void Area_RelayPlatformSlideAhead(void) {
    s8  x;
    s8  y;
    s8  offset;
    s32 facing;

    offset = 0;
    x      = (u32)(COORD_INT(SELF(Actor)->pos.x) - 11) >> 1;
    y      = (u32)(COORD_INT(SELF(Actor)->pos.y) - 177) >> 1;
    facing = SELF(Actor)->direction & 7;
    for (;;) {
        if ((u8)(x += g_FacingCellSteps[facing].x) >= 7) {
            goto done;
        }
        if ((u8)(y += g_FacingCellSteps[facing].y) >= 7) {
            goto done;
        }
        if (Area_SlideCell(x, y) == 0xF) {
            goto done;
        }
        offset += 4;
    }
done:
    if (offset != 0) {
        g_ScriptState->steps = offset + 1;
        Area_SetFacingOffsetX(SELF(Actor)->direction);
        g_AreaCameraHeightDelta = 0;
        g_ScriptState->flags |= 0x40;
        SELF(Actor)->vel.z            = 0;
        COORD_INT(SELF(Actor)->pos.z) = -0x500;
    }
}

/* Walks the lead party member toward the cell the focus actor faces, then starts
 * a 32-frame move along the step the cell's event record gives. */
/* func_801F3D3C */
MATCH void Area_RelayPlatformSlideToTarget(void) {
    Coord target_x;
    Coord target_y;
    s32   dx;
    s32   dy;
    s16   dz;
    s32   frames;
    u8    facing;

    target_x.fixed = g_PartyActors[Seam_PartyActorSlot(SELF(Actor)->args[0], PARTY_ACTOR_COUNT)].pos.x.fixed;
    target_y.fixed = g_PartyActors[Seam_PartyActorSlot(SELF(Actor)->args[0], PARTY_ACTOR_COUNT)].pos.y.fixed;
    facing         = SELF(Actor)->direction & 7;
    /* The facing step bytes count half cells. */
    COORD_INT(target_x) += g_FacingCellSteps[facing].x << 1;
    COORD_INT(target_y) += g_FacingCellSteps[facing].y << 1;
    dx = target_x.fixed - SELF(Actor)->pos.x.fixed;
    dy = target_y.fixed - SELF(Actor)->pos.y.fixed;
    dz = Area_HeightSample(target_x.fixed, target_y.fixed) - COORD_INT(SELF(Actor)->pos.z);
    if (g_ScriptState->move_mode != 0) {
        frames             = 32;
        SELF(Actor)->timer = 32;
        SELF(Actor)->vel.x = dx / frames;
        SELF(Actor)->vel.y = dy / frames;
        SELF(Actor)->vel.z = dz / frames;
    }
}

/* func_801F3EE8 */
MATCH void Area_RelayPlatformEvent(void) {
    s8 step;

    step = g_SceneEventStep_u8[0] - 1;
    switch (step) {
        case 0:
        case 2:
        case 4:
        case 6:
            Scene_SetupParty(0);
            g_SaveData.scene_event_timer = 10;
            g_SaveData.scene_event.step  = 10;
            break;
        case 9: {
            u16* timer = &g_SaveData.scene_event_timer;

            if (TIMER_EXPIRED(*timer)) {
                g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step      = 0;
                g_SaveData.scene_event.selection = 0;
                Game_ClearScriptActive();
            }
        } break;
        case 19:
            Area_CellSetPalette(0x11, 0xB7);
            g_SaveData.scene_event_timer = 30;
            g_SaveData.scene_event.step  = 0x15;
            break;
        case 20: {
            u16* timer = &g_SaveData.scene_event_timer;

            if (TIMER_EXPIRED(*timer)) {
                g_AreaScrollTargetX         = 0x118000;
                g_AreaScrollTargetY         = 0xAF0000;
                g_AreaCameraHeightDelta     = 0;
                g_SaveData.scene_event.step = 0x16;
                g_AreaCameraSpeed           = g_RouteSpeedScale[4] * 8;
            }
        } break;
        case 21:
            if (g_AreaCameraMoving == 0) {
                Area_CellSetPalette(0x11, 0xAD);
                Area_CellSetCode(0x11, 0xAD, 0xA1);
                Area_CellSetCode(0x12, 0xAD, 0xA1);
                Area_CellSetCode(0x11, 0xAE, 0xC0);
                Area_CellSetCode(0x12, 0xAE, 0xC0);
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x28);
                g_SaveData.scene_event_timer = 30;
                g_SaveData.scene_event.step  = 0x17;
            }
            break;
        case 22: {
            u16* timer = &g_SaveData.scene_event_timer;

            if (TIMER_EXPIRED(*timer)) {
                g_AreaCameraHeightDelta     = 0;
                g_SaveData.scene_event.step = 0x18;
                g_AreaScrollTargetX         = g_Game.members[0].pos.x.fixed;
                g_AreaScrollTargetY         = g_Game.members[0].pos.y.fixed;
                g_AreaCameraSpeed           = g_RouteSpeedScale[4] * 8;
            }
        } break;
        case 23:
            if (g_AreaCameraMoving == 0) {
                g_SaveData.scene_event_timer = 1;
                g_SaveData.scene_event.step  = 10;
            }
            break;
    }
}

/* Tests the area's crossing boundaries and scene trigger. */
/* func_801F4140 */
MATCH s32 Area_RelayPlatformArriveHook(s32 x, s32 y) {
    s16 cell_x;
    s16 cell_y;

    if (g_GameCellType == 0) {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 40);
    }
    if (g_GameCellType != 1) {
        return 0;
    }
    cell_x = x >> 15;
    cell_y = y >> 15;
    if (cell_x == 22 && (u16)(cell_y - 354) < 27 && cell_x - g_FacingCellSteps[SELF(Actor)->direction & 7].x == 21) {
        Area_RelayPlatformArmEvent(3);
        return 0;
    }
    if (cell_x == 48 && (u16)(cell_y - 354) < 27 && cell_x - g_FacingCellSteps[SELF(Actor)->direction & 7].x == 49) {
        Area_RelayPlatformArmEvent(7);
        return 0;
    }
    if (cell_y == 354 && (u16)(cell_x - 22) < 27 && cell_y - g_FacingCellSteps[SELF(Actor)->direction & 7].y == 353) {
        Area_RelayPlatformArmEvent(5);
        return 0;
    }
    if (cell_y == 380 && (u16)(cell_x - 22) < 27 && cell_y - g_FacingCellSteps[SELF(Actor)->direction & 7].y == 381) {
        Area_RelayPlatformArmEvent(1);
        return 0;
    }
    if (cell_x == 32 && (u16)(cell_y - 366) < 3 && cell_x - g_FacingCellSteps[SELF(Actor)->direction & 7].x == 33) {
        Area_RelayPlatformArmEvent(7);
        return 0;
    }
    if (cell_x == 38 && (u16)(cell_y - 366) < 3 && cell_x - g_FacingCellSteps[SELF(Actor)->direction & 7].x == 37) {
        Area_RelayPlatformArmEvent(3);
        return 0;
    }
    if (cell_y == 364 && (u16)(cell_x - 34) < 3 && cell_y - g_FacingCellSteps[SELF(Actor)->direction & 7].y == 365) {
        Area_RelayPlatformArmEvent(1);
        return 0;
    }
    if (cell_y == 370 && (u16)(cell_x - 34) < 3 && cell_y - g_FacingCellSteps[SELF(Actor)->direction & 7].y == 369) {
        Area_RelayPlatformArmEvent(5);
        return 0;
    }
    if ((u32)(FIX_INT(x) - 17) < 2 && (u32)(FIX_INT(y) - 183) < 2 && !SYS_TestFlag(g_SaveData.scene_event_flags, 40)) {
        Game_SetScriptActive();
        g_SaveData.scene_event.mode = 17;
        g_SaveData.scene_event.step = 20;
    }
    return 0;
}

/* func_801F4510 */
MATCH static void Area_RelayPlatformArmEvent(s32 direction) {
    u8 row;
    u8 column;
    u8 selection;

    row    = (COORD_INT(g_Game.members[0].pos.y) - 177) / 2;
    column = (COORD_INT(g_Game.members[0].pos.x) - 11) / 2;

    if ((column & 1) != 0) {
        selection = g_AreaRelayPlatformLiveGridNibbles[row][column >> 1] & 0xF;
    } else {
        selection = g_AreaRelayPlatformLiveGridNibbles[row][column >> 1] >> 4;
    }

    selection -= 1;
    g_SaveData.scene_event.selection                                           = selection;
    g_SaveData.scene_event.mode                                                = 0x11;
    g_SaveData.scene_event.step                                                = direction;
    g_PartyActors[Seam_PartyActorSlot(selection, PARTY_ACTOR_COUNT)].direction = direction;
    Game_SetScriptActive();
}

/* func_801F4604 */
MATCH void Area_RelayPlatformSetCellBlock(s32 cell_x, s32 cell_y, s32 tile_value) {
    s32 y;
    s32 y_bottom;
    s32 x;
    s32 x_right;
    s32 value;
    s32 y_top;
    s32 x_left;

    x      = (cell_x << 0x10) >> 0xF;
    x_left = x + 0xB;
    y      = (cell_y << 0x10) >> 0xF;
    y_top  = y + 0xB1;
    value  = tile_value & BYTE_MASK;
    Area_CellSetCode(x_left, y_top, value);
    x_right = x + 0xC;
    Area_CellSetCode(x_right, y_top, value);
    y_bottom = y + 0xB2;
    Area_CellSetCode(x_left, y_bottom, value);
    Area_CellSetCode(x_right, y_bottom, value);
}

/* func_801F46A8 */
MATCH void Area_RelayPlatformInit(void) {
    s16 i;
    s16 j;

    if (g_GameCellType == 0) {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 0x28);
    }
    if (g_GameCellType == 1) {
        for (i = 0; i < 7; i++) {
            for (j = 0; j < 7; j++) {
                Area_RelayPlatformSetCellBlock(j, i, g_AreaRelayPlatformCellCodes[i][j]);
            }
        }
        for (j = 0; j < 7; j++) {
            LOW(g_AreaRelayPlatformLiveGridNibbles[j]) = LOW(g_AreaRelayPlatformGridNibbles[j]);
        }
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x28) == 0) {
            Area_CellSetCode(0x11, 0xAD, 0x50);
            Area_CellSetCode(0x12, 0xAD, 0x50);
            Area_CellSetCode(0x11, 0xAE, 0);
            Area_CellSetCode(0x12, 0xAE, 0);
        } else {
            Area_CellSetCode(0x11, 0xAD, 0xA1);
            Area_CellSetCode(0x12, 0xAD, 0xA1);
            Area_CellSetCode(0x11, 0xAE, 0xC0);
            Area_CellSetCode(0x12, 0xAE, 0xC0);
        }
    }
    if (g_GameCellType == 5) {
        Area_CellSetCode(0xA, 8, 0x50);
        Area_CellSetCode(0xB, 8, 0x50);
    }
}

/* D_801F4890 */
PORT(const)
Callback g_AreaModeHandlers[AREA111_MODE_HANDLER_COUNT] = {Area_RingGrowStart, Area_RingGrowRun, Area_ClearActor};
