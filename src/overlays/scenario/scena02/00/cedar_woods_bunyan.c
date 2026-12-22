/* scena02: one object of the overlay link; its role is not known yet. */
#include "scena02_00.h"
#include "menu/save_data.h"

/* func_801FB0F0 */
MATCH void Scene_RunBunyanRecovery(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            SND_BGMPlay(15, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_AreaCameraMoving != 0 || g_ScriptVars[0] != 3) {
                break;
            }
            Char_RebuildPartyStats();
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            SYS_SetFlag(g_SceneFlags, 0x1F);
            g_ScriptVars[0] = 0;
            g_ScriptVars[1] = 0;
            g_ScriptVars[3] = 0;
            g_GameFlags |= 0x80;
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 5:
            if (g_ScriptVars[0] == 1) {
                UI_ModeSet(UI_MODE_SLOW_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (!WINDOW_EFFECT_BUSY()) {
                g_ScriptVars[0]          = 2;
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 0x0F) {
                SYS_SetFlag(g_SceneFlags, 0x20);
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                g_GameFlags ^= 0x80;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
                Scene_RequestChapterAdvance();
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FB2F8 */
MATCH void Scene_ModeIdleSlot22(void) {
}

/* func_801FB300 */
MATCH void Scene_GrantManorZenny(void) {
    u8* step = &g_ScenarioState.sub_step;

    if (*step == 0) {
        Party_AddZenny(0x32, 0);
        SYS_SetFlag(g_SceneFlags, 0x23);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        Game_ClearScriptActive();
        *step                = 0;
        g_ScenarioState.step = 0;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FB36C */
MATCH void Scene_RunGuardBribe(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_101, 1);
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[0] = 1;
            switch (g_SaveData.party.order[PARTY_ORDER_FIELD][0]) {
                case CHAR_ID_RYU_YOUNG:
                    Scene_SetupParty(0xC);
                    break;
                case CHAR_ID_TEEPO:
                    Scene_SetupParty(0x1C);
                    break;
                case CHAR_ID_REI:
                    Scene_SetupParty(0x1B);
                    break;
            }
            g_ScenarioState.sub_step = 2;
            break;
        case 2: {
            u8* vars;

            vars = g_ScriptVars;
            switch (vars[0]) {
                case 8:
                    if ((u8)Party_SpendZenny(0x32, 0) != 0) {
                        vars[0] = 9;
                        SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                        Game_ClearScriptActive();
                        SCENARIO_RETURN_TO_START();
                        SYS_SetFlag(g_SceneFlags, 0x24);
                        SYS_SetFlag(g_SceneFlags, 0x25);
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                    } else {
                        SCENARIO_MESSAGE_WAIT(MSG_SCENA02_109, 3);
                    }
                    break;
                case 0xF:
                    SCENARIO_MESSAGE_WAIT(MSG_SCENA02_108, 4);
                    break;
            }
            break;
        }
        case 10:
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12: {
            u8* vars;

            vars = g_ScriptVars;
            switch (vars[0]) {
                case 8:
                    if ((u8)Party_SpendZenny(0x32, 0) != 0) {
                        vars[0] = 9;
                        SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                        Game_ClearScriptActive();
                        SCENARIO_RETURN_TO_START();
                        SYS_SetFlag(g_SceneFlags, 0x24);
                        SYS_SetFlag(g_SceneFlags, 0x25);
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                    } else {
                        SCENARIO_MESSAGE_WAIT(MSG_SCENA02_109, 0xD);
                    }
                    break;
                case 0xF:
                    SCENARIO_MESSAGE_WAIT(MSG_SCENA02_108, 4);
                    break;
            }
            break;
        }
        case 3:
        case 4:
        case 13:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[0] = 0x10;
            g_ScriptVars[1] = 1;
            g_ScriptVars[2] = 0;
            g_ScriptVars[3] = 0;
            SYS_SetFlag(g_SceneFlags, 0x3A);
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 20: {
            u8* state;
            u8* vars;

            state = &g_GameRequest;
            if (*state == GAME_REQUEST_MESSAGE) {
                break;
            }
            vars = g_ScriptVars;
            switch (vars[0]) {
                case 8:
                    if ((u8)Party_SpendZenny(0x32, 0) != 0) {
                        vars[0]         = 9;
                        g_ScriptVars[1] = 0;
                        g_ScriptVars[2] = 0;
                        g_ScriptVars[3] = 0;
                        Game_ClearScriptActive();
                        SCENARIO_RETURN_TO_START();
                        SYS_SetFlag(g_SceneFlags, 0x24);
                        SYS_SetFlag(g_SceneFlags, 0x25);
                        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                    } else {
                        UI_MessageStartArea(MSG_SCENA02_109);
                        *state                   = GAME_REQUEST_MESSAGE;
                        g_ScenarioState.sub_step = 0xD;
                    }
                    break;
                case 0xF:
                    UI_MessageStartArea(MSG_SCENA02_108);
                    *state                   = GAME_REQUEST_MESSAGE;
                    g_ScenarioState.sub_step = 4;
                    break;
            }
            break;
        }
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F7048[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
