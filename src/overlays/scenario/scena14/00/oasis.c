/* scena14: oasis. */
#include "scena14_00.h"
#include "menu/save_data.h"

/* func_801F88DC */
MATCH void Scene_OasisRun(void) {
    u8* mode;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_OASIS, TO_COORD_HALF(60), TO_COORD_HALF(55),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 8) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0xA);
            Game_RequestAreaChange(AREA_ID_OASIS, TO_COORD_HALF(21), TO_COORD(35), FACING_RIGHT);
            g_GameRequestType        = GAME_NONE;
            g_GameEntryMode          = UI_MODE_SLOW_FADE_OUT;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_SysThreads[2].state) {
                break;
            }
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            g_ScenarioState.timer--;
            if (g_ScenarioState.timer != 0) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 4;
            g_ScriptVars[0]++;
            break;
        case 4:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_OASIS, TO_COORD_HALF(60), TO_COORD(13),
                                   AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (g_ScriptVars[0] != 0x18) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0xB);
            Game_RequestAreaChange(AREA_ID_OASIS, TO_COORD(26), TO_COORD(25),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] != 0x1B) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_OASIS, TO_COORD(59), TO_COORD_HALF(54),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (g_ScriptVars[0] != 0x24) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_SysThreads[2].state) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_021, 9);
            break;
        case 9:
            mode = &g_GameRequest;
            if (*mode == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_SaveData.characters[g_CharSlot[CHAR_ID_NINA_ADULT]].fatigue = 0;
            Char_RebuildPartyStats();
            SYS_ThreadWait(1);
            *mode                    = 6;
            g_ScenarioState.sub_step = 10;
            break;
        case 10:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            Game_SetScriptActive();
            g_ScriptVars[0] = 0;
            SYS_SetFlag(g_SceneFlags, 0xC);
            Game_RequestAreaChange(AREA_ID_OASIS, TO_COORD(60), TO_COORD(57), FACING_UP);
            g_GameRequestType        = GAME_NONE;
            g_GameEntryMode          = GAME_NONE;
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_SysThreads[2].state) {
                break;
            }
            g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
            Game_ClearScriptActive();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D38[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
