/* scena09: scenario triggers. */
#include "scena09_00.h"

/* func_801FBD6C */
MATCH void Scene_RunAngelTower(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SetupParty(2);
            g_ScriptVars[0]          = 0x20;
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 0x25) {
                break;
            }
            g_SceneCameraActorSlot = Actor_FindFreeSpawned();
            if (g_SceneCameraActorSlot != GAME_NONE) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x3C8;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = 0xF8;
                g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x30;
                g_ScenarioState.sub_step                               = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] != 0x26) {
                break;
            }
            g_SceneCameraActorSlot = Actor_FindFreeSpawned();
            if (g_SceneCameraActorSlot != GAME_NONE) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type         = 0x2B;
                g_SpawnedActors[g_SceneCameraActorSlot].pos.x.fixed  = TO_COORD_HALF(35);
                g_SpawnedActors[g_SceneCameraActorSlot].pos.y.fixed  = TO_COORD_HALF(31);
                g_SpawnedActors[g_SceneCameraActorSlot].pos.z.fixed =
                    TO_COORD(Area_HeightSample(g_SpawnedActors[g_SceneCameraActorSlot].pos.x.fixed, TO_COORD_HALF(31)));
            }
            g_ScenarioState.timer    = 95;
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (!TIMER_EXPIRED(g_ScenarioState.timer)) {
                break;
            }
            g_ScenarioState.sub_step = 4;
            g_ScriptVars[0]++;
            break;
        case 4:
            if (g_ScriptVars[0] != 0x28) {
                break;
            }
            g_SceneCameraActorSlot = Actor_FindFreeSpawned();
            if (g_SceneCameraActorSlot != GAME_NONE) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = g_AreaCameraAngle.vx;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = -0x144;
                g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x28;
                g_ScenarioState.sub_step                               = 5;
            }
            break;
        case 5:
            if (g_ScriptVars[0] != 0x29) {
                break;
            }
            g_ScenarioState.timer    = 120;
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (!TIMER_EXPIRED(g_ScenarioState.timer)) {
                break;
            }
            g_SceneCameraActorSlot = Actor_FindFreeSpawned();
            if (g_SceneCameraActorSlot != GAME_NONE) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = g_AreaCameraAngle.vx;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = ANGLE_45;
                g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x20;
                g_ScenarioState.sub_step                               = 7;
            }
            break;
        case 7:
            if (g_SpawnedActors[g_SceneCameraActorSlot].header.flags & 1) {
                break;
            }
            g_SceneCameraActorSlot = Actor_FindFreeSpawned();
            if (g_SceneCameraActorSlot != GAME_NONE) {
                g_SpawnedActors[g_SceneCameraActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneCameraActorSlot].type           = 0x13;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.x = -0x2AA;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_SceneCameraActorSlot].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_SceneCameraActorSlot].layer          = 0x7C;
                g_ScenarioState.sub_step                               = 8;
                g_ScriptVars[0]++;
            }
            break;
        case 8:
            if (g_ScriptVars[0] != 0x32) {
                break;
            }
            g_ScenarioState.timer    = 90;
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (!TIMER_EXPIRED(g_ScenarioState.timer)) {
                break;
            }
            g_ScenarioState.sub_step = 10;
            g_ScriptVars[0]++;
            break;
        case 10:
            if (g_ScriptVars[0] != 0x35) {
                break;
            }
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (!TIMER_EXPIRED(g_ScenarioState.timer)) {
                break;
            }
            g_ScenarioState.sub_step = 12;
            g_ScriptVars[0]++;
            break;
        case 12:
            if (g_ScriptVars[0] != 0x37) {
                break;
            }
            g_ScenarioState.sub_step = 13;
            break;
        case 13:
            if (g_ScriptVars[0] != 0x3B) {
                break;
            }
            g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
            g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
            Area_InitMapRenderer();
            g_ScenarioState.sub_step = 14;
            break;
        case 14:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 0x20);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 30:
            Game_ClearScriptActive();
            Scene_SetupParty(3);
            g_ScriptVars[0] = 0x20;
            Scene_RequestChapterAdvance();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 35:
            Game_ClearScriptActive();
            Scene_SetupParty(4);
            g_ScriptVars[0]          = 0x20;
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801FC588 */
MATCH void Scene_ModeIdle_801FC588(void) {
}

/* func_801FC590 */
MATCH static void Scene_ShakeCameraY(void) {
    u8 cam                   = g_SceneShakeOffsets[g_ScenarioState.timer & 3];
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY + ((cam << 24) >> 22);
}

/* func_801FC5DC */
MATCH void Scene_ModeIdle_801FC5DC(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801FC624 */
MATCH void Scene_ModeIdle_801FC624(void) {
}

/* func_801FC62C */
MATCH void Scene_BeginPlantTalk(void) {
    Game_SetScriptActive();
    g_ScriptVars[0]          = 0;
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 5;
}

/* func_801FC668 */
MATCH void Scene_BeginPlantPrompt(void) {
    Game_SetScriptActive();
    g_ScriptVars[0]          = 0;
    g_ScenarioState.sub_step = 5;
    g_ScenarioState.step     = 5;
}

/* func_801FC6A4 */
MATCH void Scene_BeginPlantSwitch(void) {
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 5;
    g_ScenarioState.step     = 4;
}

/* func_801FC6DC */
MATCH void Scene_BeginCastleTalk(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 0xA;
    g_ScenarioState.sub_step = 0;
}

/* func_801FC710 */
MATCH void Scene_SkipCastleTalk(void) {
    SCENE_START_STEP(0xA, 1);
}

/* func_801FC748 */
MATCH void Scene_ClearTriggerActor(void) {
    SCENE_CLEAR_ACTOR_START_STEP(0xD, 5);
}

/* func_801FC788 */
MATCH void Scene_UnlockSecondConsole(void) {
    SYS_SetFlag(g_SceneFlags, 0xEU);
}

/* func_801FC7B0 */
MATCH void Scene_BeginFactoryRest(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 6;
    g_ScenarioState.sub_step = 0x64;
}

/* func_801FC7E8 */
MATCH void Scene_UnlockThirdConsole(void) {
    SYS_SetFlag(g_SceneFlags, 0x10U);
}

/* func_801FC810 */
MATCH void Scene_MarkFactoryEvent(void) {
    SYS_SetFlag(g_SceneFlags, 0x14U);
}

/* func_801FC838 */
MATCH void Scene_UnlockFourthConsole(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 8;
    g_ScenarioState.sub_step = 0xF;
}

/* func_801FC870 */
MATCH void Scene_ModeIdle_801FC870(void) {
}

/* func_801FC878 */
MATCH void Scene_BeginWyndiaIntro(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 0xF;
    g_ScenarioState.sub_step = 0;
}

/* func_801FC8AC */
MATCH void Scene_BeginCastleArrival(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 0xF;
    g_ScenarioState.sub_step = 0x14;
}

/* func_801FC8E4 */
MATCH void Scene_BeginCastleMeeting(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 0xF;
    g_ScenarioState.sub_step = 0x28;
}

/* Starts the scene script for the trigger cell at (x, y) in the current area; returns 1 when one starts. */
/* func_801FC91C */
MATCH s8 Scene_Scenario9TestStepTrigger(s32 x, s32 y) {
    if (g_GameAreaId == AREA_ID_WYNDIA_LOWER) {
        if (SYS_TestFlag(g_SceneFlags, 0x2E) && !SYS_TestFlag(g_SceneFlags, 0x38) &&
            (u32)(x - TO_COORD(32)) <= TO_COORD_HALF(3) && (u32)(y - TO_COORD(65)) <= COORD_HALF) {
            Game_SetScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0xF;
            g_ScenarioState.step     = 0xF;
            return 1;
        }
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_CASTLE) {
        if ((x == TO_COORD(49) || x == TO_COORD_HALF(49)) && (u32)(y - TO_COORD(39)) <= TO_COORD_HALF(2)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x1E;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 0xF;
            return 1;
        }
    }
    if (g_GameAreaId == AREA_ID_WYNDIA_CASTLE_BASEMENT) {
        if (SYS_TestFlag(g_SceneFlags, 0x38) && !SYS_TestFlag(g_SceneFlags, 0x23)) {
            if ((x == TO_COORD(64) || x <= TO_COORD_HALF(64)) && (u32)(y - TO_COORD(39)) <= TO_COORD_HALF(1)) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 0x64;
                g_ScriptVars[0]          = 0;
                g_ScenarioState.step     = 0xF;
                return 1;
            }
            if ((u32)(x - TO_COORD(72)) <= TO_COORD_HALF(3) && (y == TO_COORD(37) || y == TO_COORD_HALF(37))) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 0x64;
                g_ScriptVars[0]          = 0;
                g_ScenarioState.step     = 0xF;
                return 1;
            }
            if ((x == TO_COORD(4) || x == TO_COORD_HALF(3)) && (u32)(y - TO_COORD(2)) <= TO_COORD_HALF(1)) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 0x64;
                g_ScriptVars[0]          = 0;
                g_ScenarioState.step     = 0xF;
                return 1;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_RHAPALA_CHECKPOINT) {
        if (SYS_TestFlag(g_SceneFlags, 0x23) && !SYS_TestFlag(g_SceneFlags, 0x24) &&
            (u32)(x - TO_COORD(15)) <= TO_COORD_HALF(1) && (y == TO_COORD(34) || y == TO_COORD_HALF(34))) {
            Game_SetScriptActive();
            g_ScriptVars[0]          = 1;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0x10;
            return 1;
        }
    }
    if (g_GameAreaId == AREA_ID_PLANT) {
        if (!SYS_TestFlag(g_SceneFlags, 2)) {
            if ((u32)(x - TO_COORD_HALF(38)) <= TO_COORD(5) && (u32)(y - TO_COORD(43)) <= TO_COORD_HALF(4)) {
                SYS_SetFlag(g_SceneFlags, 0x25);
                Game_SetScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 2;
                return 1;
            }
        } else if (!SYS_TestFlag(g_SceneFlags, 4) && (u32)(x - TO_COORD(41)) <= TO_COORD_HALF(2) &&
                   (u32)(y - TO_COORD(92)) <= COORD_HALF) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0xA;
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.step     = 2;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x1E) && !SYS_TestFlag(g_SceneFlags, 0x2E) &&
            (u32)(x - TO_COORD(78)) <= COORD_HALF && (u32)(y - TO_COORD(34)) <= TO_COORD_HALF(3)) {
            g_GameFlags |= 0xE;
            Game_SetScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0xE;
            return 1;
        }
    }
    if (g_GameAreaId == AREA_ID_DURANDAL) {
        if (SYS_TestFlag(g_SceneFlags, 0x3A)) {
            if (!SYS_TestFlag(g_SceneFlags, 0x22)) {
                if ((u32)(x - TO_COORD(71)) <= TO_COORD_HALF(2) && (u32)(y - TO_COORD(9)) <= TO_COORD_HALF(1)) {
                    Game_SetScriptActive();
                    g_ScenarioState.sub_step = 0x82;
                    g_ScriptVars[0]          = 0;
                    g_ScriptVars[1]          = 0;
                    g_ScriptVars[2]          = 0;
                    g_ScriptVars[3]          = 0;
                    g_ScenarioState.step     = 0xF;
                    return 1;
                }
            } else if (!SYS_TestFlag(g_SceneFlags, 0x23) && (u32)(x - TO_COORD(41)) <= COORD_HALF &&
                       (u32)(y - TO_COORD(17)) <= TO_COORD_HALF(7)) {
                Game_SetScriptActive();
                g_ScenarioState.sub_step = 0x8C;
                g_ScriptVars[0]          = 0;
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.step     = 0xF;
                return 1;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_HIDDEN_FACTORY_HUGE_SLUG) {
        if (SYS_TestFlag(g_SceneFlags, 0x3D) && !SYS_TestFlag(g_SceneFlags, 0x15) &&
            (u32)(x - TO_COORD(66)) <= TO_COORD_HALF(2) && (u32)(y - TO_COORD(60)) <= TO_COORD_HALF(2)) {
            SYS_SetFlag(g_SceneFlags, 0x15);
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x14;
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.step     = 8;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x3D) && !SYS_TestFlag(g_SceneFlags, 0x16) &&
            (u32)(x - TO_COORD(66)) <= TO_COORD_HALF(2) && (u32)(y - TO_COORD(65)) <= TO_COORD_HALF(2)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x19;
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.step     = 8;
            return 1;
        }
        if (!SYS_TestFlag(g_SceneFlags, 0x1E)) {
            if ((u32)(x - TO_COORD(10)) <= COORD_HALF && (u32)(y - TO_COORD(2)) <= TO_COORD(1)) {
                Game_SetScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 9;
                return 1;
            }
        } else if (!SYS_TestFlag(g_SceneFlags, 0x2C) && (u32)(x - TO_COORD(6)) <= COORD_HALF &&
                   (u32)(y - TO_COORD(2)) <= TO_COORD(1)) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x1E;
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 9;
            return 1;
        }
    }
    if (g_GameAreaId == AREA_ID_ANGEL_TOWER_OUTSIDE && g_GameCellType == 0) {
        if (SYS_TestFlag(g_SceneFlags, 0x20) && !SYS_TestFlag(g_SceneFlags, 0x21) && (u32)(FIX_INT(y) - 0x40) < 5 &&
            (u32)(FIX_INT(x) - 0x22) < 4) {
            SYS_SetFlag(g_SceneFlags, 0x21);
            Game_SetScriptActive();
            g_ScenarioState.step     = 0xB;
            g_ScenarioState.sub_step = 0x1E;
            return 1;
        }
        if ((u32)(FIX_INT(y) - 0x3C) < 5 && (u32)(FIX_INT(x) - 0x22) < 4) {
            g_ScratchPad.cells.bytes[0] = g_Game.members[0].facing;
            if (g_ScratchPad.cells.bytes[0] != 5 && g_ScratchPad.cells.bytes[0] != 6 &&
                g_ScratchPad.cells.bytes[0] != 4) {
                if (g_Game.members[0].chr.character_id != CHAR_ID_GARR) {
                    if (!SYS_TestFlag(g_SceneFlags, 0x20) || SYS_TestFlag(g_SceneFlags, 0x21)) {
                        g_ScriptVars[0] = 0x10;
                        Game_SetScriptActive();
                        return 1;
                    }
                } else if (!SYS_TestFlag(g_SceneFlags, 0x20)) {
                    Game_SetScriptActive();
                    g_ScenarioState.step     = 0xB;
                    g_ScenarioState.sub_step = 0;
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* func_801FD278 */
MATCH s8 Scene_CheckNever(s32 x, s32 y) {
    return 0;
}

/* func_801FD280 */
MATCH s8 Scene_Scenario9TestCellTrigger(s32 x, s32 y) {
    SCENE_PROBE_POSITION(g_SceneTriggerCells, 14, g_SceneTriggerHandlers);
}

/* func_801FD2E8 */
MATCH s32 Scene_CheckFirstConsole(void) {
    if (g_Game.members[0].chr.character_id == 5) {
        if (SYS_TestFlag(g_SceneFlags, 0xC) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x14;
            g_ScenarioState.step     = 6;
            return 1;
        } else {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 5;
            g_ScenarioState.step     = 6;
            return 1;
        }
    }
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 6;
    return 1;
}

/* func_801FD388 */
MATCH s32 Scene_CheckSecondConsole(void) {
    if (g_Game.members[0].chr.character_id == 5) {
        if (SYS_TestFlag(g_SceneFlags, 0xC) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 2;
            g_ScenarioState.step     = 6;
            return 1;
        } else if (SYS_TestFlag(g_SceneFlags, 0xE) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 3;
            g_ScenarioState.step     = 6;
            return 1;
        } else if (SYS_TestFlag(g_SceneFlags, 0xD) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x1E;
            g_ScenarioState.step     = 6;
            return 1;
        } else {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 5;
            g_ScenarioState.step     = 6;
            return 1;
        }
    } else {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 6;
        return 1;
    }
}

/* func_801FD498 */
MATCH s32 Scene_CheckThirdConsole(void) {
    if (g_Game.members[0].chr.character_id == 5) {
        if (SYS_TestFlag(g_SceneFlags, 0xE) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 2;
            g_ScenarioState.step     = 6;
            return 1;
        } else if (SYS_TestFlag(g_SceneFlags, 0x10) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 3;
            g_ScenarioState.step     = 6;
            return 1;
        } else if (SYS_TestFlag(g_SceneFlags, 0xF) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0x28;
            g_ScenarioState.step     = 6;
            return 1;
        } else {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 5;
            g_ScenarioState.step     = 6;
            return 1;
        }
    } else {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 6;
        return 1;
    }
}

/* func_801FD5A8 */
MATCH s32 Scene_CheckFourthConsole(void) {
    if (g_Game.members[0].chr.character_id == 5) {
        if (SYS_TestFlag(g_SceneFlags, 0x10) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 2;
            g_ScenarioState.step     = 6;
            return 1;
        } else if (SYS_TestFlag(g_SceneFlags, 0x12) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 3;
            g_ScenarioState.step     = 6;
            return 1;
        } else if (SYS_TestFlag(g_SceneFlags, 0x1D) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 50;
            *g_ScriptVars            = 0;
            g_ScenarioState.step     = 6;
            return 1;
        } else if (SYS_TestFlag(g_SceneFlags, 0x11) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 7;
            g_ScenarioState.step     = 6;
            return 1;
        } else {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 5;
            g_ScenarioState.step     = 6;
            return 1;
        }
    } else {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 0;
        g_ScenarioState.step     = 6;
        return 1;
    }
}

/* func_801FD6F8 */
MATCH s32 Scene_CheckUpperDoor(void) {
    if (g_Game.members[0].chr.character_id == 5) {
        if (SYS_TestFlag(g_SceneFlags, 0xC) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 2;
            g_ScenarioState.step     = 6;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 0xE) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 3;
            g_ScenarioState.step     = 6;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 0xD) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 6;
            g_ScenarioState.step     = 6;
            return 1;
        }
        g_AreaSceneMode = 2;
        return 1;
    }
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 6;
    return 1;
}

/* func_801FD7F4 */
MATCH s32 Scene_CheckLowerDoor(void) {
    if (g_Game.members[0].chr.character_id == 5) {
        if (SYS_TestFlag(g_SceneFlags, 0xD) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 2;
            g_ScenarioState.step     = 6;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 0x10) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 3;
            g_ScenarioState.step     = 6;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 0xF) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 6;
            g_ScenarioState.step     = 6;
            return 1;
        }
        g_AreaSceneMode = 3;
        return 1;
    }
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0;
    g_ScenarioState.step     = 6;
    return 1;
}

#define SCENE_READ_TERMINAL(next_sub_step, flag_bit) \
    if (SYS_TestFlag(g_SceneFlags, 0x3D) == 0) {     \
        Game_SetScriptActive();                      \
        g_ScenarioState.sub_step = 5;                \
        g_ScenarioState.step     = 8;                \
        return 1;                                    \
    }                                                \
    Game_SetScriptActive();                          \
    g_ScenarioState.sub_step = (next_sub_step);      \
    g_ScenarioState.step     = 8;                    \
    SYS_SetFlag(g_SceneFlags, (flag_bit));           \
    return 1

/* func_801FD8F0 */
MATCH s32 Scene_ReadFirstTerminal(void) {
    SCENE_READ_TERMINAL(0, 0x18);
}

/* func_801FD978 */
MATCH s32 Scene_ReadSecondTerminal(void) {
    SCENE_READ_TERMINAL(1, 0x19);
}

/* func_801FDA04 */
MATCH s32 Scene_ReadThirdTerminal(void) {
    SCENE_READ_TERMINAL(2, 0x1A);
}

/* func_801FDA90 */
MATCH s32 Scene_ReadFourthTerminal(void) {
    SCENE_READ_TERMINAL(3, 0x1B);
}

/* func_801FDB1C */
MATCH s32 Scene_ReadFifthTerminal(void) {
    SCENE_READ_TERMINAL(4, 0x1C);
}

#undef SCENE_READ_TERMINAL

/* func_801FDBA8 */
MATCH s32 Scene_TogglePowerSwitch(void) {
    if (SYS_TestFlag(g_SceneFlags, 0x3D) == 0) {
        SYS_SetFlag(g_SceneFlags, 0x3D);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x03));
        return 1;
    }

    Game_SetScriptActive();
    g_ScenarioState.sub_step = 6;
    g_ScenarioState.step     = 8;
    return 1;
}

/* func_801FDC1C */
MATCH s32 Scene_CheckFactoryExit(void) {
    if (SYS_TestFlag(g_SceneFlags, 0x2C) == 0) {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 0x14;
        g_ScenarioState.step     = 9;
        return 1;
    }
    return -1;
}

/* func_801FDC70 */
MATCH s32 Scene_CheckReiLock(void) {
    if (SYS_TestFlag(g_SceneFlags, 0x33) != 0) {
        return -1;
    }
    if (g_Game.members[0].chr.character_id != CHAR_ID_REI) {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 0x34;
        g_ScenarioState.step     = 0x0F;
        return 1;
    }
    *g_ScriptVars = 0;
    Game_SetScriptActive();
    g_ScenarioState.sub_step = 0x32;
    g_ScenarioState.step     = 0x0F;
    return 1;
}

/* func_801FDCF4 */
MATCH void Scene_JoinAdultNinaWithGarr(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_NINA_ADULT, CHAR_ID_GARR, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_NINA_ADULT);
    Party_LoadPalettes();
}

/* func_801FDD38 */
MATCH void Scene_JoinGarrWithAdultNina(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_NINA_ADULT, CHAR_ID_GARR, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_GARR);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinAdultNinaMomo.inc.c"

#include "overlays/scenario/shared/Scene_JoinMomo.inc.c"

#include "overlays/scenario/shared/Scene_JoinAdultNina.inc.c"

/* func_801FDE50 */
MATCH void Party_JoinPeco(void) {
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_PECO);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_JoinMomoPeco.inc.c"

/* func_801FDF10 */
MATCH void Scene_JoinMomoWithPeco(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_PECO, CHAR_ID_MOMO, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_MOMO);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RebuildRyuGarrParty.inc.c"

/* func_801FE014 */
MATCH void Scene_JoinAdultNinaWithRei(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_NINA_ADULT, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_NINA_ADULT);
    Party_LoadPalettes();
}

/* func_801FE058 */
MATCH void Scene_JoinReiAdultNina(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_NINA_ADULT, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_REI);
    Party_MemberJoin(CHAR_ID_NINA_ADULT);
    Party_LoadPalettes();
}

/* func_801FE0A4 */
MATCH void Scene_JoinReiWithAdultNina(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_NINA_ADULT, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_REI);
    Party_LoadPalettes();
}

/* func_801FE0E8 */
MATCH void Scene_JoinRyuAdult(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_NINA_ADULT, EMI_FAMILY_PL);
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RemoveRei.inc.c"

/* func_801FE154 */
MATCH void Scene_RemoveReiGarr(void) {
    Party_MemberRemove(CHAR_ID_REI);
    Party_MemberRemove(CHAR_ID_GARR);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RemoveGarr.inc.c"

/* func_801FE1AC */
MATCH void Scene_RemoveGarrAdultNina(void) {
    Party_MemberRemove(CHAR_ID_GARR);
    Party_MemberRemove(CHAR_ID_NINA_ADULT);
    Party_LoadPalettes();
}

/* func_801FE1DC */
MATCH void Scene_RemoveReiAdultNina(void) {
    Party_MemberRemove(CHAR_ID_REI);
    Party_MemberRemove(CHAR_ID_NINA_ADULT);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RemoveAdultNina.inc.c"

#include "overlays/scenario/shared/Scene_StashPartyExceptRyuAdult.inc.c"

#include "overlays/scenario/shared/Scene_RemoveMomo.inc.c"

#include "overlays/scenario/shared/Scene_RemovePeco.inc.c"

/* func_801FE35C */
MATCH void Scene_RemoveRyuAdult(void) {
    Party_MemberRemove(CHAR_ID_RYU_ADULT);
    Party_LoadPalettes();
}
