/* scena06: rhapala dock. */
#include "scena06_00.h"

/* func_801F7C6C */
MATCH static void Scene_RunWyndiaCourt(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 1;
                Scene_SetupParty(3);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 4) {
                SYS_SetFlag(g_SceneFlags, 4);
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 5:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_066, 6);
            break;
        case 6:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 0xF;
                switch (g_Game.members[0].facing) {
                    case FACING_UP_RIGHT:
                        Scene_SetupParty(4);
                        g_ScenarioState.sub_step = 11;
                        break;
                    case FACING_RIGHT:
                        Scene_SetupParty(5);
                        g_ScenarioState.sub_step = 11;
                        break;
                    case FACING_DOWN_RIGHT:
                        Scene_SetupParty(6);
                        g_ScenarioState.sub_step = 11;
                        break;
                }
            }
            break;
        case 11:
            if (g_ScriptVars[0] == 0x14) {
                SYS_SetFlag(g_SceneFlags, 5);
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
        case 15:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[0] = 0x19;
                Scene_SetupParty(8);
                g_ScenarioState.sub_step = 16;
            }
            break;
        case 16:
            if (g_ScriptVars[0] == 0x1A) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 60;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x3C;
                    g_ScenarioState.sub_step                                    = 17;
                    g_ScriptVars[1]                                             = g_ScratchPad.cells.bytes[0];
                }
            }
            break;
        case 17:
            if (g_SpawnedActors[g_ScriptVars[1]].header.flags == 0) {
                g_ScriptVars[0]          = 0x1B;
                g_ScriptVars[1]          = 0;
                g_ScenarioState.sub_step = 18;
            }
            break;
        case 18:
            if (g_ScriptVars[0] == 0x1C) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 512;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x3C;
                    g_ScenarioState.sub_step                                    = 19;
                }
            }
            break;
        case 19:
            if (g_ScriptVars[0] == 0x1E) {
                SYS_SetFlag(g_SceneFlags, 7);
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
    }
}

/* func_801F8188 */
MATCH static void Scene_RunHoneyBalcony(void) {
    u8  slot;
    u8* char_slots;

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            Game_RequestAreaChange(AREA_ID_WYNDIA_HONEY_BALCONY, TO_COORD(113) + COORD_HALF, TO_COORD(9),
                                   AREA_ENTRY_MAP_LOADING);
            g_GamePrevSelection = GAME_NONE;
            break;
        case 1:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScriptVars[0] = 1;
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x31;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 292;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].vx             = 0x700;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x5A;
                g_ScenarioState.sub_step                                    = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            SND_BGMPlay(0x27, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 5;
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            break;
        case 5:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -949;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x1E;
                g_ScenarioState.sub_step                                    = 7;
            }
            break;
        case 7:
            SND_SeqStop(0, 2);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[0] != 0xC) {
                break;
            }
            SND_BGMPlay(0x24, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
            g_ScenarioState.sub_step = 9;
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            break;
        case 9:
            if (g_ScriptVars[0] != 0xD) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -682;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x1E;
                g_ScenarioState.sub_step                                    = 10;
            }
            break;
        case 10:
            if (g_ScriptVars[0] != 0xE) {
                break;
            }
            g_ScenarioState.sub_step = 11;
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            SYS_SetFlag(g_SceneFlags, 10);
            Game_RequestAreaChange(AREA_ID_CAMP_BEFORE_ANGEL_TOWER, TO_COORD(35), TO_COORD(41), AREA_ENTRY_MAP_LOADING);
            break;
        case 11:
            Area_ScrollStartRoute(0);
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = 0;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 2;
                g_ScenarioState.sub_step                                    = 12;
            }
            break;
        case 12:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -682;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x78;
                g_ScenarioState.sub_step                                    = 13;
            }
            break;
        case 13:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            g_ScenarioState.sub_step = 14;
            SYS_SetFlag(g_SceneFlags, 11);
            SYS_SetFlag(g_SceneFlags, 9);
            Item_VitalAdd(VITAL_ITEM_PASSPORT);
            break;
        case 14:
            if (g_ScriptVars[0] != 0x32) {
                break;
            }
            g_ScenarioState.sub_step = 15;
            g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            /* FAKE: retail reads g_CharSlot as u8[]. */
            char_slots = (u8*)g_CharSlot;
            g_SaveData.characters[char_slots[CHAR_ID_PECO]].party_flags |= PARTY_FLAG_JOINED;
            g_SaveData.characters[char_slots[CHAR_ID_GARR]].party_flags |= PARTY_FLAG_JOINED;
            Game_RequestAreaChange(AREA_ID_WYNDIA_WORLD_MAP, TO_COORD(34), TO_COORD(42), FACING_RIGHT);
            break;
        case 15:
            Char_RebuildPartyStats();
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

/* func_801F8B50 */
MATCH static void Scene_RunDockArrival(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_013, 1);
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 1) {
                g_AreaScrollTargetX      = TO_COORD(53);
                g_AreaCameraSpeed        = 0x20;
                g_ScenarioState.sub_step = 3;
                g_AreaScrollTargetY      = g_Game.members[0].pos.y.fixed;
            }
            break;
        case 3:
            if (g_AreaCameraMoving == 0) {
                g_ScriptVars[0]          = 2;
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0xA) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_026, 6);
            break;
        case 6:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 7;
                SYS_SetFlag(g_SceneFlags, 13);
                Game_RequestAreaChange(AREA_ID_RHAPALA_DOCK, TO_COORD(51), TO_COORD(33),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 0xD) {
                SYS_SetFlag(g_SceneFlags, 15);
                Game_ClearScriptActive();
                Scene_ClearScriptState(&g_ScenarioState.sub_step);
            }
            break;
        case 10:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_041, 11);
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SetupParty(2);
                g_ScenarioState.sub_step = 12;
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 0x15) {
                SYS_SetFlag(g_SceneFlags, 14);
                Game_ClearScriptActive();
                Scene_ClearScriptState(&g_ScenarioState.sub_step);
            }
            break;
        case 20:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_041, 21);
            break;
        case 21:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 22;
            }
            break;
        case 22:
            if (g_ScriptVars[0] == 1) {
                SYS_SetFlag(g_SceneFlags, 16);
                Game_ClearScriptActive();
                Scene_ClearScriptState(&g_ScenarioState.sub_step);
            }
            break;
        case 30:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_019, 31);
            break;
        case 31:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
            }
            break;
    }
}

/* func_801F8F18 */
MATCH static void Scene_RunRhapalaCamp(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            UI_ModeSet(UI_MODE_LONG_FADE_OUT);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 2;
                Game_RequestAreaChange(AREA_ID_CAMP_BEFORE_ANGEL_TOWER, TO_COORD(18), TO_COORD(24),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 0x0C) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                Char_RebuildPartyStats();
                g_ScenarioState.sub_step = 3;
                SYS_SetFlag(g_SceneFlags, 0x11);
                SND_SeqFadeOut(0, 0, 4, 0x1E);
            }
            break;
        case 3:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                SND_XAStartStream(0, 1);
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (SND_XAIsIdle() != 0) {
                g_ScenarioState.sub_step = 5;
                Game_RequestAreaChange(AREA_ID_RHAPALA_WORLD_MAP, TO_COORD(49), TO_COORD(46), FACING_RIGHT);
            }
            break;
        case 5:
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Game_ClearScriptActive();
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
    }
}

/* func_801F90C0 */
MATCH static void Scene_RunShisuDock(void) {
    u8 count;
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SetupParty(3);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            g_ScenarioState.sub_step = 2;
            g_ScriptVars[2]          = 2;
            SYS_SetFlag(g_SceneFlags, 18);
            Game_RequestAreaChange(AREA_ID_RHAPALA_DOCK, TO_COORD(46), TO_COORD(46),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            break;
        case 2:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA06_056, 3);
            break;
        case 3:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            UI_ModeSet(UI_MODE_SLOW_FADE_IN);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScriptVars[0]          = 1;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -528;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 754;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
                g_ScriptVars[0]                                             = 3;
                g_ScenarioState.sub_step                                    = 6;
            }
            break;
        case 6:
            g_AreaCameraRefreshCount = 2;
            g_AreaCameraOffsetZ -= 0x40;
            count           = g_ScriptVars[3] + 1;
            g_ScriptVars[3] = count;
            if (count < 18) {
                break;
            }
            g_AreaCameraOffsetZ      = 0;
            g_AreaCameraRefreshCount = 2;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (g_ScriptVars[0] != 0x13) {
                break;
            }
            Area_ScrollStartRoute(0);
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -682;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 512;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x1E;
                g_ScenarioState.sub_step                                    = 8;
                g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
            }
            break;
        case 8:
            if (g_SpawnedActors[g_ScriptVars[3]].header.flags == 0) {
                g_ScriptVars[0]          = 0x14;
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (g_ScriptVars[0] != 0x16) {
                break;
            }
            g_ScenarioState.sub_step = 10;
            SYS_SetFlag(g_SceneFlags, 19);
            Game_RequestAreaChange(AREA_ID_RHAPALA_DOCK, TO_COORD(44), TO_COORD(41),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            g_GamePrevSelection = 0x42;
            break;
        case 10:
            if (g_ScriptVars[0] != 0x22) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 16);
            Game_ClearScriptActive();
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
        case 20:
            Scene_SetupParty(6);
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (g_ScriptVars[0] != 4) {
                break;
            }
            g_AreaCameraSpeed        = 0x20;
            g_ScenarioState.sub_step = 22;
            g_AreaScrollTargetX      = g_Game.members[0].pos.x.fixed;
            g_AreaScrollTargetY      = g_Game.members[0].pos.y.fixed;
            break;
        case 22:
            if (g_AreaCameraMoving != 0) {
                break;
            }
            g_ScriptVars[0]          = 5;
            g_ScenarioState.sub_step = 23;
            break;
        case 23:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            Party_AddZenny(1000, 0);
            g_ScriptVars[0]          = 8;
            g_ScenarioState.sub_step = 24;
            break;
        case 24:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 20);
            Game_ClearScriptActive();
            Scene_ClearScriptState(&g_ScenarioState.sub_step);
            break;
        case 30:
            g_ScenarioState.sub_step = 31;
            Game_RequestAreaChange(AREA_ID_RHAPALA_DOCK, TO_COORD(82), TO_COORD(51),
                                   AREA_ENTRY_MAP_LOADING | 0x08 | FACING_DOWN_LEFT);
            break;
        case 31:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 32;
            break;
        case 32:
            if (g_ScriptVars[0] != 0x36) {
                break;
            }
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6E18[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* D_801FE3E4 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {
    Scene_ModeIdle,       Scene_WyndiaCastleRun, Scene_RunWyndiaCourt,  Scene_RunHoneyBalcony, Scene_RunDockArrival,
    Scene_RunRhapalaCamp, Scene_RunShisuDock,    Scene_BeydTrainingRun, Scene_RunBeydSparring, Scene_RunZigDuel,
    Scene_RunBeydReward,  Scene_RunFlameChrysm,  Scene_RunMaekyssGorge, Scene_RunGenerator,    Scene_RunLighthouseBoss,
    Scene_RunBeaconLight, Scene_RunBeydGearLoot, Scene_RunCheckpoint};
