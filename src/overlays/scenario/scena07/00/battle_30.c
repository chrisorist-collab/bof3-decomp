/* scena07: battle 30. */
#include "scena07_00.h"
#include "engine/game/00/game_00.h"

static void Scene_SpawnVolcanoRocks(void);

/* func_801FB914 */
MATCH void Scene_RunGisshanBattle(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            slot                         = Actor_FindFreeSpawned();
            g_Game.members[0].param.vars = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                      = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_Game.members[0].param.vars].type      = 6;
                g_SpawnedActors[g_Game.members[0].param.vars].area_slot = 1;
                g_SpawnedActors[g_Game.members[0].param.vars].vx        = 0;
                g_SpawnedActors[g_Game.members[0].param.vars].selection =
                    g_CharIndicatorHeights[g_Game.members[0].chr.character_id];
                g_SpawnedActors[g_Game.members[0].param.vars].screen_x = g_Game.members[0].screen_x.value;
                g_SpawnedActors[g_Game.members[0].param.vars].screen_y = g_Game.members[0].screen_y.value;
                g_ScenarioState.sub_step                               = 1;
            }
            break;
        case 1:
            if (g_SpawnedActors[g_Game.members[0].param.vars].header.flags & 1) {
                break;
            }
            g_ScriptVars[0] = 1;
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            Game_BattleStartEncounter(TO_COORD(74), TO_COORD(34), 0x1E);
            Scene_SetupParty(0);
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_ScriptVars[0] != 0xA) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                       = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type        = 0x3B;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.x.fixed = g_Actors[0].pos.x.fixed;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.y.fixed = g_Actors[0].pos.y.fixed;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].pos.z.fixed = g_Actors[0].pos.z.fixed + TO_COORD(256);
                g_ScenarioState.timer                                    = 140;
                g_ScenarioState.sub_step                                 = 5;
            }
            break;
        case 5:
            if (g_ScenarioState.timer == 0) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x33E;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0xA0;
                    g_ScriptVars[0]++;
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                    g_ScenarioState.sub_step = 6;
                }
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0xC) {
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_ScriptVars[0] != 0xD) {
                break;
            }
            g_ScenarioState.timer    = 0;
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScriptVars[0] == 0xE) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x90;
                    g_ScenarioState.sub_step                                    = 9;
                }
            }
            Scene_SpawnVolcanoRocks();
            g_ScenarioState.timer++;
            break;
        case 9:
            if (g_ScriptVars[0] == 0xF) {
                SND_BGMPlay(0x5E, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.timer    = 0;
                g_ScenarioState.sub_step = 10;
                break;
            }
            Scene_SpawnVolcanoRocks();
            g_ScenarioState.timer++;
            break;
        case 10:
            if (g_ScriptVars[0] != 0x12) {
                break;
            }
            Game_BattleStartScripted(BATTLE_ENC_GISSHAN);
            g_ScenarioState.sub_step = 11;
            break;
        case 12:
            SYS_SetFlag(g_SceneFlags, 3);
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801FC094 */
MATCH static void Scene_SpawnVolcanoRocks(void) {
    u8 i;
    u8 slot_index;

    for (i = 0; i < ARRAY_COUNT(g_SceneVolcanoSpawns); i++) {
        if (g_SceneVolcanoSpawns[i].timer != g_ScenarioState.timer) {
            continue;
        }
        slot_index = Actor_FindFreeSpawned();
        if (slot_index == GAME_NONE) {
            break;
        }
        g_SpawnedActors[slot_index].header.flags     = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot_index].type             = 0x18;
        g_SpawnedActors[slot_index].link             = 0x18;
        COORD_INT(g_SpawnedActors[slot_index].pos.x) = g_SceneVolcanoSpawns[i].x;
        COORD_INT(g_SpawnedActors[slot_index].pos.y) = g_SceneVolcanoSpawns[i].y;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2) + i % 3);
    }
}

/* func_801FC1C4 */
MATCH void Scene_RunUrkanCamp(void) {
    u8* step;

    step = &g_ScenarioState.sub_step;
    switch (*step) {
        case 0:
            Game_RequestAreaChange(AREA_ID_CAMP_BEFORE_ANGEL_TOWER, 0x120000, 0x180000, FACING_UP);
            g_GamePrevSelection = 0x4D;
            *step               = 1;
            break;
        case 1:
            if (WINDOW_EFFECT_IDLE()) {
                *step = 2;
            }
            break;
        case 2:
            if (*g_ScriptVars == 9) {
                SYS_SetFlag(g_SceneFlags, 7);
                Game_RequestAreaChange(AREA_ID_URKAN_TAPA_WORLD_MAP, 0x350000, 0x230000, FACING_RIGHT);
                g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
                Game_ClearScriptActive();
                g_ScenarioState.step = 0;
                *step                = 0;
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6CD0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
