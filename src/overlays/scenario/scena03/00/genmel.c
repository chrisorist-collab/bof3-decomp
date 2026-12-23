/* scena03: genmel. */
#include "scena03_00.h"
#include "menu/save_data.h"

/* func_801FA34C */
MATCH void Scene_RunGenmelArrival(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_UIMessageState.request != 0x12) {
                break;
            }
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0;
            g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            break;
        case 2:
            if (g_ScriptVars[0] != 8) {
                break;
            }
            g_ScenarioState.timer    = 10;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScenarioState.timer == 0) {
                g_GameFlags |= 0x80;
                Game_RequestAreaChange(AREA_ID_WYNDIA_WORLD_MAP, TO_COORD(40), TO_COORD(34),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                g_GameRequestType        = UI_MODE_FADE_IN;
                g_GameEntryMode          = GAME_NONE;
                g_ScenarioState.sub_step = 4;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 4:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            g_GameFlags &= ~0x80;
            Game_RequestAreaChange(AREA_ID_GENMEL, TO_COORD(41), TO_COORD(37), FACING_DOWN);
            g_GameRequestType        = 0xFE;
            g_GameEntryMode          = UI_MODE_FADE_OUT;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            Game_SetScriptActive();
            Party_BattlersHide();
            SCENARIO_MESSAGE_WAIT(MSG_SCENA03_010, 6);
            break;
        case 6:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.timer    = 60;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (g_ScenarioState.timer == 0) {
                Area_ScrollStartRoute(1);
                g_ScenarioState.sub_step = 8;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 8:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2EC;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x376;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x80;
            }
            g_ScenarioState.timer    = 60;
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                Game_RequestAreaChange(AREA_ID_GENMEL, TO_COORD(11), TO_COORD(97), FACING_DOWN);
                g_GameRequestType        = 0xFE;
                g_ScenarioState.sub_step = 10;
            }
            break;
        case 10:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            Party_BattlersShow();
            SCENARIO_MESSAGE_WAIT(MSG_SCENA03_011, 11);
            break;
        case 11:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            Scene_RunScenario(1);
            Scene_SetupParty(3);
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_ScriptVars[0] != 5) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x1B8;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0xB4;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x60;
            }
            g_ScenarioState.sub_step = 13;
            break;
        case 13:
            if (g_ScriptVars[0] != 6) {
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
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x60;
            }
            g_ScenarioState.sub_step = 14;
            break;
        case 14:
            if (g_ScriptVars[0] != 0x15) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x19);
            Game_RequestAreaChange(AREA_ID_GENMEL, TO_COORD(23), TO_COORD(54),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            g_ScenarioState.sub_step = 15;
            break;
        case 15:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x1A);
            g_ScenarioState.sub_step = 0;
            Game_ClearScriptActive();
            break;
        case 16:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_UIMessageState.request != 0x1F) {
                break;
            }
            g_ScenarioState.sub_step = 17;
            break;
        case 17:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            break;
    }
}

/* func_801FABA8 */
MATCH void Scene_RunBoumoreClimb(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 0;
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 60;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                Game_RequestAreaChange(AREA_ID_MOUNT_BOUMORE_FIRST, TO_COORD(6), TO_COORD(38), AREA_ENTRY_MAP_LOADING);
                g_ScenarioState.sub_step = 3;
                g_ScenarioState.flags_01 |= 1;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 10) {
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 4:
            if (g_GameRequest == GAME_REQUEST_MESSAGE && g_UIMessageState.request == 0xC) {
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[1]          = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            }
            break;
        case 6:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                g_ScriptVars[0] = 1;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 5) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 60;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                SND_XAStartStream(0, 1);
                Char_RebuildPartyStats();
                g_ScenarioState.sub_step = 10;
            }
            break;
        case 10:
            if ((u8)SND_XAIsIdle() != 0) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.flags_01 &= 0xFE;
                Area_BundleRunOpcodes();
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 11;
            }
            break;
        case 11:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVars[0]          = 6;
                g_ScenarioState.sub_step = 12;
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 8) {
                g_GameFlags |= 0x80;
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 13:
            if (g_GameRequest == GAME_REQUEST_MESSAGE && g_UIMessageState.request == 0x11) {
                g_ScenarioState.sub_step = 14;
            }
            break;
        case 14:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            }
            break;
        case 15:
            Scene_SetupParty(2);
            g_ScenarioState.sub_step = 16;
            break;
        case 16:
            if (g_ScriptVars[0] == 1) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 17;
            }
            break;
        case 17:
            Game_RequestAreaChange(AREA_ID_MOUNT_BOUMORE_FIRST, TO_COORD_HALF(6), TO_COORD(35),
                                   AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            g_GameRequestType        = GAME_NONE;
            g_GameEntryMode          = GAME_NONE;
            g_ScenarioState.sub_step = 18;
            break;
        case 18:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.timer    = 60;
            g_ScenarioState.sub_step = 19;
            break;
        case 19:
            if (g_ScenarioState.timer != 0) {
                if (g_ScenarioState.timer == 50) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                }
                if (g_ScenarioState.timer == 10) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                }
                g_ScenarioState.timer--;
            } else {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 20;
            }
            break;
        case 20:
            g_AreaScrollTargetX = TO_COORD_HALF(5);
            g_AreaScrollTargetY = TO_COORD_HALF(11);
            Area_InitMapRenderer();
            g_ScenarioState.timer    = 10;
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 22;
                g_ScriptVars[0]++;
            }
            break;
        case 22:
            if (g_ScriptVars[0] == 4) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 23;
            }
            break;
        case 23:
            g_AreaScrollTargetX = TO_COORD_HALF(6);
            g_AreaScrollTargetY = TO_COORD(35);
            Area_InitMapRenderer();
            g_ScenarioState.timer    = 10;
            g_ScenarioState.sub_step = 24;
            break;
        case 24:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 25;
                g_ScriptVars[0]++;
            }
            break;
        case 25:
            if (g_ScriptVars[0] == 9) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 26;
            }
            break;
        case 26:
            g_AreaScrollTargetX = TO_COORD(6);
            g_AreaScrollTargetY = TO_COORD(9);
            Area_InitMapRenderer();
            g_ScenarioState.sub_step = 27;
            break;
        case 27:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 28;
                g_ScriptVars[0]++;
            }
            break;
        case 28:
            if (g_ScriptVars[0] == 0xD) {
                Game_ClearScriptActive();
                g_GameArea.cell_type = 3;
                SYS_SetFlag(g_SceneFlags, 0x1C);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6DE0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
