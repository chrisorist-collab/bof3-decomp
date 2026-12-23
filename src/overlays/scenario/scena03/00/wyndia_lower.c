/* scena03: wyndia lower. */
#include "scena03_00.h"

/* func_801FA0A4 */
MATCH void Scene_WyndiaLowerRun(void) {
    u16 timer;

    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SetupParty(0);
            g_ScenarioState.sub_step = 1;
            break;

        case 1:
            if (g_ScriptVars[0] == 4) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.timer    = 60;
                g_ScenarioState.sub_step = 2;
            }
            break;

        case 2:
            if (WINDOW_EFFECT_IDLE()) {
                UI_MessageStartArea(MSG_SCENA03_032);
                g_GameRequest            = GAME_REQUEST_MESSAGE;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 3;
            }
            break;

        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_RequestAreaChange(AREA_ID_WYNDIA_LOWER, TO_COORD(45), TO_COORD(40),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_GameEntryMode          = GAME_NONE;
                g_ScenarioState.sub_step = 4;
            }
            break;

        case 4:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVars[0]++;
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 5;
            }
            break;

        case 5:
            if (g_GameRequest == GAME_REQUEST_MESSAGE && g_UIMessageState.request == 0x33) {
                g_ScenarioState.sub_step = 10;
            }
            break;

        case 6:
            timer = g_ScenarioState.timer;
            if (timer != 0) {
                g_ScenarioState.timer = timer - 1;
                break;
            }
            Game_SetScriptActive();
            SYS_SetFlag(g_SceneFlags, 0x15);
            g_ScriptVars[0] = 1;
            Game_RequestAreaChange(AREA_ID_WYNDIA_LOWER, TO_COORD(45), TO_COORD(40),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_ScenarioState.sub_step = 7;
            break;

        case 7:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.sub_step = 8;
                g_ScriptVars[0]++;
            }
            break;

        case 8:
            if (g_ScriptVars[0] == 0xF) {
                g_ScriptVars[0] = 0;
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;

        case 9:
            break;

        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 5;
                g_GameFlags &= ~0x100;
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D20[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
