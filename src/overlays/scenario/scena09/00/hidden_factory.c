/* scena09: hidden factory. */
#include "scena09_00.h"
#include "menu/save_data.h"

/* func_801F9498 */
MATCH void Scene_RunFactoryConsoles(void) {
    u8* game_state_index;
    u8* script_vars;

    switch (g_ScenarioState.sub_step) {
        case 0:
            UI_MessageStartArea(0xA);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 2:
            UI_MessageStartArea(0xB);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 1;
            break;
        case 3:
            UI_MessageStartArea(0xD);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 1;
            break;
        case 5:
            UI_MessageStartArea(0xC);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 1;
            break;
        case 6:
            UI_MessageStartArea(0xF);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 1;
            break;
        case 7:
            UI_MessageStartArea(0x2B);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                if (g_ScriptVars[0] == 0xA) {
                    g_ScenarioState.sub_step = 9;
                } else if (g_ScriptVars[0] == 0x14) {
                    g_ScenarioState.sub_step = 0xA;
                }
            }
            break;
        case 9:
            g_ScriptVars[0] = 0;
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 10:
            SYS_SetFlag(g_SceneFlags, 0x11);
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 20:
            Scene_SetupParty(3);
            g_ScenarioState.sub_step = 0x15;
            break;
        case 21:
            if (g_ScriptVars[0] == 1) {
                g_ScenarioState.sub_step = 0x16;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ENTRANCE, 0x38000, 0x158000,
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            }
            break;
        case 22:
            if (g_ScriptVars[0] == 2) {
                g_ScenarioState.sub_step = 0x17;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ENTRANCE, 0x560000, 0x2E0000,
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            }
            break;
        case 23:
            if (g_ScriptVars[0] == 0xF) {
                g_ScenarioState.sub_step = 0x18;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ENTRANCE, 0x38000, 0x150000,
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
            }
            break;
        case 24:
            g_AreaSceneMode = 1;
            SYS_SetFlag(g_SceneFlags, 0xC);
            g_ScenarioState.sub_step = 0x19;
            break;
        case 25:
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0x1A;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ENTRANCE, 0x560000, 0x2E0000,
                                       AREA_ENTRY_MAP_LOADING | FACING_LEFT);
            }
            break;
        case 26:
            if (g_ScriptVars[0] == 4) {
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 30:
            Scene_SetupParty(8);
            g_ScenarioState.sub_step = 0x1F;
            break;
        case 31:
            if (g_ScriptVars[0] == 1) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 0x20;
            }
            break;
        case 32:
            if (g_UIWindowEffectBusy == 0) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x21;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ROOMS, 0x70000, 0x118000,
                                       AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            }
            break;
        case 33:
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x3B2;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x38C;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 4;
                g_ScenarioState.sub_step                                    = 0x22;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        case 34:
            if (g_SpawnedActors[g_ScriptVars[3]].header.flags == 0) {
                g_ScriptVars[3] = 0;
                g_ScriptVars[0] = 1;
                UI_ModeSet(UI_MODE_SLOW_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 0x23;
            }
            break;
        case 35:
            if (g_UIWindowEffectBusy == 0) {
                g_AreaSceneMode = 2;
                SYS_SetFlag(g_SceneFlags, 0xD);
                g_ScenarioState.sub_step = 0x24;
            }
            break;
        case 36:
            if (g_ScriptVars[0] == 2) {
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0x25;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ENTRANCE, 0x560000, 0x2B0000, 0x89);
            }
            break;
        case 37:
            if (g_ScriptVars[0] == 9) {
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 40:
            Scene_SetupParty(0xA);
            g_ScenarioState.sub_step = 0x29;
            break;
        case 41:
            if (g_ScriptVars[0] == 1) {
                UI_ModeSet(UI_MODE_SLOW_FADE_OUT);
                g_ScenarioState.sub_step = 0x2A;
            }
            break;
        case 42:
            if (g_UIWindowEffectBusy == 0) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x2B;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ROOMS, 0x88000, 0x78000,
                                       AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            }
            break;
        case 43:
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x31E;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 4;
                g_ScenarioState.sub_step                                    = 0x2C;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        case 44:
            if (g_SpawnedActors[g_ScriptVars[3]].header.flags == 0) {
                g_ScriptVars[3] = 0;
                g_ScriptVars[0] = 1;
                UI_ModeSet(UI_MODE_SLOW_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 0x2D;
            }
            break;
        case 45:
            if (g_UIWindowEffectBusy == 0) {
                g_AreaSceneMode = 3;
                SYS_SetFlag(g_SceneFlags, 0xF);
                g_ScenarioState.sub_step = 0x2E;
            }
            break;
        case 46:
            if (g_ScriptVars[0] == 2) {
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0x2F;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ENTRANCE, 0x530000, 0x300000, 0x8B);
            }
            break;
        case 47:
            if (g_ScriptVars[0] == 8) {
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 50:
            UI_MessageStartArea(0x2B);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x33;
            break;
        case 51:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                if (g_ScriptVars[0] == 0xA) {
                    Scene_SetupParty(0xC);
                    g_ScenarioState.sub_step = 0x34;
                } else if (g_ScriptVars[0] == 0x14) {
                    g_ScenarioState.sub_step = 0x35;
                }
            }
            break;
        case 52:
            if (g_ScriptVars[0] == 1) {
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 53:
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 0x36;
            break;
        case 54:
            if (g_UIWindowEffectBusy == 0) {
                g_ScriptVars[0]          = 1;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x37;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ROOMS, 0x78000, 0x38000,
                                       AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            }
            break;
        case 55:
            UI_ModeSet(UI_MODE_SLOW_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x38;
            break;
        case 56:
            if (g_UIWindowEffectBusy == 0) {
                g_AreaSceneMode = 4;
                SYS_SetFlag(g_SceneFlags, 0x11);
                SYS_SetFlag(g_SceneFlags, 0x1D);
                g_ScenarioState.sub_step = 0x39;
            }
            break;
        case 57:
            if (g_ScriptVars[0] == 2) {
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0x3A;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ENTRANCE, 0x530000, 0x290000, 0x8D);
            }
            break;
        case 58:
            if (g_ScriptVars[0] == 7) {
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 100:
            game_state_index = &g_GameRequest;
            if (*game_state_index != GAME_REQUEST_MESSAGE) {
                UI_MessageStartArea(0x1B);
                *game_state_index        = GAME_REQUEST_MESSAGE;
                g_ScenarioState.sub_step = 0x65;
            }
            break;
        case 101:
            script_vars = g_ScriptVars;
            if (script_vars[0] == 0x64) {
                script_vars[0]           = 0;
                g_ScenarioState.sub_step = 0x66;
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                Char_RebuildPartyStats();
                SND_SeqFadeOut(0, 0, 4, 0x1E);
            } else if (script_vars[0] == 0x65) {
                script_vars[0] = 0;
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 102:
            SND_XAStartStream(0, 1);
            g_ScenarioState.sub_step = 0x67;
            break;
        case 103:
            if (g_UIWindowEffectBusy == 0) {
                g_AreaDrawFlags = 0;
                if (SND_XAIsIdle()) {
                    g_ScenarioState.sub_step = 0x68;
                }
            }
            break;
        case 104:
            UI_ModeSet(UI_MODE_LONG_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x69;
            break;
        case 105:
            if (g_UIWindowEffectBusy == 0) {
                SND_BGMPlay(0x61, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
    }
}

/* func_801FA08C */
MATCH void Scene_RunFactoryRooms(void) {
    u8* step = &g_ScenarioState.sub_step;

    switch (*step) {
        case 0:
            if (g_Game.members[2].u.field.mode.unsigned_value != 2) {
                Scene_SetupParty(0);
                *step = 1;
            }
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SYS_SetFlag(g_SceneFlags, 0x13);
                Game_ClearScriptActive();
                *step                = 0;
                g_ScenarioState.step = 0;
            }
            break;
        case 5:
            if (!(g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_MENU]) && g_GameRequest == GAME_REQUEST_IDLE) {
                *g_ScriptVars = 0;
                *step         = 6;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ROOMS, 0x490000, 0x188000,
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 6:
            if (*g_ScriptVars == 1 && g_GameRequest != GAME_REQUEST_MESSAGE) {
                *g_ScriptVars = 0;
                Game_ClearScriptActive();
                *step                = 0;
                g_ScenarioState.step = 0;
            }
            break;
    }
}

/* func_801FA1F0 */
MATCH void Scene_RunFactorySlug(void) {
    Actor* work;
    u8     i;
    s32    x;
    s32    y;

    switch (g_ScenarioState.sub_step) {
        case 0:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA09_035, 0xA);
            break;
        case 1:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA09_036, 0xA);
            break;
        case 2:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA09_037, 0xA);
            break;
        case 3:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA09_038, 0xA);
            break;
        case 4:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA09_039, 0xA);
            break;
        case 5:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA09_033, 0xA);
            break;
        case 6:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA09_034, 0xA);
            break;
        case 10:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 15:
            Scene_SetupParty(0);
            g_ScenarioState.sub_step = 0x10;
            break;
        case 16:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x12);
            Game_ClearScriptActive();
            g_ScriptVars[1] = 0;
            g_ScriptVars[2] = 0;
            g_ScriptVars[3] = 0;
            SCENARIO_RETURN_TO_START();
            break;
        case 20:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
            g_AreaSceneMode = 3;
            Scene_SetupParty(2);
            g_ScenarioState.sub_step = 0x15;
            break;
        case 21:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
        case 25:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA09_044, 0xA);
            break;
        case 30:
            g_ScenarioState.sub_step = 0x1F;
            Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_HUGE_SLUG, TO_COORD(9) + COORD_HALF,
                                   TO_COORD(52) + COORD_HALF, AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            break;
        case 31:
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
            g_AreaSceneMode          = 3;
            g_ScenarioState.sub_step = 0x20;
            break;
        case 32:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            Game_BattleStartEncounter(TO_COORD(17) + COORD_HALF, TO_COORD(52) + COORD_HALF, 0x35);
            g_ScriptVars[0]          = 2;
            g_ScenarioState.sub_step = 0x21;
            break;
        case 33:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            for (i = 0; i < PARTY_SLOT_COUNT; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] != CHAR_ID_RYU_ADULT) {
                    continue;
                }
                SELF_SET((Actor*)&g_Game.members[i]);
                SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
                if (SELF(Actor)->param.actor_slot == GAME_NONE) {
                    continue;
                }
                g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 6;
                g_SpawnedActors[SELF(Actor)->param.actor_slot].area_slot    = 2;
                work                                                        = SELF(Actor);
                g_SpawnedActors[work->param.actor_slot].vx                  = 0;
                g_SpawnedActors[work->param.actor_slot].selection           = 0x24;
                g_SpawnedActors[work->param.actor_slot].screen_x            = work->screen_x;
                g_SpawnedActors[work->param.actor_slot].screen_y            = work->screen_y;
                g_ScriptVars[0]                                             = 4;
            }
            g_ScenarioState.sub_step = 0x22;
            break;
        case 34:
            if (g_ScriptVars[0] != 6) {
                break;
            }
            for (i = 0; i < PARTY_SLOT_COUNT; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_GARR) {
                    UI_MessageStartArea(MSG_SCENA09_048);
                }
            }
            for (i = 0; i < PARTY_SLOT_COUNT; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_REI) {
                    UI_MessageStartArea(MSG_SCENA09_047);
                }
            }
            for (i = 0; i < PARTY_SLOT_COUNT; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_NINA_ADULT) {
                    UI_MessageStartArea(MSG_SCENA09_046);
                }
            }
            for (i = 0; i < PARTY_SLOT_COUNT; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_MOMO) {
                    UI_MessageStartArea(MSG_SCENA09_045);
                }
            }
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x23;
            break;
        case 35:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            g_AreaSceneMode = 0;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
            g_ScenarioState.sub_step = 0x24;
            break;
        case 36:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            g_ScriptVars[0] = 0;
            Game_BattleStartEncounter(TO_COORD(13) + COORD_HALF, TO_COORD(52) + COORD_HALF, 0x35);
            Game_BattleStartScripted(BATTLE_ENC_HUGE_SLUG);
            g_ScenarioState.sub_step = 0x25;
            break;
        case 38:
            x                        = g_Game.members[0].pos.x.fixed;
            y                        = g_Game.members[0].pos.y.fixed;
            g_AreaCameraSpeed        = 0x20;
            g_ScenarioState.sub_step = 0x27;
            g_AreaScrollTargetX      = x;
            g_AreaScrollTargetY      = y;
            break;
        case 39:
            if (g_AreaCameraMoving) {
                break;
            }
            Scene_SetupParty(4);
            g_ScenarioState.sub_step = 0x28;
            break;
        case 40:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x17);
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            Game_ClearScriptActive();
            SCENARIO_RETURN_TO_START();
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6FA8[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
