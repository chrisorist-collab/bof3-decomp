/* scena07: scenario triggers. */
#include "scena07_00.h"
#include "menu/save_data.h"

static void Scene_SpawnTowerRubble(void);
static void Scene_ShakeTowerCamera(void);

static SpawnedActor* Scene_SpawnTowerEffect(u8 mode);

/* Advances the scene through its messages and actor effects. */
/* func_801FC2D0 */
MATCH void Scene_RunAngelTower(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScriptVars[0] == 5) {
                Game_ScenarioDispatch(0);
                g_ScenarioState.sub_step = 1;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 7) {
                SYS_SetFlag(g_SceneFlags, 8);
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 5: {
            s32 state = g_GameRequest;
            if (state == 2 && g_UIMessageState.request == state) {
                g_ScenarioState.sub_step = 6;
            }
            break;
        }
        case 6:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            }
            break;
        case 10:
            UI_MessageStartArea(6);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ScenarioDispatch(1);
                Scene_SetupParty(1);
                g_ScenarioState.sub_step = 12;
            }
            break;
        case 12: {
            SpawnedActor* actor;
            if (g_ScriptVars[0] == 3) {
                actor                    = Scene_SpawnTowerEffect(0);
                actor->pos.x.fixed       = 0x160000;
                actor->pos.y.fixed       = 0x3E0000;
                g_ScenarioState.timer    = 200;
                g_ScenarioState.sub_step = 13;
            }
            break;
        }
        case 13:
            if (g_ScenarioState.timer == 136) {
                Scene_SpawnTowerEffect(1);
            }
            if (g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 14;
                g_ScriptVars[0]++;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 14: {
            SpawnedActor* actor;
            if (g_ScriptVars[0] == 7) {
                actor                    = Scene_SpawnTowerEffect(0);
                actor->pos.x.fixed       = 0x360000;
                actor->pos.y.fixed       = 0x410000;
                g_ScenarioState.timer    = 168;
                g_ScenarioState.sub_step = 15;
            }
            break;
        }
        case 15: {
            SpawnedActor* landed;
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                landed              = Scene_SpawnTowerEffect(2);
                landed->vx          = 0x270000;
                landed->pos.x.fixed = 0x390000;
                landed->pos.y.fixed = 0x410000;
                landed->selection   = 0x410000;
                {
                    Coord sample_x = {landed->vx};
                    Coord sample_y = {0x410000};

                    landed->pos.z.fixed = TO_COORD(Area_HeightSample(sample_x.fixed, sample_y.fixed));
                }
                g_ScenarioState.timer    = 8;
                g_ScenarioState.sub_step = 16;
            }
            break;
        }
        case 16:
            if (g_ScenarioState.timer == 0) {
                g_ScenarioState.timer    = 1;
                g_ScenarioState.sub_step = 17;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 17:
            if (g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 18;
                g_ScriptVars[0]++;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 18:
            if (g_ScriptVars[0] == 0x13) {
                g_GameFlags |= 0x80;
                Game_BattleStartEncounter(g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed, 0x1F);
                Game_BattleStartScripted(BATTLE_ENC_GARR_ANGEL_TOWER);
                g_ScenarioState.sub_step = 19;
            }
            break;
        case 20:
            SYS_SetFlag(g_SceneFlags, 9);
            Game_RequestAreaChange(AREA_ID_ANGEL_TOWER_GARR_FIGHT, 0x258000, 0x410000,
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GameRequestType        = UI_MODE_SLOW_FADE_IN;
            g_GameEntryMode          = UI_MODE_SLOW_FADE_OUT;
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (g_ScriptVars[0] == 0x14) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x46;
                    g_ScenarioState.sub_step                          = 22;
                }
            }
            break;
        case 22: {
            SpawnedActor* actor;
            if (g_ScriptVars[0] == 0x15) {
                actor              = Scene_SpawnTowerEffect(9);
                actor->area_slot   = 0;
                actor->pos.x.fixed = 0x170000;
                actor->pos.y.fixed = 0x3F0000;
                actor->pos.z.fixed = TO_COORD(0x5C0);
                actor->vx          = 0x10000;
                actor->vz          = -0x200000;
                actor->counter_18  = 0x2D0000;
                actor->selection   = 0;
                actor->counter_1C  = 0x3F0000;
                actor->gravity     = TO_COORD(0x300);
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
                g_ScenarioState.timer    = 120;
                g_ScenarioState.sub_step = 23;
            }
            break;
        }
        case 23: {
            SpawnedActor* actor;
            if (g_ScenarioState.timer == 0) {
                actor                    = Scene_SpawnTowerEffect(9);
                actor->area_slot         = 1;
                actor->pos.x.fixed       = 0x2D0000;
                actor->pos.y.fixed       = 0x410000;
                actor->pos.z.fixed       = TO_COORD(0x300);
                actor->vx                = -0x10000;
                actor->selection         = 0;
                actor->vz                = 0;
                actor->counter_18        = 0x270000;
                actor->counter_1C        = 0x410000;
                actor->gravity           = TO_COORD(0x300);
                g_ScenarioState.timer    = 10;
                g_ScenarioState.sub_step = 24;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        }
        case 24:
            if (g_ScenarioState.timer == 0) {
                g_ScenarioState.timer    = 90;
                g_ScenarioState.sub_step = 25;
                g_ScriptVars[0]++;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 25:
            if (g_ScenarioState.timer == 0) {
                g_ScenarioState.timer    = 16;
                g_ScenarioState.sub_step = 26;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 26:
            if (g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 27;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 27:
            if (g_ScriptVars[0] == 0x1A) {
                g_AreaDrawFlags = 0;
                SND_BGMPause(g_SaveData.snd_bgm_id);
                UI_MessageStartArea(MSG_SCENA07_017);
                g_GameRequest            = GAME_REQUEST_MESSAGE;
                g_ScenarioState.sub_step = 28;
            }
            break;
        case 28:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_AreaScrollTargetX = 0x258000;
                g_AreaScrollTargetY = 0x410000;
                Area_InitMapRenderer();
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 29;
                g_ScriptVars[0]++;
            }
            break;
        case 29:
            if (g_ScriptVars[0] == 0x1C) {
                g_AreaDrawFlags = 0;
                UI_MessageStartArea(0x12);
                g_GameRequest            = GAME_REQUEST_MESSAGE;
                g_ScenarioState.sub_step = 30;
            }
            break;
        case 30:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_ScenarioState.sub_step = 31;
                g_ScriptVars[0]++;
            }
            break;
        case 31:
            if (g_ScriptVars[0] == 0x1E) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                g_ScenarioState.sub_step = 32;
            }
            break;
        case 32: {
            SpawnedActor* actor;
            if (g_ScriptVars[0] == 0x1F) {
                actor                    = Scene_SpawnTowerEffect(3);
                actor->pos.x.fixed       = 0x258000;
                actor->pos.y.fixed       = 0x410000;
                actor                    = Scene_SpawnTowerEffect(4);
                actor->pos.x.fixed       = 0x258000;
                actor->pos.y.fixed       = 0x410000;
                g_ScenarioState.timer    = 112;
                g_ScenarioState.sub_step = 33;
            }
            break;
        }
        case 33: {
            SpawnedActor* actor;
            if (g_ScenarioState.timer == 0) {
                actor                    = Scene_SpawnTowerEffect(5);
                actor->pos.x.fixed       = 0x258000;
                actor->pos.y.fixed       = 0x410000;
                actor                    = Scene_SpawnTowerEffect(8);
                actor->pos.x.fixed       = 0x258000;
                actor->pos.y.fixed       = 0x410000;
                g_ScenarioState.timer    = 60;
                g_ScenarioState.sub_step = 34;
                g_ScriptVars[0]++;
                SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            } else {
                g_ScenarioState.timer--;
            }
            break;
        }
        case 34:
            if (g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 35;
                g_ScenarioState.timer    = 150;
                g_ScriptVars[0]++;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 35: {
            SpawnedActor* actor;
            if (g_ScenarioState.timer == 0) {
                actor                    = Scene_SpawnTowerEffect(6);
                actor->pos.x.fixed       = 0x258000;
                actor->pos.y.fixed       = 0x410000;
                actor                    = Scene_SpawnTowerEffect(7);
                actor->pos.x.fixed       = 0x258000;
                actor->pos.y.fixed       = 0x410000;
                g_ScenarioState.timer    = 60;
                g_ScenarioState.sub_step = 36;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        }
        case 36:
            if (g_ScriptVars[0] == 0x25) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x370;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0xB6;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0xA8;
                    g_ScenarioState.sub_step                                    = 37;
                }
            }
            break;
        case 37:
            if (g_ScriptVars[0] == 0x26) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != 0xFF) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x1E;
                    g_ScenarioState.sub_step                                    = 38;
                }
            }
            break;
        case 38:
            if (g_ScriptVars[0] == 0x27) {
                Scene_SpawnTowerRubble();
                g_ScenarioState.sub_step = 39;
            }
            break;
        case 39:
            if (g_ScriptVars[0] == 0x29) {
                Game_ClearScriptActive();
                g_ScriptVars[0]          = 0;
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                Scene_RequestChapterAdvance();
                Game_RequestAreaChange(AREA_ID_DAUNA_MINE_GARR, 0x900000, 0x550000, FACING_RIGHT);
                g_GameEntryMode = UI_MODE_SLOW_FADE_OUT;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 10));
                g_GameFlags &= ~0x80;
            }
            break;
    }
    if (g_ScenarioState.sub_step >= 0x20) {
        Scene_ShakeTowerCamera();
    }
    if (g_ScenarioState.sub_step >= 0x27) {
        Scene_ShakeTowerCamera();
    }
}

/* func_801FCFB4 */
MATCH static void Scene_ShakeTowerCamera(void) {
    u8 cam                   = g_SceneTowerShakeY[g_FrameCount & 0x3];
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY + ((cam << 24) >> 22);
}

/* func_801FD000 */
MATCH static void Scene_SpawnTowerRubble(void) {
    u8 i;
    u8 index;

    for (i = 0; i < 0xE; i++) {
        g_ScratchPad.cells.halves[0] = Actor_FindFreeField();
        if (g_ScratchPad.cells.halves[0] != GAME_NONE) {
            index = i;
            Actor_SpawnFromRecord(&g_SceneRubbleRecords[index * 17]);
            COORD_INT(SELF(Actor)->pos.z) = 0xA00;
            if (g_SceneRubbleDelays[index] != 0) {
                g_CurrentActor->timer_75 = g_SceneRubbleDelays[index];
                SELF(Actor)->vars[0]     = SELF(Actor)->header.mode;
                SELF(Actor)->header.mode = 5;
            }
        }
    }
}

/* func_801FD0DC */
#include "overlays/scenario/shared/Scene_RunBeydGearLootBody.inc.c"

/* func_801FD0DC */
MATCH void Scene_RunLoanedGear(void) {
    SCENE_RUN_BEYD_GEAR_LOOT_BODY(MSG_SCENA07_148, MSG_SCENA07_149);
}

/* func_801FD35C */
MATCH void Scene_WaitTidalNotice(void) {
    u8* timer;

    timer = &g_ScenarioState.sub_step;
    if (*timer == 0 && g_GameRequest != GAME_REQUEST_MESSAGE) {
        Game_ClearScriptActive();
        g_ScenarioState.step = 0;
        *timer               = 0;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

static bool Scene_PartyHasGarr(void);

/* func_801FD3FC */
MATCH void Scene_TriggerUrkanTalk(Actor* actor) {
    SYS_SetFlag(g_SceneFlags, 10);
    Game_SetScriptActive();
    SCENE_START_ACTOR(actor, 3, 0x5);
}

/* func_801FD45C */
MATCH void Scene_GrantGuildLetter(Actor* actor) {
    SYS_SetFlag(g_SceneFlags, 11);
    Item_VitalAdd(VITAL_ITEM_GUILD_LETTER);
    Game_SetScriptActive();
    SCENE_START_ACTOR(actor, 4, 6);
}

/* func_801FD4C4 */
MATCH void Scene_TriggerTowerDoor(Actor* actor) {
    SYS_SetFlag(g_SceneFlags, 12);
    Game_SetScriptActive();
    SCENE_START_ACTOR(actor, 9, 0x1D);
}

/* func_801FD524 */
MATCH void Scene_BeginLoanWeapon(void) {
    Game_SetScriptActive();
    g_ScriptVars[0] = 0;
    g_ScriptVars[1] = 0;
    g_ScriptVars[2] = 0;
    g_ScriptVars[3] = 0;
    if (SYS_TestFlag(g_Scenario6Flags, 34) == 0) {
        g_ScenarioState.sub_step = 0;
    } else {
        g_ScenarioState.sub_step = 0x14;
    }
    g_ScenarioState.step = 7;
}

/* func_801FD5A0 */
MATCH void Scene_BeginLoanArmor(void) {
    Game_SetScriptActive();
    g_ScriptVars[0] = 0;
    g_ScriptVars[1] = 0;
    g_ScriptVars[2] = 0;
    g_ScriptVars[3] = 0;
    if (SYS_TestFlag(g_Scenario6Flags, 35)) {
        g_ScenarioState.sub_step = 0x14;
    } else {
        g_ScenarioState.sub_step = 0xA;
    }
    g_ScenarioState.step = 7;
}

/* func_801FD610 */
MATCH static SpawnedActor* Scene_SpawnTowerEffect(u8 mode) {
    SpawnedActor* slot;
    s32           index;

    index = Actor_FindFreeSpawned() & BYTE_MASK;
    slot  = &g_SpawnedActors[index];
    if (index != GAME_NONE) {
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x49;
        slot->header.mode  = mode;
    }
    return slot;
}

/* func_801FD67C */
MATCH s8 Scene_CheckAngelStep(s32 x, s32 y) {
    if ((g_GameArea.area_id == AREA_ID_URKAN_TAPA) && (SYS_TestFlag(g_SceneFlags, 4) != 0) &&
        (SYS_TestFlag(g_SceneFlags, 7) == 0) && (x == 0x348000) && ((u32)(FIX_INT(y) - 0x13) < 4U)) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 5;
        g_ScenarioState.sub_step = 0;
        return 1;
    }
    if ((g_GameArea.area_id == AREA_ID_ANGEL_TOWER_OUTSIDE) && ((u32)(FIX_INT(y) - 0x3C) < 5U) &&
        ((u32)(FIX_INT(x) - 0x22) < 4U)) {
        if ((SYS_TestFlag(g_SceneFlags, 4) == 0) || ((Scene_PartyHasGarr() & BYTE_MASK) == 0)) {
            u16 facing;

            facing                      = g_Game.members[0].facing;
            g_ScratchPad.cells.bytes[0] = facing;
            if (((u32)(facing - 5) >= 2U) && ((u8)facing != 4)) {
                g_ScriptVars[0] = 0x10;
                Game_SetScriptActive();
                return 1;
            }
        }
    }
    if ((g_GameArea.area_id == AREA_ID_ANGEL_TOWER_GARR_FIGHT) && (y == 0x1C8000) && ((u32)(FIX_INT(x) - 0x25) < 2U) &&
        (SYS_TestFlag(g_SceneFlags, 9) == 0)) {
        UI_MessageStartArea(MSG_SCENA07_002);
        g_GameRequest            = GAME_REQUEST_MESSAGE;
        g_ScenarioState.step     = 6;
        g_ScenarioState.sub_step = 5;
        g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
        return 1;
    }
    if (g_GameArea.area_id == AREA_ID_TIDAL_CAVES_OUTSIDE) {
        u8 facing;

        facing                      = g_Game.members[0].facing;
        g_ScratchPad.cells.bytes[0] = facing;
        if (((u32)facing >= 2U) && (facing != 2) && (FIX_INT(y) >= 0x1E)) {
            Game_SetScriptActive();
            UI_MessageStartArea(MSG_SCENA07_001);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.step     = 8;
            g_ScenarioState.sub_step = 0;
            return 1;
        }
    }
    if ((g_GameArea.area_id == AREA_ID_FAIRY_VILLAGE_DOLPHIN) && (SYS_TestFlag(g_SceneFlags, 0) != 0) &&
        (SYS_TestFlag(g_SceneFlags, 1) == 0) && ((u32)(FIX_INT(y) - 0x20) < 5U) && ((u32)(FIX_INT(x) - 0x18) < 0x16U)) {
        Game_SetScriptActive();
        g_ScenarioState.step     = 2;
        g_ScenarioState.sub_step = 0;
        return 1;
    }
    return 0;
}

/* func_801FD960 */
MATCH s8 Scene_BeginGisshanFight(s32 x, s32 y) {
    if (g_GameArea.area_id == AREA_ID_MOUNT_ZUBLO_GISSHAN) {
        if ((SYS_TestFlag(g_SceneFlags, 3) == 0) && (y <= TO_COORD(32))) {
            if ((FIX_INT(x) - 74) < 2U) {
                Game_SetScriptActive();
                SND_StartDecrescendo(g_BGMTracks[g_SaveData.snd_bgm_id].sep_slot,
                                     g_BGMTracks[g_SaveData.snd_bgm_id].sequence, BGM_CUE_LEVEL_DEFAULT, 0x20);
                g_ScenarioState.step     = 4;
                g_ScenarioState.sub_step = 0;
                return 1;
            }
        }
    }
    return 0;
}

/* func_801FDA34 */
MATCH static bool Scene_PartyHasGarr(void) {
    SCENE_PARTY_HAS_CHAR(CHAR_ID_GARR);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchByPosition.inc.c"

/* func_801FDAFC */
MATCH void Scene_BeginAngelTower(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 6;
    g_ScenarioState.sub_step = 0xA;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SetPartyRyuYoungNinaYoungMomo.inc.c"

/* func_801FDB80 */
MATCH void Scene_SetPartyRyuYoungNinaYoungGarr(void) {
    SCENE_SET_PARTY_NO_RESTAGE(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_GARR);
}

/* func_801FDBCC */
MATCH void Party_RemoveThirdMember(void) {
    Party_MemberRemove(g_Game.members[2].chr.character_id);
}

/* func_801FDBF4 */
MATCH void Party_RemoveCompanions(void) {
    Party_MemberRemove(CHAR_ID_GARR);
    g_SaveData.characters[g_CharSlot[CHAR_ID_NINA_YOUNG]].party_flags &= ~PARTY_FLAG_JOINED;
    g_SaveData.characters[g_CharSlot[CHAR_ID_MOMO]].party_flags &= ~PARTY_FLAG_JOINED;
    g_SaveData.characters[g_CharSlot[CHAR_ID_PECO]].party_flags &= ~PARTY_FLAG_JOINED;
    g_SaveData.characters[g_CharSlot[CHAR_ID_GARR]].party_flags &= ~PARTY_FLAG_JOINED;
}
