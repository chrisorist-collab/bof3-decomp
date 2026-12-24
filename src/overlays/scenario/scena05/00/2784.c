/* scena05: one object of the overlay link; its role is not known yet. */
#include "scena05_00.h"
#include "menu/save_data.h"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F9384 */
MATCH void Scene_SwapArenaPartner(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_UIMessageState.flags & 2) {
                switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                    case 1:
                        g_ScenarioState.sub_step = 0xF;
                        break;
                    case 2:
                        g_ScenarioState.sub_step = 1;
                        break;
                }
            }
            break;

        case 1:
            if (g_UIMessageState.flags & 2) {
                UI_MessageStartArea(MSG_SCENA05_032);
                g_GameRequest            = GAME_REQUEST_MESSAGE;
                g_ScenarioState.sub_step = 2;
            }
            break;

        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 3;
            }
            break;

        case 3:
            if (g_ScriptVars[0] == 0x2B) {
                if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                    g_ScriptVars[0]          = 0x2D;
                    g_ScenarioState.sub_step = 4;
                }
            } else if (g_ScriptVars[0] == 0x2C) {
                if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                    g_ScriptVars[0]          = 0x32;
                    g_ScenarioState.sub_step = 5;
                }
            }
            break;

        case 4:
            if (g_ScriptVars[0] == 0x2E) {
                if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                    g_ScriptVars[0] = 0;
                    goto scene_end;
                }
            }
            break;

        case 5:
            if (g_ScriptVars[0] == 0x33) {
                if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                    g_ScriptVars[2]          = 6;
                    g_ScenarioState.sub_step = 6;
                    SYS_SetFlag(g_SceneFlags, 0x17);
                    SYS_ClearFlag(g_SceneFlags, 0x16);
                    Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, 0x270000, 0xAD0000, FACING_RIGHT);
                }
            }
            break;

        case 6:
            if (g_ScriptVars[0] == 2) {
            scene_end:
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;

        case 15:
            if (g_UIMessageState.flags & 2) {
                UI_MessageStartArea(MSG_SCENA05_031);
                g_GameRequest            = GAME_REQUEST_MESSAGE;
                g_ScenarioState.sub_step = 0x11;
            }
            break;

        case 17:
            if (g_ScriptVars[0] == 0x2B) {
                if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                    g_ScriptVars[0]          = 0x2D;
                    g_ScenarioState.sub_step = 4;
                }
            } else if (g_ScriptVars[0] == 0x2C) {
                if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                    g_ScriptVars[0]          = 0x32;
                    g_ScenarioState.sub_step = 0x12;
                }
            }
            break;

        case 18:
            if (g_ScriptVars[0] == 0x33) {
                if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                    g_ScriptVars[2]          = 5;
                    g_ScenarioState.sub_step = 6;
                    SYS_SetFlag(g_SceneFlags, 0x16);
                    SYS_ClearFlag(g_SceneFlags, 0x17);
                    Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, 0x270000, 0xAD0000, FACING_RIGHT);
                }
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6DC8[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
