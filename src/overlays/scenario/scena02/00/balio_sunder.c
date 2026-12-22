/* scena02: balio sunder. */
#include "scena02_00.h"

/* func_801FA548 */
MATCH void Scene_RunMcneilHeist(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            SND_SeqStop(0, 0);
            SND_BGMPlay(0x25, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_020, 1);
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Area_ScrollStartRoute(2);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] == 1) {
                Scene_SetupParty(5);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 6) {
                SND_SeqStop(0, 1);
                g_ScenarioState.sub_step = 4;
                g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0xE) {
                SND_XAStartStream(1, 1);
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
                g_ScriptVars[1]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            Scene_ShakeManorCamera(0xA);
            if (g_ScriptVars[0] == 0x14) {
                g_AreaCameraRefreshCount = 2;
                g_AreaCameraOffsetY      = 0;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScriptVars[0]          = 0x15;
                g_ScenarioState.sub_step = 0xF;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            }
            break;
        case 15:
            if (g_ScriptVars[0] == 0x19) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                UI_ModeSet(UI_MODE_LONG_WHITE_OUT);
                g_ScenarioState.sub_step = 0x10;
            }
            break;
        case 16:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVars[0]          = 0x1A;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x11;
            }
            break;
        case 17:
            if (g_ScriptVars[0] == 0x1B) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_LONG_WHITE_IN);
                g_ScenarioState.sub_step = 0x12;
                Game_BattleStartEncounter(0x1C0000, 0x5B0000, 0xC);
                g_ScriptVars[0] = 0x1C;
            }
            break;
        case 18:
            if (g_ScriptVars[0] == 0x1D) {
                Game_BattleStartScripted(BATTLE_ENC_AMALGAM);
                g_ScenarioState.sub_step = 0x13;
            }
            break;
        case 19:
            if (g_ScriptVars[0] == 0x23) {
                SND_SeqStop(0, 0);
                SND_SeqStop(0, 1);
                Scene_SetupParty(6);
                g_ScenarioState.sub_step = 0x14;
            }
            break;
        case 20:
            if (g_ScriptVars[0] == 0x2B) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0x15;
            }
            break;
        case 21:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x16;
            }
            break;
        case 22:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_041, 0x17);
            break;
        case 23:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0x18;
            SYS_SetFlag(g_SceneFlags, 0x36);
            Game_RequestAreaChange(AREA_ID_MCNEIL, 0x200000, 0x160000, AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            g_GamePrevSelection = 1;
            break;
        case 24:
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 0x19;
            break;
        case 25:
            if (g_ScriptVars[0] == 1) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0x1A;
            }
            break;
        case 26:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x1B;
            }
            break;
        case 27:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_056, 0x1C);
            break;
        case 28:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[2] = 6;
            g_ScenarioFlags ^= 1;
            g_ScenarioState.sub_step = 0x1D;
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, 0x530000, 0x230000, AREA_ENTRY_MAP_LOADING | FACING_LEFT);
            break;
        case 29:
            if (g_ScriptVars[0] == 6) {
                Char_RebuildPartyStats();
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* func_801FAA68 */
MATCH void Scene_RunFarmReturn(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 2) {
                SYS_SetFlag(g_SceneFlags, 0x1A);
                Scene_SetupParty(2);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 4) {
                g_ScriptVars[1] = 0;
                g_ScriptVars[3] = 0;
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 5:
            g_ScenarioState.sub_step = 6;
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            SND_SeqStop(0, 0);
            g_ScriptVars[2] = 1;
            Game_RequestAreaChange(AREA_ID_FARM, TO_COORD(6), TO_COORD(84), AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            break;
        case 6:
            if (g_ScriptVars[0] == 0x11) {
                SYS_SetFlag(g_SceneFlags, 0x1C);
                SYS_SetFlag(g_SceneFlags, 0x38);
                SYS_SetFlag(g_SceneFlags, 0x1B);
                g_ScenarioState.sub_step = 7;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                Game_ClearScriptActive();
            }
            break;
        case 7:
            if (g_GameArea.cell_type == 0) {
                SND_BGMPlay(16, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScriptVars[0] = 0;
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* func_801FAC54 */
MATCH void Scene_RunCabinAttack(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 10:
            g_ScenarioState.sub_step = 0xB;
            SYS_SetFlag(g_SceneFlags, 0x1D);
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BALIO_SUNDER, TO_COORD(0x20), TO_COORD(0x11),
                                   AREA_ENTRY_MAP_LOADING);
            break;
        case 11:
            UI_ModeSet(UI_MODE_SLOW_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScriptVars[0] = 1;
            Area_ScrollStartRoute(0);
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x4D0;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x2B0;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0xB4;
                g_ScenarioState.sub_step                                    = 0xD;
            }
            break;
        case 13:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x40;
                g_ScenarioState.sub_step                                    = 0xE;
            }
            break;
        case 14:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            g_GameFlags |= 8;
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 0xF;
            break;
        case 15:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            SND_SeqStop(0, 0);
            SND_BGMPlay(0xD, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 0x10;
            g_ScriptVars[0]          = 0x1E;
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BALIO_SUNDER, TO_COORD(0x22), TO_COORD(0x11),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GamePrevSelection = 0xD;
            break;
        case 16:
            if (g_ScriptVars[0] != 0x27) {
                break;
            }
            Game_BattleStartEncounter(TO_COORD(0x1E), TO_COORD(0x11), 0xD);
            Game_BattleStartScripted(BATTLE_ENC_BALIO_SUNDER_CAPTURE);
            g_ScenarioState.sub_step = 0x11;
            break;
        case 17:
            if (g_ScriptVars[0] != 0x3C) {
                break;
            }
            SCENARIO_RETURN_TO_START();
            g_ScriptVars[2] = 0;
            SYS_SetFlag(g_SceneFlags, 0x1E);
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_BUNYAN, TO_COORD(0x4F), TO_COORD(0x1A), AREA_ENTRY_MAP_LOADING);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 18:
        case 19:
        case 20:
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FB0E8 */
MATCH void Scene_ModeIdleSlot20(void) {
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6FD0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
