/* area188: code that recurs in other area overlays. */
#include "area188_13.h"

#include "overlays/area/shared/Area_DrawSpinTriangle.inc.c"

/* func_801F40F4 */
MATCH static void Area_DrawSpinTriangle(const SpinEffect* spin) {
    Area_DrawSpinTriangleOn(spin, 2);
}

/* Shared code, placed here for link order. */
#include "shared/Area_InitSpin.inc.c"

#include "overlays/area/shared/Area_DrawSlotRecords.inc.c"

/* func_801F44B4 */
MATCH void Area_BlackShipDrawSlots(void) {
    AREA_DRAW_SLOT_RECORDS(Area_DrawSpinTriangle);
}

/* func_801F4568 */
MATCH static void Area_BlackShipDrawLine(s32* pos_a, s32* pos_b, u8 shade) {
    LINE_F2* prim;
    DVECTOR  xy;

    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Camera_ProjectPoint(pos_a, &xy);
    setXY0(prim, (u16)xy.vx, (u16)xy.vy);
    Camera_ProjectPoint(pos_b, &xy);
    prim->x1 = (u16)xy.vx;
    prim->y1 = (u16)xy.vy;
    setRGB0(prim, shade, shade, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(LINE_F2));
}

/* func_801F4618 */
MATCH void Area_AnswerStartEvent(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x2B, 0);
        g_SaveData.scene_event.selection = 0;
    }
}

/* func_801F4670 */
MATCH void Area_BlackShipStartEvent1(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x2B, 0);
        g_SaveData.scene_event.selection = 1;
    }
}

/* func_801F46CC */
MATCH void Area_AnswerBlackShipRest(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_ScenarioState.scenario_id >= SCENARIO_DRAGNIER) {
        if (g_UIMessageChoice == 0) {
            g_SaveData.scene_event.mode      = SCENE_EVENT_INN;
            g_SaveData.scene_event.step      = 0;
            g_SaveData.scene_event.selection = 0xFF;
        }
    } else if (g_UIMessageChoice != 0) {
        if (g_UIMessageChoice == 1) {
            Game_SetScriptActive();
            *g_ScriptVars = 5;
        }
    } else {
        Game_SetScriptActive();
        *g_ScriptVars = 0xA;
    }
}

/* Applies the message menu's choice: no request is pending, the two row ids the
 * choice selects go to the script work record, and choice 1 of the first scenes
 * starts the script step. */
/* func_801F477C */
MATCH void Area_AnswerBlackShipRoute(void) {
    Actor* work;

    work                     = g_ScriptActor;
    g_UIMessageState.request = MESSAGE_NONE;
    work->args[0]            = g_BlackShipRouteChoiceArgs[g_UIMessageChoice][0];
    FAKE_BARRIER(); /* FAKE: retail reads the choice again for the second row. */
    work->args[1] = g_BlackShipRouteChoiceArgs[g_UIMessageChoice][1];
    FAKE_BARRIER(); /* FAKE: retail reads the choice again for the comparison. */

    if (g_ScenarioState.scenario_id < SCENARIO_DRAGNIER && g_UIMessageChoice == 1) {
        D_8014865F = 0;
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 0x14;
        g_ScenarioState.step     = 0x8;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorWalkWhileWithinLimit.inc.c"

/* func_801F4840 */
MATCH void Area_ActorWalkWhileWithinLimit(void) {
    Area_WalkWhileWithinLimit(g_BlackShipWalkLimits);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_AddCameraOffsetY2.inc.c"

#include "overlays/area/shared/Area_SubCameraOffsetY2.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* func_801F494C */
MATCH void Area_SetCellCodes(void) {
    Area_CellSetCode(15, 60, 0);
    Area_CellSetCode(16, 60, 0);
    Area_CellSetCode(15, 59, 0x51);
    Area_CellSetCode(16, 59, 0x51);
}

/* func_801F49A4 */
MATCH void Area_BlackShipSetCells1(void) {
    Area_CellSetCode(15, 60, 0xC0);
    Area_CellSetCode(16, 60, 0xC0);
    Area_CellSetCode(15, 59, 0xA1);
    Area_CellSetCode(16, 59, 0xA1);
}

/* func_801F49FC */
MATCH void Area_BlackShipClearCells2(void) {
    Area_CellSetCode(28, 3, 0);
    Area_CellSetCode(29, 3, 0);
    Area_CellSetCode(31, 21, 0x50);
    Area_CellSetCode(31, 22, 0x50);
}

/* func_801F4A54 */
MATCH void Area_BlackShipSetCells2(void) {
    Area_CellSetCode(28, 3, 0xC0);
    Area_CellSetCode(29, 3, 0xC0);
    Area_CellSetCode(32, 21, 0xA1);
    Area_CellSetCode(32, 22, 0xA1);
}

/* func_801F4AAC */
MATCH void Area_ClearCellCodes(void) {
    Area_CellSetCode(56, 71, 0);
    Area_CellSetCode(56, 72, 0);
    Area_CellSetCode(57, 71, 0);
    Area_CellSetCode(57, 72, 0);
    Area_CellSetCode(55, 63, 0);
    Area_CellSetCode(55, 64, 0);
}

/* func_801F4B24 */
MATCH void Area_BlackShipSpawnLaunch(void) {
    s32           slot;
    SpawnedActor* spawned_actor;

    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        spawned_actor               = &g_SpawnedActors[slot];
        spawned_actor->header.flags = ACTOR_FLAG_IN_USE;
        spawned_actor->type         = 0xB9;
    }
}

/* func_801F4B80 */
MATCH void Area_RunBlackShipIDGateEvent(void) {
    u8* state;

    switch (g_SaveData.scene_event.step) {
        case 0:
            if ((Item_VitalHas(VITAL_ITEM_ID_CARD) & BYTE_MASK) != 0) {
                g_SaveData.scene_event.step = 0xA;
            } else {
                g_SaveData.scene_event.step = 1;
            }
            break;
        case 1:
            state = &g_GameRequest;
            if (*state != GAME_REQUEST_MESSAGE) {
                UI_MessageStartArea(MSG_AREA188_ID_REJECTED);
                *state                      = GAME_REQUEST_MESSAGE;
                g_SaveData.scene_event.step = 2;
            }
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step      = 0;
                g_SaveData.scene_event.selection = 0;
                Game_ClearScriptActive();
            }
            break;
        case 10:
            state = &g_GameRequest;
            if (*state != GAME_REQUEST_MESSAGE) {
                UI_MessageStartArea(MSG_AREA188_ID_ACCEPTED);
                *state = GAME_REQUEST_MESSAGE;
                SYS_ToggleFlag(g_SaveData.scene_event_flags, 0x69);
                g_SaveData.scene_event.step = 0xB;
            }
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SetupParty(6);
                g_SaveData.scene_event.step = 0xC;
            }
            break;
        case 12:
            if (g_ScriptVars[3] == 0x28) {
                if (g_SaveData.scene_event.selection == 0) {
                    Game_RequestAreaChange(AREA_ID_BLACK_SHIP, TO_COORD(51), TO_COORD(71),
                                           AREA_ENTRY_MAP_LOADING | FACING_LEFT);
                } else {
                    Game_RequestAreaChange(AREA_ID_BLACK_SHIP, TO_COORD(8), TO_COORD(34), AREA_ENTRY_MAP_LOADING | 8);
                }
                g_SaveData.scene_event.step = 0xD;
            }
            break;
        case 13:
            if (g_ScriptVars[3] == 0) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode      = SCENE_EVENT_NONE;
                g_SaveData.scene_event.step      = 0;
                g_SaveData.scene_event.selection = 0;
            }
            break;
    }
}

/* func_801F4D88 */
MATCH void Area_BlackShipUpdateCellScript(void) {
    if (g_GameLastCellType == 1) {
        if (g_GameCellType == 4) {
            g_PartyActors[0].script_index = 0xC;
        }
    }
    if (g_GameLastCellType == 4) {
        if (g_GameCellType == 1) {
            g_PartyActors[0].script_index = 0xE;
        }
    }
}
