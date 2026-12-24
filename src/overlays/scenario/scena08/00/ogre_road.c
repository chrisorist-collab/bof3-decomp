#include "scena08_00.h"
#include "menu/save_data.h"
#include "overlays/scenario/scenario.h"

/* scena08: one object of the overlay link; its role is not known yet. */

/* Runs the scene script one step per frame, keyed on g_ScenarioState.step. */
/* func_801FBCA4 */
MATCH void Scene_OgreRoadRun(void) {
    SpawnedActor* actor;
    u8            slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            SND_StartDecrescendo(g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot,
                                 g_BGMTracks[g_SaveData.snd_bgm_id].sequence, BGM_CUE_LEVEL_DEFAULT, 0x20);
            g_ScenarioState.timer    = 32;
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScenarioState.timer-- == 0) {
                SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, 0x20);
                g_ScriptVars[0] = 0;
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] == 1) {
                slot                 = Actor_FindFreeSpawned();
                g_SceneActiveCamSlot = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActiveCamSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.x = -0x318;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_SceneActiveCamSlot].layer          = 0x1E;
                }
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (!(g_SpawnedActors[g_SceneActiveCamSlot].header.flags & 1)) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != GAME_NONE) {
                    actor               = &g_SpawnedActors[slot];
                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x5F;
                    actor->header.mode  = 0;
                }
                slot                 = Actor_FindFreeSpawned();
                g_SceneActiveCamSlot = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActiveCamSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.z = 0x1C;
                    g_SpawnedActors[g_SceneActiveCamSlot].layer          = 0xB4;
                }
                g_ScenarioState.sub_step = 4;
                g_ScriptVars[0]++;
            }
            break;
        case 4:
            if (!(g_SpawnedActors[g_SceneActiveCamSlot].header.flags & 1)) {
                slot                 = Actor_FindFreeSpawned();
                g_SceneActiveCamSlot = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActiveCamSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.y = 0;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_SceneActiveCamSlot].layer          = 0x5A;
                }
                g_ScriptVars[0]++;
                Game_BattleStartEncounter(TO_COORD(0x43), TO_COORD(0x38), 0x21);
                Scene_SetupParty(1);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (!(g_SpawnedActors[g_SceneActiveCamSlot].header.flags & 1)) {
                g_ScenarioState.sub_step = 6;
                g_ScriptVars[0]++;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 5) {
                Game_BattleStartScripted(BATTLE_ENC_WERETIGER);
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 8:
            g_ScriptVars[0] = 0;
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 8);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
            break;
    }
}

/* Bytes between the placed rows, from the data unit. */
const u8 D_801F6CE0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
