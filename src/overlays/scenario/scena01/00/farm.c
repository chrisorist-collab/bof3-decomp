/* scena01: farm. */
#include "scena01_00.h"
#include "shared/etc.h"

/* func_801FC488 */
MATCH void Scene_RunManorDeparture(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 3;
            SND_SeqStop(0, 0);
            SND_BGMPlay(0x11, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_AreaDrawFlags = 0;
            g_GameFlags |= 0x80;
            MESSAGE_START_WAIT(MSG_SCENA01_016);
            break;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 4;
                SYS_SetFlag(g_SceneFlags, 0x3E);
                Game_RequestAreaChange(AREA_ID_FARM, TO_COORD(8), TO_COORD(83), AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 7) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioFlags |= 1;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 7;
                Area_InitMapRenderer();
                g_ScriptVars[0] = 8;
                MESSAGE_START_WAIT(MSG_SCENA01_028);
            }
            break;
        case 7:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                UI_ModeSet(UI_MODE_LONG_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVars[0]          = 9;
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (g_ScriptVars[0] == 0x14) {
                SCENARIO_RETURN_TO_START();
                g_AreaDrawFlags = 0;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_AREA, TO_COORD(54), TO_COORD(80), FACING_UP_LEFT);
                Scene_RequestChapterAdvance();
            }
            break;
    }
}

/* func_801FC6B4 */
MATCH void Scene_RunFarmRest(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                if (g_ScriptVars[0] == 0x64) {
                    g_ScriptVars[0]          = 0;
                    g_ScenarioState.sub_step = 1;
                    UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                    Char_RebuildPartyStats();
                    SND_SeqFadeOut(0, 0, 4, 0x1E);
                } else if (g_ScriptVars[0] == 0x65) {
                    Game_ClearScriptActive();
                    g_ScriptVars[0] = 0;
                    g_ScriptVars[1] = 0;
                    g_ScriptVars[2] = 0;
                    SCENARIO_RETURN_TO_START();
                }
            }
            break;
        case 1:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = 0;
                if (SND_XAIsIdle() & BYTE_MASK) {
                    g_ScenarioState.sub_step = 3;
                }
            }
            break;
        case 3:
            UI_ModeSet(UI_MODE_LONG_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (!WINDOW_EFFECT_BUSY()) {
                SND_BGMPlay(27, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                SCENARIO_MESSAGE_WAIT(MSG_SCENA01_010, 5);
            }
            break;
        case 5:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FC890 */
MATCH void Scene_ModeIdleSlot16(void) {
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FC898 */
MATCH void Scene_RunHouseRest(void) {
    switch (g_ScenarioState.sub_step) {
        case 0: {
            u8* vars;

            vars = g_ScriptVars;
            if (vars[0] == 0x64) {
                vars[0]         = 0;
                g_ScriptVars[2] = 5;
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
            if (g_Game.party_size != 3) {
                break;
            }
            g_ScenarioState.sub_step = 0x18;
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x51), TO_COORD(8),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            SND_BGMPlay(7, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            break;
        case 0x18:
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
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
        case 5:
            if (g_ScriptVars[0] == 0x64) {
                g_ScenarioState.sub_step = 6;
                g_ScriptVars[0]          = 0;
                g_ScriptVars[2]          = 5;
                Char_RebuildPartyStats();
                SND_XAStartStream(0, 1);
                if (g_Game.party_size == 3) {
                    Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x51), TO_COORD(8),
                                           AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                } else {
                    Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x51), TO_COORD(8),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                }
            }
            if (g_ScriptVars[0] == 0x65) {
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 1) {
                g_MenuFontParam          = -2;
                g_ShopScreenType         = 1;
                g_GameMode               = GAME_MODE_SHOP;
                g_MenuStep.step          = 0;
                g_ShopStockParam         = 0;
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 3:
        case 7:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SCRIPT_VARS_CLEAR_ALL();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FCC24 */
MATCH void Scene_RunCubsScene(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            SND_SeqStop(0, 0);
            SND_BGMPlay(26, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_GameFlags |= 0x80;
            Scene_SetupParty(0xB);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScenarioState.sub_step = 0x2D;
            g_ScenarioState.step     = 9;
            break;
    }
}

/* func_801FCCF4 */
MATCH void Scene_ModeIdleSlot19(void) {
}

/* func_801FCCFC */
MATCH void Scene_ShowHouseWarning(void) {
    u8* state;

    state = &g_ScenarioState.sub_step;
    switch (*state) {
        case 0:
            MESSAGE_START_WAIT(MSG_SCENA01_024);
            *state = 1;
            return;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScriptVars[1]      = 0;
                g_ScriptVars[2]      = 0;
                *state               = 0;
                g_ScenarioState.step = 0;
            }
            return;
    }
}

/* func_801FCD9C */
MATCH void Scene_ShowBunyanWarning(void) {
    SCENE_SHOW_WARNING_STEP(MSG_SCENA01_052, 0x6);
}

/* func_801FCE30 */
MATCH void Scene_ShowWoodsWarning(void) {
    SCENE_SHOW_WARNING_STEP(MSG_SCENA01_052, 0);
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F7158[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
