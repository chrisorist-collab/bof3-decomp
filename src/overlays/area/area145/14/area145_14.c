/* area145: one source file; the bytes show no boundary inside this image. */
#include "hooks/viewport.h"
#include "area145_14.h"
#include "platform/seams.h"

#define AREA145_SCREEN_COUNT 2
#define AREA145_SIZE_COUNT   2
#define AREA145_SCALE_COUNT  2
#define AREA145_POS_COUNT    3

static void Area_FenceArcDrawSpan(s32* first, s32* second);
static void Area_BeamBarrierDraw(s32* first, s32* second);
static void Area_FenceArcDrawGlow(s16 x0, s16 y0, s16 x1, s16 y1);
static void Area_BeamBarrierDrawSides(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2, u16 angle2);
static void Area_DrawMatrixLightPillar(s32* pos);
static u8   Area_ColonySpawnTrail(s32 x1, s32 y1, s32 x2, s32 y2);
static u8   Area_LaserTraceMirror0(u32 frame);
static u8   Area_LaserTraceMirror1(s32 t, u32 stage);
static u8   Area_LaserTraceOrigin(u16 frame);
static u8   Area_LaserTraceMirror2(s32 t, u32 stage);

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C90 */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2CD4 */
MATCH void Area_FenceArcInit(void) {
    SELF(Actor)->pos.x.fixed = TO_COORD(49) + COORD_HALF;
    SELF(Actor)->pos.y.fixed = TO_COORD(99) + COORD_HALF;
    SELF(Actor)->gravity     = 0x500000;
    SELF(Actor)->vel.z       = 5242880;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 8));
    SELF(Actor)->header.mode++;
    SELF(Actor)->header.step = 0;
}

/* func_801F2D44 */
MATCH void Area_FenceArcUpdate(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        SELF(Actor)->vel.x   = (g_AreaColonyFenceArcSpans[i].x0 << 16) | 0x8000;
        SELF(Actor)->vel.y   = (g_AreaColonyFenceArcSpans[i].y0 << 16) | 0x8000;
        SELF(Actor)->args[0] = (g_AreaColonyFenceArcSpans[i].x_end << 16) | 0x8000;
        SELF(Actor)->args[1] = (g_AreaColonyFenceArcSpans[i].y_end << 16) | 0x8000;
        Area_FenceArcDrawSpan(&SELF(Actor)->vel.x, &SELF(Actor)->args[0]);
    }
    g_AreaColonyFenceArcStepHandlers[SELF(Actor)->header.step]();
}

/* func_801F2E2C */
MATCH void Area_FenceArcWaitIdle(void) {
    if (g_GameRequest != GAME_REQUEST_AREA_CHANGE) {
        SELF(Actor)->header.step = 1;
    }
}

/* Area_PlaySEOnAreaChange */
/* Area_PlaySEOnAreaChange */
/* func_801F2E58 */
MATCH void Area_PlaySEOnAreaChange(void) {
    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2E88 */
MATCH static void Area_RunBeamBarrier(void) {
    SYS_DISPATCH_BYTE(g_AreaColonyBeamBarrierModeHandlers, SELF(Actor)->header.mode);
}

/* Area_BeamBarrierStart */
/* Area_BeamBarrierStart */
/* func_801F2ECC */
MATCH void Area_BeamBarrierStart(void) {
    Actor* work;

    work = SELF(Actor);
    Area_BeamBarrierDraw(&work->vel.x, work->args);
    SELF(Actor)->header.mode += 1;
}

/* func_801F2F10 */
MATCH void Area_ClearActor(void) {
    Actor_Clear();
}

/* func_801F2F30 */
MATCH static void Area_FenceArcDrawSpan(s32* first, s32* second) {
    DVECTOR  screen;
    VECTOR   vertex;
    MATRIX   camera;
    LINE_F2* prim;
    u16      tpage;
    s32      vz;
    s32      delta;
    u8       i;

    Camera_SetMatrix(&camera);
    tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, tpage);

    memcpy(&vertex, first, sizeof(vertex));
    vz = vertex.vz;
    Camera_ProjectPoint(&vertex.vx, &screen);

    i = 1;
    do {
        prim = GFX_CURSOR(LINE_F2);
        SetLineF2(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, screen.vx, screen.vy);
        delta = second[0] - first[0];
        if (delta < 0) {
            delta += 15;
        }
        vertex.vx += delta >> 4;
        delta = second[1] - first[1];
        if (delta < 0) {
            delta += 15;
        }
        vertex.vz = vz;
        vertex.vy += delta >> 4;
        if (i < 16) {
            vertex.vz = vertex.vz - (0x800000 - (RANDOM_MASK(0xFFF) << 12));
        }
        Camera_ProjectPoint(&vertex.vx, &screen);
        prim->x1 = screen.vx;
        prim->y1 = screen.vy;
        PSX_SET_NEUTRAL_RGB(prim);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
        Area_FenceArcDrawGlow(prim->x0, prim->y0, prim->x1, prim->y1);
        i++;
    } while (i < 17);
}

/* func_801F311C */
MATCH static void Area_FenceArcDrawGlow(s16 x0, s16 y0, s16 x1, s16 y1) {
    VECTOR   normal;
    POLY_G4* prim;

    setVector(&normal, y0 - y1, x1 - x0, 0);
    VectorNormal(&normal, &normal);
    normal.vx = FIXED_MUL(normal.vx, 5);
    normal.vy = FIXED_MUL(normal.vy, 5);
    prim      = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    setXY4(prim, x0, y0, x0 + normal.vx, y0 + normal.vy, x1, y1, x1 + normal.vx, y1 + normal.vy);
    setRGB0(prim, 64, 64, 64);
    setRGB1(prim, 0, 0, 0);
    setRGB2(prim, 64, 64, 64);
    setRGB3(prim, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    prim     = GFX_CURSOR(POLY_G4);
    /* The second quad starts as the first with the other side of the normal. */
    prim[0]  = prim[-1];
    prim->x1 = x0 - normal.vx;
    prim->y1 = y0 - normal.vy;
    prim->x3 = x1 - normal.vx;
    prim->y3 = y1 - normal.vy;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
}

/* func_801F332C */
MATCH static void Area_BeamBarrierDraw(s32* first, s32* second) {
    SVECTOR screen[AREA145_SCREEN_COUNT];
    u16     size[AREA145_SIZE_COUNT];
    u16     scale[AREA145_SCALE_COUNT];
    MATRIX  matrix;
    s32     angle;
    u16     angle1;
    u16     angle2;
    s16     radius1;
    s16     radius2;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Camera_SetMatrix(&matrix);
    /* Each point keeps a full SVECTOR: the projection fills the SDK's two-word result. */
    Camera_ProjectPoint(first, (DVECTOR*)&screen[0]);
    Camera_ProjectPoint(second, (DVECTOR*)&screen[1]);
    angle   = ratan2(screen[1].vy - screen[0].vy, screen[1].vx - screen[0].vx);
    size[0] = 0x10;
    size[1] = 0;
    Game_ProjectWorldPoint(first, size, scale);
    angle1  = angle + ANGLE_90;
    radius1 = scale[0] + (g_FrameCount & 1);
    Area_BeamBarrierDrawEnd(screen[0].vx, screen[0].vy, radius1, angle1);
    Game_ProjectWorldPoint(second, size, scale);
    radius2 = scale[0] + (g_FrameCount & 1);
    angle2  = angle + ANGLE_270;
    Area_BeamBarrierDrawEnd(screen[1].vx, screen[1].vy, radius2, angle2);
    Area_BeamBarrierDrawSides(screen[0].vx, screen[0].vy, radius1, angle1, screen[1].vx, screen[1].vy, radius2, angle2);
}

/* Draws a semi-transparent fan of eight Gouraud triangles from (x, y) around the radius, one per 0x100 of the angle. */
/* Area_BeamBarrierDrawEnd */
/* Area_BeamBarrierDrawEnd */
/* func_801F34C8 */
MATCH void Area_BeamBarrierDrawEnd(s16 x, s16 y, s16 radius, u16 angle) {
    POLY_G3* packet;
    u8       i;

    i = 0;
    do {
        packet = GFX_BeginPolyG3(1);
        setXY2(packet, x, y, (s16)(x + FIXED_MUL(radius, rcos(angle))), (s16)(y + FIXED_MUL(radius, rsin(angle))));
        angle += 0x100;
        packet->x2 = (s16)(x + FIXED_MUL(radius, rcos(angle)));
        i += 1;
        packet->y2 = (s16)(y + FIXED_MUL(radius, rsin(angle)));
        setRGB0(packet, GFX_COLOR_NEUTRAL, GFX_COLOR_NEUTRAL, 0);
        setRGB1(packet, 0, 0, 0);
        setRGB2(packet, 0, 0, 0);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
    } while (i < 8);
}

/* Area_BeamBarrierDrawSides */
/* Area_BeamBarrierDrawSides */
/* func_801F3618 */
MATCH static void Area_BeamBarrierDrawSides(s16 x1, s16 y1, s16 radius1, u16 angle1, s16 x2, s16 y2, s16 radius2,
                                            u16 angle2) {
    POLY_G4* poly;

    poly = GFX_CURSOR(POLY_G4);
    SetPolyG4(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);
    setXY4(poly, x1, y1, x2, y2, x1 + FIXED_MUL(radius1, rcos(angle1)), y1 + FIXED_MUL(radius1, rsin(angle1)),
           x2 + FIXED_MUL(radius2, rcos(angle2 + ANGLE_180)), y2 + FIXED_MUL(radius2, rsin(angle2 + ANGLE_180)));
    setRGB0(poly, 0x80, 0x80, 0);
    setRGB1(poly, 0x80, 0x80, 0);
    setRGB2(poly, 0, 0, 0);
    setRGB3(poly, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));

    poly++;
    *poly    = poly[-1];
    poly->x2 = x1 + FIXED_MUL(radius1, rcos(angle1 + ANGLE_180));
    poly->y2 = y1 + FIXED_MUL(radius1, rsin(angle1 + ANGLE_180));
    poly->x3 = x2 + FIXED_MUL(radius2, rcos(angle2));
    poly->y3 = y2 + FIXED_MUL(radius2, rsin(angle2));
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F389C */
MATCH static void Area_RunLightPillar(void) {
    SYS_DISPATCH_BYTE(g_AreaColonyLightPillarModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F38E0 */
MATCH void Area_LightPillarInit(void) {
    Actor* work;
    Actor* depth_target;
    s32    result;

    work = SELF(Actor);
    COORD_SET_INT(work->pos.x, 10);
    COORD_SET_INT(work->pos.y, 99);
    result       = Area_HeightSample(work->pos.x.fixed, TO_COORD(99));
    depth_target = SELF(Actor);
    COORD_SET_INT(depth_target->pos.z, result);
    depth_target->header.mode++;
}

/* func_801F3938 */
MATCH void Area_DrawActorLightPillar(void) {
    Actor* work;
    u32    pos[AREA145_POS_COUNT];

    work   = SELF(Actor);
    pos[0] = work->pos.x.fixed;
    pos[1] = work->pos.y.fixed;
    pos[2] = work->pos.z.fixed;
    Area_DrawMatrixLightPillar(pos);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawMatrixLightPillar.inc.c"

/* func_801F3C90 */
MATCH void Area_AnswerColonyPrompt(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_ScriptVars[0] = 8;
    } else {
        g_ScriptVars[0]          = 0xA;
        g_ScenarioState.step     = 3;
        g_ScenarioState.sub_step = 0xA;
    }
}

/* func_801F3CE4 */
MATCH void Area_MirrorStartTurn(void) {
    u8*          index;
    s32          offset;
    s32          delta;
    ScriptState* state;

    index                              = &g_ScratchPad.cells.bytes[1];
    *index                             = Seam_TurnRampSlot(g_CurrentActor - g_PartyActors, ACTOR_TURN_RAMP_COUNT);
    g_ActorTurnRamps[*index].frames_z  = 16;
    g_ActorTurnRamps[*index].frames_xy = 0;
    offset                             = *index;
    delta                              = ANGLE_45 / g_ActorTurnRamps[offset].frames_z;
    state                              = g_ScriptState;
    g_ActorTurnRamps[offset].delta.z   = delta;
    state->flags |= 8;
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3DCC */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

/* func_801F3E10 */
MATCH void Area_ColonyDropStart(void) {
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed) + 2000;
    SELF(Actor)->gravity          = -8;
    SELF(Actor)->vel.x            = 0;
    SELF(Actor)->vel.y            = 0;
    SELF(Actor)->vel.z            = 0;
    SELF(Actor)->vars[1]          = 1;
    Script_Select(0x3B);
    g_ScriptState->flags |= 0x40;
    g_ScriptState->wait_timer = (g_GameState - g_Game.members) * 20;
    g_ScriptState->cursor -= 2;
}

/* func_801F3F18 */
MATCH void Area_ColonyDropFall(void) {
    s16 result;

    SELF(Actor)->vel.z += SELF(Actor)->gravity;
    Actor_MovementUpdate();
    result = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (COORD_INT(SELF(Actor)->pos.z) < result) {
        COORD_INT(SELF(Actor)->pos.z) = result;
        SELF(Actor)->vel.z            = 0;
        SELF(Actor)->gravity          = 0;
        SELF(Actor)->vars[1]          = 2;
        Script_Select(0x39U);
        g_ScriptState->wait_timer = 4;
        return;
    }
    g_ScriptState->cursor -= 2;
}

/* func_801F3FD8 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_EnterRelayPointPortal.inc.c"

#include "overlays/area/shared/Area_ActorRunAreaStep.inc.c"

#include "overlays/area/shared/UI_MessageShowPartySlot0.inc.c"

/* func_801F4100 */
#include "overlays/area/shared/Area_ShowPartyMessage1.inc.c"

/* func_801F41C4 */
#include "overlays/area/shared/Area_ShowPartyMessage2.inc.c"

/* func_801F4288 */
MATCH void Area_ShowFoundKeyItem(void) {
    u8* record;
    u8  i;

    record = Item_GetRecord(ITEM_CATEGORY_VITAL, VITAL_ITEM_KEY);
    for (i = 0; i < 12; i++) {
        g_TextVariables[0][i] = record[i];
    }
    g_TextVariableNameEnd[0] = 0;
    Item_VitalAdd(VITAL_ITEM_KEY);
    UI_MessageRequest(MSG_SYSTEM_FOUND_ITEM);
    g_GameRequest = GAME_REQUEST_MESSAGE;
}

/* func_801F4304 */
MATCH void Area_SkipIfHasKey(void) {
    if ((Item_VitalHas(VITAL_ITEM_KEY) & BYTE_MASK) != 0) {
        g_ScriptState->cursor = (g_ScriptState->cursor + 3);
    }
}

/* func_801F434C */
MATCH void Area_PauseBGM(void) {
    SND_BGMPause(g_SaveData.snd_bgm_id);
}

/* func_801F4374 */
MATCH void Area_ResumeBGM(void) {
    SND_BGMResume(g_SaveData.snd_bgm_id);
}

/* func_801F439C */
MATCH static void Area_ColonyStartEvent2CSelection15(void) {
    Scene_StartEvent(0x2C, 0);
    g_SaveData.scene_event.selection = 0xF;
}

/* Area_TestStepTrigger */
/* Area_TestStepTrigger */
/* func_801F43DC */
MATCH static s32 Area_TestStepTrigger(s32 entry_x, s32 entry_y) {
    if ((g_GameArea.cell_type == 0) && (entry_y == TO_COORD(9) + COORD_HALF) && (((entry_x >> 0x10) - 27) < 2U) &&
        (((u16)COORD_INT(g_Game.members[0].pos.x) - 0x1B) < 2U)) {
        Scene_StartEvent(0x14, 0x19);
        return 1;
    }
    if (g_GameArea.cell_type == 4) {
        if ((SYS_TestFlag(g_SaveData.scene_event_flags, 45) != 0) && (((entry_x >> 0x10) - 9) < 3U)) {
            if ((((entry_y >> 0x10) - 98) < 3U) &&
                ((g_Game.members[0].facing == FACING_UP_LEFT) || ((g_Game.members[0].facing - 6) < 2U))) {
                *g_ScriptVars = 0;
                Scene_SetupParty(3U);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

/* Area_TestCellFacing */
/* Area_TestCellFacing */
/* func_801F4504 */
MATCH static u8 Area_TestCellFacing(u8 x, u8 y) {
    s32 i;

    for (i = 0; i < 7; i++) {
        if (x == g_Area145Triggers[i].x && y == g_Area145Triggers[i].y &&
            (g_Area145Triggers[i].facing & 0xF) == g_Game.members[0].facing) {
            break;
        }
    }
    if (i == 7) {
        return 0;
    }
    if (SYS_TestFlag(g_Scenario13Flags, 9)) {
        Game_SetScriptActive();
        g_SaveData.scene_event.mode = 0x14;
        g_SaveData.scene_event.step = g_Area145Triggers[i].step;
        return 1;
    }
    return 0;
}

/* Runs the area 145 opening scene: the two actor spawns, the scroll route and the window that
 * closes it. */
/* func_801F45EC */
MATCH void Area_RunOpeningScene(void) {
    u8 slot;
    u8 result;

    switch (g_SaveData.scene_event.step) {
        case 2:
        case 4:
        case 6:
            g_ScriptVars[3]             = g_SaveData.scene_event.step;
            g_SaveData.scene_event.step = 8;
            break;
        case 8:
            if (g_ScriptVars[3] == 0) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 10:
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x2C);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            Area_ScrollStartRoute(0);
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if (slot == GAME_NONE) {
                break;
            }
            g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x31A;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x260;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x30;
            g_SaveData.scene_event.step                                 = 11;
            break;
        case 11:
            if (g_ScriptVars[3] != 0x40) {
                break;
            }
            g_SaveData.scene_event.step  = 12;
            g_SaveData.scene_event_timer = 0;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            break;
        case 12:
            result = Area_LaserTraceOrigin(++g_SaveData.scene_event_timer);
            switch (result) {
                case 1:
                    break;
                case 0:
                    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x2D) == 0) {
                        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
                        g_SaveData.scene_event.step = 0x1E;
                        break;
                    }
                default:
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                    g_SaveData.scene_event.step = 0x14;
                    break;
            }
            break;
        case 20:
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if (slot == GAME_NONE) {
                break;
            }
            g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x30;
            g_AreaScrollTargetX                                         = g_Game.members[0].pos.x.fixed;
            g_AreaScrollTargetY                                         = g_Game.members[0].pos.y.fixed;
            g_SaveData.scene_event.step                                 = 0x15;
            break;
        case 21:
            if (g_AreaCameraMoving != 0) {
                break;
            }
            g_ScriptVars[3]             = 0;
            g_SaveData.scene_event.step = 0x16;
            break;
        case 22:
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x2C);
            Game_ClearScriptActive();
            g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            break;
        case 25:
            g_Game.members[0].header.mode  = 2;
            g_Game.members[0].header.step  = 3;
            g_SaveData.scene_event_timer   = 23;
            g_Game.members[0].sub.sub_step = 0;
            g_SaveData.scene_event.step    = 0x1A;
            break;
        case 26:
            if (g_SaveData.scene_event_timer == 0) {
                Game_ClearScriptActive();
                Game_RequestAreaChange(AREA_ID_COLONY_OUTSIDE, TO_COORD_HALF(59), TO_COORD(93),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x2E) == 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
                    SYS_SetFlag(g_SaveData.scene_event_flags, 0x2E);
                }
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step = 0;
            } else {
                g_SaveData.scene_event_timer--;
            }
            break;
        case 30:
            UI_ModeSet(UI_MODE_WHITE_OUT);
            g_AreaScrollTargetX         = TO_COORD_HALF(48);
            g_AreaScrollTargetY         = TO_COORD_HALF(99);
            g_SaveData.scene_event.step = 0x1F;
            break;
        case 31:
            if (g_UIWindowEffectBusy != 0) {
                break;
            }
            UI_ModeSet(UI_MODE_WHITE_IN);
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x3E;
            }
            g_SaveData.scene_event.step = 0x20;
            break;
        case 32:
            if (g_AreaCameraMoving != 0) {
                break;
            }
            g_SaveData.scene_event_timer = 30;
            g_SaveData.scene_event.step  = 0x21;
            break;
        case 33:
            if (g_SaveData.scene_event_timer == 0) {
                g_SaveData.scene_event.step = 0x22;
            } else {
                g_SaveData.scene_event_timer--;
            }
            break;
        case 34:
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x2D);
            Game_RequestAreaChange(AREA_ID_COLONY_OUTSIDE, TO_COORD(10), TO_COORD(99),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_LEFT);
            g_SaveData.scene_event.step = 0x23;
            break;
        case 35:
            if (g_UIWindowEffectBusy != 0) {
                break;
            }
            g_SaveData.scene_event_timer = 90;
            g_SaveData.scene_event.step  = 0x24;
            break;
        case 36:
            if (g_SaveData.scene_event_timer == 0) {
                Game_RequestAreaChange(AREA_ID_COLONY_OUTSIDE, TO_COORD(62), TO_COORD(95), FACING_UP);
                g_SaveData.scene_event.step = 0x16;
            } else {
                g_SaveData.scene_event_timer--;
            }
            break;
    }
}

/* func_801F4CF0 */
MATCH static u8 Area_LaserTraceOrigin(u16 frame) {
    u8  result;
    s32 y;

    result = 1;
    if (frame < 5) {
        y = 4358144 - TO_COORD(frame);
    } else {
        y = 4030464;
    }
    Area_ColonySpawnTrail(0x428000, 0x638000, y, 0x638000);
    if (frame == 5) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
    }
    if (frame >= 5) {
        result = Area_LaserTraceMirror0(frame);
        if (frame >= 56) {
            return 2;
        }
    }
    return result;
}

/* func_801F4DA4 */
MATCH static u8 Area_LaserTraceMirror0(u32 frame) {
    s32 elapsed;
    u16 t;
    u32 off;
    u32 limit;
    s32 dx;
    s32 dy;
    s32 mx;
    s32 my;
    s32 x;
    s32 y;

    elapsed = (s32)frame - 5;
    t       = elapsed;
    off     = ((s32)g_PartyActors[0].angle.z >> 9) & 3;
    limit   = g_AreaColonyMirror0Steps[off].duration;
    dx      = g_FacingCellSteps[g_AreaColonyMirror0Steps[off].heading].x << 16;
    mx      = elapsed;
    if (limit < t) {
        mx = limit;
    }
    x  = g_PartyActors[0].pos.x.fixed + dx * (u16)mx;
    dy = TO_COORD(g_FacingCellSteps[g_AreaColonyMirror0Steps[off].heading].y);
    my = elapsed;
    if (limit < t) {
        my = limit;
    }
    y = g_AreaFocus.y.fixed + dy * (u16)my;
    Area_ColonySpawnTrail(0x3D8000, 0x638000, x, y);
    if (t < g_AreaColonyMirror0Steps[off].duration) {
        return 1;
    }
    if (g_AreaColonyMirror0Steps[off].next_stage == 0) {
        return 1;
    }
    if (t == g_AreaColonyMirror0Steps[off].duration) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
    }
    return Area_LaserTraceMirror1(t, g_AreaColonyMirror0Steps[off].next_stage);
}

/* func_801F4EDC */
MATCH static u8 Area_LaserTraceMirror1(s32 t, u32 stage) {
    Area145Step* step;
    Actor*       actor;
    u16          elapsed;
    u32          duration;
    u32          direction;
    s32          dx;
    s32          dy;
    s32          moved_x;
    s32          moved_y;
    s32          x;
    s32          y;

    direction = (g_PartyActors[Seam_PartyActorSlot((u8)stage, PARTY_ACTOR_COUNT)].angle.z >> 9) & 3;
    if ((u8)stage != 1) {
        step = &g_AreaColonyMirror1OtherSteps[direction];
    } else {
        step = &g_AreaColonyMirror1Stage1Steps[direction];
    }
    t -= 5;
    moved_x  = t;
    actor    = &g_PartyActors[Seam_PartyActorSlot((u8)stage,
                                                  PARTY_ACTOR_COUNT)]; /* Unused: retail forms the actor index here. */
    elapsed  = t;
    duration = step->duration;
    dx       = g_FacingCellSteps[step->heading].x << 16;
    if (duration < elapsed) {
        moved_x = duration;
    }
    x       = g_PartyActors[Seam_PartyActorSlot((u8)stage, PARTY_ACTOR_COUNT)].pos.x.fixed + dx * (u16)moved_x;
    dy      = g_FacingCellSteps[step->heading].y << 16;
    moved_y = t;
    if (duration < elapsed) {
        moved_y = duration;
    }
    y = g_PartyActors[Seam_PartyActorSlot((u8)stage, PARTY_ACTOR_COUNT)].pos.y.fixed + dy * (u16)moved_y;
    Area_ColonySpawnTrail(g_PartyActors[Seam_PartyActorSlot((u8)stage, PARTY_ACTOR_COUNT)].pos.x.fixed,
                          g_PartyActors[Seam_PartyActorSlot((u8)stage, PARTY_ACTOR_COUNT)].pos.y.fixed, x, y);
    if (elapsed < step->duration) {
        return 1;
    }
    if (step->next_stage == 0) {
        return 1;
    }
    if (elapsed == step->duration) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
    }
    return Area_LaserTraceMirror2(elapsed, step->next_stage);
}

/* The second leg of Area_LaserTraceMirror1's reflection: traces the final laser beam leg from frame 10
 * and returns 1 while advancing, then the target completion code. */
/* func_801F504C */
MATCH static u8 Area_LaserTraceMirror2(s32 t, u32 stage) {
    Area145Step* step;
    Actor*       actor;
    u16          elapsed;
    u32          duration;
    u32          direction;
    s32          dx;
    s32          dy;
    s32          moved_x;
    s32          moved_y;
    s32          x;
    s32          y;

    direction = (g_PartyActors[Seam_PartyActorSlot((u8)stage, PARTY_ACTOR_COUNT)].angle.z >> 9) & 3;
    if ((u8)stage != 1) {
        step = &g_AreaColonyMirror2OtherSteps[direction];
    } else {
        step = &g_AreaColonyMirror2Stage1Steps[direction];
    }
    t -= 10;
    moved_x  = t;
    actor    = &g_PartyActors[Seam_PartyActorSlot((u8)stage,
                                                  PARTY_ACTOR_COUNT)]; /* Unused: retail forms the actor index here. */
    elapsed  = t;
    duration = step->duration;
    dx       = g_FacingCellSteps[step->heading].x << 16;
    if (duration < elapsed) {
        moved_x = duration;
    }
    x       = g_PartyActors[Seam_PartyActorSlot((u8)stage, PARTY_ACTOR_COUNT)].pos.x.fixed + dx * (u16)moved_x;
    dy      = g_FacingCellSteps[step->heading].y << 16;
    moved_y = t;
    if (duration < elapsed) {
        moved_y = duration;
    }
    y = g_PartyActors[Seam_PartyActorSlot((u8)stage, PARTY_ACTOR_COUNT)].pos.y.fixed + dy * (u16)moved_y;
    Area_ColonySpawnTrail(g_PartyActors[Seam_PartyActorSlot((u8)stage, PARTY_ACTOR_COUNT)].pos.x.fixed,
                          g_PartyActors[Seam_PartyActorSlot((u8)stage, PARTY_ACTOR_COUNT)].pos.y.fixed, x, y);
    if (elapsed < step->duration) {
        return 1;
    }
    return step->next_stage;
}

/* func_801F5190 */
MATCH static u8 Area_ColonySpawnTrail(s32 x1, s32 y1, s32 x2, s32 y2) {
    u8 slot;

    slot                        = Actor_FindFreeSpawned();
    g_ScratchPad.cells.bytes[0] = slot;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags                      = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type       = 0x3F;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].vx         = x1;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].selection  = y1;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].counter_18 = x2;
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].counter_1C = y2;
        slot                                                    = g_ScratchPad.cells.bytes[0];
        g_SpawnedActors[slot].gravity                           = 0x500000;
        g_SpawnedActors[slot].vz                                = 0x500000;
        return 0;
    }
    return 1;
}

/* func_801F5324 */
MATCH void Area_DoNothing(void) {
}

/* func_801F532C */
MATCH static void Area_ColonyDrawGradient(void) {
    POLY_G4* prim;
    s32      tpage;

    if (g_AreaSceneMode == 0) {
        return;
    }
    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BACKDROP, tpage);
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    SetSemiTrans(prim, 0);
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT(), 0, HOOK_VIEWPORT_LEFT(), SCREEN_HEIGHT,
           HOOK_VIEWPORT_RIGHT(), SCREEN_HEIGHT);
    setRGB0(prim, prim->r1 = 0, prim->g1 = 0xC8, prim->b1 = 0xFF);
    setRGB2(prim, prim->r3 = 0, prim->g3 = 0, prim->b3 = 0x20);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
}

/* D_801F5434 */
PORT(const) Callback g_AreaModeHandlers[AREA145_MODE_HANDLERS_COUNT] = {Area_FenceArcInit, Area_FenceArcUpdate};
