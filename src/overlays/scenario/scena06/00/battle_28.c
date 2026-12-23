/* scena06: battle 28. */
#include "scena06_00.h"

static void Scene_PlayLighthouseLines(void);

/* Step script: party lines, a field actor for Ryu in the party, then scripted battle 0x1C. */
/* func_801FB30C */
MATCH void Scene_RunLighthouseBoss(void) {
    u8 i;

    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SetupParty(3);
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_GARR) {
                    UI_MessageStartArea(MSG_SCENA06_018);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_MOMO) {
                    UI_MessageStartArea(MSG_SCENA06_017);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_NINA_YOUNG) {
                    UI_MessageStartArea(MSG_SCENA06_016);
                }
            }
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_YOUNG) {
                SELF_SET(&g_Game.members[0]);
                SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
                if (SELF(Actor)->param.actor_slot != GAME_NONE) {
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 6;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].area_slot    = 3;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].vx           = 0;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].selection =
                        g_PartySlotSelection[g_SaveData.party.order[PARTY_ORDER_FIELD][0]];
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].screen_x = SELF(Actor)->screen_x;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].screen_y = SELF(Actor)->screen_y;
                }
            }
            if (g_SaveData.party.order[PARTY_ORDER_FIELD][1] == CHAR_ID_RYU_YOUNG) {
                SELF_SET(&g_Game.members[1]);
                SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
                if (SELF(Actor)->param.actor_slot != GAME_NONE) {
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 6;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].area_slot    = 3;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].vx           = 0;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].selection =
                        g_PartySlotSelection[g_SaveData.party.order[PARTY_ORDER_FIELD][1]];
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].screen_x = SELF(Actor)->screen_x;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].screen_y = SELF(Actor)->screen_y;
                }
            }
            if (g_SaveData.party.order[PARTY_ORDER_FIELD][2] == CHAR_ID_RYU_YOUNG) {
                SELF_SET(&g_Game.members[2]);
                SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
                if (SELF(Actor)->param.actor_slot != GAME_NONE) {
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 6;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].area_slot    = 3;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].vx           = 0;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].selection =
                        g_PartySlotSelection[g_SaveData.party.order[PARTY_ORDER_FIELD][2]];
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].screen_x = SELF(Actor)->screen_x;
                    g_SpawnedActors[SELF(Actor)->param.actor_slot].screen_y = SELF(Actor)->screen_y;
                }
            }
            g_ScenarioState.sub_step = 5;
            g_ScriptVars[0]          = 5;
            break;
        case 5:
            if (g_ScriptVars[0] != 10) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 40);
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 10:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Scene_SeedRhapalaActor(0x93);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            Scene_PlayLighthouseLines();
            break;
        case 12:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Scene_SetupParty(4);
            g_ScenarioState.sub_step = 13;
            break;
        case 13:
            if (g_ScriptVars[0] != 15) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 41);
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 20:
            g_GameFlags |= 8;
            SND_SeqStop(0, 0);
            Scene_SetupParty(5);
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (g_ScriptVars[0] != 0x15) {
                break;
            }
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 22;
            break;
        case 22:
            if (g_ScriptVars[0] != 0x1A) {
                break;
            }
            Game_BattleStartEncounter(0x2E0000, 0x60000, 0x1C);
            g_ScenarioState.sub_step = 23;
            break;
        case 23:
            if (g_ScriptVars[0] != 0x1C) {
                break;
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_MOMO) {
                    UI_MessageStartArea(MSG_SCENA06_025);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_NINA_YOUNG) {
                    UI_MessageStartArea(MSG_SCENA06_024);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_GARR) {
                    UI_MessageStartArea(MSG_SCENA06_023);
                }
            }
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 30;
            break;
        case 30:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_BattleStartScripted(BATTLE_ENC_GAZER);
            g_ScenarioState.sub_step = 35;
            break;
        case 35:
            if (g_ScriptVars[0] != 30) {
                break;
            }
            g_GameFlags ^= 8;
            SYS_SetFlag(g_SceneFlags, 42);
            g_ScriptVars[1] = 0;
            g_ScriptVars[2] = 0;
            g_ScriptVars[3] = 0;
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* func_801FBC88 */
MATCH static void Scene_PlayLighthouseLines(void) {
    u8 i;

    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_GARR) {
            UI_MessageStartArea(MSG_SCENA06_022);
        }
    }
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_NINA_YOUNG) {
            UI_MessageStartArea(MSG_SCENA06_021);
        }
    }
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_MOMO) {
            UI_MessageStartArea(MSG_SCENA06_020);
        }
    }
    g_GameRequest            = GAME_REQUEST_MESSAGE;
    g_ScenarioState.sub_step = 0xC;
}

/* func_801FBD88 */
MATCH void Scene_RunBeaconLight(void) {
    SpawnedActor* actor;
    u8            slot;
    u8            i;

    switch (g_ScenarioState.sub_step) {
        case 0:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_026, 1);
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            SCRIPT_VARS_CLEAR_ALL();
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 5:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_027, 6);
            break;
        case 6:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                actor               = &g_SpawnedActors[slot];
                actor->header.flags = ACTOR_FLAG_IN_USE;
                actor->type         = 0x4B;
            }
            Scene_SetupParty(6);
            g_AreaSceneMode = 1;
            SYS_SetFlag(g_SaveData.scene_event_flags, 7);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (g_ScriptVars[0] != 0x29) {
                break;
            }
            UI_ModeSet(UI_MODE_LONG_WHITE_OUT);
            g_ScenarioState.sub_step = 10;
            break;
        case 10:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            UI_ModeSet(UI_MODE_LONG_WHITE_IN);
            Scene_SetupParty(7);
            Area_ScrollStartRoute(2);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScriptVars[0]          = 0x2A;
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_ScriptVars[0] != 0x2D) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x32E;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x50;
                g_ScenarioState.sub_step                                    = 13;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        case 13:
            if (g_SpawnedActors[g_ScriptVars[3]].header.flags != 0) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x28;
                g_ScenarioState.sub_step                                    = 14;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        case 14:
            if (g_SpawnedActors[g_ScriptVars[3]].header.flags != 0) {
                break;
            }
            g_ScriptVars[0]          = 0x2F;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 17;
            break;
        case 17:
            if (g_ScriptVars[0] != 0x35) {
                break;
            }
            SND_SeqStop(0, 2);
            SND_BGMPlay(0x5C, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 18;
            break;
        case 18:
            if (g_ScriptVars[0] != 0x42) {
                break;
            }
            SND_SeqFadeOut(0, 1, 4, 0x1E);
            SND_XAStartStream(2, 1);
            g_ScenarioState.sub_step = 19;
            break;
        case 19:
            if ((u8)SND_XAIsIdle() == 0) {
                break;
            }
            SND_BGMPlay(0x5C, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScriptVars[0]          = 0x43;
            g_ScenarioState.sub_step = 20;
            break;
        case 20:
            if (g_ScriptVars[0] != 0x47) {
                break;
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_GARR) {
                    UI_MessageStartArea(MSG_SCENA06_037);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_MOMO) {
                    UI_MessageStartArea(MSG_SCENA06_036);
                }
            }
            for (i = 0; i < 3; i++) {
                if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == CHAR_ID_NINA_YOUNG) {
                    UI_MessageStartArea(MSG_SCENA06_035);
                }
            }
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[0]          = 0x48;
            g_ScenarioState.sub_step = 22;
            break;
        case 22:
            if (g_ScriptVars[0] != 0x49) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x2C);
            Item_Add(ITEM_CATEGORY_ITEM, ITEM_FAERIE_TIARA, 1, 0);
            g_ScriptVars[1] = 0;
            g_ScriptVars[2] = 0;
            g_ScriptVars[3] = 0;
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 30:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_038, 1);
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F71F0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
