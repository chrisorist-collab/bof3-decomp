#include "scena13_00.h"
#include "overlays/scenario/scenario.h"

/* scena13: one object of the overlay link; its role is not known yet. */

/* Step script: camera-actor cuts, area changes and scene flags 0x11 to 0x16. */
/* func_801F9F18 */
MATCH void Scene_DragnierSurfaceRun(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Game_RequestAreaChange(AREA_ID_DRAGNIER_SURFACE, 0x3A8000, 0x1F8000,
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 7) {
                g_SceneActorSlot = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_SceneActorSlot].layer          = 0x20;
                    g_ScenarioState.sub_step                         = 2;
                }
            }
            break;
        case 2:
            if (!(g_SpawnedActors[g_SceneActorSlot].header.flags & 1)) {
                g_ScenarioState.sub_step = 3;
                g_ScriptVars[0]++;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0xE) {
                SYS_SetFlag(g_SceneFlags, 0x20);
                Game_RequestAreaChange(AREA_ID_DRAGNIER_SURFACE, 0x98000, 0x518000, 0x28);
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0xD) {
                SYS_SetFlag(g_SceneFlags, 0x11);
                SYS_SetFlag(g_SceneFlags, 0x21);
                Game_RequestAreaChange(AREA_ID_DRAGNIER_SURFACE, 0x350000, 0x330000,
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                g_GameRequestType        = GAME_NONE;
                g_GamePrevSelection      = GAME_NONE;
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (WINDOW_EFFECT_IDLE()) {
                SYS_ClearFlag(g_SceneFlags, 0x20);
                g_ScenarioState.timer    = 60;
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (--g_ScenarioState.timer == 0) {
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags      = AREA_DRAW_ALL_FLAGS;
                g_AreaCameraAngle.vx = -0x1CE;
                g_AreaCameraOffsetZ  = -0x780;
                g_SceneActorSlot     = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type           = 0x31;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActorSlot].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_SceneActorSlot].vx             = 0;
                    g_SpawnedActors[g_SceneActorSlot].layer          = 0x3C;
                }
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (!(g_SpawnedActors[g_SceneActorSlot].header.flags & 1)) {
                g_ScenarioState.sub_step = 8;
                g_ScriptVars[0]++;
            }
            break;
        case 8:
            if (g_ScriptVars[0] == 0xB) {
                g_SceneActorSlot = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type         = 0x81;
                }
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (g_ScriptVars[0] == 0xC) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 10;
            }
            break;
        case 10:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 60;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 11;
            }
            break;
        case 11:
            if (--g_ScenarioState.timer == 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                SCENARIO_MESSAGE_WAIT(MSG_SCENA13_020, 12);
            }
            break;
        case 12:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SYS_SetFlag(g_SceneFlags, 0x22);
                SYS_ClearFlag(g_SceneFlags, 0x21);
                Game_RequestAreaChange(AREA_ID_DRAGNIER_SURFACE, 0x90000, 0x4C0000,
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                g_GameEntryMode          = GAME_NONE;
                g_GameRequestType        = GAME_NONE;
                g_ScenarioState.sub_step = 13;
            }
            break;
        case 13:
            if (WINDOW_EFFECT_IDLE()) {
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 14;
            }
            break;
        case 14:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.sub_step = 15;
                g_ScriptVars[0]++;
            }
            break;
        case 15:
            if (g_ScriptVars[0] == 0) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 0x12);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                g_GameFlags |= 0x10;
            }
            break;
        case 20:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA13_038, 21);
            break;
        case 21:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 25:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_RunScenario(7);
                Scene_SetupParty(7);
                g_Game.members[2].pos.x.fixed = g_ScriptActor->pos.x.fixed;
                g_Game.members[2].pos.y.fixed = g_ScriptActor->pos.y.fixed;
                COORD_INT(g_Game.members[2].pos.z) =
                    Area_HeightSample(g_Game.members[2].pos.x.fixed, g_Game.members[2].pos.y.fixed);
                g_ScriptActor->header.flags = 0;
                g_ScenarioState.sub_step    = 26;
            }
            break;
        case 26:
            if (g_ScriptVars[0] == 2) {
                SYS_SetFlag(g_SceneFlags, 0x14);
                SYS_ClearFlag(g_SceneFlags, 0x22);
                Game_RequestAreaChange(AREA_ID_DRAGNIER_SURFACE, 0x78000, 0x508000, 0x88);
                g_GameEntryMode          = GAME_NONE;
                g_GameRequestType        = GAME_NONE;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 27;
            }
            break;
        case 27:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                SCENARIO_MESSAGE_WAIT(MSG_SCENA13_042, 28);
            }
            break;
        case 28:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SYS_SetFlag(g_SceneFlags, 0x15);
                Game_RequestAreaChange(AREA_ID_DRAGNIER_SURFACE, 0xC8000, 0x218000, 0x89);
                g_ScenarioState.sub_step = 29;
            }
            break;
        case 29:
            if (g_ScriptVars[0] == 0xA) {
                g_ScenarioState.sub_step = 30;
            }
            break;
        case 30:
            if (g_ScriptVars[0] == 0) {
                Game_ClearScriptActive();
                g_GameFlags &= ~0x10;
                SYS_SetFlag(g_SceneFlags, 0x16);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* Bytes between the placed rows, from the data unit. */
const u8 D_801F6DF8[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
