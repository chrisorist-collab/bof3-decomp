/* scena08: dauna mine worker. */
#include "scena08_00.h"

/* func_801FB8A0 */
MATCH void Scene_RunMineWages(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[0] = 0x0A;
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 5);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_Actors[g_ScriptVars[3]].header.flags & ACTOR_FLAG_OFFSCREEN) {
                Scene_SetupParty(2);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 5:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA08_036, 6);
            break;
        case 6:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 10:
            if (g_ScriptVars[0] == 0x0A) {
                g_ScriptVars[0] = 0;
                SYS_SetFlag(g_SceneFlags, 6);
                Party_AddZenny(3000, 0);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                Game_ClearScriptActive();
                Game_RequestAreaChange(AREA_ID_DAUNA_MINE_ADULT, TO_COORD(44), TO_COORD_HALF(14), FACING_RIGHT);
                g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
            }
            break;
    }
}

/* func_801FBA70 */
MATCH void Scene_RunMineDeparture(void) {
    u8            index;
    SpawnedActor* actor;

    switch (g_ScenarioState.sub_step) {
        case 0:
            Game_RequestAreaChange(AREA_ID_DAUNA_MINE_WORKER, TO_COORD(78), TO_COORD(52),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN);
            g_GamePrevSelection      = GAME_NONE;
            g_ScenarioState.sub_step = 100;
            break;
        case 100:
            if (g_GameArea.area_id == AREA_ID_DAUNA_MINE_WORKER) {
                index = Actor_FindFreeSpawned();
                if (index != GAME_NONE) {
                    actor               = &g_SpawnedActors[index];
                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x57;
                }
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 0x1) {
                Game_RequestAreaChange(AREA_ID_CAMP_BEFORE_ANGEL_TOWER, TO_COORD_HALF(61), TO_COORD_HALF(13),
                                       AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                g_GameRequestType        = GAME_NONE;
                g_GamePrevSelection      = GAME_NONE;
                g_ScenarioState.sub_step = 2;
            }
            /* fallthrough */
        case 2:
            if (g_ScriptVars[0] == 0x2) {
                Game_RequestAreaChange(AREA_ID_CAMP_BEFORE_ANGEL_TOWER, TO_COORD_HALF(19), TO_COORD(24),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0x6) {
                g_AreaSceneMode          = 1;
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 0x8) {
                Char_RebuildPartyStats();
                SYS_SetFlag(g_SceneFlags, 7);
                Game_RequestAreaChange(AREA_ID_DAUNA_WORLD_MAP, TO_COORD(27), TO_COORD(33), FACING_RIGHT);
                g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6CB8[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
