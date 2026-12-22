/* scena11: parch. */
#include "scena11_00.h"

/* func_801F8B84 */
MATCH void Scene_RunParchShisu(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[0] = 1;
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 1;
            break;
        case 1: {
            u8* mode;

            if (g_ScriptVars[0] != 7) {
                break;
            }
            mode = &g_GameRequest;
            if (*mode == 2) {
                break;
            }
            *mode           = 8;
            g_AreaDrawFlags = 0;
            break;
        }
        case 5:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_ScenarioState.sub_step = 6;
            g_ScriptVars[0]          = 0;
            SYS_SetFlag(g_SceneFlags, 0xA);
            Game_RequestAreaChange(AREA_ID_PARCH, 0x290000, 0x540000, AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            break;
        case 6:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 10:
            Game_SetScriptActive();
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            SND_SeqFadeOut(0, 0, 4, 0x1E);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_GameRequest   = GAME_REQUEST_SHISU;
            g_AreaDrawFlags = 0;
            SND_SeqPlay(0, 1, 0x64, 0x64);
            break;
        case 12:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_ScenarioState.sub_step = 0xD;
            g_ScriptVars[0]          = 0;
            Game_RequestAreaChange(AREA_ID_PARCH, 0x290000, 0x540000, AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            break;
        case 13:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0xE;
            break;
        case 14:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 20:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_ScriptVars[0] = 0;
            SYS_SetFlag(g_SceneFlags, 0xA);
            if (g_ScriptVars[3] == 1) {
                g_ScenarioState.sub_step = 0x1E;
                Game_RequestAreaChange(AREA_ID_PARCH, 0x290000, 0x540000, AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                g_GamePrevSelection = GAME_NONE;
            } else {
                g_ScenarioState.sub_step = 0x28;
                Game_RequestAreaChange(AREA_ID_PARCH, 0x290000, 0x540000, AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            }
            break;
        case 30:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x1F;
            break;
        case 31:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            SND_XAStartStream(7, 1);
            g_ScenarioState.sub_step = 0x20;
            break;
        case 32:
            if ((SND_XAIsIdle() & BYTE_MASK) == 0) {
                break;
            }
            g_ScenarioState.sub_step = 0x21;
            break;
        case 33:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            SND_XAStartStream(6, 1);
            g_ScenarioState.sub_step = 0x22;
            break;
        case 34:
            if ((SND_XAIsIdle() & BYTE_MASK) == 0) {
                break;
            }
            g_ScriptVars[0]          = 5;
            g_ScenarioState.sub_step = 0x23;
            break;
        case 35:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            Char_HPLose(0xFFFF, CHAR_ID_RYU_ADULT);
            Game_ClearScriptActive();
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 40:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x29;
            break;
        case 41:
            if (g_ScriptVars[0] != 5) {
                break;
            }
            SND_SeqPlay(0, 1, 0x64, 0x64);
            g_ScenarioState.sub_step = 0x2A;
            break;
        case 42: {
            u8* progress = &g_ScriptVars[0];

            if (*progress != 0xA) {
                break;
            }
            SND_SeqFadeOut(0, 1, 4, 0x1E);
            *progress                = 0;
            g_ScenarioState.sub_step = 0x2B;
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            break;
        }
        case 43:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0x2C;
            break;
        case 44:
            UI_MessageStartArea(MSG_SCENA11_064);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x2D;
            break;
        case 45:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0x2E;
            g_ScriptVars[2]          = 1;
            SYS_SetFlag(g_SceneFlags, 0xB);
            Game_RequestAreaChange(AREA_ID_PARCH, 0x290000, 0x530000, AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            SND_BGMPlay(0x83, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            break;
        case 46:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            SND_BGMPause(0x83);
            SND_XAStartStream(2, 1);
            g_ScenarioState.sub_step = 0x2F;
            break;
        case 47:
            if ((SND_XAIsIdle() & BYTE_MASK) == 0) {
                break;
            }
            SND_BGMResume(0x83);
            g_ScenarioState.sub_step = 0x30;
            break;
        case 48:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0xC);
            Game_ClearScriptActive();
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* func_801F917C */
MATCH void Scene_ModeIdleSlot7(void) {
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6FE8[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
