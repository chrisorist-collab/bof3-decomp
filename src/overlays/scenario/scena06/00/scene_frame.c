/* scena06: scene modes. */
#include "scena06_00.h"

/* func_801F7298 */
MATCH void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneRhapalaModes, SCENARIO_MODE);
}

/* func_801F72D4 */
MATCH void Scene_InitRhapalaChapter(void) {
    Scene_InitBeydStats();
    g_ScenarioMode = 1;
}

/* func_801F7300 */
MATCH void Scene_ModeEnterArea(void) {
    if (g_GameArea.area_id == AREA_ID_WYNDIA_CASTLE) {
        if (!SYS_TestFlag(g_SceneFlags, 3)) {
            g_ScriptVars[0] = 0;
            g_ScriptVars[1] = 0;
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 0:
                    g_SaveData.characters[g_CharSlot[5]].party_flags &= 0xFE;
                    g_SaveData.characters[g_CharSlot[6]].party_flags &= 0xFE;
                    Game_ScenarioDispatch(0);
                    break;
                case 1:
                    g_SaveData.characters[g_CharSlot[6]].party_flags &= 0xFE;
                    g_SaveData.characters[g_CharSlot[2]].party_flags &= 0xFE;
                    Game_ScenarioDispatch(1);
                    break;
                case 2:
                    g_SaveData.characters[g_CharSlot[2]].party_flags &= 0xFE;
                    g_SaveData.characters[g_CharSlot[5]].party_flags &= 0xFE;
                    Game_ScenarioDispatch(2);
                    break;
            }
        }
    }
    if (g_GameArea.area_id == AREA_ID_RHAPALA_CHECKPOINT) {
        if (SYS_TestFlag(g_SceneFlags, 0xB) && !SYS_TestFlag(g_SceneFlags, 0x3C)) {
            g_AreaDrawFlags = 0;
            Game_SetScriptActive();
            SCRIPT_VARS_CLEAR_ALL();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0x11;
            SYS_SetFlag(g_SceneFlags, 0x3C);
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 0:
                    break;
                case 1:
                    Game_ScenarioDispatch(6);
                    Scene_RunScenario(7);
                    break;
                case 2:
                    Game_ScenarioDispatch(4);
                    Scene_RunScenario(7);
                    break;
                case 3:
                    Game_ScenarioDispatch(6);
                    Scene_RunScenario(8);
                    break;
                case 4:
                    Game_ScenarioDispatch(4);
                    Scene_RunScenario(8);
                    break;
                case 5:
                    break;
                case 6:
                    Game_ScenarioDispatch(7);
                    Scene_RunScenario(9);
                    break;
            }
        }
    }
    if (g_GameArea.area_id == AREA_ID_CAMP_BEFORE_ANGEL_TOWER) {
        if (!SYS_TestFlag(g_SceneFlags, 0xB)) {
            Scene_RunScenario(0);
            SCRIPT_VARS_CLEAR_ALL();
        }
        if (SYS_TestFlag(g_SceneFlags, 0xE) && !SYS_TestFlag(g_SceneFlags, 0x11)) {
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Scene_SyncRhapalaParty();
        }
    }
    if (g_GameArea.area_id == AREA_ID_LIGHTHOUSE_OUTSIDE) {
        if (SYS_TestFlag(g_SceneFlags, 0x2C) && !SYS_TestFlag(g_SceneFlags, 0x3F)) {
            SCRIPT_VARS_CLEAR_ALL();
            SYS_SetFlag(g_SceneFlags, 0x3F);
            Scene_RequestChapterAdvance();
        }
    }
    if (g_GameArea.area_id == AREA_ID_RHAPALA_WORLD_MAP) {
        u8* script_phase = &g_ScriptVars[2];

        switch (*script_phase) {
            case 0:
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0x1F)) {
                    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                    Game_ClearScriptActive();
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    *script_phase            = 0;
                    g_ScriptVars[3]          = 0;
                    g_ScenarioState.sub_step = 0;
                    g_ScenarioState.step     = 0;
                }
                break;
            case 2:
                if (!SYS_TestFlag(g_SceneFlags, 0x21)) {
                    SYS_SetFlag(g_SceneFlags, 0x21);
                    Game_ClearScriptActive();
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    *script_phase            = 0;
                    g_ScriptVars[3]          = 0;
                    g_ScenarioState.sub_step = 0;
                    g_ScenarioState.step     = 0;
                }
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_BEYD_TRAINING) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0x1A)) {
                    g_AreaDrawFlags = 0;
                }
                break;
            case 2:
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                break;
            case 3:
                break;
            case 4:
                Game_BattleStartEncounter(TO_COORD(0x1D), TO_COORD(0x3E), 0x1B);
                break;
        }
    }
    if (g_GameArea.area_id == AREA_ID_RHAPALA_DOCK) {
        switch (g_ScriptVars[2]) {
            case 0:
                break;
            case 1:
                if (!SYS_TestFlag(g_SceneFlags, 0xF)) {
                    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                }
                break;
            case 2:
                if (!SYS_TestFlag(g_SceneFlags, 0x13)) {
                    g_AreaCameraOffsetZ      = 0x480;
                    g_ScriptVars[3]          = 0;
                    g_AreaCameraRefreshCount = 2;
                    g_AreaDrawFlags          = 0;
                    Scene_SyncRhapalaParty();
                }
                break;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x11) && !SYS_TestFlag(g_SceneFlags, 0x3B)) {
            SYS_SetFlag(g_SceneFlags, 0x3B);
            g_AreaDrawFlags = 0;
            Scene_SyncRhapalaParty();
            g_ScenarioState.sub_step = 0x1E;
            g_ScenarioState.step     = 6;
        }
    }
    if (g_GameArea.area_id == AREA_ID_WYNDIA_WORLD_MAP || g_GameArea.area_id == AREA_ID_MOMO_TOWER_WORLD_MAP ||
        g_GameArea.area_id == AREA_ID_RHAPALA_WORLD_MAP || g_GameArea.area_id == AREA_ID_YRAAL_WORLD_MAP) {
        SCRIPT_VARS_CLEAR_ALL();
    }
    g_ScenarioState.mode = 2;
}

/* func_801F7A00 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_ModeRun.inc.c"

/* func_801F7A3C */
MATCH void Scene_ModeIdle(void) {
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6C38[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
