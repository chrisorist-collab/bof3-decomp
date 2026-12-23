/* scena05: garr fight. */
#include "scena05_00.h"
#include "menu/save_data.h"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FBDBC */
MATCH void Scene_RunGarrMatch(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if ((g_UIMessageState.flags & 2) == 0) {
                break;
            }
            if (g_ScriptVars[0] == 1) {
                g_ScenarioState.sub_step = 1;
            } else {
                Game_ClearScriptActive();
                g_ScriptVars[0] = 0;
                Scene_ClearScriptState(&g_ScenarioState.sub_step);
            }
            break;
        case 1:
            g_ScriptVars[0]          = 2;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 3;
            SYS_SetFlag(g_SceneFlags, 0x2D);
            Game_RequestAreaChange(AREA_ID_CONTEST_GARR_FIGHT, TO_COORD(32), TO_COORD(10),
                                   AREA_ENTRY_MAP_LOADING | 0x08 | FACING_DOWN_LEFT);
            g_GamePrevSelection = 0x4F;
            break;
        case 3:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            g_ScenarioState.sub_step = 4;
            SYS_SetFlag(g_SceneFlags, 0x2E);
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 1:
                    Game_RequestAreaChange(AREA_ID_CONTEST_GARR_FIGHT, TO_COORD(129), TO_COORD(7),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                    g_GamePrevSelection = GAME_NONE;
                    break;
                case 2:
                    Game_RequestAreaChange(AREA_ID_CONTEST_GARR_FIGHT, TO_COORD(129), TO_COORD(7),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                    g_GamePrevSelection = GAME_NONE;
                    break;
            }
            break;
        case 4:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 1:
                    Game_ScenarioDispatch(0);
                    break;
                case 2:
                    Game_ScenarioDispatch(1);
                    Game_ScenarioDispatch(3);
                    break;
            }
            g_ScriptVars[2]          = 1;
            g_ScenarioState.sub_step = 7;
            Game_RequestAreaChange(AREA_ID_CONTEST_GARR_FIGHT, TO_COORD(198), TO_COORD(15) + COORD_HALF,
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 7:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
            SND_BGMPlay(0x66, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 10;
            break;
        case 10:
            if (g_ScriptVars[0] != 0xB) {
                break;
            }
            Game_BattleStartEncounter(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed, 0x16);
            Game_BattleStartScripted(BATTLE_ENC_CONTEST_GARR);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScriptVars[0] != 0xC) {
                break;
            }
            Scene_SetupParty(3);
            SND_BGMPlay(0x6A, BGM_CUE_LEVEL_DEFAULT, 0x10);
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_ScriptVars[0] != 0x14) {
                break;
            }
            g_ScenarioState.sub_step = 13;
            SYS_SetFlag(g_SceneFlags, 0x2F);
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            break;
        case 13:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 14;
            break;
        case 14:
            switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                case 1:
                    g_ScenarioState.sub_step = 15;
                    Scene_RunScenario(1);
                    Scene_RunScenario(2);
                    Game_RequestAreaChange(AREA_ID_CONTEST_GARR_FIGHT, TO_COORD(129), TO_COORD(11),
                                           AREA_ENTRY_MAP_LOADING | FACING_UP);
                    break;
                case 2:
                    g_ScenarioState.sub_step = 15;
                    Scene_RunScenario(1);
                    Scene_RunScenario(3);
                    Game_RequestAreaChange(AREA_ID_CONTEST_GARR_FIGHT, TO_COORD(129), TO_COORD(11),
                                           AREA_ENTRY_MAP_LOADING);
                    break;
            }
            break;
        case 15:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 16;
            break;
        case 16:
            if (g_ScriptVars[0] != 8) {
                break;
            }
            Char_RebuildPartyStats();
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            SYS_SetFlag(g_SceneFlags, 0x3D);
            Game_ClearScriptActive();
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FC2F0 */
MATCH void Scene_ShowGarrPrompt(void) {
    SCENE_SHOW_WARNING_STEP(MSG_SCENA05_132, 0);
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F73D8[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
