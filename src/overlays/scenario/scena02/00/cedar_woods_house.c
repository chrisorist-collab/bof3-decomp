/* scena02: cedar woods house. */
#include "scena02_00.h"
#include "shared/etc.h"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F936C */
MATCH void Scene_CedarWoodsHouseRun(void) {
    switch (g_ScenarioState.sub_step) {
        case 0: {
            u8* vars;

            vars = g_ScriptVars;
            if (vars[0] == 0x64) {
                vars[0] = 0;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0x14;
            }
            if (vars[0] == 0x65) {
                vars[0]         = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        }
        case 0x14:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            Char_RebuildPartyStats();
            g_ScenarioState.sub_step = 0x15;
            SND_SeqFadeOut(0, 0, 4, 0x1E);
            break;
        case 0x15:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 0x16;
            break;
        case 0x16:
            if ((SND_XAIsIdle() & BYTE_MASK) == 0) {
                break;
            }
            g_ScenarioState.sub_step = 0x17;
            break;
        case 0x17:
            if (g_Game.party_size == 3) {
                g_ScriptVars[2]          = 5;
                g_ScenarioState.sub_step = 0x18;
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x51), TO_COORD(8),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            } else {
                g_ScriptVars[2]          = 5;
                g_ScenarioState.sub_step = 0x18;
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x50), TO_COORD(5),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
            }
            SND_BGMPlay(7, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            break;
        case 0x18:
            if (g_ScriptVars[0] == 1) {
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 1) {
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 2:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_ScriptVars[0] == 0xC8) {
                g_MenuFontParam          = -2;
                g_ShopScreenType         = 1;
                g_GameMode               = GAME_MODE_SHOP;
                g_MenuStep.step          = 0;
                g_ShopStockParam         = 0;
                g_ScenarioState.sub_step = 3;
            } else if (g_ScriptVars[0] == 0xC9) {
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 7:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_ScriptVars[0] == 0xC8) {
                g_MenuFontParam          = -2;
                g_ShopScreenType         = 1;
                g_GameMode               = GAME_MODE_SHOP;
                g_MenuStep.step          = 0;
                g_ShopStockParam         = 0;
                g_ScenarioState.sub_step = 3;
            } else if (g_ScriptVars[0] == 0xC9) {
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 3:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SCRIPT_VARS_CLEAR_ALL();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 8:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SCRIPT_VARS_CLEAR_ALL();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6E08[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
