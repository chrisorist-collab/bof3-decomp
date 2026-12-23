/* scena11: scenario triggers. */
#include "scena11_00.h"

/* func_801F9184 */
MATCH void Scene_RunMarinerVoyage(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            SYS_SetFlag(g_SceneFlags, 0xE);
            Game_RequestAreaChange(AREA_ID_LEGENDARY_MARINER_HUT, 0x240000, 0x250000, AREA_ENTRY_MAP_LOADING);
            break;

        case 1: {
            u8 object_index;

            Area_ScrollStartRoute(0);
            g_AreaCameraRefreshCount = 2;
            g_AreaCameraOffsetZHalf -= 0x500;

            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;

            if (object_index != 0xFF) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x1A2;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngleY;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 4;
                g_ScenarioState.sub_step                                    = 2;
            }
            break;
        }

        case 2:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 3;
            break;

        case 3: {
            u8 object_index;

            g_AreaScrollTargetX = 0x220000;
            g_AreaScrollTargetY = 0x230000;
            g_AreaCameraSpeed   = 4;

            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;

            if (object_index != 0xFF) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x31;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngleY;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].vx             = 0;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0xFF;
                g_ScenarioState.sub_step                                    = 4;
            }
            break;
        }

        case 4:
            if (g_AreaCameraMoving != 0) {
                break;
            }
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 6;
            break;

        case 6: {
            u8 object_index;

            if (g_ScriptVars[0] != 4) {
                break;
            }

            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;

            if (object_index != 0xFF) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2EC;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngleY;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x0A;
                g_ScenarioState.sub_step                                    = 7;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        }

        case 7: {
            u8* claimed;

            claimed = &g_ScriptVars[3];
            if (g_SpawnedActors[*claimed].header.flags == 0) {
                g_ScriptVars[0]          = 5;
                *claimed                 = 0;
                g_ScenarioState.sub_step = 8;
            }
        }
            /* Falls into the sub-state 8 body. */
        case 8: {
            u8 object_index;

            if (g_ScriptVars[0] != 0xA) {
                break;
            }

            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;

            if (object_index != 0xFF) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngleY;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x0A;
                g_ScenarioState.sub_step                                    = 9;
            }
            break;
        }

        case 9:
            if (g_ScriptVars[0] != 0x14) {
                break;
            }
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 0xA;
            break;

        case 10:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0xB;
            break;

        case 11:
            UI_MessageStartArea(MSG_SCENA11_004);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0xC;
            break;

        case 12:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0xD;
            g_ScriptVars[0]          = 0;
            g_ScriptVars[2]          = 1;
            Game_RequestAreaChange(AREA_ID_LEGENDARY_MARINER_HUT, 0x490000, 0x90000,
                                   AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;

        case 13: {
            u8* progress;

            progress = &g_ScriptVars[0];
            if (*progress != 0x14) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 1;
            g_ScenarioState.sub_step = 0xE;
            Game_RequestAreaChange(AREA_ID_BOAT_FROM_JUNK_TOWN, 0x530000, 0x1B0000,
                                   AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            break;
        }

        case 14: {
            u8 object_index;

            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            Area_ScrollStartRoute(1);
            g_AreaCameraRefreshCount = 2;
            g_AreaCameraOffsetZHalf -= 0x780;

            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;

            if (object_index != 0xFF) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x3C8;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngleY;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x258;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 4;
                g_ScenarioState.sub_step                                    = 0xF;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }

            Area_CellSetPalette(0x53, 0x1B);

            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;

            if (object_index != 0xFF) {
                g_SpawnedActors[object_index].header.flags               = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type        = 0x18;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.mode = 0x5F;
            }

            g_AreaSceneMode = 0x23;
            break;
        }

        case 15: {
            u8* claimed;

            claimed = &g_ScriptVars[3];
            if (g_SpawnedActors[*claimed].header.flags != 0) {
                break;
            }
            *claimed = 0;
            UI_MessageStartArea(MSG_SCENA11_026);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x10;
            break;
        }

        case 16:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 0x11;
            break;

        case 17:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScriptVars[0]          = 1;
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0x12;
            break;

        case 18: {
            u8 object_index;

            if (g_ScriptVars[0] != 2) {
                break;
            }

            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;

            if (object_index != 0xFF) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x31;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x370;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngleY;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x258;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].vx             = 0x580;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x3C;
                g_ScenarioState.sub_step                                    = 0x13;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        }

        case 19: {
            u8* claimed;

            claimed = &g_ScriptVars[3];
            if (g_SpawnedActors[*claimed].header.flags != 0) {
                break;
            }
            g_ScriptVars[0]          = 3;
            *claimed                 = 0;
            g_ScenarioState.sub_step = 0x14;
            break;
        }

        case 20: {
            u8 object_index;

            if (g_ScriptVars[0] != 4) {
                break;
            }

            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;

            if (object_index != 0xFF) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x256;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngleY;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0xE2;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x3C;
                g_ScenarioState.sub_step                                    = 0x15;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        }

        case 21: {
            u8 object_index;

            if (g_ScriptVars[0] != 6) {
                break;
            }
            if (g_SpawnedActors[g_ScriptVars[3]].header.flags != 0) {
                break;
            }
            g_ScriptVars[3] = 0;

            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;

            if (object_index != 0xFF) {
                g_SpawnedActors[object_index].header.flags                  = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x31;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x386;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngleY;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0xE2;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].vx             = 0;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x3C;
                g_ScenarioState.sub_step                                    = 0x16;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        }

        case 22: {
            u8* claimed;

            claimed = &g_ScriptVars[3];
            if (g_SpawnedActors[*claimed].header.flags != 0) {
                break;
            }
            g_ScriptVars[0]          = 7;
            *claimed                 = 0;
            g_ScenarioState.sub_step = 0x1B;
            break;
        }

        case 27: {
            u8* progress;

            progress = &g_ScriptVars[0];
            if (*progress != 0x16) {
                break;
            }
            *progress                = 0;
            g_ScriptVars[2]          = 2;
            g_ScriptVars[1]          = 0;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0x1D;
            SYS_SetFlag(g_SceneFlags, 0xF);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
            Game_RequestAreaChange(AREA_ID_BOAT_FROM_JUNK_TOWN, 0x50000, 0x460000,
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            break;
        }

        case 29: {
            u8* progress;

            progress = &g_ScriptVars[0];
            if (*progress != 1) {
                break;
            }
            *progress                = 2;
            g_ScenarioState.sub_step = 0x1F;
            break;
        }

        case 31: {
            u8* progress;

            progress = &g_ScriptVars[0];
            if (*progress != 3) {
                break;
            }
            *progress                = 4;
            g_ScenarioState.sub_step = 0x21;
            break;
        }

        case 33: {
            u8* progress;

            progress = &g_ScriptVars[0];
            if (*progress != 0x0A) {
                break;
            }
            *progress                = 0;
            g_ScenarioState.sub_step = 0x22;
            SYS_SetFlag(g_SceneFlags, 0x10);
            Game_RequestAreaChange(AREA_ID_ZIG_BOAT, 0x200000, 0x2F0000, AREA_ENTRY_MAP_LOADING | FACING_LEFT);
            break;
        }

        case 34:
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 0x23;
            break;

        case 35:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            UI_ModeSet(UI_MODE_SLOW_FADE_OUT);
            g_ScenarioState.sub_step = 0x24;
            break;

        case 36:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScriptVars[2]          = 2;
            g_ScriptVars[0]          = 0;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0x25;
            break;

        case 37:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0x26;
            SYS_SetFlag(g_SceneFlags, 0x11);
            Game_RequestAreaChange(AREA_ID_ZIG_BOAT, 0x50000, 0x5D0000, 0x88);
            break;

        case 38:
            Area_ScrollStartRoute(2);
            g_ScenarioState.sub_step = 0x27;
            break;

        case 39: {
            u8* progress;

            progress = &g_ScriptVars[0];
            if (*progress != 0x15) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x12);
            Game_ClearScriptActive();
            *progress                = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        }
    }
}

/* func_801FA3A4 */
MATCH void Scene_RunVoyageEnd(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 1;
                Scene_SetupParty(9);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 7) {
                SYS_SetFlag(g_SceneFlags, 0x13);
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 2:
        case 3:
        case 4:
            break;
        case 5:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 1;
                Scene_SetupParty(10);
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 6) {
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 0xF) {
                UI_ModeSet(UI_MODE_SLOW_FADE_OUT);
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            if (g_UIWindowEffectBusy == 0) {
                g_AreaDrawFlags = 0;
                SCENARIO_MESSAGE_WAIT(MSG_SCENA11_063, 9);
            }
            break;
        case 9:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
                Scene_RequestChapterAdvance();
                g_ScriptVars[2] = 2;
                g_GameFlags ^= 0x16;
                Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, 0x290000, 0x330000, FACING_LEFT);
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801FA5F8 */
MATCH void Scene_ActorIdleSlot0(void) {
}

/* func_801FA600 */
MATCH void Scene_BeginBoatArrival(void) {
    if (SYS_TestFlag(g_SceneFlags, 5) == 0) {
        Game_SetScriptActive();
        g_ScriptVars[1]          = 0;
        g_ScriptVars[2]          = 0;
        g_ScriptVars[3]          = 0;
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 2;
        SYS_SetFlag(g_SceneFlags, 5U);
    }
}

/* func_801FA674 */
MATCH void Scene_ShisuIngredientsBegin(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 3;
}

/* func_801FA6C0 */
MATCH void Scene_CafeBegin(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 5;
}

/* func_801FA70C */
MATCH void Scene_CheckShisuItems(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0xa;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 3;
}

/* func_801FA75C */
MATCH void Scene_BeginParchShisu(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 6;
}

/* func_801FA7A8 */
MATCH void Scene_BeginIdleWait(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 7;
}

/* func_801FA7F4 */
MATCH void Scene_BeginVoyageTalk(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 9;
}

/* func_801FA840 */
MATCH void Scene_BeginVoyageEnd(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 5;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 9;
}

/* func_801FA890 */
MATCH void Scene_StartHarborEvent(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x14;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 0xa;
}

/* func_801FA8E0 */
MATCH void Scene_StartDeckEvent(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x14;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 0xb;
}

/* func_801FA930 */
MATCH void Scene_ResetDeckEvent(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 2;
    g_ScriptVars[0]          = 0;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 11;
}

/* func_801FA988 */
MATCH void Scene_StartSeaEvent(void) {
    Game_SetScriptActive();
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 14;
}

/* func_801FA9D4 */
MATCH void Scene_ResumeSeaEvent(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x1e;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 0xe;
}

/* func_801FAA24 */
MATCH void Scene_RetryCafeGame(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x28;
    g_ScriptVars[1]          = 0;
    g_ScriptVars[2]          = 0;
    g_ScriptVars[3]          = 0;
    g_ScenarioState.step     = 5;
}

/* func_801FAA74 */
MATCH s8 Scene_Scenario11TestArriveTrigger(s32 y, s32 unused) {
    if (g_GameArea.area_id == AREA_ID_STEEL_BEACH_MAP) {
        if (SYS_TestFlag(g_SceneFlags, 0) == 0) {
            if (y <= TO_COORD(22)) {
                if (((g_Game.members[0].facing - 6) < 2U) || (g_Game.members[0].facing == FACING_UP_LEFT)) {
                    Game_SetScriptActive();
                    g_ScenarioState.sub_step = 0;
                    g_ScenarioState.step     = 1;
                    return 1;
                }
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 0x32;
                g_ScenarioState.step     = 1;
                return 1;
            }
            return 0;
        }
        if (y <= TO_COORD(22)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x3C;
            g_ScenarioState.step     = 1;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* func_801FAB64 */
MATCH s8 Scene_CheckNever(s32 x, s32 y) {
    return 0;
}

/* func_801FAB6C */
MATCH s8 Scene_Scenario11TestCellTrigger(s32 x, s32 y) {
    return -1;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinAdultNinaMomo.inc.c"

#include "overlays/scenario/shared/Scene_JoinAdultNina.inc.c"

#include "overlays/scenario/shared/Scene_JoinMomo.inc.c"

/* func_801FAC48 */
MATCH void Scene_JoinAdultNinaMomoSlot3(void) {
    SCENE_JOIN_ADULT_NINA_AND_MOMO();
}

/* func_801FAC94 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinMomoWithGarr.inc.c"

/* func_801FACD8 */
MATCH void Scene_JoinMomoSlot5(void) {
    SCENE_JOIN_MOMO();
}

/* Bytes between the placed rows, from the data unit. */
const u8 D_801F70B4[SCENE_RODATA_FILL_PAIR_BYTES] = {
    0x80, 0x1F, 0x02, 0x3C, 0x44, 0x00, 0x42, 0x8C,
};

#include "overlays/scenario/shared/Scene_JoinMomoPeco.inc.c"

#include "overlays/scenario/shared/Scene_JoinReiGarr.inc.c"

#include "overlays/scenario/shared/Scene_RemoveRei.inc.c"

#include "overlays/scenario/shared/Scene_RemoveGarr.inc.c"

#include "overlays/scenario/shared/Scene_RemovePeco.inc.c"

#include "overlays/scenario/shared/Scene_RemoveMomo.inc.c"

#include "overlays/scenario/shared/Scene_RemoveAdultNina.inc.c"
