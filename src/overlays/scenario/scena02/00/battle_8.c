/* scena02: battle 8. */
#include "scena02_00.h"
#include "menu/save_data.h"

#include "shared/Actor_SeedPartySlot.inc.c"

/* Runs the scene script one step per frame, keyed on g_ScenarioState.step. */
/* func_801F8740 */
MATCH void Scene_RunCourtyardGate(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] == 3) {
                Area_ScrollStartRoute(4);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 8) {
                Game_BattleStartEncounter(TO_COORD(7), TO_COORD(0xE), 0xE);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0xB) {
                Game_BattleStartScripted(BATTLE_ENC_ROCKY);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0xC) {
                g_ScriptVars[2] = 1;
                Scene_SetupParty(0x12);
                g_ScenarioState.sub_step = 4;
                SYS_SetFlag(g_SceneFlags, 7);
                SYS_SetFlag(g_SceneFlags, 0x3E);
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_COURTYARD, TO_COORD(0x34), TO_COORD(8),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                g_GamePrevSelection = 0x1F;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0x31) {
                SYS_SetFlag(g_SceneFlags, 0xC);
                SYS_ClearFlag(g_SceneFlags, 0x2C);
                SYS_ClearFlag(g_SceneFlags, 0x2B);
                Game_ClearScriptActive();
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 1) {
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 8;
                g_ScenarioState.step     = 8;
            }
            break;
        case 6:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA02_154, 7);
            break;
        case 7:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 8;
                g_ScenarioState.step     = 8;
            }
            break;
        case 8:
            if (g_SaveData.party.order[PARTY_ORDER_FIELD][0] == CHAR_ID_RYU_YOUNG) {
                if (!SYS_TestFlag(g_SceneFlags, 9) && (u32)((u16)COORD_INT(g_Game.members[0].pos.x) - 4) < 2 &&
                    COORD_INT(g_Game.members[0].pos.y) < 5 && g_Game.members[0].script_record == 0x42 &&
                    g_Game.members[0].facing == FACING_UP) {
                    Game_SetScriptActive();
                    g_ScriptVars[3] = 1;
                    SYS_SetFlag(g_SceneFlags, 9);
                    g_ScenarioState.sub_step = 9;
                }
                if (!SYS_TestFlag(g_SceneFlags, 0xA) && (u32)((u16)COORD_INT(g_Game.members[0].pos.x) - 8) < 2 &&
                    COORD_INT(g_Game.members[0].pos.y) < 9 && g_Game.members[0].script_record == 0x42 &&
                    g_Game.members[0].facing == FACING_UP) {
                    Game_SetScriptActive();
                    g_ScriptVars[3] = 5;
                    SYS_SetFlag(g_SceneFlags, 0xA);
                    g_ScenarioState.sub_step = 10;
                }
                if (!SYS_TestFlag(g_SceneFlags, 0xB) && (u32)((u16)COORD_INT(g_Game.members[0].pos.x) - 0xC) < 2 &&
                    COORD_INT(g_Game.members[0].pos.y) < 5 && g_Game.members[0].script_record == 0x42 &&
                    g_Game.members[0].facing == FACING_UP) {
                    Game_SetScriptActive();
                    g_ScriptVars[3] = 10;
                    SYS_SetFlag(g_SceneFlags, 0xB);
                    g_ScenarioState.sub_step = 11;
                }
            }
            if (g_ScriptVars[2] == 3) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 0x35);
                SYS_SetFlag(g_SceneFlags, 0x3E);
                SYS_ClearFlag(g_SceneFlags, 0x34);
                SYS_ClearFlag(g_SceneFlags, 0x2B);
                SYS_ClearFlag(g_SceneFlags, 0x2C);
                g_ScriptVars[0] = 0;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                g_ScriptVars[3] = 0;
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 9:
            if (g_ScriptVars[3] == 2) {
                Scene_StepCourtyardSwitch();
            }
            break;
        case 10:
            if (g_ScriptVars[3] == 6) {
                Scene_StepCourtyardSwitch();
            }
            break;
        case 11:
            if (g_ScriptVars[3] == 0xB) {
                Scene_StepCourtyardSwitch();
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F8C78 */
MATCH void Scene_RunManorEntry(void) {
    u8  slot;
    u8* actor_slot_address;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (!SYS_TestFlag(g_SceneFlags, 0x35)) {
                SND_SeqStop(0, 1);
            }
            SND_SeqStop(0, 0);
            Scene_SetupParty(0x18);
            Area_ScrollStartRoute(5);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x2C6;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x10;
                g_ScenarioState.sub_step                                    = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] != 0xA2) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x1FE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x10;
                g_ScenarioState.sub_step                                    = 3;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        case 3:
            actor_slot_address = &g_ScriptVars[3];
            if (g_SpawnedActors[*actor_slot_address].header.flags != 0) {
                break;
            }
            *actor_slot_address = 0;
            Scene_SetupParty(10);
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_ScriptVars[0] != 0x63) {
                break;
            }
            g_GameFlags |= 8;
            SND_BGMPlay(0x20, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 5;
            g_GameFlags |= 0x80;
            break;
        case 5:
            if (g_ScriptVars[0] != 0x71) {
                break;
            }
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] != 0x7E) {
                break;
            }
            g_ScriptVars[2] = 0;
            g_GameFlags ^= 8;
            Game_ScenarioDispatch(0);
            g_ScenarioState.sub_step = 7;
            g_GameFlags ^= 0x80;
            Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(0x22), TO_COORD(0x26), AREA_ENTRY_MAP_LOADING);
            break;
        case 7:
            SYS_SetFlag(g_SceneFlags, 0x3F);
            Game_ClearScriptActive();
            g_ScriptVars[2]          = 1;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801F9134 */
MATCH void Scene_RunHallAmbush(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Game_SetScriptActive();
            Scene_SetupParty(3);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 1) {
                g_ScriptVars[2]          = 4;
                g_ScenarioState.sub_step = 3;
                g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
                Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR, TO_COORD(64), TO_COORD(27), 0x94);
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 9) {
                SYS_SetFlag(g_SceneFlags, 0xF);
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
                Game_ClearScriptActive();
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 5:
            Scene_SetupParty(4);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] == 1) {
                Area_ScrollStartRoute(0);
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 2) {
                Game_BattleStartEncounter(0x200000, 0x260000, 8);
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            if (g_ScriptVars[0] == 0x10) {
                Game_BattleStartScripted(BATTLE_ENC_TORAST);
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (g_ScriptVars[0] == 0x11) {
                Scene_SetupParty(0x12);
                g_ScenarioState.sub_step = 10;
            }
            break;
        case 10:
            if (g_ScriptVars[0] == 0x14) {
                SYS_SetFlag(g_SceneFlags, 0x10);
                Game_ClearScriptActive();
                SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
                SCENARIO_RETURN_TO_START();
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6DA0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
