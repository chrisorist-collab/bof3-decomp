/* scena14: scenario triggers. */
#include "scena14_00.h"
#include "engine/game/00/game_00.h"

/* func_801FA904 */
static u16 Scene_ShowMemberReply(u8* tags, u16* messages);

/* func_801F9320 */
MATCH void Scene_RunMyriaStation(void) {
    u16*          timer;
    u8            slot;
    SpawnedActor* actor;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            if ((u8)Scene_SpawnActor(0x13, -0x318, g_AreaCameraAngle.vy, 0x150, 0x70, 0)) {
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            if ((u8)Scene_SpawnActor(0x13, -0x2AA, g_AreaCameraAngle.vy, ANGLE_45, 0x40, 0)) {
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 5:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Area_ScrollStartRoute(1);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0xE);
            g_ScenarioState.timer    = 120;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            g_ScenarioState.timer--;
            if (g_ScenarioState.timer != 0) {
                break;
            }
            g_ScriptVars[0]          = 2;
            g_ScenarioState.sub_step = 2;
            break;
        case 10:
            if (g_ScriptVars[0] != 0x1C) {
                break;
            }
            Game_BattleStartEncounter(0xB8000, 0x728000, 0x25);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[0] != 0x1E) {
                break;
            }
            g_Game.members[2].scale_flag = 1;
            g_Game.members[1].scale_flag = 1;
            g_Game.members[0].scale_flag = 1;
            g_ScenarioState.timer        = 16;
            g_ScenarioState.sub_step     = 0xC;
            break;
        case 12:
            timer = &g_ScenarioState.timer;
            (*timer)--;
            if (*timer != 0) {
                g_AreaCameraRefreshCount = 2;
                g_AreaCameraOffsetZ += 0x58;
            } else {
                slot = Actor_FindFreeSpawned();
                if (slot != GAME_NONE) {
                    actor               = &g_SpawnedActors[slot];
                    actor->header.flags = ACTOR_FLAG_IN_USE;
                    actor->type         = 0x8E;
                }
                *timer                   = 100;
                g_ScenarioState.sub_step = 0xD;
            }
            Scene_ShakeCameraY(4);
            break;
        case 13:
            g_ScenarioState.timer--;
            if (g_ScenarioState.timer == 0) {
                g_ScenarioState.timer    = 16;
                g_ScenarioState.sub_step = 0xE;
                g_ScriptVars[0]++;
            }
            Scene_ShakeCameraY(4);
            break;
        case 14:
            g_ScenarioState.timer--;
            if (g_ScenarioState.timer != 0) {
                g_AreaCameraRefreshCount = 2;
                g_AreaCameraOffsetZ -= 0x58;
            } else {
                Game_BattleStartScripted(BATTLE_ENC_CHIMERA);
                g_ScenarioState.sub_step = 0xF;
            }
            break;
        case 16:
            Game_ClearScriptActive();
            g_ScriptVars[0] = 0;
            g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
            SYS_SetFlag(g_SceneFlags, 0xF);
            goto clear_step;
        case 20:
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_028, 0x15);
            break;
        case 21:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            goto clear_script;
        case 30:
            g_ScriptVars[0] = 0;
            Scene_SetupParty(3);
            g_ScenarioState.sub_step = 0x1F;
            break;
        case 31:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            SND_BGMPause(g_SaveData.snd_bgm_id);
            SND_XAStartStream(2, 1);
            Item_VitalAdd(VITAL_ITEM_CARD_KEY_B);
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_029, 0x20);
            break;
        case 32:
            if (SND_XAIsIdle() == 0) {
                break;
            }
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            SND_BGMResume(g_SaveData.snd_bgm_id);
            g_ScenarioState.sub_step = 0x21;
            g_ScriptVars[0]++;
            break;
        case 2:
        case 33:
            if (g_ScriptVars[0] != 0) {
                break;
            }
        clear_script:
            Game_ClearScriptActive();
        clear_step:
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* Spawns an actor of type 0x94 into the free g_SpawnedActors slot g_SceneActorSlot. */
#define SCENE_SPAWN_SLOT_ACTOR()                               \
    g_SceneActorSlot = Actor_FindFreeSpawned();                \
    if (g_SceneActorSlot != GAME_NONE) {                       \
        g_SpawnedActors[g_SceneActorSlot].header.flags = 1;    \
        g_SpawnedActors[g_SceneActorSlot].type         = 0x94; \
    }

/* The same spawn, started in header mode 3. */
#define SCENE_SPAWN_SLOT_ACTOR_MODE3()                         \
    g_SceneActorSlot = Actor_FindFreeSpawned();                \
    if (g_SceneActorSlot != GAME_NONE) {                       \
        g_SpawnedActors[g_SceneActorSlot].header.flags = 1;    \
        g_SpawnedActors[g_SceneActorSlot].type         = 0x94; \
        g_SpawnedActors[g_SceneActorSlot].header.mode  = 3;    \
    }

/* Requests the area change with no entry mode, request type or previous selection. */
#define SCENE_AREA_CHANGE(area, x, y, entry)           \
    Game_RequestAreaChange((area), (x), (y), (entry)); \
    g_GameEntryMode     = GAME_NONE;                   \
    g_GameRequestType   = GAME_NONE;                   \
    g_GamePrevSelection = GAME_NONE

/* Scene 14's event script: one case per g_ScenarioState.step. */
/* func_801F9834 */
MATCH void Scene_RunEdenFlashback(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            Game_SetScriptActive();
            Scene_SetupParty(0);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[3] != 0x14) {
                break;
            }
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x4E);
            Game_RequestAreaChange(AREA_ID_EDEN_TEEPO_FIGHT, TO_COORD(38), TO_COORD(54),
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            if (g_SpawnedActors[g_SceneActorSlot].header.flags & 1) {
                break;
            }
            Scene_ShowMemberReply(g_EdenIntroOrder, g_EdenIntroMessages);
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[0]          = 0xA;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_ScriptVars[0] != 0xB) {
                break;
            }
            if ((u8)Scene_SpawnActor(0x31, -0x2AA, g_AreaCameraAngle.vy, ANGLE_45, 0x1E, 0)) {
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (g_SpawnedActors[g_SceneActorSlot].header.flags & 1) {
                break;
            }
            g_ScriptVars[0]++;
            Scene_ShowMemberReply(g_EdenReplyOrder, g_EdenReplyMessages);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 7;
            g_ScriptVars[0]++;
            break;
        case 7:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x12);
            Game_ClearScriptActive();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 10:
            g_ScriptVars[0] = 0xF;
            Scene_SetupParty(5);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[0] != 0x12) {
                break;
            }
            g_ScenarioState.sub_step = 0xC;
            for (g_ScratchPad.cells.bytes[0] = 0; g_ScratchPad.cells.bytes[0] < g_PartySize;
                 g_ScratchPad.cells.bytes[0]++) {
                if (g_Game.members[g_ScratchPad.cells.bytes[0]].chr.character_id == CHAR_ID_REI) {
                    Scene_SetupParty(6);
                    return;
                }
            }
            Scene_SetupParty(7);
            break;
        case 12:
            if (g_ScriptVars[0] != 0x23) {
                break;
            }
            SCENE_SPAWN_SLOT_ACTOR();
            g_ScenarioState.timer    = 90;
            g_ScenarioState.sub_step = 0xD;
            break;
        case 13:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_ScenarioState.sub_step = 0xE;
            g_ScriptVars[0]++;
            break;
        case 14:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x13);
            Game_RequestAreaChange(AREA_ID_CEDAR_WOODS_HOUSE_BALIO_SUNDER, TO_COORD(30), TO_COORD(11), FACING_UP_LEFT);
            g_GameRequestType        = GAME_NONE;
            g_ScenarioState.sub_step = 0xF;
            break;
        case 15:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step = 0x10;
            break;
        case 16:
            if (!WINDOW_EFFECT_BUSY()) {
                g_ScenarioState.sub_step = 0x11;
                g_ScriptVars[0]++;
            }
            /* fall through */
        case 17:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            Scene_SpawnActor(0x13, -0x2AA, g_AreaCameraAngle.vy, ANGLE_45, 0x80, 0);
            g_ScenarioState.sub_step = 0x12;
            break;
        case 18:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            SND_StartDecrescendo(g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot,
                                 g_BGMTracks[g_SaveData.snd_bgm_id].sequence, BGM_CUE_LEVEL_DEFAULT, 0x20);
            g_ScenarioState.sub_step = 0x13;
            break;
        case 19:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SND_SeqStop(g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot, g_BGMTracks[g_SaveData.snd_bgm_id].sequence);
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_048, 0x14);
            break;
        case 20:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0x15;
            break;
        case 21:
            SCENE_AREA_CHANGE(AREA_ID_MOUNT_MYRNEG, TO_COORD(3), TO_COORD(7), AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_ScenarioState.sub_step = 0x16;
            break;
        case 22:
        case 28:
        case 34:
        case 40:
        case 46:
        case 52:
        case 58:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Scene_GrayscalePalettes();
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step++;
            break;
        case 23:
        case 29:
        case 35:
        case 41:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.timer = 60;
            g_ScenarioState.sub_step++;
            break;
        case 24:
        case 30:
        case 36:
        case 42:
        case 48:
        case 54:
        case 60:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step++;
            break;
        case 25:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_039, 0x1A);
            break;
        case 26:
        case 32:
        case 38:
        case 44:
        case 50:
        case 56:
        case 62:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step++;
            break;
        case 27:
            SCENE_AREA_CHANGE(AREA_ID_MAEKYSS_GORGE, TO_COORD(30), TO_COORD(54),
                              AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
            g_ScenarioState.sub_step = 0x1C;
            break;
        case 31:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_065, 0x20);
            break;
        case 33:
            SCENE_AREA_CHANGE(AREA_ID_ANGEL_TOWER_GARR_FIGHT, TO_COORD_HALF(38), TO_COORD_HALF(67),
                              AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            g_ScenarioState.sub_step = 0x22;
            break;
        case 37:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_020, 0x26);
            break;
        case 39:
            SCENE_AREA_CHANGE(AREA_ID_MIKBA_CHECKPOINT, TO_COORD(17), TO_COORD(25), 0);
            g_ScenarioState.sub_step = 0x28;
            break;
        case 43:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_039, 0x2C);
            break;
        case 45:
            SCENE_AREA_CHANGE(AREA_ID_MOUNT_ZUBLO_GISSHAN, TO_COORD(76), TO_COORD(31), 0);
            g_ScenarioState.sub_step = 0x2E;
            break;
        case 47:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.timer    = 50;
            g_ScenarioState.sub_step = 0x30;
            break;
        case 49:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_010, 0x32);
            break;
        case 51:
            SCENE_AREA_CHANGE(AREA_ID_CLIFF_GAIST, TO_COORD_HALF(31), TO_COORD_HALF(116), 0);
            g_ScenarioState.sub_step = 0x34;
            break;
        case 53:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.timer    = 40;
            g_ScenarioState.sub_step = 0x36;
            break;
        case 55:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_073, 0x38);
            break;
        case 57:
            SCENE_AREA_CHANGE(AREA_ID_DRAGNIER_ELDER_FIGHT, TO_COORD(35), TO_COORD_HALF(29), 0);
            g_ScenarioState.sub_step = 0x3A;
            break;
        case 59:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 0x3C;
            break;
        case 61:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_073, 0x3E);
            break;
        case 63:
            Game_RequestAreaChange(AREA_ID_EDEN_TEEPO_FIGHT, TO_COORD_HALF(6), TO_COORD_HALF(44), FACING_UP_LEFT);
            g_GameEntryMode          = GAME_NONE;
            g_GamePrevSelection      = 8;
            g_ScenarioState.sub_step = 0x40;
            break;
        case 64:
            if (g_ScriptVars[0] != 0x14) {
                break;
            }
            SCENE_SPAWN_SLOT_ACTOR_MODE3();
            g_Game.members[1].header.flags |= ACTOR_FLAG_HIDDEN;
            g_Game.members[2].header.flags |= ACTOR_FLAG_HIDDEN;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
            g_ScenarioState.sub_step = 0x41;
            break;
        case 65:
            if (g_ScriptVars[0] != 0x15) {
                break;
            }
            SCENE_SPAWN_SLOT_ACTOR_MODE3();
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
            g_ScenarioState.sub_step = 0x42;
            break;
        case 66:
            if (g_ScriptVars[0] != 0x16) {
                break;
            }
            SCENE_SPAWN_SLOT_ACTOR_MODE3();
            g_Game.members[0].header.flags |= ACTOR_FLAG_HIDDEN;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
            g_ScenarioState.sub_step = 0x43;
            break;
        case 67:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_RYU_DREAM_FIRST, TO_COORD_HALF(95), TO_COORD_HALF(10), FACING_UP_LEFT);
            g_GameRequestType        = UI_MODE_LONG_FADE_IN;
            g_GamePrevSelection      = GAME_NONE;
            g_ScenarioState.sub_step = 0x44;
            break;
        case 68:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            if (g_SpawnedActors[g_SceneActorSlot].header.flags & 1) {
                break;
            }
            SND_BGMRequest(0x50);
            g_ScenarioState.sub_step = 0x45;
            g_ScriptVars[0]++;
            break;
        case 69:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            if ((u8)Scene_SpawnActor(0x13, -0x344, g_AreaCameraAngle.vy, 0x34A, 0x20, 0)) {
                g_ScenarioState.sub_step = 0x46;
            }
            break;
        case 70:
            if (g_SpawnedActors[g_SceneActorSlot].header.flags & 1) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x14);
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 0x47;
            break;
        case 71:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            if ((u8)Scene_SpawnActor(0x13, -0x2AA, g_AreaCameraAngle.vy, ANGLE_45, 0x20, 0)) {
                g_ScenarioState.sub_step = 0x48;
                g_ScriptVars[0]++;
            }
            break;
        case 72:
            if (g_SpawnedActors[g_SceneActorSlot].header.flags & 1) {
                break;
            }
            g_ScenarioState.sub_step = 0x49;
            g_ScriptVars[0]++;
            break;
        case 73:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            Game_ClearScriptActive();
            SND_BGMPlay(0x50, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801FA904 */
MATCH static u16 Scene_ShowMemberReply(u8* tags, u16* messages) {
    u8 i;
    u8 j;

    for (i = 0; i < PARTY_MEMBER_MESSAGE_COUNT; i++) {
        for (j = 0; j < g_PartySize; j++) {
            if (g_Game.members[j].chr.character_id == tags[i]) {
                UI_MessageStartArea((s16)messages[i]);
                do {
                    g_GameRequest = GAME_REQUEST_MESSAGE;
                } while (0); /* FAKE: keeps the state store before the return value's reload. */
                return messages[i];
            }
        }
    }
    return MESSAGE_NONE;
}

/* Spawns the actor of `actor_type` on the ground at (TO_COORD_HALF(28), TO_COORD_HALF(38)). */
#define SCENE_SPAWN_ON_GROUND(actor_type)                                                                       \
    slot = Actor_FindFreeSpawned();                                                                             \
    if (slot != GAME_NONE) {                                                                                    \
        SpawnedActor* actor = &g_SpawnedActors[slot];                                                           \
        actor->pos.x.fixed  = TO_COORD_HALF(28);                                                                \
        actor->header.flags = 1;                                                                                \
        actor->type         = (actor_type);                                                                     \
        actor->pos.y.fixed  = TO_COORD_HALF(38);                                                                \
        actor->pos.z.fixed  = (Area_HeightSample(actor->pos.x.fixed, TO_COORD_HALF(38)) << 16) + TO_COORD(128); \
    }

/* The scena14 Eden scenes: the party setups that end each one, the Teepo fight's approach and the
 * party restore after it. */
/* func_801FA9C8 */
MATCH void Scene_RunTeepoFight(void) {
    u8  slot;
    u8* state;

    switch (g_ScenarioState.sub_step) {
        case 0:
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 0x15);
            Scene_SetupParty(1);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 1:
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 0x16);
            Scene_SetupParty(2);
            Area_SpawnPairAnimated();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 2:
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 0x17);
            Scene_SetupParty(3);
            Area_SpawnOneAnimated();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 3:
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 0x19);
            Scene_SetupParty(6);
            Area_SpawnPairFromRecord();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 4:
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 0x1A);
            Scene_SetupParty(7);
            Area_SpawnOne();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 5:
            Game_ClearScriptActive();
            SYS_SetFlag(g_SceneFlags, 0x1C);
            Scene_SetupParty(0);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 6:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            g_AreaDrawFlags = 0;
            SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, 4);
            g_ScenarioState.timer    = 8;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            g_ScriptVars[0]++;
            break;
        case 10:
            if (!EMI_IsReady()) {
                break;
            }
            Scene_SetupParty(3);
            SND_BGMPlay(0x9F, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScriptVars[0] != 0x19 || g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.timer    = 10;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 13;
            g_ScriptVars[0]++;
            break;
        case 13:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            Game_BattleStartEncounter(TO_COORD_HALF(44), TO_COORD_HALF(39), 0x25);
            Game_BattleStartScripted(BATTLE_ENC_ARWAN);
            g_ScenarioState.sub_step = 14;
            break;
        case 15:
            Game_RequestAreaChange(AREA_ID_EDEN_TEEPO_FIGHT, TO_COORD_HALF(32), TO_COORD_HALF(38), 0x89);
            g_GamePrevSelection      = GAME_NONE;
            g_ScenarioState.sub_step = 16;
            break;
        case 16:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            Scene_SpawnActor(0x31, g_AreaCameraAngle.vx, g_AreaCameraAngle.vy, g_AreaCameraAngle.vz, 0x14, 0);
            SND_BGMRequest(0x9F);
            g_ScenarioState.sub_step = 17;
            break;
        case 17:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            SCENE_SPAWN_ON_GROUND(0x97);
            g_ScenarioState.sub_step = 18;
            break;
        case 18:
            if (g_ScriptVars[0] != 10) {
                break;
            }
            g_ScenarioState.timer    = 120;
            g_ScenarioState.sub_step = 19;
            break;
        case 20:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            g_ScriptVars[0]++;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_034, 21);
            break;
        case 21:
            state = &g_GameRequest;
            if (*state == GAME_REQUEST_MESSAGE) {
                break;
            }
            Scene_RunScenario(0xB);
            SYS_ThreadWait(1);
            *state                   = 6;
            g_ScenarioState.sub_step = 22;
            break;
        case 22: {
            u8* index = &g_GameRequest;

            if (*index != 0) {
                break;
            }
            *index                   = 1;
            g_MenuDirectFormation    = 1;
            g_ScenarioState.sub_step = 23;
            break;
        }
        case 23:
            if (g_GameRequest != GAME_REQUEST_IDLE) {
                break;
            }
            g_AreaDrawMode           = 4;
            g_AreaBattleSortX        = 0;
            g_AreaCameraRefreshCount = 2;
            Scene_SetupParty(0xA);
            Game_BattleStartEncounter(TO_COORD_HALF(37), TO_COORD_HALF(39), 0x22);
            for (g_ScratchPad.cells.bytes[0] = 1; g_ScratchPad.cells.bytes[0] < 8; g_ScratchPad.cells.bytes[0]++) {
                if (g_SaveData.characters[g_ScratchPad.cells.bytes[0]].party_flags & 1) {
                    g_SaveData.characters[g_ScratchPad.cells.bytes[0]].willpower =
                        g_SaveData.characters[g_ScratchPad.cells.bytes[0]].stats.willpower;
                    g_SaveData.characters[g_ScratchPad.cells.bytes[0]].hp =
                        g_SaveData.characters[g_ScratchPad.cells.bytes[0]].stats.max_hp;
                    g_SaveData.characters[g_ScratchPad.cells.bytes[0]].ap =
                        g_SaveData.characters[g_ScratchPad.cells.bytes[0]].stats.max_ap;
                    g_SaveData.characters[g_ScratchPad.cells.bytes[0]].status = 0;
                }
            }
            for (g_ScratchPad.cells.bytes[0] = 1; g_ScratchPad.cells.bytes[0] < g_PartySize;
                 g_ScratchPad.cells.bytes[0]++) {
                g_Game.members[g_ScratchPad.cells.bytes[0]].chr =
                    g_SaveData
                        .characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_ScratchPad.cells.bytes[0]]]];
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.timer    = 64;
            g_ScenarioState.sub_step = 24;
            SCENE_SPAWN_ON_GROUND(0x98);
            break;
        case 24:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            Game_BattleStartScripted(BATTLE_ENC_DRAGON_LORD);
            g_ScenarioState.sub_step = 25;
            break;
        case 26:
            g_ScriptVars[0]++;
            SYS_SetFlag(g_SceneFlags, 0x1F);
            Game_RequestAreaChange(AREA_ID_EDEN_TEEPO_FIGHT, TO_COORD_HALF(32), TO_COORD_HALF(38), FACING_RIGHT);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 30:
            SND_BGMPause(g_SaveData.snd_bgm_id);
            SND_XAStartStream(2, 1);
            Item_VitalAdd(VITAL_ITEM_CARD_KEY_A);
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_042, 31);
            break;
        case 31:
            if (!SND_XAIsIdle() || g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            SND_BGMResume(g_SaveData.snd_bgm_id);
            g_ScenarioState.sub_step = 32;
            g_ScriptVars[0]++;
            break;
        case 32:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            Scene_RequestChapterAdvance();
            SYS_SetFlag(g_SceneFlags, 0x31);
            Game_ClearScriptActive();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801FB374 */
MATCH void Scene_ModeIdleSlot9(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* Starts the area message `message` via the active desert camp overlay's lookup. */
#define SCENA14_START_AREA_MESSAGE(message)                         \
    if (g_GameAreaId == AREA_ID_DESERT_CAMP_SECOND) {               \
        s16 message_id = Area_DesertCampSecondTalkMessage(message); \
        UI_MessageStartArea(message_id);                            \
    } else {                                                        \
        s16 message_id = Area_DesertCampFirstTalkMessage(message);  \
        UI_MessageStartArea(message_id);                            \
    }                                                               \
    g_GameRequest = GAME_REQUEST_MESSAGE

/* func_801FB3BC */
MATCH void Scene_TalkNinaCamp(void) {
    SCENA14_START_AREA_MESSAGE(MSG_SCENA14_008);
}

/* func_801FB414 */
MATCH void Scene_TalkReiCamp(void) {
    SCENA14_START_AREA_MESSAGE(MSG_SCENA14_004);
}

/* func_801FB46C */
MATCH void Scene_TalkGarrCamp(void) {
    SCENA14_START_AREA_MESSAGE(MSG_SCENA14_002);
}

/* func_801FB4C4 */
MATCH void Scene_TalkMomoCamp(void) {
    SCENA14_START_AREA_MESSAGE(MSG_SCENA14_005);
}

/* func_801FB51C */
MATCH void Scene_TalkPecoCamp(void) {
    SCENA14_START_AREA_MESSAGE(MSG_SCENA14_006);
}

/* func_801FB574 */
MATCH void Scene_BeginStationScroll(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 5;
    g_ScenarioState.sub_step = 5;
}

/* func_801FB5A8 */
MATCH void Scene_BeginCardKeyB(void* entity) {
    Actor* actor;

    actor = entity;
    Game_SetScriptActive();
    g_ScenarioState.step     = 5;
    g_ScenarioState.sub_step = 30;
    actor->script_cursor     = actor->script_cursor + 1;
}

/* func_801FB5F8 */
MATCH void Scene_BeginCardKeyA(void* entity) {
    Actor* actor;

    actor = entity;
    Game_SetScriptActive();
    g_ScenarioState.step     = 7;
    g_ScenarioState.sub_step = 30;
    actor->script_cursor     = actor->script_cursor + 1;
}

/* func_801FB648 */
MATCH s8 Scene_Scenario14TestStepTrigger(s32 x, s32 y) {
    s32 map_x;
    s32 map_y;
    u8  cell_count;
    u8  origin_hit;
    s32 cell_code;

    if (g_GameAreaId == AREA_ID_CAER_XHAN_LIFT_AREA && g_GameCellType == 4 && !SYS_TestFlag(g_SceneFlags, 0x10) &&
        x == 0x738000 && (u32)(FIX_INT(y) - 0x36) < 2) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 4;
        g_ScenarioState.sub_step = 0;
        return 1;
    }

    if (g_GameAreaId == AREA_ID_DESERT_CAMP_FIRST && SYS_TestFlag(g_SceneFlags, 5)) {
        map_x      = FIX_INT(x);
        map_y      = FIX_INT(y);
        cell_count = origin_hit = (u8)Area_CellGetCode(map_x, map_y) == 0xA6;
        cell_code               = 0xA6;
        if ((u16)x != 0 && (u8)Area_CellGetCode((s16)(map_x + 1), map_y) == cell_code) {
            cell_count++;
        }
        if ((u16)y != 0 && (u8)Area_CellGetCode(FIX_INT(x), (s16)(FIX_INT(y) + 1)) == 0xA6) {
            cell_count++;
        }
        if ((u16)x != 0 && (u16)y != 0 && (u8)Area_CellGetCode((s16)(FIX_INT(x) + 1), (s16)(FIX_INT(y) + 1)) == 0xA6) {
            cell_count++;
        }
        if (cell_count != 0) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 2;
            g_ScenarioState.sub_step = 20;
            return 1;
        }
    }
    return 0;
}

/* func_801FB84C */
MATCH s8 Scene_Scenario14TestArriveTrigger(s32 x, s32 y) {
    if (g_GameAreaId == AREA_ID_RYU_DREAM_FIRST) {
        if (g_GameCellType == 0) {
            if (!SYS_TestFlag(g_SceneFlags, 21)) {
                if (x < TO_COORD_HALF(79) && (u32)(FIX_INT(y) - 7) < 8) {
                    Game_SetScriptActive();
                    g_ScenarioState.step     = 7;
                    g_ScenarioState.sub_step = 0;
                }
            } else if (!SYS_TestFlag(g_SceneFlags, 22)) {
                if (x < TO_COORD_HALF(73) && (u32)(FIX_INT(y) - 9) < 4) {
                    Game_SetScriptActive();
                    g_ScenarioState.step     = 7;
                    g_ScenarioState.sub_step = 1;
                }
            } else if (!SYS_TestFlag(g_SceneFlags, 23)) {
                if (x < TO_COORD_HALF(64) && (u32)(FIX_INT(y) - 9) < 4) {
                    Game_SetScriptActive();
                    g_ScenarioState.step     = 7;
                    g_ScenarioState.sub_step = 2;
                }
            }
        }
        if (g_GameCellType == 1 && SYS_TestFlag(g_SaveData.scene_event_flags, 0x7A)) {
            if (!SYS_TestFlag(g_SceneFlags, 25)) {
                if (x < TO_COORD_HALF(57) && (u32)(FIX_INT(y) - 0x31) < 4) {
                    Game_SetScriptActive();
                    g_ScenarioState.step     = 7;
                    g_ScenarioState.sub_step = 3;
                }
            } else if (!SYS_TestFlag(g_SceneFlags, 26)) {
                if (x < TO_COORD_HALF(45) && (u32)(FIX_INT(y) - 0x31) < 4) {
                    Game_SetScriptActive();
                    g_ScenarioState.step     = 7;
                    g_ScenarioState.sub_step = 4;
                }
            }
        }
    }
    if (g_GameAreaId == AREA_ID_RYU_DREAM_LAST) {
        if (g_GameCellType == 1) {
            if (!SYS_TestFlag(g_SceneFlags, 28) && y < TO_COORD_HALF(29) && (u32)(FIX_INT(x) - 0x13) < 4) {
                Game_SetScriptActive();
                g_ScenarioState.step     = 7;
                g_ScenarioState.sub_step = 5;
            }
        }
        if (g_GameCellType == 3 && !SYS_TestFlag(g_SceneFlags, 31) && x < TO_COORD_HALF(44) &&
            (u32)(FIX_INT(y) - 0x26) < 4) {
            Game_SetScriptActive();
            SND_SeqStop(0, 0);
            SND_BGMRequest(0x9F);
            g_ScenarioState.step     = 7;
            g_ScenarioState.sub_step = 10;
        }
    }
    if (g_GameAreaId == AREA_ID_CAER_XHAN_LIFT_AREA && g_GameCellType == 0 && !SYS_TestFlag(g_SceneFlags, 17) &&
        FIX_INT(y) == 0x1C && (u32)(FIX_INT(x) - 0x12) < 3) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 4;
        g_ScenarioState.sub_step = 10;
        return 1;
    }
    if (g_GameAreaId == AREA_ID_EDEN_TEEPO_FIGHT && g_GameCellType == 0) {
        if (!SYS_TestFlag(g_SceneFlags, 19) && x < TO_COORD_HALF(11) && (u32)(FIX_INT(y) - 0x3F) < 2) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 6;
            g_ScenarioState.sub_step = 10;
        }
    }
    if (g_GameAreaId == AREA_ID_DESERT_CAMP_FIRST && g_GameCellType == 0) {
        if ((u32)(FIX_INT(x) - 0x1D) < 5 && (u32)(FIX_INT(y) - 0x14) < 2 && SYS_TestFlag(g_SceneFlags, 8) &&
            !SYS_TestFlag(g_SceneFlags, 9)) {
            Game_SetScriptActive();
            g_ScenarioState.step     = 2;
            g_ScenarioState.sub_step = 0x1D;
            return 1;
        }
    }
    return 0;
}

/* func_801FBD2C */
MATCH void Scene_JoinPartyRyuAdultReiNinaAdult(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_NINA_ADULT, CHAR_ID_REI, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_MemberJoin(CHAR_ID_REI);
    Party_MemberJoin(CHAR_ID_NINA_ADULT);
}

/* func_801FBD78 */
MATCH void Scene_SetPartyRyuAdultReiPeco(void) {
    SCENE_SET_PARTY_NO_RESTAGE(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_PECO);
}

/* func_801FBDC4 */
MATCH void Scene_SetPartyRyuAdultMomoPeco(void) {
    SCENE_SET_PARTY_NO_RESTAGE(CHAR_ID_RYU_ADULT, CHAR_ID_MOMO, CHAR_ID_PECO);
}

/* func_801FBE10 */
MATCH void Party_SwapToWhelp(void) {
    u8 ids[PARTY_SLOT_COUNT];
    u8 slot;

    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        if (g_Game.members[slot].chr.character_id != CHAR_ID_RYU_ADULT &&
            g_Game.members[slot].chr.character_id != CHAR_ID_REI) {
            g_StashedPartyIds[0] = g_Game.members[slot].chr.character_id;
        }
        ids[slot] = g_Game.members[slot].chr.character_id;
    }
    for (slot = 0; slot < 3; slot++) {
        Party_MemberRemove(ids[slot]);
    }
    EMI_PartyLoadArchives(CHAR_ID_WHELP, CHAR_ID_BLANK, CHAR_ID_BLANK, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_WHELP);
    Party_LoadPalettes();
}

/* func_801FBF18 */
MATCH void Party_JoinRyuReiNinaAdult(void) {
    g_SaveData.characters[g_CharSlot[10]].party_flags &= 0xFE;
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_NINA_ADULT, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_MemberJoin(CHAR_ID_REI);
    Party_MemberJoin(CHAR_ID_NINA_ADULT);
    Party_LoadPalettes();
}

/* func_801FBFA8 */
MATCH void Party_JoinRyuNinaMomoYoung(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_MOMO, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_YOUNG);
    Party_MemberJoin(CHAR_ID_NINA_YOUNG);
    Party_MemberJoin(CHAR_ID_MOMO);
    Party_LoadPalettes();
    g_SaveData.party.order[PARTY_ORDER_BATTLE][0] = 7;
    g_PartyBattleOrderSlot1                       = 8;
    g_PartyBattleOrderSlot2                       = 5;
}

/* func_801FC020 */
MATCH void Scene_SetPartyRyuAdultGarrPeco(void) {
    SCENE_SET_PARTY(CHAR_ID_RYU_ADULT, CHAR_ID_GARR, CHAR_ID_PECO);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SetPartyRyuAdultGarrNinaAdult.inc.c"

/* func_801FC0C8 */
MATCH void Party_JoinRyuReiSaved(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, *g_StashedPartyIds, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_MemberJoin(CHAR_ID_REI);
    Party_MemberJoin(*g_StashedPartyIds);
    Party_LoadPalettes();
}

/* func_801FC130 */
MATCH void Party_SwapToRyuNinaRei(void) {
    u8 slot;
    /* FAKE: the retail frame holds 8 bytes no statement explains. */
    FAKE_STACK_PADS(u8, 8);

    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        g_StashedPartyIds[slot] = g_Game.members[slot].chr.character_id;
    }
    for (slot = 0; slot < 3; slot++) {
        Party_MemberRemove(g_StashedPartyIds[slot]);
    }
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_NINA_ADULT, CHAR_ID_REI, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_LoadPalettes();
}

/* func_801FC1E8 */
MATCH void Party_LoadRyuGarrPecoAdult(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_GARR, CHAR_ID_PECO, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_LoadPalettes();
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SetPartyRyuAdultNinaAdultRei.inc.c"

/* func_801FC280 */
MATCH void Party_JoinRyuReiSavedCompanion(void) {
    u8 slot;
    u8 character;

    for (slot = 0; slot < 3; slot++) {
        character = g_StashedPartyIds[slot];
        if (character != CHAR_ID_RYU_ADULT && character != CHAR_ID_REI) {
            break;
        }
    }
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, character, EMI_FAMILY_PL);
    g_Game.party_size = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_MemberJoin(CHAR_ID_REI);
    Party_MemberJoin(character);
    Party_LoadPalettes();
}

/* func_801FC328 */
MATCH void Party_KeepOnlyRyuAdult(void) {
    u8 ids[PARTY_SLOT_COUNT];
    u8 slot;
    u8 count;

    slot  = 0;
    count = 0;
    for (; slot < PARTY_SLOT_COUNT; slot++) {
        if (g_Game.members[slot].header.flags & PARTY_MEMBER_FLAG_OCCUPIED) {
            count++;
        }
        ids[slot] = g_Game.members[slot].chr.character_id;
    }
    g_Game.party_size = count;
    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        if (ids[slot] != CHAR_ID_RYU_ADULT) {
            Party_MemberRemove(ids[slot]);
        }
    }
}
