/* scena09: yggdrasil master. */
#include "scena09_00.h"

/* func_801F8504 */
MATCH void Scene_RunPlantArrival(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_AreaWalkFlags & 7) {
                break;
            }
            g_GameFlags |= 8;
            Area_ScrollStartRoute(1);
            Scene_SetupParty(5);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (*g_ScriptVars != 0x12) {
                break;
            }
            *g_ScriptVars            = 0;
            g_ScriptVars[2]          = 0;
            g_ScenarioState.sub_step = 3;
            SYS_SetFlag(g_SceneFlags, 2);
            Game_RequestAreaChange(AREA_ID_PLANT, 0x540000, 0x640000, AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
            break;
        case 3:
            if (g_AreaCameraMoving) {
                break;
            }
            *g_ScriptVars            = 1;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (*g_ScriptVars != 0x11) {
                break;
            }
            SND_SeqFadeOut(0, 0, 4, 0x1E);
            SND_XAStartStream(3, 1);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (SND_XAIsIdle() == 0) {
                break;
            }
            *g_ScriptVars = 0x12;
            SND_BGMPlay(0x10, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (*g_ScriptVars != 0x12) {
                break;
            }
            g_GameFlags ^= 8;
            SYS_SetFlag(g_SceneFlags, 3);
            SYS_ClearFlag(g_SceneFlags, 0x25);
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 10:
            g_ScenarioState.sub_step = 0xB;
            SYS_SetFlag(g_SceneFlags, 4);
            Game_RequestAreaChange(AREA_ID_PLANT, 0x3F8000, 0x140000, AREA_ENTRY_MAP_LOADING | FACING_LEFT);
            break;
        case 11:
            if (*g_ScriptVars != 0xB) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 4);
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* func_801F8770 */
MATCH void Scene_RunYggdrasilMeet(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (!WINDOW_EFFECT_BUSY()) {
                MESSAGE_START_WAIT(MSG_SCENA09_000);
                Area_ScrollStartRoute(0);
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                UI_ModeSet(UI_MODE_SLOW_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (!WINDOW_EFFECT_BUSY()) {
                g_ScriptVars[0]          = 1;
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x252;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0xA0;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x14;
                g_ScenarioState.sub_step                                    = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 2) {
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x35A;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x3FA;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x8C;
                    g_ScenarioState.sub_step                                    = 5;
                    g_ScriptVars[3]                                             = g_ScratchPad.cells.bytes[0];
                }
            }
            break;
        case 5:
            g_AreaCameraRefreshCount = 2;
            g_AreaCameraOffsetZ -= 0x100;
            if (++g_ScriptVars[3] >= 0xD) {
                g_AreaCameraOffsetZ      = -0x280;
                g_AreaCameraRefreshCount = 2;
                g_ScriptVars[3]          = 0;
                g_ScriptVars[0]          = 3;
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 6:
            break;
        case 7:
            if (g_ScriptVars[0] == 4) {
                g_ScenarioState.sub_step = 8;
                SYS_SetFlag(g_SceneFlags, 5);
                Game_RequestAreaChange(AREA_ID_YGGDRASIL_MASTER, 0x250000, 0x130000,
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 8:
            if (g_ScriptVars[0] == 0x16) {
                UI_ModeSet(UI_MODE_LONG_FADE_OUT);
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags = 0;
                g_ScriptVars[0] = 0x17;
                SCENARIO_MESSAGE_WAIT(MSG_SCENA09_020, 0xA);
                SND_SeqFadeOut(0, 1, 4, 0x1E);
            }
            break;
        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SND_XAStartStream(3, 1);
                g_ScenarioState.sub_step = 0xB;
            }
            break;
        case 11:
            if ((u8)SND_XAIsIdle() != 0) {
                Scene_RunScenario(5);
                g_ScenarioState.sub_step = 0xC;
                SYS_SetFlag(g_SceneFlags, 6);
            }
            break;
        case 12:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                g_ScenarioState.sub_step = 0xD;
                Game_RequestAreaChange(AREA_ID_YGGDRASIL_MASTER, 0x160000, 0x130000,
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                SND_BGMPlay(0x79, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            }
            break;
        case 13:
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
    }
}

/* func_801F8D30 */
MATCH void Scene_RunPlantSwitches(void) {
    u8 slot;
    u8 counter;

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScenarioState.sub_step = 1;
            SYS_SetFlag(g_SceneFlags, 7);
            Game_RequestAreaChange(AREA_ID_PLANT, 0x490000, 0x238000, 0x88);
            break;
        case 1:
            g_ScenarioState.sub_step = 2;
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            break;
        case 2:
            if (g_ScriptVars[0] == 1) {
                goto clear_script;
            }
            break;
        case 5:
            if (g_Game.members[0].pos.z.fixed > (BIT(27) - 1)) {
                SYS_SetFlag(g_SceneFlags, 0x27);
                if (SYS_TestFlag(g_SceneFlags, 0x26)) {
                    g_ScriptVars[0]          = 5;
                    g_ScriptVars[1]          = 1;
                    g_ScenarioState.sub_step = 10;
                    break;
                }
            }
            goto clear_script;
        case 6:
            if (g_Game.members[0].pos.z.fixed > (BIT(27) - 1)) {
                SYS_SetFlag(g_SceneFlags, 0x26);
                if (SYS_TestFlag(g_SceneFlags, 0x27)) {
                    g_ScriptVars[0]          = 5;
                    g_ScriptVars[1]          = 2;
                    g_ScenarioState.sub_step = 10;
                    break;
                }
            }
            goto clear_script;
        case 10:
            Scene_SetupParty(9);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScriptVars[0] == 7) {
                g_ScriptVars[2]          = 1;
                g_ScenarioState.sub_step = 12;
                Game_RequestAreaChange(AREA_ID_PLANT, 0x248000, 0x210000, 0x8A);
            }
            break;
        case 12:
            Area_ScrollStartRoute(3);
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x268;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x10E;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 2;
                g_ScenarioState.sub_step                                    = 13;
            }
            break;
        case 13:
            if (!g_SysThreads[2].state) {
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 14;
            }
            break;
        case 14:
            g_AreaCameraRefreshCount = 2;
            counter                  = g_ScriptVars[3] + 1;
            g_AreaCameraOffsetZ      = (u16)(g_AreaCameraOffsetZ - 0x5C);
            g_ScriptVars[3]          = counter;
            if (counter < 0x20) {
                break;
            }
            g_ScriptVars[0]          = 8;
            g_AreaCameraOffsetZ      = 0;
            g_AreaCameraRefreshCount = 2;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 15;
            break;
        case 15:
            if (g_ScriptVars[0] == 9) {
                SYS_SetFlag(g_SceneFlags, 0x3E);
                g_ScenarioState.sub_step = 16;
            }
            break;
        case 16:
            if (g_ScriptVars[0] == 10) {
                g_ScriptVars[2]          = 0;
                g_ScenarioState.sub_step = 17;
                SYS_SetFlag(g_SceneFlags, 8);
                switch (g_ScriptVars[1]) {
                    case 1:
                        Game_RequestAreaChange(AREA_ID_PLANT, 0x80000, 0x378000, 0x8B);
                        break;
                    case 2:
                        Game_RequestAreaChange(AREA_ID_PLANT, 0x1A0000, 0x2F0000, 0x8C);
                        break;
                }
            }
            break;
        case 17:
            if (g_ScriptVars[0] != 5) {
                break;
            }
            g_GameFlags &= ~GAME_FLAG_MENU_LOCK;
            g_ScriptVars[1] = 0;
        clear_script:
            Game_ClearScriptActive();
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.step     = 0;
            break;
        case 30:
            Area_CellSetPalette(0xB, 0x54);
            Scene_SetupParty(0xD);
            g_ScenarioState.sub_step = 31;
            break;
        case 31:
            if (g_ScriptVars[0] == 7) {
                g_ScenarioState.sub_step = 32;
                g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ENTRANCE, 0x3F0000, 0x58000, AREA_ENTRY_MAP_LOADING);
            }
            break;
        case 32:
            if (g_ScriptVars[0] == 5) {
                g_ScenarioState.sub_step = 33;
                g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
                Game_RequestAreaChange(AREA_ID_HIDDEN_FACTORY_ENTRANCE, 0xE0000, 0x148000,
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
            }
            break;
        case 33:
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 34;
            break;
        case 34:
            if (g_ScriptVars[0] == 0x11 && !g_AreaCameraMoving) {
                SYS_SetFlag(g_SceneFlags, 0xB);
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.step     = 0;
                g_GameFlags ^= GAME_FLAG_SCROLL_LOCK;
            }
            break;
    }
}

/* func_801F9354 */
MATCH void Scene_RunPlantTalk(void) {
    u8* step = &g_ScenarioState.sub_step;
    u8* vars;

    switch (*step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                *g_ScriptVars = 1;
                Scene_SetupParty(0xC);
                *step = 1;
            }
            break;
        case 1:
            if (*g_ScriptVars == 9) {
                SYS_SetFlag(g_SceneFlags, 0x3F);
                Game_ClearScriptActive();
                g_ScriptVars[1]      = 0;
                g_ScriptVars[2]      = 0;
                g_ScriptVars[3]      = 0;
                *step                = 0;
                g_ScenarioState.step = 0;
            }
            break;
        case 5:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                *g_ScriptVars = 1;
                *step         = 6;
            }
            break;
        case 6:
            vars = g_ScriptVars;
            if (*vars == 2) {
                Game_ClearScriptActive();
                *vars                = 0;
                g_ScriptVars[1]      = 0;
                g_ScriptVars[2]      = 0;
                g_ScriptVars[3]      = 0;
                *step                = 0;
                g_ScenarioState.step = 0;
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6D58[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
