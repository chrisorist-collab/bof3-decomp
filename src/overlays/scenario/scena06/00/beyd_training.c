/* scena06: beyd training. */
#include "scena06_00.h"

/* Runs the scene script one step per frame, keyed on g_ScenarioState.step. */
/* func_801F97C0 */
MATCH void Scene_BeydTrainingRun(void) {
    u8* state;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 2;
                g_ScenarioState.flags_01 |= 1;
                Game_RequestAreaChange(AREA_ID_BEYD_TRAINING, TO_COORD(14), TO_COORD(60), AREA_ENTRY_MAP_LOADING);
                g_GamePrevSelection = GAME_NONE;
            }
            break;
        case 2:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_001, 3);
            break;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                Area_ScrollStartRoute(0);
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 2) {
                g_GameRequest            = GAME_REQUEST_ABILITY_MENU;
                g_MenuBateMode           = 0;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_SaveData.characters[7].equip.weapon == WEAPON_NOTHING) {
                g_ScenarioState.sub_step = 0xE;
            } else if (g_SaveData.characters[7].equip.armor != ARMOR_NOTHING) {
                g_ScenarioState.sub_step = 0xA;
            } else {
                g_ScenarioState.sub_step = 0xE;
            }
            break;
        case 10:
            g_ScriptVars[2]          = 2;
            g_ScenarioState.sub_step = 0xB;
            SYS_SetFlag(g_SceneFlags, 0x1A);
            SYS_SetFlag(g_SceneFlags, 0x1B);
            Game_RequestAreaChange(AREA_ID_BEYD_TRAINING, TO_COORD(25), TO_COORD(60),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP);
            g_GamePrevSelection = 0x3C;
            break;
        case 14:
            g_ScriptVars[2]          = 2;
            g_ScenarioState.sub_step = 0xF;
            SYS_SetFlag(g_SceneFlags, 0x17);
            Game_RequestAreaChange(AREA_ID_BEYD_TRAINING, TO_COORD(25), TO_COORD(60),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            break;
        case 18:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 1;
                SYS_SetFlag(g_SceneFlags, 0x1B);
                g_ScenarioState.sub_step = 0x13;
            }
            break;
        case 19:
            if (g_ScriptVars[0] == 2) {
                Party_AddZenny(1000, 0);
                g_ScriptVars[0]          = 3;
                g_ScenarioState.sub_step = 0x14;
            }
            break;
        case 20:
            if (g_ScriptVars[0] == 4) {
                g_ScenarioState.sub_step = 0x15;
                Char_RebuildPartyStats();
                g_ScenarioState.flags_01 ^= 1;
                SYS_ClearFlag(g_SceneFlags, 0x15);
                SYS_ClearFlag(g_SceneFlags, 0x17);
                Game_RequestAreaChange(AREA_ID_RHAPALA_WORLD_MAP, TO_COORD(49), TO_COORD(45), FACING_DOWN_RIGHT);
            }
            break;
        case 21:
            Game_ClearScriptActive();
            SCRIPT_VARS_CLEAR_ALL();
            SCENARIO_RETURN_TO_START();
            break;
        case 25:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 0x1A;
            }
            break;
        case 26:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x1B;
                g_ScenarioState.flags_01 |= 1;
                Game_RequestAreaChange(AREA_ID_BEYD_TRAINING, TO_COORD(14), TO_COORD(60), AREA_ENTRY_MAP_LOADING);
            }
            break;
        case 27:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_001, 0x1C);
            break;
        case 28:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                Area_ScrollStartRoute(0);
                g_ScenarioState.sub_step = 0x1D;
            }
            break;
        case 29:
            if (g_ScriptVars[0] == 2) {
                g_GameRequest            = GAME_REQUEST_ABILITY_MENU;
                g_MenuBateMode           = 0;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x1E;
            }
            break;
        case 30:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScenarioState.sub_step = 0x1F;
            }
            break;
        case 31:
            if (g_SaveData.characters[7].equip.weapon == WEAPON_NOTHING) {
                g_ScenarioState.sub_step = 0x20;
            } else if (g_SaveData.characters[7].equip.armor != ARMOR_NOTHING) {
                g_ScenarioState.sub_step = 0x28;
            } else {
                g_ScenarioState.sub_step = 0x20;
            }
            break;
        case 32:
            g_ScriptVars[2]          = 2;
            g_ScenarioState.sub_step = 0x21;
            SYS_SetFlag(g_SceneFlags, 0x17);
            Game_RequestAreaChange(AREA_ID_BEYD_TRAINING, TO_COORD(25), TO_COORD(60),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            break;
        case 35:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0]          = 1;
                g_ScenarioState.sub_step = 0x24;
                Scene_SetupParty(3);
            }
            break;
        case 36:
            if (g_ScriptVars[0] == 3) {
                g_ScenarioState.sub_step = 0x25;
                Char_RebuildPartyStats();
                g_ScenarioState.flags_01 ^= 1;
                SYS_ClearFlag(g_SceneFlags, 0x15);
                SYS_ClearFlag(g_SceneFlags, 0x17);
                Game_RequestAreaChange(AREA_ID_RHAPALA_WORLD_MAP, TO_COORD(49), TO_COORD(45), FACING_DOWN_RIGHT);
            }
            break;
        case 37:
            Game_ClearScriptActive();
            SCRIPT_VARS_CLEAR_ALL();
            SCENARIO_RETURN_TO_START();
            break;
        case 40:
            g_ScenarioState.sub_step = 0x2D;
            g_ScriptVars[2]          = 2;
            SYS_SetFlag(g_SceneFlags, 0x1A);
            SYS_SetFlag(g_SceneFlags, 0x1B);
            Game_RequestAreaChange(AREA_ID_BEYD_TRAINING, TO_COORD(25), TO_COORD(60),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP);
            g_GamePrevSelection = 0x3C;
            break;
        case 50:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 0x33;
                g_ScriptVars[2]          = 1;
                g_ScenarioState.flags_01 |= 1;
                Game_RequestAreaChange(AREA_ID_BEYD_TRAINING, TO_COORD(25), TO_COORD(60), 0x88);
            }
            break;
        case 11:
        case 15:
        case 33:
        case 45:
        case 51:
            if (g_ScriptVars[0] == 3) {
                Game_ClearScriptActive();
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 60:
            state = &g_GameRequest;
            if (*state == GAME_REQUEST_MESSAGE) {
                break;
            }
            *state                   = 7;
            g_MenuBateMode           = 0;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0x3D;
            break;
        case 61:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScenarioState.sub_step = 0x3E;
            }
            break;
        case 62:
            if (g_SaveData.characters[7].equip.weapon == WEAPON_NOTHING) {
                g_ScenarioState.sub_step = 0x20;
            } else if (g_SaveData.characters[7].equip.armor != ARMOR_NOTHING) {
                g_ScenarioState.sub_step = 0x28;
            } else {
                g_ScenarioState.sub_step = 0x20;
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6F18[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
