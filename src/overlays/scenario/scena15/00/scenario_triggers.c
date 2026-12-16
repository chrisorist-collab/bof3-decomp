/* scena15: scenario triggers. */
#include "scena15_00.h"
#include "menu/save_data.h"

/* func_801FDB84 */
static void Scene_TickCollapsePulse(void);
static void Scene_ShakeCameraY(s32 shift);

/* Scene 15's step script: the rooftop approach, the battle and the world-map return. */
/* func_801FCBAC */
MATCH void Scene_RunMyriaBattle(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0xFB;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step = 1;
            g_ScriptVars[0]++;
            EMI_ArchiveLoad(0x293);
            break;
        case 1:
            if (!EMI_IsReady()) {
                break;
            }
            if (g_ScriptVars[0] != 5) {
                break;
            }
            SND_BGMRequest(0x5F);
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] != 8) {
                break;
            }
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0xA9;
            }
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (--g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 5;
                g_ScriptVars[0]++;
            }
            break;
        case 5:
            if (g_ScriptVars[0] != 0xB) {
                break;
            }
            if (!EMI_IsReady()) {
                break;
            }
            if (!(u8)Scene_SpawnActor(0x31, g_AreaCameraAngle.vx, g_AreaCameraAngleY, g_AreaCameraAngleZ, 0x20,
                                      0x380)) {
                break;
            }
            SND_BGMPlay(0x5F, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_SpawnedActors[g_SceneActorSlot].header.flags & 1) {
                break;
            }
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0xA8;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            Game_BattleStartEncounter(TO_COORD(0x17), TO_COORD(0x12), 0x22);
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            g_ScenarioState.sub_step = 9;
            g_ScriptVars[0]++;
            break;
        case 9:
            if (g_ScriptVars[0] != 0xD) {
                break;
            }
            g_ScenarioState.sub_step = 0xA;
            break;
        case 10:
            if (g_ScriptVars[0] != 0xE) {
                break;
            }
            SND_StartDecrescendo(0, 0, BGM_CUE_LEVEL_DEFAULT, 0x10);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[0] != 0xF) {
                break;
            }
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0xAA;
            }
            SND_SeqStop(0, 0);
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            if (!(u8)Scene_SpawnActor(0x31, g_AreaCameraAngle.vx, g_AreaCameraAngleY, g_AreaCameraAngleZ, 0x20, 0)) {
                break;
            }
            g_ScenarioState.sub_step = 0xD;
            break;
        case 13:
            if (g_SpawnedActors[g_SceneActorSlot].header.flags & 1) {
                break;
            }
            Game_BattleStartScripted(BATTLE_ENC_MYRIA);
            g_ScenarioState.sub_step = 0xE;
            break;
        case 15:
            if (!EMI_IsReady()) {
                break;
            }
            g_ScriptVars[0] = 0;
            EMI_ArchiveLoad(0x294);
            Scene_SetupParty(1);
            g_ScenarioState.sub_step = 0x10;
            break;
        case 16:
            if (!EMI_IsReady()) {
                break;
            }
            if (g_ScriptVars[0] != 1) {
                break;
            }
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0xAB;
            }
            g_ScenarioState.timer    = 60;
            g_ScenarioState.sub_step = 0x11;
            break;
        case 17:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_ScenePulseTimer = 0;
            Scene_TickCollapsePulse();
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
            g_ScenarioState.timer    = 60;
            g_ScenarioState.sub_step = 0x12;
            break;
        case 18:
            if (--g_ScenarioState.timer == 0) {
                g_ScriptVars[0]          = 2;
                g_ScenarioState.sub_step = 0x13;
            }
            Scene_TickCollapsePulse();
            break;
        case 19:
            if (g_ScriptVars[0] == 0) {
                g_ScenarioState.timer    = 60;
                g_ScenarioState.sub_step = 0x14;
            }
            Scene_TickCollapsePulse();
            break;
        case 20:
            if (--g_ScenarioState.timer == 0) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 0x15;
            }
            Scene_TickCollapsePulse();
            break;
        case 21:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
            g_ScenarioState.timer    = 120;
            g_ScenarioState.sub_step = 0x16;
            break;
        case 22:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x13);
            Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MYRIA_ROOM, TO_COORD(0x35), TO_COORD(0x27), FACING_UP_LEFT);
            g_GameEntryMode          = GAME_NONE;
            g_GamePrevSelection      = GAME_NONE;
            g_ScenarioState.sub_step = 0x17;
            break;
        case 23:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            SND_BGMRequest(0x5F);
            g_SceneShakeActive = 1;
            g_SceneShakeShift  = 4;
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
            g_ScenarioState.timer    = 8;
            g_ScenarioState.sub_step = 0x18;
            break;
        case 24:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_SceneShakeActive       = 0;
            g_ScenarioState.sub_step = 0x19;
            g_ScriptVars[0]++;
            break;
        case 25:
            if (g_ScriptVars[0] != 7) {
                break;
            }
            SND_BGMPlay(0x5F, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_SceneShakeActive       = 1;
            g_SceneShakeShift        = 3;
            g_ScenarioState.sub_step = 0x1A;
            break;
        case 26:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0xAD;
            }
            g_ScenarioState.sub_step = 0x1B;
            break;
        case 27:
            if (g_ScriptVars[0] != 0xB) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MYRIA_FIGHT, TO_COORD(0x17), TO_COORD(0x12),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GamePrevSelection      = 0x5F;
            g_ScenarioState.sub_step = 0x1C;
            break;
        case 28:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0xAE;
            }
            g_ScenarioState.timer    = 12;
            g_ScenarioState.sub_step = 0x1D;
            break;
        case 29:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            g_ScenarioState.sub_step = 0x1E;
            g_ScriptVars[0]++;
            break;
        case 30:
            if (g_ScriptVars[0] != 0) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 0x1F;
            break;
        case 31:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            UI_MessageStartArea(0xA);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x20;
            break;
        case 32:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0x21;
            break;
        case 33:
            SYS_SetFlag(g_SceneFlags, 0x14);
            Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MYRIA_ROOM, TO_COORD(0x34), TO_COORD(0x27), 0x94);
            g_GameEntryMode          = GAME_NONE;
            g_GamePrevSelection      = 0x5F;
            g_ScenarioState.sub_step = 0x22;
            break;
        case 34:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 0x23;
            break;
        case 35:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            UI_MessageStartArea(0x6B);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x24;
            break;
        case 36:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0x25;
            break;
        case 37:
            Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MYRIA_FIGHT, TO_COORD(0x17), TO_COORD(0x12),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GameEntryMode          = GAME_NONE;
            g_GamePrevSelection      = 0x5F;
            g_ScenarioState.sub_step = 0x26;
            break;
        case 38:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            g_ScriptVars[0] = 0;
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 0x27;
            break;
        case 39:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            UI_MessageStartArea(0xC);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x28;
            break;
        case 40:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0x29;
            break;
        case 41:
            SYS_SetFlag(g_SceneFlags, 0x15);
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x58);
            Game_RequestAreaChange(AREA_ID_MYRIA_STATION_AFTER_SAMPLES, TO_COORD(0x2E), TO_COORD(0x61), FACING_UP_LEFT);
            g_GameEntryMode          = GAME_NONE;
            g_GamePrevSelection      = 0xA1;
            g_ScenarioState.sub_step = 0x2A;
            break;
        case 42:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            g_AreaSceneMode          = 2;
            g_ScenarioState.sub_step = 0x2B;
            break;
        case 43:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            g_ScriptVars[0] = 0;
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 0x2C;
            break;
        case 44:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_AreaDrawFlags = 0;
            UI_MessageStartArea(0xC);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 0x2D;
            break;
        case 45:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0x2E;
            break;
        case 46:
            Game_RequestAreaChange(AREA_ID_MYRIA_STATION_MYRIA_FIGHT, TO_COORD(0x17), TO_COORD(0x12),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GameEntryMode          = GAME_NONE;
            g_GamePrevSelection      = 0x5F;
            g_ScenarioState.sub_step = 0x2F;
            break;
        case 47:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            g_SceneShakeShift        = 3;
            g_ScenarioState.sub_step = 0x30;
            break;
        case 48:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            if (!(u8)Scene_SpawnActor(0x31, g_AreaCameraAngle.vx, g_AreaCameraAngleY, g_AreaCameraAngleZ, 0x80,
                                      0xB00)) {
                break;
            }
            g_ScenarioState.sub_step = 0x31;
            break;
        case 49:
            if (g_AreaCameraOffsetZ < 0x781) {
                break;
            }
            SYS_SetFlag(g_SceneFlags, 0x16);
            Game_RequestAreaChange(AREA_ID_CAER_XHAN_LIFT_RIDE, TO_COORD(0x8), TO_COORD(0xC),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GameEntryMode          = 8;
            g_GameRequestType        = 9;
            g_GamePrevSelection      = 0x5F;
            g_ScenarioState.sub_step = 0x32;
            break;
        case 50:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.sub_step = 0x33;
            break;
        case 51:
            if (g_ScriptVars[0] == 0x15) {
                SND_StartDecrescendo(0, 0, BGM_CUE_LEVEL_DEFAULT, 8);
                SND_SEPlay(2);
                UI_ModeSet(UI_MODE_LONG_WHITE_OUT);
                g_ScenarioState.sub_step = 0x34;
            }
            Area_LiftRideWrapScroll();
            break;
        case 52:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            SND_SeqStop(0, 0);
            g_AreaDrawFlags = 0;
            UI_ModeSet(UI_MODE_LONG_WHITE_IN);
            g_ScenarioState.sub_step = 0x35;
            break;
        case 53:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.timer    = 150;
            g_ScenarioState.sub_step = 0x36;
            break;
        case 54:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            Game_RequestAreaChange(AREA_ID_END_GAME_SAVE, TO_COORD(0xB6), TO_COORD_HALF(0x12), FACING_LEFT);
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            g_AreaScrollMode         = 0;
            g_GameFlags &= 0xFFF7;
            Scene_RequestChapterAdvance();
            break;
    }
    Scene_ShakeCameraY(g_SceneShakeShift);
}

/* func_801FDB84 */
MATCH static void Scene_TickCollapsePulse(void) {
    if (g_ScenePulseTimer == 0) {
        g_ScriptVars[1]   = 1;
        g_ScenePulseTimer = (RANDOM_MOD(38) + 42) / 2;
    } else {
        g_ScenePulseTimer--;
    }
}

/* func_801FDC10 */
MATCH static void Scene_ShakeCameraY(s32 shift) {
    s32 offset;

    if (g_SceneShakeActive != 0) {
        offset                   = g_SceneShakeOffsets[g_FrameCount & 0x3];
        g_AreaCameraRefreshCount = 2;
        g_AreaCameraOffsetY += offset << shift;
    }
}

/* func_801FDC6C */
MATCH s32 Scene_BandSpawn(s32 x, s32 y, s32 area_slot, s32 owner_slot, u8 link) {
    u8 slot;

    slot = Actor_FindFreeSpawned();
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].pos.x.fixed  = x;
        g_SpawnedActors[slot].type         = 0x9E;
        g_SpawnedActors[slot].pos.y.fixed  = y;
        g_SpawnedActors[slot].pos.z.fixed =
            TO_COORD(Area_HeightSample(g_SpawnedActors[slot].pos.x.fixed, y)) + TO_COORD(512);
        g_SpawnedActors[slot].area_slot  = area_slot;
        g_SpawnedActors[slot].owner_slot = owner_slot;
        g_SpawnedActors[slot].link       = link;
        return 1;
    }
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801FDDC0 */
MATCH void Scene_ShowEntityMessage(Actor* entity) {
    u8 message;

    message = g_CampCharacterIds[entity->callback_index];
    if (g_GameAreaId == AREA_ID_DESERT_CAMP_SECOND) {
        s16 message_id = Area_DesertCampSecondTalkMessage(message);
        UI_MessageStartArea(message_id);
    } else {
        s16 message_id = Area_DesertCampFirstTalkMessage(message);
        UI_MessageStartArea(message_id);
    }
    g_GameRequest = GAME_REQUEST_MESSAGE;
}

/* func_801FDE2C */
MATCH void Scene_BeginDaunaVision(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 3;
    g_ScenarioState.sub_step = 0x32;
}

/* func_801FDE64 */
MATCH void Scene_TalkReiRoom(void* entity) {
    Actor* actor;

    actor = entity;
    Game_SetScriptActive();
    SYS_SetFlag(g_SceneFlags, 13);
    Scene_SetupParty(11);
    actor->script_cursor = actor->script_cursor + 1;
}

/* func_801FDEB4 */
MATCH void Scene_TalkGarrRoom(void* entity) {
    Actor* actor;

    actor = entity;
    Game_SetScriptActive();
    SYS_SetFlag(g_SceneFlags, 14);
    Scene_SetupParty(12);
    actor->script_cursor = actor->script_cursor + 1;
}

/* func_801FDF04 */
MATCH void Scene_TalkNinaRoom(void* entity) {
    Actor* actor;

    actor = entity;
    Game_SetScriptActive();
    SYS_SetFlag(g_SceneFlags, 12);
    actor->script_cursor = actor->script_cursor + 1;
}

/* func_801FDF4C */
MATCH void Scene_TalkMomoRoom(void* entity) {
    Actor* actor;

    actor = entity;
    Game_SetScriptActive();
    SYS_SetFlag(g_SceneFlags, 16);
    Scene_SetupParty(14);
    actor->script_cursor = actor->script_cursor + 1;
}

/* func_801FDF9C */
MATCH void Scene_TalkPecoRoom(void* entity) {
    Actor* actor;

    actor = entity;
    Game_SetScriptActive();
    SYS_SetFlag(g_SceneFlags, 15);
    Scene_SetupParty(13);
    actor->script_cursor = actor->script_cursor + 1;
}

/* func_801FDFEC */
MATCH void Scene_AdvanceActorScript(void* entity) {
    Actor* actor;

    actor = entity;
    Game_SetScriptActive();
    actor->script_cursor = actor->script_cursor + 1;
}

/* func_801FE024 */
MATCH s8 Scene_Scenario15TestStepTrigger(s32 x, s32 y) {
    if (g_GameAreaId == AREA_ID_MYRIA_STATION_AFTER_SAMPLES) {
        if (g_GameCellType == 1) {
            if (SYS_TestFlag(g_SceneFlags, 1) == 0 && y > TO_COORD(71)) {
                Game_SetScriptActive();
                g_ScenarioState.step     = 3;
                g_ScenarioState.sub_step = 15;
            }
        }
        if (g_GameCellType == 2) {
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x81) == 0 && FIX_INT(x) >= 45 &&
                (u32)(FIX_INT(y) - 120) < 8) {
                Game_SetScriptActive();
                g_ScenarioState.step     = 3;
                g_ScenarioState.sub_step = 0;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_MYRIA_STATION_MYRIA_ROOM && g_GameCellType == 0 && x == TO_COORD(65) + COORD_HALF &&
        (u32)(FIX_INT(y) - 34) < 3) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 4;
        g_ScenarioState.sub_step = 0;
        return 1;
    }
    return 0;
}

/* func_801FE18C */
MATCH s8 Scene_Scenario15TestArriveTrigger(s32 x, s32 y) {
    if (g_GameAreaId == AREA_ID_MYRIA_STATION_MYRIA_ROOM) {
        if (SYS_TestFlag(g_SceneFlags, 2) == 0) {
            if (x > 4456447 && (u32)(FIX_INT(y) - 3) < 2) {
                Game_SetScriptActive();
                g_ScenarioState.step     = 3;
                g_ScenarioState.sub_step = 0x14;
            }
            return 0;
        }
        if (SYS_TestFlag(g_SceneFlags, 4) == 0) {
            if (x <= 5439488 && (u32)(FIX_INT(y) - 0x2E) < 3) {
                Game_SetScriptActive();
                g_ScenarioState.step     = 3;
                g_ScenarioState.sub_step = 0x1E;
            }
            return 0;
        }
        if (SYS_TestFlag(g_SceneFlags, 5) == 0) {
            if (y <= 3801088 && (u32)(FIX_INT(x) - 0x23) < 4) {
                Game_SetScriptActive();
                g_ScenarioState.step     = 3;
                g_ScenarioState.sub_step = 0x28;
            }
            return 0;
        }
        if (x == 3211264 && (u32)(FIX_INT(y) - 0x27) < 2) {
            if (SYS_TestFlag(g_SceneFlags, 12) && SYS_TestFlag(g_SceneFlags, 14) && SYS_TestFlag(g_SceneFlags, 13) &&
                SYS_TestFlag(g_SceneFlags, 15) && SYS_TestFlag(g_SceneFlags, 16)) {
                Game_SetScriptActive();
                g_ScenarioState.step     = 5;
                g_ScenarioState.sub_step = 5;
            } else {
                Game_SetScriptActive();
                g_ScenarioState.step     = 5;
                g_ScenarioState.sub_step = 0;
            }
        }
    }
    return 0;
}

/* func_801FE3C8 */
MATCH void Party_ReplaceWithRyuReiGarr(void) {
    u8 ids[PARTY_SLOT_COUNT];
    u8 slot;

    for (slot = 0; slot < g_PartySize; slot++) {
        ids[slot] = g_Game.members[slot].chr.character_id;
    }
    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        Party_MemberRemove(ids[slot]);
    }
    EMI_PartyLoadArchives(CHAR_ID_RYU_ADULT, CHAR_ID_REI, CHAR_ID_GARR, EMI_FAMILY_PL);
    g_PartySize = 0;
    Party_MemberJoin(CHAR_ID_RYU_ADULT);
    Party_LoadPalettes();
}

/* func_801FE49C */
MATCH void Party_JoinReiGarr(void) {
    Party_MemberJoin(CHAR_ID_REI);
    Party_MemberJoin(CHAR_ID_GARR);
    Party_LoadPalettes();
}

/* func_801FE4CC */
MATCH void Scene_SetPartyRyuAdultNinaAdultGarr(void) {
    SCENE_SET_PARTY(CHAR_ID_RYU_ADULT, CHAR_ID_NINA_ADULT, CHAR_ID_GARR);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SetPartyRyuAdultNinaAdultRei.inc.c"

/* func_801FE574 */
MATCH void Scene_DispatchIdle(void) {
}
