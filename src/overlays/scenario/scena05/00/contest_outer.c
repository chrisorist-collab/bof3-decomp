/* scena05: contest outer. */
#include "scena05_00.h"
#include "menu/save_data.h"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F8564 */
MATCH static void Scene_RunDumpBattle(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[2]          = 2;
            g_ScenarioState.sub_step = 1;
            Game_RequestAreaChange(AREA_ID_DUMP, TO_COORD(0x3E), TO_COORD(0x27),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 1:
            if (g_ScriptVars[0] == 3) {
                Area_ScrollStartRoute(0);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0xD) {
                Game_BattleStartEncounter(TO_COORD(0x3E), TO_COORD(0x20), 0x11);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0xF) {
                Game_BattleStartScripted(BATTLE_ENC_MUTANT);
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 0x14) {
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            if (g_ScriptVars[0] == 0x16) {
                g_ScriptVars[2]          = 3;
                g_ScenarioState.sub_step = 9;
                SYS_SetFlag(g_SceneFlags, 5);
                Game_RequestAreaChange(AREA_ID_DUMP, TO_COORD(0x85), TO_COORD(0xF),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                g_GamePrevSelection = 0x3B;
            }
            break;
        case 9:
            if (g_ScriptVars[0] == 8) {
                g_GameFlags |= 0x20;
                SYS_SetFlag(g_SceneFlags, 6);
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 5;
            }
            break;
        case 20:
            MESSAGE_START_WAIT(MSG_SCENA05_011);
            g_ScenarioState.sub_step = 0x15;
            break;
        case 21:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 5;
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F87C4 */
MATCH static void Scene_RunPecoBirth(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            break;
        case 1:
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA05_013, 3);
            break;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0]          = 0x1E;
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            g_ScenarioState.sub_step = 5;
            Scene_SetupParty(6);
            break;
        case 5:
            if (g_ScriptVars[0] == 0x23) {
                g_ScriptVars[2]          = 4;
                g_ScriptVars[1]          = 1;
                g_ScenarioState.sub_step = 6;
                Game_RequestAreaChange(AREA_ID_DUMP, TO_COORD(133), TO_COORD(16), AREA_ENTRY_MAP_LOADING | FACING_LEFT);
                g_GamePrevSelection = 0x3B;
            }
            break;
        case 6:
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 5;
            break;
        case 7:
            break;
        case 8:
            break;
        case 9:
            break;
        case 10:
            break;
        case 11:
            break;
        case 12:
            break;
        case 13:
            break;
        case 14:
            break;
        case 15:
            break;
        case 16:
            break;
        case 17:
            break;
        case 18:
            break;
        case 19:
            break;
        case 20:
            break;
        case 21:
            break;
        case 22:
            break;
        case 23:
            break;
        case 24:
            break;
        case 25:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA05_013, 0x1A);
            break;
        case 26:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 0x28;
                Area_ScrollStartRoute(1);
                g_ScenarioState.sub_step = 0x1B;
            }
            break;
        case 27:
            Scene_SetupParty(8);
            g_ScenarioState.sub_step = 0x1C;
            break;
        case 28: {
            u8* progress = &g_ScriptVars[0];

            if (*progress == 0x2C) {
                g_ScenarioState.sub_step = 0x1D;
                *progress                = 0x2D;
                SND_SeqStop(0, 2);
            }
            break;
        }
        case 29:
            if (g_ScriptVars[0] == 0x32) {
                SND_BGMPlay(0x39, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.sub_step = 0x1F;
            }
            break;
        case 30:
            break;
        case 31:
            if (g_ScriptVars[0] == 0x50) {
                SND_SeqStop(0, 1);
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0x20;
            }
            break;
        case 32:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SND_SeqPlay(0, 3, 0x64, 0x64);
            SCENARIO_MESSAGE_WAIT(MSG_SCENA05_019, 0x21);
            break;
        case 33:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SYS_SetFlag(g_SceneFlags, 8);
                Scene_RunScenario(0);
                g_ScenarioState.sub_step = 0x22;
                g_ScriptVars[0]          = 0x51;
            }
            break;
        case 34:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScriptVars[2]          = 5;
                g_ScenarioState.sub_step = 0x23;
                Game_RequestAreaChange(AREA_ID_DUMP, TO_COORD(133), TO_COORD(21), 0x89);
                g_GamePrevSelection = 0x38;
            }
            break;
        case 35:
            SYS_SetFlag(g_SceneFlags, 9);
            g_GameFlags ^= 0x20;
            Game_ClearScriptActive();
            SCRIPT_VARS_CLEAR_ALL();
            SCENARIO_RETURN_TO_START();
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F8B94 */
MATCH static void Scene_EndPlantReturn(void) {
    if (g_ScenarioState.sub_step == 0) {
        if (g_ScriptVars[0] == 0x18) {
            SYS_SetFlag(g_SceneFlags, 10);
            Game_ClearScriptActive();
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            SCENARIO_RETURN_TO_START();
        }
    }
}

/* func_801F8C1C */
MATCH static void Scene_ShowPlantWarning(void) {
    SCENE_SHOW_WARNING_STEP(MSG_SCENA05_038, 0);
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F8CAC */
MATCH static void Scene_RunPlantRest(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            SYS_SetFlag(g_SceneFlags, 0xB);
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            break;
        case 1:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                Char_RebuildPartyStats();
                g_ScenarioState.sub_step = 2;
                SND_SeqFadeOut(0, 0, 4, 0x1E);
            }
            break;
        case 2:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (SND_XAIsIdle()) {
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            g_ScenarioState.sub_step = 5;
            Game_RequestAreaChange(AREA_ID_PLANT, TO_COORD(0x44), TO_COORD(0x21), AREA_ENTRY_MAP_LOADING);
            SND_BGMPlay(0x10, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            break;
        case 5:
            g_ScenarioState.sub_step = 6;
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            break;
        case 6:
            if (g_ScriptVars[0] == 0x28) {
                g_ScenarioState.sub_step = 7;
                SYS_SetFlag(g_SceneFlags, 0xC);
                SYS_SetFlag(g_SceneFlags, 0xE);
                SYS_SetFlag(g_SceneFlags, 0xF);
                SYS_ClearFlag(g_SceneFlags, 0x3F);
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                Game_RequestAreaChange(AREA_ID_EYGNOCK_ROAD, TO_COORD(0x1E), TO_COORD(0x19), AREA_ENTRY_MAP_LOADING);
                g_GamePrevSelection = GAME_NONE;
            }
            break;
        case 7:
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F8EB0 */
MATCH static void Scene_RunContestTravel(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            SND_BGMPlay(1, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 0x5) {
                g_ScriptVars[0]          = 0x6;
                g_ScenarioState.sub_step = 2;
            }
            /* fallthrough */
        case 2:
            if (g_ScriptVars[0] == 0x8) {
                g_ScenarioState.sub_step = 3;
                SYS_SetFlag(g_SceneFlags, 0x10);
                Game_RequestAreaChange(AREA_ID_WYNDIA_WORLD_MAP, TO_COORD(60), TO_COORD(46),
                                       AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                g_GamePrevSelection = 1;
            }
            break;
        case 3:
            Area_ScrollStartRoute(3);
            g_ScenarioState.sub_step = 10;
            break;
        case 10:
            if (g_ScriptVars[0] == 0xC) {
                g_ScenarioState.sub_step = 11;
                g_ScriptVars[0]          = 0x14;
                SYS_SetFlag(g_SceneFlags, 0x11);
                g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
                Game_RequestAreaChange(AREA_ID_GENMEL, TO_COORD(8), TO_COORD(38),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_LEFT);
            }
            break;
        case 11:
            if (g_ScriptVars[0] == 0x1C) {
                Area_ScrollStartRoute(0);
                g_ScenarioState.sub_step = 12;
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 0x1D) {
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                SYS_SetFlag(g_SceneFlags, 0x12);
                switch (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) {
                    case 1:
                        g_ScriptVars[2] = 0;
                        SYS_SetFlag(g_SceneFlags, 0x13);
                        Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, TO_COORD(36), TO_COORD(173),
                                               AREA_ENTRY_MAP_LOADING | FACING_UP_LEFT);
                        g_GamePrevSelection = GAME_NONE;
                        break;
                    case 2:
                        g_ScriptVars[2] = 2;
                        SYS_SetFlag(g_SceneFlags, 0x13);
                        Game_ScenarioDispatch(3);
                        Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, TO_COORD(36), TO_COORD(173), FACING_RIGHT);
                        g_GamePrevSelection = GAME_NONE;
                        break;
                    case 6:
                        g_ScriptVars[2] = 3;
                        SYS_SetFlag(g_SceneFlags, 0x13);
                        Game_ScenarioDispatch(3);
                        Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, TO_COORD(36), TO_COORD(173), FACING_RIGHT);
                        g_GamePrevSelection = GAME_NONE;
                        break;
                }
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F9148 */
MATCH static void Scene_RunContestCheckin(void) {
    u8* step = &g_ScenarioState.sub_step;

    switch (*step) {
        case 0:
            if (*g_ScriptVars == 0x23) {
                *step = 1;
            }
            break;
        case 1:
            if (*g_ScriptVars == 0x23) {
                *step = 4;
                SYS_SetFlag(g_SceneFlags, 24);
                if (SYS_TestFlag(g_SceneFlags, 23) == 0) {
                    g_ScriptVars[2] = 4;
                    Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, 0x270000, 0xAD0000, FACING_RIGHT);
                    g_GamePrevSelection = GAME_NONE;
                }
                if (SYS_TestFlag(g_SceneFlags, 22) == 0) {
                    g_ScriptVars[2] = 1;
                    Game_RequestAreaChange(AREA_ID_CONTEST_OUTER, 0x270000, 0xAD0000,
                                           AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                    g_GamePrevSelection = GAME_NONE;
                }
            }
            break;
        case 4:
            if (*g_ScriptVars == 3) {
                SYS_SetFlag(g_SceneFlags, 25);
                SYS_SetFlag(g_SceneFlags, 20);
                SYS_SetFlag(g_SceneFlags, 26);
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                Game_ClearScriptActive();
                *step                = 0;
                g_ScenarioState.step = 0;
            }
            break;
    }
}

/* func_801F92EC */
MATCH static void Scene_ShowGorgeWarning(void) {
    SCENE_SHOW_WARNING_STEP(MSG_SCENA05_000, 0);
}

/* func_801F937C */
MATCH static void Scene_ModeIdleSlot12(void) {
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D78[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* D_801FD5DC */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_InitContestChapter, Scene_ModeEnterArea,
                                                            Scene_ModeRun};
/* D_801FD5E8 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {
    Scene_ModeIdle,         Scene_RunCafeVisit,         Scene_ModeIdleSlot2,
    Scene_ModeIdleSlot3,    Scene_RunDumpBattle,        Scene_RunPecoBirth,
    Scene_EndPlantReturn,   Scene_ShowPlantWarning,     Scene_RunPlantRest,
    Scene_RunContestTravel, Scene_RunContestCheckin,    Scene_ShowGorgeWarning,
    Scene_ModeIdleSlot12,   Scene_SwapArenaPartner,     Scene_PromptArenaEntry,
    Scene_ModeIdleSlot15,   Scene_ContestFirstFightRun, Scene_EmitaiFightRun,
    Scene_RunGarrMatch,     Scene_ShowGarrPrompt,       Scene_RunContestEnding,
    Scene_RunArenaPan,      Scene_ShowArenaClosed};
