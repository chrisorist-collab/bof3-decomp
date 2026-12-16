/* scena05: one object of the overlay link; its role is not known yet. */
#include "scena05_00.h"
#include "menu/save_data.h"

/* func_801F96E0 */
MATCH void Scene_PromptArenaEntry(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (!(g_UIMessageState.flags & FRONTEND_FLAG_CONFIRM)) {
                break;
            }
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 1:
                    UI_MessageStartArea(MSG_SCENA05_035);
                    break;
                case 2:
                    UI_MessageStartArea(MSG_SCENA05_036);
                    break;
                default:
                    return;
            }
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 2) {
                if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                    g_ScenarioState.sub_step = 2;
                }
                break;
            }
            if (g_ScriptVars[0] == 0x0A) {
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 2:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA05_037, 3);
            break;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SCRIPT_VARS_CLEAR_ALL();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0x14) {
                SYS_SetFlag(g_SceneFlags, 0x1A);
                Game_ClearScriptActive();
                SCRIPT_VARS_CLEAR_ALL();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* func_801F989C */
MATCH void Scene_ModeIdleSlot15(void) {
}
