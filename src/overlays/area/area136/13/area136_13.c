/* area136: one source file; the bytes show no boundary inside this image. */
#include "area136_13.h"

/* func_801F2C3C */
MATCH void Area_BoostAnswerEvent0(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x13, 0);
        g_SaveData.scene_event.selection = 0;
    }
}

/* func_801F2C94 */
MATCH void Area_AnswerStartEvent(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x13, 0);
        g_SaveData.scene_event.selection = 1;
    }
}

/* func_801F2CF0 */
MATCH void Area_AnswerPickMessageScript(void) {
    g_UIMessageState.request = g_AreaAnswerScriptMessages[g_UIMessageChoice];
    if (MENU_SELECTION_IDLE()) {
        g_ScriptVars[0] = 6;
    }
}

/* func_801F2D2C */
MATCH void Area_BoostAnswerMessage(void) {
    g_UIMessageState.request = g_AreaBoostCounterChoiceMessages[g_UIMessageChoice];
    if (MENU_SELECTION_IDLE()) {
        g_ScriptVars[0] = 6;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorWalkWhileWithinLimit.inc.c"

/* func_801F2D68 */
MATCH void Area_ActorWalkWhileWithinLimit(void) {
    Area_WalkWhileWithinLimit(g_AreaBoostCounterWalkLimits);
}

/* func_801F2E08 */
MATCH void Area_BoostCounterSetCellCode51(void) {
    Area_CellSetCode(9, 89, 0x51);
    Area_CellSetCode(9, 90, 0x51);
    Area_CellSetCode(9, 91, 0x51);
}

/* func_801F2E50 */
MATCH void Area_SpawnMember1Effect2(void) {
    PartyMember* work;
    u8           index;
    s16          y;
    s16          x;
    u8           selection;
    s32          result;

    SELF_SET((u8*)&g_Game.members[1]);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][1];
    y         = g_Game.members[1].screen_y.signed_value;
    x         = g_Game.members[1].screen_x.signed_value;
    selection = g_AreaBoostCounterActorSelections[index];
    result    = Actor_ClaimSlot(2, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(PartyMember);
        work->param.timer = result;
    }
}

/* func_801F2ED0 */
MATCH void Area_SpawnMember2Effect2(void) {
    PartyMember* work;
    u8           index;
    s16          y;
    s16          x;
    u8           selection;
    s32          result;

    SELF_SET((u8*)&g_Game.members[2]);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][2];
    y         = g_Game.members[2].screen_y.signed_value;
    x         = g_Game.members[2].screen_x.signed_value;
    selection = g_AreaBoostCounterActorSelections[index];
    result    = Actor_ClaimSlot(2, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(PartyMember);
        work->param.timer = result;
    }
}

/* func_801F2F50 */
MATCH void Area_SpawnMember1Effect1(void) {
    PartyMember* work;
    u8           index;
    s16          y;
    s16          x;
    u8           selection;
    s32          result;

    SELF_SET((u8*)&g_Game.members[1]);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][1];
    y         = g_Game.members[1].screen_y.signed_value;
    x         = g_Game.members[1].screen_x.signed_value;
    selection = g_AreaBoostCounterActorSelections[0xCu + index];
    result    = Actor_ClaimSlot(1, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(PartyMember);
        work->param.timer = result;
    }
}

/* func_801F2FD0 */
MATCH void Area_BoostCounterSetCellCode10(void) {
    Area_CellSetCode(9, 89, 0x10);
    Area_CellSetCode(9, 90, 0x10);
    Area_CellSetCode(9, 91, 0x10);
}

/* func_801F3018 */
MATCH void Area_BoostCounterCheckRange(void) {
    u8 value;

    value = D_801FD288 - 0x62;
    if (value < 5) {
        g_ScriptVars[0] = 0xA;
    } else {
        g_ScriptVars[0] = 0x1E;
    }
}

/* func_801F3048 */
MATCH void Area_SpawnMember1Effect3(void) {
    PartyMember* work;
    u8           index;
    s16          y;
    s16          x;
    u8           selection;
    s32          result;

    SELF_SET((u8*)&g_Game.members[1]);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][1];
    y         = g_Game.members[1].screen_y.signed_value;
    x         = g_Game.members[1].screen_x.signed_value;
    selection = g_AreaBoostCounterActorSelections[0xCu + index];
    result    = Actor_ClaimSlot(3, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(PartyMember);
        work->param.timer = result;
    }
}

/* func_801F30C8 */
MATCH void Area_SpawnLeaderEffect1(void) {
    PartyMember* work;
    u8           index;
    s16          y;
    s16          x;
    u8           selection;
    s32          result;

    SELF_SET((u8*)g_Game.members);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][1];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = g_AreaBoostCounterActorSelections[0xCu + index];
    result    = Actor_ClaimSlot(1, 0, selection, x, y);
    if ((u8)result != 0xFF) {
        work              = SELF(PartyMember);
        work->param.timer = result;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SubCameraOffsetY2.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY2.inc.c"

/* func_801F3198 */
MATCH void Area_BoostCounterEvent(void) {
    u8* state;

    switch (g_SaveData.scene_event.step) {
        case 0:
            if (Item_VitalHas(VITAL_ITEM_ID_CARD)) {
                g_SaveData.scene_event.step = 10;
            } else {
                g_SaveData.scene_event.step = 1;
            }
            break;
        case 1:
            state = &g_GameRequest;
            if (*state != GAME_REQUEST_MESSAGE) {
                UI_MessageStartArea(MSG_AREA136_ID_REJECTED);
                *state                      = GAME_REQUEST_MESSAGE;
                g_SaveData.scene_event.step = 2;
            }
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_SaveData.scene_event.mode      = 0;
                g_SaveData.scene_event.step      = 0;
                g_SaveData.scene_event.selection = 0;
                Game_ClearScriptActive();
            }
            break;
        case 10:
            SYS_SetFlag(g_SceneFlags, 0x2E);
            FAKE_ORDER_FENCE(); /* FAKE: sets the state address after the flag call. */
            state = &g_GameRequest;
            if (*state != GAME_REQUEST_MESSAGE) {
                UI_MessageStartArea(MSG_AREA136_ID_ACCEPTED);
                *state = GAME_REQUEST_MESSAGE;
                SYS_ToggleFlag(g_SaveData.scene_event_flags, 0x29);
                g_SaveData.scene_event.step = 0xB;
            }
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SetupParty(0);
                g_SaveData.scene_event.step = 0xC;
            }
            break;
        case 12:
            if (g_ScriptVars[3] == 0x28) {
                if (g_SaveData.scene_event.selection == 0) {
                    Game_RequestAreaChange(AREA_ID_BLACK_SHIP_BOOST_COUNTER, TO_COORD(51), TO_COORD(71),
                                           AREA_ENTRY_MAP_LOADING | FACING_UP);
                } else {
                    Game_RequestAreaChange(AREA_ID_BLACK_SHIP_BOOST_COUNTER, TO_COORD(8), TO_COORD(34),
                                           AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                }
                g_SaveData.scene_event.step = 0xD;
            }
            break;
        case 13:
            if (g_ScriptVars[3] == 0) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode      = 0;
                g_SaveData.scene_event.step      = 0;
                g_SaveData.scene_event.selection = 0;
                SYS_ClearFlag(g_SceneFlags, 0x2E);
            }
            break;
    }
}

/* func_801F33BC */
MATCH void Area_BoostCounterUpdateCellScript(void) {
    if (g_GameLastCellType == 1 && g_GameCellType == 4) {
        g_PartyActors[0].script_index = 2;
    }
    if (g_GameLastCellType == 4 && g_GameCellType == 1) {
        g_PartyActors[0].script_index = 4;
    }
}
