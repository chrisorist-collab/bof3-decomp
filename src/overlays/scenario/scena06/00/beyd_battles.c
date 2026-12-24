/* scena06: beyd battles. */
#include "scena06_00.h"

/* func_801F9DF4 */
MATCH void Scene_RunBeydSparring(void) {
    PartyMember member;
    u8          i;
    u8          j;

    switch (g_ScenarioState.sub_step) {
        case 0:
            Char_RebuildPartyStats();
            Area_ScrollStartRoute(1);
            for (i = 0; i < PARTY_SLOT_COUNT - 1; i++) {
                for (j = i + 1; j < PARTY_SLOT_COUNT; j++) {
                    if (g_Game.members[i].chr.character_id > g_Game.members[j].chr.character_id) {
                        member            = g_Game.members[i];
                        g_Game.members[i] = g_Game.members[j];
                        g_Game.members[j] = member;
                    }
                }
            }
            for (i = 0; i < g_PartySize; i++) {
                g_SceneSavedBattleOrder[i] = g_SaveData.party.order[PARTY_ORDER_BATTLE][i];
            }
            g_SceneSavedPartySize                         = g_PartySize;
            g_SaveData.party.order[PARTY_ORDER_BATTLE][1] = FORMATION_SLOT_EMPTY;
            g_SaveData.party.order[PARTY_ORDER_BATTLE][2] = FORMATION_SLOT_EMPTY;
            g_SaveData.party.order[PARTY_ORDER_BATTLE][0] = 0;
            g_Game.party_size                             = 1;
            g_ScenarioState.sub_step                      = 1;
            break;
        case 1:
            Game_BattleStartEncounter(TO_COORD(25), TO_COORD(65), 25);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            Game_BattleStartScripted(BATTLE_ENC_BEYD_TRAINING_1);
            g_ScenarioState.sub_step = 3;
            break;
        case 4:
            Char_RebuildPartyStats();
            g_ScriptVars[2]          = 2;
            g_ScenarioState.sub_step = 5;
            Game_RequestAreaChange(AREA_ID_BEYD_TRAINING, TO_COORD(25), TO_COORD(60),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            break;
        case 5:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            Game_ClearScriptActive();
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
        case 10:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Scene_SetupParty(6);
            Area_ScrollStartRoute(2);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            Game_BattleStartEncounter(TO_COORD(25), TO_COORD(65), 26);
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            Game_BattleStartScripted(BATTLE_ENC_BEYD_TRAINING_2);
            g_ScenarioState.sub_step = 13;
            break;
        case 13:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            g_ScriptVars[2]          = 2;
            g_ScenarioState.sub_step = 14;
            Game_RequestAreaChange(AREA_ID_BEYD_TRAINING, TO_COORD(25), TO_COORD(60),
                                   AREA_ENTRY_MAP_LOADING | FACING_LEFT);
            break;
        case 14:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            g_GameRequest            = GAME_REQUEST_ABILITY_MENU;
            g_MenuBateMode           = 1;
            g_ScenarioState.sub_step = 15;
            break;
        case 15:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_ScenarioState.sub_step = 16;
            break;
        case 16:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_035, 17);
            break;
        case 17:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 18;
            Char_RebuildPartyStats();
            g_ScenarioState.flags_01 ^= 0x01;
            SYS_SetFlag(g_SceneFlags, 28);
            Game_RequestAreaChange(AREA_ID_RHAPALA_WORLD_MAP, TO_COORD(49), TO_COORD(45), FACING_DOWN_RIGHT);
            break;
        case 18:
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 20: {
            /* FAKE: retail reads the request byte through a register. */
            u8* state;

            state = &g_GameRequest;
            if (*state == GAME_REQUEST_MESSAGE) {
                break;
            }
            *state                   = GAME_REQUEST_SHOP;
            g_ScenarioState.sub_step = 21;
            break;
        }
        case 21:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_ScenarioState.sub_step = 22;
            break;
        case 22:
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 30: {
            /* FAKE: retail reads the request byte through a register. */
            u8* state;

            state = &g_GameRequest;
            if (*state == GAME_REQUEST_MESSAGE) {
                break;
            }
            *state                   = GAME_REQUEST_ABILITY_MENU;
            g_MenuBateMode           = 0;
            g_ScenarioState.sub_step = 31;
            break;
        }
        case 31:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_ScenarioState.sub_step = 32;
            break;
        case 32:
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 40:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 41;
            Char_RebuildPartyStats();
            g_ScenarioState.flags_01 ^= 0x01;
            Game_RequestAreaChange(AREA_ID_RHAPALA_WORLD_MAP, TO_COORD(49), TO_COORD(45), FACING_DOWN_RIGHT);
            break;
        case 41:
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* func_801FA3D0 */
MATCH void Scene_RunZigDuel(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0]          = 1;
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0]          = 1;
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 1:
        case 3:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            g_ScenarioState.sub_step = 5;
            SYS_SetFlag(g_SceneFlags, 29);
            g_ScriptVars[2] = 4;
            g_ScenarioState.flags_01 |= 0x01;
            Game_RequestAreaChange(AREA_ID_BEYD_TRAINING, TO_COORD(24), TO_COORD(61),
                                   AREA_ENTRY_MAP_LOADING | 0x08 | FACING_UP);
            g_GamePrevSelection = 0x3C;
            break;
        case 5:
            if (g_ScriptVars[0] != 0xF) {
                break;
            }
            Game_BattleStartScripted(BATTLE_ENC_BEYD_ZIG_DUEL);
            g_ScenarioState.sub_step = 6;
            break;
        case 7:
            Scene_SetupParty(14);
            g_ScenarioState.sub_step = 10;
            SYS_SetFlag(g_SceneFlags, 31);
            Game_RequestAreaChange(AREA_ID_BEYD_TRAINING, TO_COORD(24), TO_COORD(60),
                                   AREA_ENTRY_MAP_LOADING | 0x08 | FACING_UP_RIGHT);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 10:
            if (g_ScriptVars[0] != 0x14) {
                break;
            }
            Char_RebuildPartyStats();
            g_ScriptVars[2]          = 2;
            g_ScenarioState.sub_step = 6;
            g_ScenarioState.flags_01 ^= 0x01;
            Game_RequestAreaChange(AREA_ID_RHAPALA_WORLD_MAP, TO_COORD(49), TO_COORD(45), FACING_DOWN_RIGHT);
            break;
        case 15:
            Scene_SetupParty(11);
            g_ScenarioState.sub_step = 16;
            break;
        case 16:
            if (g_ScriptVars[0] != 0x14) {
                break;
            }
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            SYS_SetFlag(g_SceneFlags, 32);
            g_ScenarioState.sub_step = 17;
            break;
        case 17:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_043, 18);
            break;
        case 18:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Char_RebuildPartyStats();
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 6;
                SYS_ClearFlag(g_SceneFlags, 29);
                g_ScenarioState.flags_01 ^= 0x01;
                Game_RequestAreaChange(AREA_ID_RHAPALA_WORLD_MAP, TO_COORD(49), TO_COORD(45), FACING_DOWN_RIGHT);
            }
            break;
        case 20:
            Scene_SetupParty(13);
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            SYS_SetFlag(g_SceneFlags, 32);
            g_ScenarioState.sub_step = 22;
            break;
        case 22:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_041, 23);
            break;
        case 23:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Char_RebuildPartyStats();
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 6;
                SYS_ClearFlag(g_SceneFlags, 29);
                g_ScenarioState.flags_01 ^= 0x01;
                Game_RequestAreaChange(AREA_ID_RHAPALA_WORLD_MAP, TO_COORD(49), TO_COORD(45), FACING_DOWN_RIGHT);
            }
            break;
    }
}

/* func_801FA760 */
MATCH void Scene_RunBeydReward(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 1;
                Scene_SetupParty(7);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 0x08) {
                SND_BGMPause(0x42);
                SND_XAStartStream(2, 1);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (SND_XAIsIdle() != 0) {
                SND_BGMResume(0x42);
                g_ScriptVars[0]          = 9;
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0x0A) {
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 5:
            Scene_SetupParty(8);
            SYS_SetFlag(g_SceneFlags, 0x24);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] == 0x17) {
                Game_ClearScriptActive();
                Scene_ClearScriptState(&g_ScenarioState.sub_step);
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F7040[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
