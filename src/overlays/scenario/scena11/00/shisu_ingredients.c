/* scena11: shisu ingredients. */
#include "scena11_00.h"

/* func_801F7CC8 */
MATCH void Scene_ShisuIngredientsRun(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[0] = 1;
            Scene_SetupParty(4);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 6);
            Game_ClearScriptActive();
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 10:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            if ((u16)Item_Count(ITEM_CATEGORY_ITEM, ITEM_SHALY_SEED, 0) == 0 ||
                (u16)Item_Count(ITEM_CATEGORY_ITEM, ITEM_VINEGAR, 0) == 0 ||
                (u16)Item_Count(ITEM_CATEGORY_ITEM, ITEM_HORSERADISH, 0) == 0 ||
                (u16)Item_Count(ITEM_CATEGORY_ITEM, ITEM_MACKEREL, 0) == 0) {
                g_ScenarioState.sub_step = 0xB;
            } else {
                g_ScenarioState.sub_step = 0xF;
            }
            break;
        case 11:
            UI_MessageStartArea(MSG_SCENA11_053);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12: {
            u8* progress;

            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            progress = &g_ScriptVars[0];
            if (*progress != 6) {
                break;
            }
            Game_ClearScriptActive();
            *progress                = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        }
        case 15:
            g_ScriptVars[0] = 1;
            Scene_SetupParty(5);
            g_ScenarioState.sub_step = 0x10;
            break;
        case 16:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_ScriptVars[0] != 5) {
                break;
            }
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 9);
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6DA0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
