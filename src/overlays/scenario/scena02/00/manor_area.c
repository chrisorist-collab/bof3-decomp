/* scena02: manor area. */
#include "scena02_00.h"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F82F4 */
MATCH void Scene_RunCourtyardRetreat(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Game_SetScriptActive();
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_048, 1);
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                if (g_ScriptVars[0] == 0xBE) {
                    g_ScenarioState.sub_step = 2;
                }
                if (g_ScriptVars[0] == 0xBF) {
                    g_ScenarioState.sub_step = 5;
                }
            }
            break;
        case 2:
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 3;
            Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_AREA, 0x110000, 0x3E0000, 0x88);
            g_GamePrevSelection = 0x11;
            g_GameFlags |= 0x80;
            break;
        case 3:
            SYS_ClearFlag(g_SceneFlags, 0x24);
            if (SYS_TestFlag(g_SceneFlags, 7)) {
                SYS_ClearFlag(g_SceneFlags, 0x2B);
                SYS_ClearFlag(g_SceneFlags, 0x2C);
                SYS_ClearFlag(g_SceneFlags, 0x3E);
                SYS_SetFlag(g_SceneFlags, 0x34);
                SYS_ClearFlag(g_SceneFlags, 0x35);
                SYS_ClearFlag(g_SceneFlags, 9);
                SYS_ClearFlag(g_SceneFlags, 0xA);
                SYS_ClearFlag(g_SceneFlags, 0xB);
            }
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 5:
            Game_ClearScriptActive();
            g_ScriptVars[0] = 0;
            g_ScriptVars[2] = 0;
            g_ScriptVars[3] = 0;
            SCENARIO_RETURN_TO_START();
            if (SYS_TestFlag(g_SceneFlags, 0x3A) == 0) {
                g_ScriptVars[1] = 0;
            } else {
                g_ScriptVars[1] = 1;
            }
            break;
    }
}

/* func_801F8538 */
MATCH void Scene_RunGuardCapture(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[2] = 5;
            Scene_SetupParty(6);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 0x21) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = 0;
                SCENARIO_MESSAGE_WAIT(MSG_SCENA02_022, 3);
            }
            break;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[2]          = 0;
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 4;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_AREA, TO_COORD(38), TO_COORD(25),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                g_GamePrevSelection = 0x11;
                g_GameFlags |= 0x80;
            }
            break;
        case 4:
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            SYS_ClearFlag(g_SceneFlags, 0x24);
            if (SYS_TestFlag(g_SceneFlags, 7)) {
                SYS_ClearFlag(g_SceneFlags, 0x2B);
                SYS_ClearFlag(g_SceneFlags, 0x2C);
                SYS_ClearFlag(g_SceneFlags, 0x3E);
                SYS_SetFlag(g_SceneFlags, 0x34);
                SYS_ClearFlag(g_SceneFlags, 0x35);
                SYS_ClearFlag(g_SceneFlags, 9);
                SYS_ClearFlag(g_SceneFlags, 0xA);
                SYS_ClearFlag(g_SceneFlags, 0xB);
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D20[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
