/* scena11: zig boat. */
#include "scena11_00.h"

/* func_801F778C */
MATCH void Scene_RunBoatVoyage(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            g_ScenarioState.sub_step = 1;
            switch (g_Game.members[0].facing) {
                case FACING_DOWN_LEFT:
                    Scene_SetupParty(3);
                    break;
                case FACING_LEFT:
                    Scene_SetupParty(1);
                    break;
                case FACING_UP_LEFT:
                    Scene_SetupParty(4);
                    break;
            }
            break;
        case 1:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 3;
            break;
        case 3: {
            u8* progress = &g_ScriptVars[0];

            if (*progress != 2) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 2;
            g_ScenarioState.sub_step = 4;
            Game_RequestAreaChange(AREA_ID_ZIG_BOAT, 0x50000, 0x5D0000, AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            g_GameEntryMode = GAME_NONE;
            break;
        }
        case 4: {
            u8* progress = &g_ScriptVars[0];

            if (*progress != 1) {
                break;
            }
            *progress                = 0;
            g_AreaCameraRefreshCount = 2;
            g_ScriptVars[2]          = 0;
            g_AreaCameraOffsetY      = 0;
            g_ScenarioState.sub_step = 5;
            Game_RequestAreaChange(AREA_ID_ZIG_BOAT_ARRIVAL, 0x190000, 0x190000, AREA_ENTRY_MAP_LOADING);
            g_GamePrevSelection = 0x92;
            break;
        }
        case 5:
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            g_ScenarioState.sub_step = 8;
            break;
        case 8: {
            u8* progress = &g_ScriptVars[0];

            if (*progress != 1) {
                break;
            }
            *progress                = 0;
            g_ScenarioState.sub_step = 9;
            SYS_SetFlag(g_SceneFlags, 1);
            Game_RequestAreaChange(AREA_ID_ZIG_BOAT, 0x50000, 0x5D0000, AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            break;
        }
        case 9: {
            u8* progress = &g_ScriptVars[0];

            if (*progress != 2) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 1;
            g_ScenarioState.sub_step = 0xA;
            Game_RequestAreaChange(AREA_ID_ZIG_BOAT, 0x200000, 0x2F0000, AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            break;
        }
        case 10:
            Area_ScrollStartRoute(0);
            Area_ScrollAdvance(0x498);
            g_AreaCameraRefreshCount = 2;
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_AreaCameraMoving == 0) {
                g_ScriptVars[0]          = 1;
                g_ScenarioState.sub_step = 0xC;
            }
            /* Falls into the sub-state 12 body. */
        case 12:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 0xD;
            break;
        case 13:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0xE;
            break;
        case 14: {
            u8* progress = &g_ScriptVars[0];

            if (*progress != 3) {
                break;
            }
            g_ScriptVars[2]          = 3;
            *progress                = 0;
            g_ScenarioState.sub_step = 0xF;
            SYS_SetFlag(g_SceneFlags, 2);
            Game_RequestAreaChange(AREA_ID_ZIG_BOAT, 0x70000, 0x5C0000, AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
            break;
        }
        case 15: {
            u8* progress = &g_ScriptVars[0];

            if (*progress != 0x14) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0);
            SYS_SetFlag(g_SceneFlags, 4);
            Game_ClearScriptActive();
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            *progress                = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        }
        case 0x32:
            UI_MessageStartArea(MSG_SCENA11_006);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x33;
            break;
        case 0x33:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 0x3C:
            UI_MessageStartArea(MSG_SCENA11_007);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x33;
            break;
    }
}

/* func_801F7BFC */
MATCH void Scene_RunBoatArrival(void) {
    u8* state;
    s32 next;

    state = &g_ScenarioState.sub_step;
    switch (*state) {
        case 0:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            next            = 1;
            g_ScriptVars[0] = next;
            Scene_SetupParty(0);
            *state = next;
            break;
        case 1:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 5);
            Game_ClearScriptActive();
            Scene_ClearScriptState(state);
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D58[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
