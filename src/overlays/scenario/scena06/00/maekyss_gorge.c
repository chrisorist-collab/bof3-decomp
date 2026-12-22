/* scena06: one object of the overlay link; its role is not known yet. */
#include "scena06_00.h"

/* func_801FA8EC */
MATCH void Scene_RunFlameChrysm(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            if (!SYS_TestFlag(g_SceneFlags, 39)) {
                UI_MessageStartArea(MSG_SCENA06_008);
            } else {
                UI_MessageStartArea(MSG_SCENA06_010);
            }
            g_GameRequest = GAME_REQUEST_MESSAGE;
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 5:
            if (SYS_TestFlag(g_SceneFlags, 39)) {
                UI_MessageStartArea(MSG_SCENA06_010);
            } else if (SYS_TestFlag(g_SceneFlags, 37)) {
                UI_MessageStartArea(MSG_SCENA06_008);
            } else {
                SCENARIO_MESSAGE_WAIT(MSG_SCENA06_009, 6);
                break;
            }
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 1;
            break;
        case 6:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                if (g_ScriptVars[0] == 1) {
                    g_ScenarioState.sub_step = 7;
                    break;
                }
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 7:
            Scene_SetupParty(0);
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 37);
            Game_ClearScriptActive();
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
    }
}

/* Runs the scene script one step per frame, keyed on g_ScenarioState.step. */
/* func_801FAB08 */
MATCH void Scene_RunMaekyssGorge(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SeedRhapalaActor(0x91);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            Scene_SetupParty(0);
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] == 1) {
                SND_SeqStop(0, 0);
                SND_BGMPlay(0x45, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 3) {
                Game_BattleStartEncounter(TO_COORD(0x1D), TO_COORD(0x1D), 0x17);
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 5) {
                Game_BattleStartScripted(BATTLE_ENC_BULLY);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 10) {
                Scene_SetupParty(1);
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0x1D) {
                UI_ModeSet(UI_MODE_SLOW_FADE_OUT);
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                g_ScriptVars[0] = 0x1F;
                SND_SeqStop(0, 1);
                SND_SeqPlay(0, 2, 100, 100);
                SCENARIO_MESSAGE_WAIT(MSG_SCENA06_013, 8);
            }
            break;
        case 8:
            if (g_UIMessageState.flags & 2) {
                Party_MemberAdd(2);
                g_GameRequest            = GAME_REQUEST_SHOP;
                D_8014865F               = 0;
                g_ScenarioState.sub_step = 10;
            }
            break;
        case 10:
            if (LOB(D_8014865F) != 0) {
                g_ScenarioState.sub_step = 11;
            }
            break;
        case 11:
            g_SaveData.characters[g_CharSlot[CHAR_ID_GARR]].party_flags &= ~0x02;
            g_GameRequest            = GAME_REQUEST_MENU;
            g_MenuDirectFormation    = 1;
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_MenuDirectFormation == 0) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                Game_BattleStartEncounter(TO_COORD(0x1D), TO_COORD(0x1D), 0x18);
                SND_BGMPlay(0x45, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.sub_step = 13;
            }
        case 13:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScriptVars[0]          = 0x28;
                g_ScenarioState.sub_step = 14;
            }
            break;
        case 14:
            if (g_ScriptVars[0] == 0x3C) {
                Game_BattleStartScripted(BATTLE_ENC_STALLION);
                g_ScenarioState.sub_step = 15;
            }
            break;
        case 15:
            if (g_ScriptVars[0] == 5) {
                Scene_SetupParty(3);
                SYS_SetFlag(g_SceneFlags, 0);
                g_ScenarioState.sub_step = 16;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            }
            break;
        case 16:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 17;
            }
            break;
        case 17:
            g_ScenarioState.sub_step = 18;
            SYS_SetFlag(g_SceneFlags, 1);
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 0:
                    g_ScriptVars[2] = 0;
                    Game_RequestAreaChange(AREA_ID_MAEKYSS_GORGE, TO_COORD(0x1D), TO_COORD(0x1C),
                                           AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                    break;
                case 3:
                    g_ScriptVars[2] = 0;
                    Game_ScenarioDispatch(6);
                    Scene_RunScenario(6);
                    Game_RequestAreaChange(AREA_ID_MAEKYSS_GORGE, TO_COORD(0x1D), TO_COORD(0x1C),
                                           AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                    break;
                case 4:
                    g_ScriptVars[2] = 0;
                    Game_ScenarioDispatch(4);
                    Scene_RunScenario(6);
                    Game_RequestAreaChange(AREA_ID_MAEKYSS_GORGE, TO_COORD(0x1D), TO_COORD(0x1C),
                                           AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                    break;
            }
            break;
        case 18:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 19;
            break;
        case 19:
            if (g_ScriptVars[0] == 0x14) {
                SND_BGMPlay(0x44, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* func_801FB014 */
MATCH void Scene_RunGenerator(void) {
    SpawnedActor* actor;
    s32           index;

    switch (g_ScenarioState.sub_step) {
        case 0:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_012, 1);
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Area_CellSetCode(93, 46, 0);
            index = Actor_FindFreeSpawned() & BYTE_MASK;
            if (index != GAME_NONE) {
                actor               = &g_SpawnedActors[index];
                actor->header.flags = ACTOR_FLAG_IN_USE;
                actor->type         = 0x45;
            }
            SYS_ClearFlag(g_SceneFlags, 38);
            SYS_SetFlag(g_SceneFlags, 45);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (!SYS_TestFlag(g_SceneFlags, 45)) {
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (SYS_TestFlag(g_SceneFlags, 38)) {
                g_ScenarioState.sub_step = 4;
            } else {
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 4:
            Area_CellSetCode(93, 46, 81);
            SYS_SetFlag(g_SaveData.scene_event_flags, 47);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 39);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            SND_BGMPlay(91, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            goto clear_script_state;
        case 6:
            Area_CellSetCode(93, 46, 81);
            if (!SYS_TestFlag(g_SceneFlags, 37)) {
                g_ScenarioState.sub_step = 7;
                break;
            }
            SYS_SetFlag(g_SaveData.scene_event_flags, 47);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            SND_BGMPlay(91, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            Scene_SetupParty(2);
            SYS_ClearFlag(g_SceneFlags, 37);
            g_ScenarioState.sub_step = 8;
            break;
        case 7:
            SYS_ClearFlag(g_SaveData.scene_event_flags, 47);
            g_ScriptVars[0] = 0;
            goto clear_script_state;
        case 8:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            SYS_ClearFlag(g_SaveData.scene_event_flags, 47);
            goto clear_script_state;
    }
    return;

clear_script_state:
    g_ScriptVars[1] = 0;
    g_ScriptVars[2] = 0;
    g_ScriptVars[3] = 0;
    Game_ClearScriptActive();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 0;
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F70E0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
