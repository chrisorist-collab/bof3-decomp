/* scena01: cedar woods house. */
#include "scena01_00.h"

#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FA844 */
MATCH void Scene_RunNueHunt(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
            break;
        case 1:
            UI_MessageStartArea(1);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
                g_ScriptVars[0]          = 0;
                g_GameFlags ^= GAME_FLAG_SCRIPT_ACTIVE;
            }
            break;
        case 3:
            if (COORD_INT(g_Game.members[0].pos.y) == 0xD) {
                if (COORD_INT(g_Game.members[0].pos.x) == 0x5B) {
                    g_ScenarioState.sub_step = 4;
                    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
                }
                if (COORD_INT(g_Game.members[0].pos.x) == 0x5C) {
                    g_ScenarioState.sub_step = 4;
                    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
                }
                if (COORD_INT(g_Game.members[0].pos.x) == 0x5D) {
                    g_ScenarioState.sub_step = 4;
                    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
                }
                if (COORD_INT(g_Game.members[0].pos.x) == 0x5E) {
                    g_ScenarioState.sub_step = 4;
                    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
                }
            }
            break;
        case 4:
            UI_MessageStartArea(2);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Area_CellSetCode(0x51, 0x1F, 0);
                Area_CellSetCode(0x52, 0x1F, 0);
                Area_CellSetCode(0x51, 0x20, 0);
                Area_CellSetCode(0x52, 0x20, 0);
                g_ScenarioState.sub_step = 6;
                g_GameFlags ^= GAME_FLAG_SCRIPT_ACTIVE;
                SYS_SetFlag(g_SceneFlags, 0xC);
            }
            break;
        case 6:
        case 7:
            break;
        case 8:
            if (g_ScriptVars[0] == 7) {
                Area_CellSetCode(0x51, 0x1F, 0xC0);
                Area_CellSetCode(0x52, 0x1F, 0xC0);
                Area_CellSetCode(0x51, 0x20, 0xA1);
                Area_CellSetCode(0x52, 0x20, 0xA1);
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (COORD_INT(g_Game.members[0].pos.x) == 0x41 && COORD_INT(g_Game.members[0].pos.y) == 9) {
                g_ScenarioState.sub_step = 0xB;
            }
            break;
        case 10:
            break;
        case 11:
            if (g_ScriptVars[0] == 0x1E) {
                Scene_SetupParty(2);
                g_ScenarioState.sub_step = 0xC;
                SYS_SetFlag(g_SceneFlags, 0xF);
            }
            if (g_ScriptVars[0] == 0x32) {
                Scene_SetupParty(4);
                g_ScenarioState.sub_step = 0xE;
                SYS_SetFlag(g_SceneFlags, 0xF);
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 0x21) {
                Scene_SetupParty(3);
                Area_ScrollStartRoute(1);
                g_ScenarioState.sub_step = 0xD;
            }
            break;
        case 13:
            if (g_AreaCameraMoving == 0) {
                if (g_ScriptVars[0] == 0x22) {
                    g_ScenarioState.sub_step = 0xF;
                    Area_CellSetCode(4, 7, 0xC0);
                    Area_CellSetCode(4, 8, 0xC0);
                    Area_CellSetCode(3, 7, 0xA1);
                    Area_CellSetCode(3, 8, 0xA1);
                    Game_ClearScriptActive();
                }
            }
            break;
        case 14:
            if (g_ScriptVars[0] == 0x35) {
                g_ScenarioState.sub_step = 0x11;
                Area_CellSetCode(4, 7, 0xC0);
                Area_CellSetCode(4, 8, 0xC0);
                Area_CellSetCode(3, 7, 0xA1);
                Area_CellSetCode(3, 8, 0xA1);
                Game_ClearScriptActive();
            }
            break;
        case 15:
        case 16:
            break;
        case 17:
            if (SYS_TestFlag(g_SceneFlags, 0x12)) {
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 18:
            UI_MessageStartArea(0xC);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x13;
            break;
        case 19:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 0x14;
            }
            break;
        case 20:
            if (g_ScriptVars[0] == 0x3C) {
                SYS_SetFlag(g_SceneFlags, 0x10);
                Scene_SetupParty(5);
                g_ScenarioState.sub_step = 0x15;
            }
            if (g_ScriptVars[0] == 0x46) {
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0x11;
            }
            break;
        case 21:
            g_ScenarioState.sub_step = 0x16;
            break;
        case 22:
            g_ScenarioState.sub_step = 0x17;
            break;
        case 23:
            if (g_ScriptVars[0] == 0x45) {
                g_ScenarioState.sub_step = 0x18;
                Game_RequestAreaChange(AREA_ID_NUE_CAVE, 0x540000, 0x70000, AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
            }
            break;
        case 24:
            if (g_ScriptVars[0] == 4) {
                if (SYS_TestFlag(g_SceneFlags, 0x1D) == 0) {
                    g_ScenarioState.sub_step = 0x19;
                    SYS_SetFlag(g_SceneFlags, 0x1D);
                    Game_RequestAreaChange(AREA_ID_NUE_CAVE, 0x3D0000, 0x470000, AREA_ENTRY_MAP_LOADING | FACING_LEFT);
                } else {
                    g_ScenarioState.sub_step = 0x19;
                    Game_RequestAreaChange(AREA_ID_NUE_CAVE, 0x3D0000, 0x470000, 0x8E);
                }
            }
            break;
        case 25:
            if (g_ScriptVars[0] == 9) {
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0x1A;
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            }
            break;
        case 26:
            if (COORD_INT(g_Game.members[0].pos.y) < 0x2B) {
                if (COORD_INT(g_Game.members[0].pos.x) == 0x3D) {
                    g_ScenarioState.sub_step = 0x1E;
                    SND_SEQueueVolume(0x1206, 0x50, 0x50);
                    Game_SetScriptActive();
                }
                if (COORD_INT(g_Game.members[0].pos.x) == 0x3E) {
                    g_ScenarioState.sub_step = 0x1E;
                    SND_SEQueueVolume(0x1206, 0x50, 0x50);
                    Game_SetScriptActive();
                }
                if (COORD_INT(g_Game.members[0].pos.x) == 0x3F) {
                    g_ScenarioState.sub_step = 0x1E;
                    SND_SEQueueVolume(0x1206, 0x50, 0x50);
                    Game_SetScriptActive();
                }
            }
            if ((g_Game.members[0].pos.y.fixed == TO_COORD(72) || g_Game.members[0].pos.y.fixed == TO_COORD_HALF(72)) &&
                (u32)(g_Game.members[0].pos.x.fixed - TO_COORD(62)) <= TO_COORD_HALF(1)) {
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0xA;
                Game_SetScriptActive();
                Game_RequestAreaChange(AREA_ID_NUE_CAVE, 0x540000, 0xA0000, 0x8C);
            }
            break;
        case 27:
            if (g_GameArea.cell_type == 4) {
                g_ScenarioState.sub_step = 0x1A;
            }
            break;
        case 28:
        case 29:
            break;
        case 30:
            g_ScriptVars[0] = 0x64;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
            g_ScriptVars[0] = 0x65;
            Scene_SetupParty(9);
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 0x1F;
            break;
        case 31:
            if (g_ScriptVars[0] == 0x66) {
                SND_SeqStop(0, 0);
                SND_BGMPlay(0x19, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.sub_step = 0x20;
            }
            break;
        case 32:
            g_ScenarioState.sub_step = 0x21;
            break;
        case 33:
            g_ScenarioState.sub_step = 0x22;
            break;
        case 34:
            g_ScenarioState.sub_step = 0x23;
            break;
        case 35:
            if (g_ScriptVars[0] == 0x68) {
                Game_BattleStartEncounter(0x3F0000, 0x320000, 3);
                g_ScenarioState.sub_step = 0x24;
            }
            break;
        case 36:
            if (g_ScriptVars[0] == 0x6C) {
                Game_BattleStartScripted(BATTLE_ENC_NUE_CAVE);
                g_ScenarioState.sub_step = 0x25;
            }
            break;
        case 37:
            if (g_ScriptVars[0] == 0x6D) {
                SYS_SetFlag(g_SceneFlags, 0x12);
                SYS_ClearFlag(g_SceneFlags, 0x3F);
                Scene_SetupParty(0xA);
                g_ScenarioState.sub_step = 0x26;
            }
            break;
        case 38:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
            g_ScriptVars[0]          = 0x6E;
            g_ScenarioState.sub_step = 0x27;
            break;
        case 39:
            if (g_ScriptVars[0] == 0x78) {
                g_GameFlags |= 0x20;
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0x2D;
                g_ScriptVars[1]          = 0;
                g_ScenarioState.step     = 9;
            }
            break;
        case 40:
            g_ScenarioState.sub_step = 0x29;
            Game_RequestAreaChange(AREA_ID_NUE_CAVE, 0x2A0000, 0x490000, 0x8D);
            break;
        case 41:
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0x2D;
            g_ScenarioState.step     = 9;
            break;
        case 42:
        case 43:
        case 44:
            break;
        case 45:
            if (g_Game.members[0].pos.y.fixed == TO_COORD(72) || g_Game.members[0].pos.y.fixed == TO_COORD_HALF(72)) {
                if ((u32)(g_Game.members[0].pos.x.fixed - TO_COORD(62)) <= TO_COORD_HALF(1)) {
                    g_ScenarioState.sub_step = 0;
                    g_ScenarioState.step     = 0xA;
                    Game_SetScriptActive();
                    Game_RequestAreaChange(AREA_ID_NUE_CAVE, 0x540000, 0xA0000, 0x8C);
                }
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FB218 */
MATCH void Scene_RunNueExit(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[0] = 0xA;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA01_024, 1);
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 2;
            break;
        case 2: {
            u8* vars;

            vars = g_ScriptVars;
            if (vars[0] == 0x14) {
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0x1B;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScenarioState.step     = 9;
            } else {
                g_ScenarioState.sub_step = 3;
                SYS_ClearFlag(g_SceneFlags, 0x10);
                vars[0] = 0xB;
            }
            break;
        }
        case 3:
            Scene_SetupParty(8);
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[0] == 0x14) {
                g_ScenarioState.sub_step = 0xC;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
                g_ScriptVars[2] = 5;
                if (SYS_TestFlag(g_SceneFlags, 0x12) == 0) {
                    g_ScenarioState.sub_step = 0xC;
                    g_ScriptVars[2]          = 6;
                    Game_RequestAreaChange(AREA_ID_MOUNT_GLAUS, TO_COORD(0xF), TO_COORD(0x28),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                } else if (SYS_TestFlag(g_SceneFlags, 0x14) == 0) {
                    g_ScriptVars[2]          = 6;
                    g_ScenarioState.sub_step = 0x1E;
                    Game_RequestAreaChange(AREA_ID_MOUNT_GLAUS, TO_COORD(0xF), TO_COORD(0x28),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                } else {
                    g_ScriptVars[2]          = 6;
                    g_ScenarioState.sub_step = 0x14;
                    Game_RequestAreaChange(AREA_ID_MOUNT_GLAUS, TO_COORD(0xF), TO_COORD(0x28),
                                           AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                }
            }
            break;
        case 12:
            Area_ScrollStartRoute(3);
            g_ScenarioState.sub_step = 0xD;
            break;
        case 13:
            if (g_ScriptVars[0] == 0xA) {
                Game_ClearScriptActive();
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 20:
            Area_ScrollStartRoute(6);
            g_ScenarioState.sub_step = 0x15;
            break;
        case 21:
            if (g_ScriptVars[0] == 8) {
                Area_ScrollStartRoute(4);
                g_ScenarioState.sub_step = 0x19;
            }
            break;
        case 25:
            if (g_ScriptVars[0] == 0xD) {
                g_GameFlags ^= 0x80;
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                SCENARIO_RETURN_TO_START();
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x30), TO_COORD(1), FACING_UP_LEFT);
                g_GamePrevSelection = GAME_NONE;
            }
            break;
        case 30:
            Area_ScrollStartRoute(3);
            g_ScenarioState.sub_step = 0x1F;
            break;
        case 31:
            if (g_ScriptVars[0] == 0xA) {
                g_ScriptVars[1] = 0;
                g_ScriptVars[2] = 0;
                SCENARIO_RETURN_TO_START();
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x30), TO_COORD(1), FACING_UP_LEFT);
                g_GamePrevSelection = GAME_NONE;
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FB5BC */
MATCH void Scene_RunMcneilArrival(void) {
    u8  slot;
    u8  v;
    u8* step;

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            SYS_SetFlag(g_SceneFlags, 0x19);
            Game_RequestAreaChange(AREA_ID_MCNEIL_BEFORE_NUE, TO_COORD(2), TO_COORD(0x14), AREA_ENTRY_MAP_LOADING);
            break;
        case 1:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) == GAME_NONE) {
                break;
            }
            g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x31E;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
            g_ScenarioState.sub_step                                    = 3;
            break;
        case 3:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) == GAME_NONE) {
                break;
            }
            g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
            g_ScenarioState.sub_step                                    = 4;
            break;
        case 4:
            if (g_ScriptVars[0] != 0x12) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x1A);
            Game_ClearScriptActive();
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            SCENARIO_RETURN_TO_START();
            break;
        case 10:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA01_032, 11);
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                SCENARIO_RETURN_TO_START();
            }
            break;
        case 15:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SetupParty(1);
                g_ScenarioState.sub_step = 0x10;
            }
            break;
        case 16:
            if (g_ScriptVars[0] == 0x19) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 0x11;
            }
            break;
        case 17:
            g_ScriptVars[2]          = 0;
            g_ScenarioState.sub_step = 0x12;
            SYS_SetFlag(g_SceneFlags, 0x1B);
            Game_RequestAreaChange(AREA_ID_FARM_BEFORE_NUE, TO_COORD(0xF), TO_COORD(0x1F), AREA_ENTRY_MAP_LOADING);
            break;
        case 18:
            step                     = &g_ScriptVars[3];
            g_AreaCameraRefreshCount = 2;
            g_AreaCameraOffsetZ -= 0x40;
            v     = *step + 1;
            *step = v;
            if (v < 0x2E) {
                break;
            }
            g_AreaCameraOffsetZ      = 0;
            g_AreaCameraRefreshCount = 2;
            *step                    = 0;
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            g_ScriptVars[0]          = 2;
            g_ScenarioState.sub_step = 0x13;
            break;
        case 19:
            if (g_ScriptVars[0] != 0x19) {
                break;
            }
            if (g_AreaCameraMoving != 0) {
                break;
            }
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            SYS_SetFlag(g_SceneFlags, 0x1C);
            g_GameFlags ^= 0x60;
            Game_ClearScriptActive();
            SCRIPT_VARS_CLEAR_EXCEPT_CHOICE();
            SCENARIO_RETURN_TO_START();
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FBB1C */
MATCH void Scene_RunCabinMorning(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[2]          = 1;
            g_ScenarioState.sub_step = 1;
            g_GameFlags ^= 0x20;
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x30), TO_COORD(1), FACING_UP_LEFT);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 1:
            g_ScriptVars[0] = 1;
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] == 2) {
                UI_ModeSet(UI_MODE_LONG_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SND_BGMPlay(8, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_ScriptVars[0] == 5) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0xE3;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x40;
                    g_ScenarioState.sub_step                                    = 5;
                }
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 6) {
                if (Camera_TurnX(-0x50, -2) == 0) {
                    g_ScenarioState.sub_step = 6;
                }
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 8) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            g_ScriptVars[0] = 9;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA01_004, 8);
            break;
        case 8:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[2]          = 2;
            g_ScenarioState.sub_step = 9;
            SYS_SetFlag(g_SceneFlags, 0x15);
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x54), TO_COORD(0x25),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
        case 9:
            if (g_ScriptVars[0] == 0x14) {
                g_ScriptVars[2]          = 3;
                g_ScenarioState.sub_step = 0xA;
                SYS_SetFlag(g_SceneFlags, 0x16);
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE, TO_COORD(0x10), TO_COORD(0xD),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            }
            break;
        case 10:
            Game_ClearScriptActive();
            Char_RebuildPartyStats();
            SCRIPT_VARS_CLEAR_ALL();
            SCENARIO_RETURN_TO_START();
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F7060[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
