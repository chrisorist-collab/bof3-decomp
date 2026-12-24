/* scena15: character swap. */
#include "scena15_00.h"
#include "menu/save_data.h"

/* func_801FC100 */
static void Scene_SpawnRoomActors(void);

/* Step script: the cutscene that swaps the party's loaded character, then the area changes that follow it. */
/* func_801FB788 */
MATCH void Scene_CharacterSwapRun(void) {
    SpawnedActor* actor;
    s32           slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            EMI_ArchiveLoad(0x292);
            Scene_SetupParty(0);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x10) {
                slot = Actor_FindFreeSpawned() & BYTE_MASK;
                if (slot != 0xFF) {
                    actor               = &g_SpawnedActors[slot];
                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->pos.x.fixed  = 0x3B8000;
                    actor->type         = 0x88;
                    actor->area_slot    = 1;
                    actor->pos.y.fixed  = 0x220000;
                    COORD_SET_INT(actor->pos.z, 0x800);
                    actor->vx        = 0x3F8000;
                    actor->selection = 0x220000;
                    actor->vz        = TO_COORD(0x600);
                }
                g_ScenarioState.timer    = 32;
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (--g_ScenarioState.timer == 0) {
                g_ScriptVars[3]          = 0x18;
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (g_ScriptVars[3] == 0) {
                Scene_SetupParty(7);
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (EMI_IsReady() && g_ScriptVars[0] == 0xF) {
                g_SceneActorSlot = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type         = 0xA0;
                }
                SND_StartDecrescendo(0, 0, BGM_CUE_LEVEL_DEFAULT, 0x10);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 0x11) {
                g_SceneActorSlot = Actor_FindFreeSpawned();
                if (g_SceneActorSlot != 0xFF) {
                    g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActorSlot].type         = 0x9F;
                    g_ScenarioState.sub_step                       = 6;
                }
                SND_SeqStop(0, 0);
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0x12) {
                g_ScenarioState.timer    = 30;
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (--g_ScenarioState.timer == 0) {
                SND_BGMRequest(0xA2);
                g_ScenarioState.sub_step = 8;
                g_ScriptVars[0]++;
            }
            break;
        case 8:
            if (g_ScriptVars[0] == 0x14 && EMI_IsReady()) {
                Area_ScrollStartRoute(1);
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (g_ScriptVars[0] == 0x15) {
                g_ScenarioState.sub_step = 10;
            }
            break;
        case 10:
            if (g_ScriptVars[0] == 0x16) {
                u8* loaded;

                loaded            = &g_SaveData.emi_loaded_character_index;
                g_ScenePulseTimer = *loaded;
                EMI_PartyLoad(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_GARR, EMI_FAMILY_PL);
                if (g_ScenePulseTimer != *loaded) {
                    g_ScenePulseTimer = *loaded;
                    *loaded           = 0xFF;
                } else {
                    g_ScenePulseTimer = 0xFF;
                }
                g_ScenarioState.timer    = 60;
                g_ScenarioState.sub_step = 11;
            }
            break;
        case 11:
            if (g_ScenarioState.timer == 0) {
                if (!EMI_IsReady()) {
                    break;
                }
                if (g_ScenePulseTimer != 0xFF) {
                    u8* loaded = &g_SaveData.emi_loaded_character_index;

                    *loaded = g_ScenePulseTimer;
                    Scene_RunScenario(0);
                    *loaded = 0xFF;
                    EMI_PartyLoadCode(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_GARR);
                    *loaded = g_ScenePulseTimer;
                } else {
                    Scene_RunScenario(0);
                }
                Scene_SetupParty(8);
                Scene_SpawnRoomActors();
                g_ScriptVars[0]++;
                SND_BGMPlay(0xA2, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_SpawnedActors[g_SceneActorSlot].header.mode++;
                g_ScenarioState.sub_step = 12;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 0x2B && EMI_IsReady()) {
                SYS_SetFlag(g_SceneFlags, 9);
                Game_RequestAreaChange(AREA_ID_DESERT_MANMO, 0x120000, 0x140000, AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_GamePrevSelection      = 0x95;
                g_ScenarioState.sub_step = 13;
            }
            break;
        case 13:
            if (g_ScriptVars[0] == 1) {
                Game_RequestAreaChange(AREA_ID_WYNDIA_WORLD_MAP, 0xF8000, 0x358000,
                                       AREA_ENTRY_MAP_LOADING | FACING_LEFT);
                g_GameRequestType        = 1;
                g_GamePrevSelection      = 0xA2;
                g_ScenarioState.sub_step = 14;
            }
            break;
        case 14:
            if (g_ScriptVars[0] == 2) {
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MYRIA_ROOM, 0x320000, 0x270000, 0x89);
                g_GamePrevSelection      = 0xA2;
                g_GameEntryMode          = UI_MODE_FADE_OUT;
                g_ScenarioState.sub_step = 15;
            }
            break;
        case 15:
            if (g_ScriptVars[0] == 0xD) {
                SYS_SetFlag(g_SceneFlags, 0xA);
                Game_RequestAreaChange(AREA_ID_DRAGNIER_WORLD_MAP, 0x180000, 0x270000, AREA_ENTRY_MAP_LOADING);
                g_GameRequestType        = 1;
                g_GamePrevSelection      = 0xA2;
                g_ScenarioState.sub_step = 16;
            }
            break;
        case 16:
            if (g_ScriptVars[0] == 0) {
                SYS_SetFlag(g_SceneFlags, 0xA);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MYRIA_ROOM, 0x2F8000, 0x278000, 0x8A);
                g_GameRequestType        = GAME_NONE;
                g_GamePrevSelection      = GAME_NONE;
                g_GameEntryMode          = UI_MODE_FADE_OUT;
                g_ScenarioState.sub_step = 17;
            }
            break;
        case 17:
            if (WINDOW_EFFECT_IDLE()) {
                SCENARIO_MESSAGE_WAIT(MSG_SCENA15_030, 18);
            }
            break;
        case 18:
            if (g_GameRequest != GAME_REQUEST_MESSAGE && EMI_IsReady()) {
                SND_BGMPlay(0xA2, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScriptVars[0]          = 1;
                g_ScenarioState.sub_step = 19;
            }
            break;
        case 19:
            if (g_ScriptVars[0] == 0x14) {
                g_ScriptVars[0]++;
                g_ScenarioState.timer    = 90;
                g_ScenarioState.sub_step = 20;
            }
            break;
        case 20:
            if (g_ScriptVars[0] == 0x26 && --g_ScenarioState.timer == 0) {
                Scene_SpawnActor(0x13, -0x2AA, g_AreaCameraAngle.vy, 0x5E, 0x40, 0);
                g_ScenarioState.sub_step = 21;
            }
            break;
        case 21:
            if (g_ScriptVars[0] == 0x2B) {
                Scene_SpawnActor(0x13, -0x2AA, g_AreaCameraAngle.vy, ANGLE_45, 0x28, 0);
                g_ScenarioState.sub_step = 22;
            }
            break;
        case 22:
            if (g_ScriptVars[0] == 0x3C) {
                SND_BGMRequest(0x79);
                g_ScenarioState.sub_step = 23;
            }
            break;
        case 23:
            if (g_ScriptVars[0] == 0x3F && EMI_IsReady()) {
                g_ScenarioState.sub_step = 24;
                g_ScriptVars[0]++;
            }
            break;
        case 24:
            if (g_ScriptVars[0] == 0) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 0xB);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* func_801FC100 */
MATCH static void Scene_SpawnRoomActors(void) {
    u8 i;

    for (i = 0; i < 3; i++) {
        g_ScratchPad.cells.halves[0] = Actor_FindFreeField();
        if (g_ScratchPad.cells.halves[0] != GAME_NONE) {
            Actor_SpawnFromRecord(&g_MyriaActorSpawns[i * 17]);
        }
    }
    for (i = 0; i < 2; i++) {
        g_ScratchPad.cells.halves[0] = Actor_FindFreeField();
        if (g_ScratchPad.cells.halves[0] != GAME_NONE) {
            Actor_SpawnPartyFromRecord(&g_MyriaPartySpawns[i * 16]);
        }
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6DC0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
