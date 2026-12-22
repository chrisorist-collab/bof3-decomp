/* scena02: manor cutscene. */
#include "scena02_00.h"
#include "menu/save_data.h"

/* func_801F9EA4 */
MATCH void Scene_ManorCutsceneRun(void) {
    switch (g_ScenarioState.sub_step) {
        case 0: {
            u8* vars;

            vars = g_ScriptVars;
            if (vars[0] == 5) {
                vars[0]         = 0;
                g_ScriptVars[2] = 2;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 1;
            }
            if (vars[0] == 6) {
                vars[0]         = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        }
        case 1:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            Char_RebuildPartyStats();
            g_ScenarioState.sub_step = 2;
            SND_SeqFadeOut(0, 0, 4, 0x1E);
            break;
        case 2:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if ((SND_XAIsIdle() & BYTE_MASK) == 0) {
                break;
            }
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_Game.party_size == 3) {
                g_ScenarioState.sub_step = 5;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(0x5E), TO_COORD(0x49), 0x8E);
            } else if (g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_YOUNG) {
                g_ScenarioState.sub_step = 5;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(0x5E), TO_COORD(0x49), 0x8C);
            } else {
                g_ScenarioState.sub_step = 5;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(0x5E), TO_COORD(0x49), 0x8D);
            }
            SND_BGMPlay(0x21, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            break;
        case 5:
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 10:
            Game_SetScriptActive();
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            SYS_SetFlag(g_SceneFlags, 0x18);
            Scene_SetupParty(0x11);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[2]          = 4;
                g_ScenarioState.sub_step = 0xC;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(0x5C), TO_COORD(0x48), 0x93);
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 5) {
                if ((g_UIMessageState.flags & 2) != 0) {
                    SND_SeqFadeOut(0, 0, 4, 0x1E);
                    Char_RebuildPartyStats();
                    g_ScenarioState.sub_step = 0;
                    g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                }
            }
            if (g_ScriptVars[0] == 6) {
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6EA8[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
