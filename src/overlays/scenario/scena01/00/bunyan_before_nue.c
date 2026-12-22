/* scena01: bunyan before nue. */
#include "scena01_00.h"
#include "menu/save_data.h"

#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* Runs the scene script one step per frame, keyed on g_ScenarioState.step. */
/* func_801F9AA0 */
MATCH void Scene_RunBunyanRaid(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_UIMessageState.request == 2 && (g_UIMessageState.flags & 2) && SYS_TestFlag(g_ChestFlags, 4)) {
                Game_SetScriptActive();
                g_ScriptVars[0]          = 5;
                g_ScenarioState.sub_step = 1;
                g_ScenarioState.step     = 6;
            }
            break;
        case 1:
            SYS_SetFlag(g_SceneFlags, 6);
            g_ScenarioState.sub_step = 2;
            Scene_SetupParty(2);
            g_ScriptVars[3] = 0;
            break;
        case 2:
            if (g_ScriptVars[0] == 0xC) {
                SND_SeqStop(0, 1);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[0] == 0x23) {
                SCENARIO_RETURN_TO_START();
                g_ScriptVars[1] = 3;
                g_ScriptVars[2] = 3;
                g_ScriptVars[0] = 0;
                Game_ClearScriptActive();
            }
            break;
        case 10:
            if (g_ScriptVars[0] == 2) {
                SND_BGMPlay(10, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_AreaDrawFlags = 0;
                Area_ScrollStartRoute(1);
                g_ScenarioState.sub_step = 0xB;
            }
            break;
        case 11:
            if (g_ScriptVars[0] == 3) {
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 0xC;
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 0x1A) {
                g_ScenarioState.sub_step = 0xF;
                UI_ModeSet(UI_MODE_SLOW_FADE_OUT);
            }
            break;
        case 15:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.sub_step = 0x10;
                g_ScriptVars[2]          = 4;
                g_AreaDrawFlags          = 0;
                g_SaveData.characters[g_CharSlot[CHAR_ID_REI]].party_flags &= ~PARTY_FLAG_JOINED;
                Game_ScenarioDispatch(0);
                SYS_SetFlag(g_SceneFlags, 5);
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_BUNYAN_BEFORE_NUE, TO_COORD(0x32), TO_COORD(0x12),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            }
            break;
        case 16:
            if (g_GameRequest != GAME_REQUEST_MESSAGE && g_ScriptVars[0] == 1) {
                g_ScriptVars[0]          = 2;
                g_ScenarioState.sub_step = 0x11;
            }
            break;
        case 17:
            if (g_ScriptVars[0] == 5) {
                SND_BGMPlay(9, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x15;
                }
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x55;
                }
                g_ScenarioState.sub_step = 0x12;
            }
            break;
        case 18:
            if (g_ScriptVars[3] & 0x80) {
                g_GameState = &g_Game.members[0];
                SELF_SET(&g_Game.members[0]);
                g_ScenarioState.sub_step = 0x14;
                g_Game.members[0].u.field.flags &= 0xBF;
            } else if (g_ScriptVars[1] != 2 && g_PadStates[0].pressed == PADRup) {
                g_GameState = &g_Game.members[0];
                SELF_SET(&g_Game.members[0]);
                g_Game.members[0].u.field.flags |= 0x40;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 15));
                Script_Select(0x44);
                g_ScriptVars[1]          = 1;
                g_ScenarioState.sub_step = 0x13;
            }
            break;
        case 19:
            g_GameState = &g_Game.members[0];
            SELF_SET(&g_Game.members[0]);
            if (g_Game.members[0].script_pc == 0xC && g_Game.members[0].anim_delay == 1) {
                Script_Select(5);
                g_ScenarioState.sub_step = 0x12;
            }
            break;
        case 20:
            if (g_ScriptVars[2] & 0x80) {
                g_ScriptVars[0]          = 6;
                g_ScenarioState.sub_step = 0x19;
            } else {
                g_ScriptVars[0]          = 7;
                g_ScenarioState.sub_step = 0x15;
            }
            break;
        case 21:
            if (g_ScriptVars[0] == 0x1E) {
                g_ScriptVars[0]       = 0x1F;
                g_ScriptVars[1]       = 0;
                g_ScriptVars[2]       = 0;
                g_ScriptVars[3]       = 0;
                g_ScenarioState.timer = 0;
                SND_BGMPlay(9, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x15;
                }
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x55;
                }
                g_GameState = &g_Game.members[0];
                SELF_SET(&g_Game.members[0]);
                g_GameState = &g_Game.members[1];
                SELF_SET(&g_Game.members[1]);
                g_Game.members[0].u.field.flags |= 0x40;
                g_Game.members[1].u.field.flags |= 0x40;
                Scene_SetupParty(5);
                g_ScenarioState.sub_step = 0x12;
            }
            break;
        case 25:
            Scene_SetupParty(6);
            Area_ScrollStartRoute(2);
            g_ScenarioState.sub_step = 0x1A;
            break;
        case 26:
            if (g_ScriptVars[0] == 0xF && !g_AreaCameraMoving) {
                g_GameFlags ^= 0x10;
                SYS_SetFlag(g_SceneFlags, 7);
                Game_ClearScriptActive();
                g_ScriptVars[1]          = 0;
                g_ScriptVars[2]          = 0;
                g_ScriptVars[3]          = 0;
                g_ScenarioState.sub_step = 0;
                g_ScenarioState.timer    = 0;
                g_ScenarioState.step     = 0;
            }
            break;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawDimQuad.inc.c"

#include "shared/Actor_SeedPartySlot.inc.c"

/* func_801FA244 */
MATCH void Scene_ModeIdleSlot7(void) {
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6DB0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
