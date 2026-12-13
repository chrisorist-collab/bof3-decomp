/* scena08: scenario triggers. */
/* FAKE: retail re-reads each scroll target right after storing it. */
#define FAKE_DECL_AREA_SCROLL_TARGET_VOLATILE
#define FAKE_DECL_AREA_SCROLL_TARGET_Y_VOLATILE
#include "scena08_00.h"
#include "menu/save_data.h"

static void Scene_SpawnTwoPartyActors(void);
static void Scene_SetUpRei(void);

/* func_801FC21C */
MATCH void Scene_RunMcNeilRest(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScenarioState.timer-- == 0) {
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 0) {
                SYS_SetFlag(g_SceneFlags, 9);
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 10:
            Game_RequestAreaChange(AREA_ID_MCNEIL, TO_COORD(92), TO_COORD_HALF(73),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScriptVars[0] == 12) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 12;
            }
            break;
        case 12:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = 0;
                Char_RebuildPartyStats();
                SND_BGMPause(g_SaveData.snd_bgm_id);
                SND_XAStartStream(0, 1);
                g_ScenarioState.sub_step = 13;
            }
            break;
        case 13:
            if (SND_XAIsIdle() != 0) {
                SND_BGMResume(g_SaveData.snd_bgm_id);
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 14;
            }
            break;
        case 14:
            if (WINDOW_EFFECT_IDLE()) {
                SYS_SetFlag(g_SceneFlags, 11);
                g_ScenarioState.sub_step = 15;
                g_ScriptVars[0]++;
            }
            break;
        case 15:
            if (g_ScriptVars[0] == 0) {
                g_ScriptActor->vars[3] = 5;
                g_ScriptActor->args[0] = 1;
                g_ScriptActor->args[1] = 3;
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* Scene 08 step script: the balcony scene, the party transition and the return to the world map. */
/* func_801FC45C */
MATCH void Scene_RunHouseMemory(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (!WINDOW_EFFECT_BUSY()) {
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BALIO_SUNDER, 0x138000, 0x238000,
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
                g_GameRequestType        = GAME_NONE;
                g_GameEntryMode          = GAME_NONE;
                g_GamePrevSelection      = GAME_NONE;
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (!WINDOW_EFFECT_BUSY()) {
                UI_MessageStartArea(0x27);
                g_GameRequest            = GAME_REQUEST_MESSAGE;
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                SND_BGMStart(0xC, BGM_CUE_LEVEL_DEFAULT, 0x20);
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 3;
            }
            break;
        case 3:
            if (!WINDOW_EFFECT_BUSY()) {
                g_ScriptVars[0]          = 1;
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (g_ScriptVars[0] == 2) {
                slot                 = Actor_FindFreeSpawned();
                g_SceneActiveCamSlot = slot;
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags                   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActiveCamSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.x = -0x44C;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.z = 0x124;
                    g_SpawnedActors[g_SceneActiveCamSlot].layer          = 0x40;
                }
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 5) {
                UI_ModeSet(UI_MODE_LAYER_FADE_OUT);
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (!WINDOW_EFFECT_BUSY()) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                SYS_SetFlag(g_SceneFlags, 0xC);
                Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_AFTER_BALIO_SUNDER, g_SceneSavedPosX, g_SceneSavedPosY,
                                       g_SceneSavedFacing);
                g_GameEntryMode          = GAME_NONE;
                g_GameRequestType        = GAME_NONE;
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            if (!WINDOW_EFFECT_BUSY() && g_GameRequest != 5) {
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                g_ScriptVars[0] = 0;
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 10:
            if (g_ScenarioState.timer-- == 0) {
                Game_ClearScriptActive();
                Scene_SetupParty(0);
                g_ScenarioState.sub_step = 11;
            }
            break;
        case 11:
            if (g_ScriptVars[0] == 2) {
                slot                 = Actor_FindFreeSpawned();
                g_SceneActiveCamSlot = slot;
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags                   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActiveCamSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.z = 0x2B0;
                    g_SpawnedActors[g_SceneActiveCamSlot].layer          = 0x20;
                    g_ScenarioState.sub_step                             = 12;
                    g_ScenarioState.timer                                = 0x20;
                    SND_StartDecrescendo(g_SelectionSepSlots[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                                         g_SelectionSequences[g_SaveData.snd_bgm_id * BGM_TRACK_SIZE],
                                         BGM_CUE_LEVEL_DEFAULT, 0x20);
                }
            }
            break;
        case 12:
            if (g_ScenarioState.timer-- == 0) {
                SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, 0x20);
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                g_ScenarioState.sub_step = 13;
                g_ScriptVars[0]++;
            }
            break;
        case 13:
            if (g_ScriptVars[0] == 6) {
                slot                 = Actor_FindFreeSpawned();
                g_SceneActiveCamSlot = slot;
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags                   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActiveCamSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_SceneActiveCamSlot].layer          = 0x20;
                    g_ScenarioState.sub_step                             = 14;
                }
            }
            break;
        case 14:
            if (!(g_SpawnedActors[g_SceneActiveCamSlot].header.flags & 1)) {
                g_GameFlags |= 0x20;
                g_ScriptVars[0]        = g_ScriptVars[0] + 1;
                g_SceneReunionOrder[0] = g_SaveData.party.order[PARTY_ORDER_BATTLE][0];
                g_SceneReunionOrder[1] = g_SaveData.party.order[PARTY_ORDER_BATTLE][1];
                Game_ScenarioDispatch(0);
                Scene_SpawnTwoPartyActors();
                g_ScenarioState.sub_step = 15;
            }
            break;
        case 20:
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (g_ScriptVars[0] == 10) {
                slot                 = Actor_FindFreeSpawned();
                g_SceneActiveCamSlot = slot;
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags                   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActiveCamSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.z = 0x13A;
                    g_SpawnedActors[g_SceneActiveCamSlot].layer          = 0x40;
                    g_ScenarioState.sub_step                             = 22;
                }
            }
            break;
        case 22:
            if (g_ScriptVars[0] == 0x12) {
                slot                 = Actor_FindFreeSpawned();
                g_SceneActiveCamSlot = slot;
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags                   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActiveCamSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.z = 0x360;
                    g_SpawnedActors[g_SceneActiveCamSlot].layer          = 0x20;
                    Area_ScrollStartRoute(0);
                    g_ScenarioState.sub_step = 23;
                    g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
                }
            }
            break;
        case 23:
            if (g_ScriptVars[0] == 0x16) {
                slot                 = Actor_FindFreeSpawned();
                g_SceneActiveCamSlot = slot;
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags                   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActiveCamSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_SceneActiveCamSlot].layer          = 0x20;
                    g_ScenarioState.sub_step                             = 24;
                }
            }
            break;
        case 24:
            if (g_ScriptVars[0] == 0x1A) {
                Game_ClearScriptActive();
                SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                SYS_SetFlag(g_SceneFlags, 0xD);
                g_ScenarioState.timer    = 0x3C;
                g_ScenarioState.sub_step = 25;
            }
            break;
        case 25:
            if (g_ScenarioState.timer-- == 0) {
                SND_BGMStart(g_GamePrevSelection, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.sub_step = 26;
            }
            break;
        case 26:
            if (g_UIMessageState.request == 0xE && g_GameRequest == GAME_REQUEST_MESSAGE) {
                g_SceneSavedFacing = g_ScriptActor - g_Actors;
                g_SceneSavedPosX   = g_ScriptActor->pos.x.fixed;
                g_SceneSavedPosY   = g_ScriptActor->pos.y.fixed;
                Scene_SetupParty(2);
                g_ScenarioState.sub_step = 27;
            }
            break;
        case 27:
            if (g_ScriptVars[0] == 0) {
                SYS_SetFlag(g_SceneFlags, 0xE);
                g_GameFlags &= ~0x20;
                g_Actors[g_SceneSavedFacing].header.flags = 0;
                Scene_RunScenario(2);
                g_SaveData.party.order[PARTY_ORDER_BATTLE][0] = g_SceneReunionOrder[0];
                g_SaveData.party.order[PARTY_ORDER_BATTLE][1] = g_SceneReunionOrder[1];
                g_Game.members[1].pos.x.fixed                 = g_SceneSavedPosX;
                g_Game.members[1].pos.y.fixed                 = g_SceneSavedPosY;
                COORD_INT(g_Game.members[1].pos.z)            = Area_HeightSample(g_SceneSavedPosX, g_SceneSavedPosY);
                g_ScenarioState.step                          = 0;
                g_ScenarioState.sub_step                      = 0;
            }
            break;
    }
}

/* func_801FD07C */
MATCH static void Scene_SpawnTwoPartyActors(void) {
    s16* counter;
    s32  first;
    s32  second;

    first            = Actor_FindFreeField();
    g_SceneSavedPosX = first;
    if (first == GAME_NONE) {
        return;
    }
    g_Actors[first].header.flags = ACTOR_FLAG_IN_USE;
    second                       = Actor_FindFreeField();
    g_SceneSavedPosY             = second;
    if (second == GAME_NONE) {
        g_Actors[g_SceneSavedPosX].header.flags = 0;
        return;
    }
    g_Actors[second].header.flags = ACTOR_FLAG_IN_USE;
    /* kept: one base register for both writes; writing the view member directly adds four bytes. */
    counter                       = &g_ScratchPad.cells.halves[0];
    *counter                      = g_SceneSavedPosX;
    Actor_SpawnPartyFromRecord(g_SceneReunionRecords);
    Script_Begin(0x4C, 0);
    *counter = g_SceneSavedPosY;
    Actor_SpawnPartyFromRecord(g_SceneReunionRecords + 0x10);
    Script_Begin(0x36, 0);
}

/* func_801FD1A4 */
MATCH void Scene_RunManorVisit(void) {
    SpawnedActor* record;
    u8*           progress;
    u8            progress_value;
    u16*          countdown;
    u16           countdown_value;
    u8            object_index;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] != 8) {
                break;
            }
            Area_ScrollStartRoute(0);
            g_ScenarioState.sub_step = 1;
            g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
            break;
        case 1:
            progress       = &g_ScriptVars[0];
            progress_value = *progress;
            if ((progress_value & BYTE_MASK) != 0x14) {
                break;
            }
            *progress                = progress_value + 1;
            g_ScenarioState.timer    = 0x78;
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            countdown       = &g_ScenarioState.timer;
            countdown_value = *countdown - 1;
            *countdown      = countdown_value;
            if (countdown_value != 0) {
                break;
            }
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            Game_ClearScriptActive();
            Game_RequestAreaChange(AREA_ID_FARM, TO_COORD(25), TO_COORD(16),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            SYS_SetFlag(g_SceneFlags, 0xF);
            goto reset;
        case 4:
            break;
        case 5:
            Scene_SetupParty(5);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] != 5) {
                break;
            }
            object_index                = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = object_index;
            if (object_index != 0xFF) {
                record               = &g_SpawnedActors[object_index];
                record->header.flags = ACTOR_FLAG_IN_USE;
                record->type         = 0x5F;
                record->header.mode  = 6;
            }
            g_ScenarioState.timer    = 0x1E;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            countdown       = &g_ScenarioState.timer;
            countdown_value = *countdown - 1;
            *countdown      = countdown_value;
            if (countdown_value != 0) {
                break;
            }
            g_ScriptVars[0] = 0;
            Game_ClearScriptActive();
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
            SYS_SetFlag(g_SceneFlags, 0x10);
            Game_RequestAreaChange(AREA_ID_MCNEIL_MANOR_AREA, TO_COORD_HALF(25), TO_COORD(81), FACING_UP);
        reset:
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801FD400 */
MATCH void Scene_RunSynCity(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            Game_ClearScriptActive();
            Scene_SetupParty(1);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 10:
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -748;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 182;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x20;
                g_ScenarioState.sub_step                                    = 11;
            }
            break;
        case 11:
            if (g_ScriptVars[0] == 0x6) {
                slot                 = Actor_FindFreeSpawned();
                g_SceneActiveCamSlot = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_SceneActiveCamSlot].type           = 0x13;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.x = -682;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_SceneActiveCamSlot].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_SceneActiveCamSlot].layer          = 0x20;
                    g_ScenarioState.sub_step                             = 12;
                }
            }
            break;
        case 12:
            if ((g_SpawnedActors[g_SceneActiveCamSlot].header.flags & ACTOR_FLAG_IN_USE) == 0) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 0x14);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
    }
}

/* Step script: the party loads, the Rei collapse cutscene, the scripted battle and the chapter advance. */
/* func_801FD704 */
MATCH void Scene_RunMikbaFight(void) {
    u8  slot;
    s32 x;
    s32 y;

    switch (g_ScenarioState.sub_step) {
        case 0:
            Scene_SetupParty(0);
            EMI_PartyLoadCode(7, 8, 4);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            g_AreaScrollTargetX      = TO_COORD(23);
            g_PartyPos.x.fixed       = TO_COORD(23);
            g_AreaScrollTargetY      = TO_COORD(15);
            g_PartyPos.y.fixed       = TO_COORD(15);
            g_ScenarioState.sub_step = 2;
            g_AreaCameraSpeed        = g_RouteSpeedScale[5] * 8;
            break;
        case 2:
            if (!EMI_IsReady()) {
                break;
            }
            if (g_AreaCameraMoving != 0) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                SpawnedActor* actor = &g_SpawnedActors[slot];

                actor->header.flags = ACTOR_FLAG_IN_USE;
                actor->type         = 0x5F;
                actor->header.mode  = 8;
            }
            g_ScenarioState.timer    = 0x10;
            g_ScenarioState.sub_step = 100;
            break;
        case 100:
            if (!TIMER_EXPIRED(g_ScenarioState.timer)) {
                break;
            }
            EMI_PartyLoad(7, 8, 4, 0);
            g_ScenarioState.sub_step = 3;
            g_ScriptVars[0]++;
            break;
        case 3:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            if (!EMI_IsReady()) {
                break;
            }
            Scene_RunScenario(5);
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 4;
            g_ScriptVars[0]++;
            break;
        case 4:
            if (g_ScriptVars[0] != 8) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                SpawnedActor* actor = &g_SpawnedActors[slot];

                actor->header.flags = ACTOR_FLAG_IN_USE;
                actor->type         = 0x60;
                actor->header.mode  = 0;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            g_ScenarioState.timer    = 0xC;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (!TIMER_EXPIRED(g_ScenarioState.timer)) {
                break;
            }
            g_ScenarioState.sub_step = 6;
            g_ScriptVars[0]++;
            break;
        case 6:
            if (g_ScriptVars[0] != 0x17) {
                break;
            }
            g_AreaDrawFlags = 0;
            SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, 0x20);
            SCENARIO_MESSAGE_WAIT(MSG_SCENA08_009, 7);
            break;
        case 7: {
            u8* state = &g_GameRequest;
            u8* slots = (u8*)g_CharSlot;

            if (*state == GAME_REQUEST_MESSAGE) {
                break;
            }
            Scene_SetUpRei();
            *state = 6;
            g_SaveData.characters[slots[CHAR_ID_RYU_ADULT]].party_flags |= 0x02;
            g_SaveData.characters[slots[CHAR_ID_REI]].party_flags |= 0x02;
            g_SaveData.characters[slots[CHAR_ID_REI]].hp = 0;
            g_SaveData.characters[slots[CHAR_ID_REI]].status |= 0x6000;
            g_ScenarioState.sub_step = 8;
            break;
        }
        case 8: {
            u8* state = &g_GameRequest;

            if (*state != 0) {
                break;
            }
            *state                   = 1;
            D_80148660               = 1;
            g_ScenarioState.sub_step = 9;
            break;
        }
        case 9:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            Scene_SetupParty(2);
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            Game_BattleStartEncounter(TO_COORD(21), TO_COORD(25), 0x22);
            g_ScenarioState.sub_step = 10;
            break;
        case 10:
            if (g_ScriptVars[0] != 0x1A) {
                break;
            }
            Game_BattleStartScripted(BATTLE_ENC_MIKBA);
            g_ScenarioState.sub_step = 11;
            break;
        case 12:
            g_ScriptVars[0]++;
            Scene_SetupParty(3);
            g_ScenarioState.sub_step = 13;
            SYS_SetFlag(g_SceneFlags, 0x15);
            break;
        case 13:
            if (g_ScriptVars[0] != 0x1E) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 14;
            break;
        case 14:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            Scene_RunScenario(6);
            Game_RequestAreaChange(AREA_ID_MIKBA_CHECKPOINT, TO_COORD(17), TO_COORD(23),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            g_GamePrevSelection      = GAME_NONE;
            g_ScenarioState.timer    = 0x78;
            g_ScenarioState.sub_step = 15;
            break;
        case 15:
            if (!TIMER_EXPIRED(g_ScenarioState.timer)) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            SND_BGMStart(0x73, BGM_CUE_LEVEL_DEFAULT, 0x20);
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step = 16;
            g_ScriptVars[0]++;
            break;
        case 16:
            if (g_ScriptVars[0] != 0x3A) {
                break;
            }
            SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SND_XAStartStream(3, 1);
            g_ScenarioState.sub_step = 17;
            break;
        case 17:
            if ((u8)SND_XAIsIdle() == 0) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 18;
            break;
        case 18:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA08_034, 19);
            break;
        case 19: {
            u8* state = &g_GameRequest;
            u8* slots = (u8*)g_CharSlot;

            if (*state == GAME_REQUEST_MESSAGE) {
                break;
            }
            *state = 6;
            g_SaveData.characters[slots[CHAR_ID_RYU_ADULT]].party_flags |= 0x02;
            g_SaveData.characters[slots[CHAR_ID_REI]].party_flags &= ~0x02;
            g_ScenarioState.sub_step = 20;
            break;
        }
        case 20:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            SND_BGMStart(100, BGM_CUE_LEVEL_DEFAULT, 0x20);
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaScrollTargetX = g_Game.members[0].pos.x.fixed;
            x                   = g_AreaScrollTargetX;
            g_AreaScrollTargetY = g_Game.members[0].pos.y.fixed;
            y                   = g_AreaScrollTargetY;
            g_ScriptVars[0]     = 0;
            Area_ScrollAdvance(Area_HeightSample(x, y));
            Area_InitMapRenderer();
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            Game_ClearScriptActive();
            Scene_RequestChapterAdvance();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801FDF84 */
MATCH static void Scene_SetUpRei(void) {
    g_SaveData.characters[CHAR_INDEX_REI].exp += 10000;
    Char_ApplyLevelUps(CHAR_INDEX_REI);
    g_SaveData.characters[CHAR_INDEX_REI].equip.weapon = WEAPON_MOON_SWORD;
    g_SaveData.characters[CHAR_INDEX_REI].equip.shield = ARMOR_STEEL_GAUNTLETS;
    g_SaveData.characters[CHAR_INDEX_REI].equip.helmet = ARMOR_BANDANA;
    g_SaveData.characters[CHAR_INDEX_REI].equip.armor  = ARMOR_LIGHT_CLOTHING;
    Char_RebuildStats(&g_SaveData.characters[CHAR_INDEX_REI]);
    Char_HPRestore(CHAR_INDEX_REI, 0, 0);
    Char_APRestore(CHAR_INDEX_REI, 0, 0);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801FE058 */
MATCH void Scene_BeginMcNeilTalk(void) {
    g_ScriptVars[0] = 0;
    Game_SetScriptActive();
    g_ScenarioState.step     = 7;
    g_ScenarioState.timer    = 32;
    g_ScenarioState.sub_step = 0;
}

/* func_801FE0A0 */
MATCH void Scene_BeginMcNeilRest(void) {
    g_ScriptVars[0] = 0;
    Game_SetScriptActive();
    g_ScenarioState.step     = 7;
    g_ScenarioState.sub_step = 0xA;
}

/* func_801FE0E0 */
MATCH void Scene_BeginSynCity(void) {
    g_ScriptVars[0] = 0;
    Game_SetScriptActive();
    g_ScenarioState.step     = 10;
    g_ScenarioState.sub_step = 0;
    SYS_SetFlag(g_SceneFlags, 19);
}

/* func_801FE12C */
MATCH void Scene_ReplacePassportWithOldPassport(void) {
    s32 index;
    u8* item;

    item  = g_SaveData.vital_item_ids;
    index = 0;
    do {
        if (*item == 4) {
            *item = 0xE;
        }
        index += 1;
        item += 1;
    } while ((index & BYTE_MASK) < 0x20U);
}

/* func_801FE170 */
MATCH s8 Scene_CheckAdultStep(s32 x, s32 y) {
    if ((g_GameArea.area_id == AREA_ID_DAUNA_MINE_ADULT) && (x == TO_COORD(51) + COORD_HALF) &&
        ((FIX_INT(y) - 39) < 2U)) {
        if (SYS_TestFlag(g_SceneFlags, 6) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 4;
            g_ScenarioState.sub_step = 5;
            return 1;
        }
        if (SYS_TestFlag(g_SceneFlags, 7) == 0) {
            Game_SetScriptActive();
            *g_ScriptVars            = 0;
            g_ScenarioState.step     = 5;
            g_ScenarioState.sub_step = 0;
            return 1;
        }
    }
    if ((g_GameArea.area_id == AREA_ID_MOUNT_LEVETT) && (x == TO_COORD(56) + COORD_HALF) && ((FIX_INT(y) - 46) < 4U)) {
        SYS_SetFlag(g_SceneFlags, 22U);
    }
    return 0;
}

/* Starts the scene script for the cell at x, y in the mine, the Cedar Woods house, the farm, the Ogre Road and the Mikba checkpoint; returns 1 when one starts. */
/* func_801FE2A0 */
MATCH s8 Scene_CheckAdultArrive(s32 x, s32 y) {
    if (g_GameArea.area_id == AREA_ID_DAUNA_MINE_ADULT && !SYS_TestFlag(g_SceneFlags, 5) &&
        (u32)(FIX_INT(x) - 0x1C) < 2 && (u32)(FIX_INT(y) - 0x2B) < 2) {
        g_ScenarioState.step     = 4;
        g_ScenarioState.sub_step = 0;
        Game_SetScriptActive();
        return 1;
    }
    if (g_GameArea.area_id == AREA_ID_CEDAR_WOODS_HOUSE_AFTER_BALIO_SUNDER && SYS_TestFlag(g_SceneFlags, 0xB) &&
        !SYS_TestFlag(g_SceneFlags, 0xD)) {
        if (x == TO_COORD(0x2F) && y <= TO_COORD(0x1F) && g_ScenarioState.step != 8) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 8;
            g_ScenarioState.sub_step = 10;
            g_ScenarioState.timer    = 20;
            return 1;
        }
        if (x == TO_COORD(0x1B) && y == TO_COORD(0x11) && !SYS_TestFlag(g_SceneFlags, 0x18)) {
            SYS_SetFlag(g_SceneFlags, 0x18);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        if (x == TO_COORD(0x16) && y == TO_COORD(0xD) && !SYS_TestFlag(g_SceneFlags, 0x19)) {
            SYS_SetFlag(g_SceneFlags, 0x19);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
        }
        if (x == TO_COORD(0x11) && y == TO_COORD(0x13) && !SYS_TestFlag(g_SceneFlags, 0x1A)) {
            SYS_SetFlag(g_SceneFlags, 0x1A);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        }
        if (x == TO_COORD(7) && y == TO_COORD(0x13)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            Game_SetScriptActive();
            g_ScenarioState.step     = 8;
            g_ScenarioState.sub_step = 20;
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_FARM && !SYS_TestFlag(g_SceneFlags, 0x10) && SYS_TestFlag(g_SceneFlags, 0xF) &&
        y <= 0x38000 && (u32)(FIX_INT(x) - 0x1C) < 2) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 9;
        g_ScenarioState.sub_step = 5;
        return 1;
    }
    if (g_GameArea.area_id == AREA_ID_OGRE_ROAD && !SYS_TestFlag(g_SceneFlags, 8) && (u32)(FIX_INT(x) - 0x45) < 3 &&
        (u32)(FIX_INT(y) - 0x37) < 3) {
        g_ScratchPad.cells.bytes[0] = g_Game.members[0].facing;
        if (g_ScratchPad.cells.bytes[0] != 6 && g_ScratchPad.cells.bytes[0] != 7 && g_ScratchPad.cells.bytes[0] != 0) {
            g_ScenarioState.step     = 6;
            g_ScenarioState.sub_step = 0;
            Game_SetScriptActive();
            return 1;
        }
    }
    if (g_GameArea.area_id == AREA_ID_MIKBA_CHECKPOINT && SYS_TestFlag(g_SceneFlags, 0x14) &&
        !SYS_TestFlag(g_SceneFlags, 0x15)) {
        if (y >= TO_COORD(0xF) && (u32)(FIX_INT(x) - 0x20) < 6) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 0xB;
            g_ScenarioState.sub_step = 0;
            g_ScriptVars[0]          = 0;
            return 1;
        }
    }
    return 0;
}

/* func_801FE698 */
MATCH void Scene_SetPartyWhelp(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_GARR, CHAR_ID_WHELP, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_WHELP);
    Party_LoadPalettes();
}

/* func_801FE6DC */
MATCH void Scene_SetPartyRyuAdult(void) {
    g_SaveData.characters[g_CharSlot[10]].party_flags &= ~PARTY_FLAG_JOINED;
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
}

/* func_801FE740 */
MATCH void Party_JoinGarr(void) {
    Party_MemberJoin(CHAR_ID_GARR);
}

/* func_801FE760 */
MATCH void Party_LoadRyuGarr(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_GARR, CHAR_ID_REI, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_MemberJoin(CHAR_ID_GARR);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SetPartyRyuAdultGarrNinaAdult.inc.c"

/* func_801FE800 */
MATCH void Party_JoinRyuNinaReiAdult(void) {
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_MemberJoin(CHAR_ID_NINA_ADULT);
    Party_MemberJoin(CHAR_ID_REI);
    Party_LoadPalettes();
}

/* func_801FE840 */
MATCH void Party_LoadRyuNinaRei(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_NINA_ADULT, CHAR_ID_REI, EMI_FAMILY_PL);
    Party_JoinRyuNinaReiAdult();
}

/* func_801FE874 */
MATCH void Party_RemoveGarr(void) {
    Party_MemberRemove(CHAR_ID_GARR);
}
