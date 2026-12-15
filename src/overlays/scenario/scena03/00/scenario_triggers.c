/* scena03: scenario triggers. */
#include "scena03_00.h"
#include "engine/game/00/game_00.h"

static s32 Scene_EndHideSeek(void);

static s32 Scene_ShowMessage(s32 message_index);
static s8  Scene_CheckWyndiaExit(s32 entry_x, s32 entry_y);
static s32 Scene_CheckBasementTrigger(s32 entry_x, s32 entry_y);
static s8  Scene_CheckGenmelExit(s32 entry_x, s32 entry_y);
static s32 Scene_MountMyrnegBegin(s32 entry_x, s32 entry_y);
static s8  Scene_EygnockRoadBegin(s32 entry_x, s32 entry_y);
static s8  Scene_MountBoumoreFirstBegin(s32 entry_x, s32 entry_y);
static s8  Scene_MountBoumoreSecondBegin(s32 x, s32 y);

static s32  Scene_SpawnStandInAtMember(s32 member_index);
static void Scene_TremorSlowZ(void);
static void Scene_TremorFastZ(void);
static s32  Scene_EndHideSeek(void);

/* Sets one scene flag bit, then runs Scene_BeginStep6WhenFourFlagsSet. */
static inline void Scene_SetFlagThenContinue(void* flags, u8 bit) {
    SYS_SetFlag(flags, bit);
    Scene_EndHideSeek();
}

/* func_801FB268 */
MATCH void Scene_RunBoumoreBurst(void) {
    u8  slot;
    s8  staged_index;
    s8  staged;
    s8* staged_slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScriptVars[0] = 0;
            Scene_SetupParty(4);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] == 2) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            Game_RequestAreaChange(AREA_ID_MOUNT_BOUMORE_FIRST, 0x68000, 0x230000, FACING_UP);
            g_GameRequestType        = GAME_NONE;
            g_GameEntryMode          = GAME_NONE;
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_ScriptVars[0] == 7) {
                Game_RequestAreaChange(AREA_ID_MOUNT_BOUMORE_FIRST, 0x230000, 0x510000,
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN);
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (g_ScriptVars[0] == 0x12) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x32E;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x38;
                }
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_ScriptVars[0] == 0x16) {
                staged                            = Actor_FindFreeSpawned();
                g_ScenarioState.staged_actor_slot = staged;
                staged_slot                       = (s8*)&g_ScenarioState.staged_actor_slot;
                if (staged != -1) {
                    g_SpawnedActors[staged].header.flags      = ACTOR_FLAG_IN_USE;
                    staged_index                              = *staged_slot;
                    g_SpawnedActors[staged_index].type        = 0x22;
                    staged_index                              = *staged_slot;
                    g_SpawnedActors[staged_index].pos.x.fixed = 0x230000;
                    FAKE_BARRIER(); /* FAKE: retain the staged slot reload after x. */
                    staged_index                              = *staged_slot;
                    g_SpawnedActors[staged_index].pos.y.fixed = 0x4F0000;
                    FAKE_BARRIER(); /* FAKE: retain the staged slot reload after y. */
                    staged_index                              = *staged_slot;
                    g_SpawnedActors[staged_index].pos.z.fixed = TO_COORD(0x480);
                }
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (g_ScriptVars[0] == 0x18) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if (slot != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x38;
                }
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            if (g_ScriptVars[0] == 0x27) {
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            g_ScenarioState.timer    = 0xA;
            g_ScenarioState.sub_step = 0xA;
            g_ScriptVars[0]++;
            break;
        case 10:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_ScenarioState.sub_step = 0xB;
            g_ScriptVars[0]++;
            break;
        case 11:
            if (g_ScriptVars[0] == 0x2F) {
                g_ScenarioState.sub_step = 0xC;
            }
            break;
        case 12:
            g_ScenarioState.sub_step = 0xD;
            break;
        case 13:
            if (g_ScriptVars[0] == 0x34) {
                Game_ClearScriptActive();
                g_ScriptVars[0] = 0;
                SYS_SetFlag(g_SceneFlags, 0x1D);
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
                g_GameFlags &= ~0x80;
            }
            break;
    }
}

/* func_801FB8A4 */
MATCH void Scene_RunBoumoreWarp(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                break;
            }
            if (g_UIMessageState.request != 1) {
                break;
            }
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            break;
        case 2:
            if (g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 3;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 3:
            SND_StartDecrescendo(0, 0, BGM_CUE_LEVEL_DEFAULT, 0x20);
            Scene_SetupParty(0);
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if (g_ScriptVars[0] != 0x10) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x344;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x192;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x10;
            }
            g_ScenarioState.timer    = 0x10;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (g_ScriptVars[0] != 0x13) {
                break;
            }
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                g_AreaCameraRefreshCount = 2;
                g_AreaCameraOffsetZ += 0x40;
            } else {
                g_ScenarioState.timer    = 6;
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (g_ScenarioState.timer == 0) {
                g_ScenarioState.sub_step = 7;
            } else {
                g_ScenarioState.timer--;
            }
            break;
        case 7:
            if (g_ScenarioState.timer == 0x20) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                g_ScenarioState.sub_step = 8;
                break;
            }
            if ((g_ScenarioState.timer & 3) == 3) {
                Scene_SpawnStandInAtMember(0);
                Scene_SpawnStandInAtMember(1);
            }
            Scene_TremorSlowZ();
            g_ScenarioState.timer++;
            break;
        case 8:
            if (g_ScenarioState.timer == 0x30) {
                g_ScenarioState.sub_step = 9;
                break;
            }
            if (g_ScenarioState.timer & 1) {
                Scene_SpawnStandInAtMember(0);
                Scene_SpawnStandInAtMember(1);
            }
            Scene_TremorFastZ();
            g_ScenarioState.timer++;
            break;
        case 9:
            if (g_ScenarioState.timer == 0x50) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                g_ScenarioState.sub_step = 10;
                break;
            }
            if (g_ScenarioState.timer & 1) {
                Scene_SpawnStandInAtMember(0);
                Scene_SpawnStandInAtMember(1);
            }
            Scene_TremorFastZ();
            g_ScenarioState.timer++;
            break;
        case 10:
            if (g_ScenarioState.timer == 0x90) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
                g_ScenarioState.sub_step    = 11;
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x23;
                }
                break;
            }
            if (g_ScenarioState.timer & 1) {
                Scene_SpawnStandInAtMember(0);
                Scene_SpawnStandInAtMember(1);
            }
            Scene_TremorFastZ();
            g_ScenarioState.timer++;
            break;
        case 11:
            if (g_ScenarioState.timer == 0xA0) {
                g_ScenarioState.sub_step = 12;
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
                break;
            }
            if (g_ScenarioState.timer & 1) {
                Scene_SpawnStandInAtMember(0);
                Scene_SpawnStandInAtMember(1);
            }
            Scene_TremorFastZ();
            g_ScenarioState.timer++;
            break;
        case 12:
            if (g_ScenarioState.timer == 0x110) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
                g_ScenarioState.sub_step = 13;
                break;
            }
            if (g_ScenarioState.timer & 1) {
                Scene_SpawnStandInAtMember(0);
                Scene_SpawnStandInAtMember(1);
            }
            Scene_TremorFastZ();
            g_ScenarioState.timer++;
            break;
        case 13:
            if (g_ScenarioState.timer == 0x130) {
                g_ScenarioState.sub_step = 14;
                break;
            }
            if ((g_ScenarioState.timer & 3) == 1) {
                Scene_SpawnStandInAtMember(0);
                Scene_SpawnStandInAtMember(1);
            }
            Scene_TremorFastZ();
            g_ScenarioState.timer++;
            break;
        case 14:
        case 15:
            if (g_ScriptVars[0] == 0x15) {
                slot                        = Actor_FindFreeSpawned();
                g_ScratchPad.cells.bytes[0] = slot;
                if ((slot & BYTE_MASK) != GAME_NONE) {
                    g_SpawnedActors[slot].header.flags                          = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x2AA;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x3C;
                }
                g_ScenarioState.sub_step = 16;
            } else if (g_ScriptVars[0] < 0x15) {
                Scene_SpawnStandInAtMember(0);
                Scene_SpawnStandInAtMember(1);
            }
            break;
        case 16:
            if (g_ScriptVars[0] != 0x17) {
                break;
            }
            g_AreaDrawFlags = 0;
            SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScenarioState.sub_step = 17;
            break;
        case 17:
            g_AreaScrollTargetX = TO_COORD(36);
            g_AreaScrollTargetY = TO_COORD(74);
            Area_InitMapRenderer();
            g_ScenarioState.timer    = 10;
            g_ScenarioState.sub_step = 18;
            break;
        case 18:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
            } else {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScriptVars[0]++;
                SND_BGMPlay(0x49, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.sub_step = 19;
            }
            break;
        case 19:
            if (g_ScriptVars[0] != 0x1C) {
                break;
            }
            slot                        = Actor_FindFreeSpawned();
            g_ScratchPad.cells.bytes[0] = slot;
            if ((slot & BYTE_MASK) != GAME_NONE) {
                g_SpawnedActors[slot].header.flags                = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x25;
            }
            g_ScenarioState.sub_step = 20;
            break;
        case 20:
            if (g_ScriptVars[0] != 0x27) {
                break;
            }
            SND_BGMFadeOut(0x49, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SND_BGMPlay(0x51, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SYS_SetFlag(g_SceneFlags, 0x1E);
            SYS_SetFlag(&g_SaveData.found_genes, 6);
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            Scene_RequestChapterAdvance();
            break;
    }
}

/* func_801FC1D0 */
MATCH static s32 Scene_SpawnStandInAtMember(s32 member_index) {
    s32    actor_index;
    s16    height;
    u8     option_flags;
    Actor* actor;
    Actor* task;
    Actor* task2;
    Actor* task3;
    Actor* task4;

    actor_index = Actor_FindFreeField() & BYTE_MASK;
    if (actor_index == GAME_NONE) {
        return 0;
    }

    actor             = &g_Actors[actor_index];
    g_ScratchPad.self = (void*)actor;
    g_CurrentActor    = actor;
    Actor_ResetMotion();
    Area_SceneSelectRecord(0x67);
    SELF(Actor)->header.flags = ACTOR_FLAG_IN_USE;

    task                               = SELF(Actor);
    task->pos.x.fixed                  = COORD_HALF + g_Game.members[(u8)member_index].pos.x.fixed;
    g_Actors[actor_index].walk_dest_x  = task->pos.x.fixed;
    task->pos.y.fixed                  = g_Game.members[(u8)member_index].pos.y.fixed;
    g_Actors[actor_index].walk_dest_y  = task->pos.y.fixed;
    g_Actors[actor_index].best_dist_sq = 0;

    height                             = Area_HeightSample(task->pos.x.fixed, task->pos.y.fixed);
    task2                              = SELF(Actor);
    task2->header.mode                 = 4;
    COORD_INT(task2->pos.z)            = height;
    SELF(Actor)->header.step           = 0;
    SELF(Actor)->direction             = 0;
    SELF(Actor)->vars[3]               = 0;
    actor->ext.bounds.half_height      = 0;
    g_Actors[actor_index].script_index = 2;
    g_Actors[actor_index].move_mode    = 2;

    g_Actors[actor_index].ext.bounds.half_width = 0;
    g_Actors[actor_index].message_id            = 0;
    option_flags                                = 0x88;
    Actor_SetOptionFlags(&option_flags);
    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    task3                 = SELF(Actor);
    task3->tint.rgb.b     = 0;
    task3->tint.rgb.g     = 0;
    task3->tint.rgb.r     = 0;
    task4                 = SELF(Actor);
    task4->tint.rgb.flags = 1;
    Actor_StartFacingScript();
    return 1;
}

/* func_801FC3B4 */
MATCH static void Scene_TremorSlowZ(void) {
    SCENA03_NUDGE_SCROLL(g_SceneSlowTremorSteps, 3);
}

/* func_801FC410 */
MATCH static void Scene_TremorFastZ(void) {
    SCENA03_NUDGE_SCROLL(g_SceneFastTremorSteps, 1);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801FC4AC */
MATCH void Scene_WyndiaLowerBegin(void* entity, void* bits) {
    Game_SetScriptActive();
    SYS_SetFlag(bits, 20U);
    g_ScenarioState.step     = 4;
    g_ScenarioState.sub_step = 0;
}

/* func_801FC4F4 */
MATCH void Scene_FindFirstKid(void* entity, void* flags) {
    Scene_SetFlagThenContinue(flags, 0x10);
}

/* func_801FC520 */
MATCH void Scene_FindSecondKid(void* entity, void* flags) {
    Scene_SetFlagThenContinue(flags, 0x11);
}

/* func_801FC54C */
MATCH void Scene_FindThirdKid(void* entity, void* flags) {
    Scene_SetFlagThenContinue(flags, 0x12);
}

/* func_801FC578 */
MATCH void Scene_FindFourthKid(void* entity, void* flags) {
    Scene_SetFlagThenContinue(flags, 0x13);
}

/* func_801FC5A4 */
MATCH static s32 Scene_EndHideSeek(void) {
    if ((D_80144EA2 & 0xF) == 0xF) {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 6;
        g_ScenarioState.timer    = 30;
        return 1;
    }
    return 0;
}

/* func_801FC5FC */
MATCH void Scene_GiveFlier(void) {
    Item_VitalAdd(VITAL_ITEM_FLIER);
    MESSAGE_START_WAIT(MSG_SCENA03_047);
    SND_BGMPause(g_SaveData.snd_bgm_id);
    SND_XAStartStream(2, 1);
    while (!(SND_XAIsIdle() & BYTE_MASK)) {
        Area_RunLoadingFrame();
        SYS_ThreadWait(1U);
    }
    SND_BGMResume(g_SaveData.snd_bgm_id);
}

/* func_801FC688 */
MATCH void Scene_ModeIdle_801FC688(void) {
}

/* func_801FC690 */
MATCH s32 Scene_BeginBoumoreClimb(void) {
    Game_SetScriptActive();
    g_ScenarioState.step     = 6;
    g_ScenarioState.sub_step = 0;
    return 0;
}

/* func_801FC6C4 */
MATCH s32 Scene_BeginBoumoreBurst(void) {
    Game_SetScriptActive();
    g_ScenarioState.timer    = 30;
    g_ScenarioState.step     = 7;
    g_ScenarioState.sub_step = 0;
    return 0;
}

/* func_801FC704 */
MATCH s8 Scene_CheckWyndiaStep(s32 entry_x, s32 entry_y) {
    /* kept: the LOHU halfword compare matches retail; the plain u16 lvalue adds four bytes. */
    switch (g_GameArea.area_id) {
        case AREA_ID_WYNDIA_LOWER:
            return Scene_CheckWyndiaExit(entry_x, entry_y);
        case AREA_ID_WYNDIA_CASTLE_BASEMENT:
            return Scene_CheckBasementTrigger(entry_x, entry_y);
        case AREA_ID_GENMEL:
            return Scene_CheckGenmelExit(entry_x, entry_y);
        case AREA_ID_MOUNT_MYRNEG:
            return Scene_MountMyrnegBegin(entry_x, entry_y);
        case AREA_ID_EYGNOCK_ROAD:
            return Scene_EygnockRoadBegin(entry_x, entry_y);
        case AREA_ID_MOUNT_BOUMORE_FIRST:
            return Scene_MountBoumoreFirstBegin(entry_x, entry_y);
    }
    return 0;
}

/* func_801FC7EC */
MATCH static s32 Scene_MountMyrnegBegin(s32 entry_x, s32 entry_y) {
    u8 state;

    if (SYS_TestFlag(g_SceneFlags, 1) == 0) {
        if (SYS_TestFlag(g_SceneFlags, 0) == 0) {
            if (((entry_x >> 0x10) - 2) < 3U) {
                if (entry_y == TO_COORD(6)) {
                    state = 2;
                    goto next_step;
                }
            }
        } else if ((SYS_TestFlag(g_SceneFlags, 0) != 0) && (((entry_x >> 0x10) - 3) < 2U)) {
            if (entry_y == TO_COORD(4)) {
                state = 1;
            next_step:
                g_ScenarioState.step = state;
            }
        }
    }
    return 0;
}

/* func_801FC8AC */
MATCH static s32 Scene_CheckBasementTrigger(s32 entry_x, s32 entry_y) {
    if (SYS_TestFlag(g_SceneFlags, 7) == 0) {
        if (((entry_y >> 0x10) - 7) < 2U) {
            if (entry_x == TO_COORD(92)) {
                SYS_SetFlag(g_SceneFlags, 7U);
                g_ScenarioState.step     = 3;
                g_ScenarioState.sub_step = 0xA;
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

/* func_801FC944 */
MATCH static s8 Scene_CheckWyndiaExit(s32 entry_x, s32 entry_y) {
    if (SYS_TestFlag(g_SceneFlags, 21) == 0) {
        if (entry_y == TO_COORD(65) + COORD_HALF) {
            if (((entry_x >> 0x10) - 32) < 4U) {
                g_ScenarioState.step     = 4;
                g_ScenarioState.sub_step = 5;
                return Scene_ShowMessage(MSG_SCENA03_051);
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

/* func_801FC9DC */
MATCH static s8 Scene_EygnockRoadBegin(s32 entry_x, s32 entry_y) {
    if (SYS_TestFlag(g_SceneFlags, 24) == 0) {
        if (entry_x == TO_COORD(58) + COORD_HALF) {
            if (((entry_y >> 0x10) - 60) >= 2U) {
                goto next_step;
            }
            g_ScenarioState.step     = 5;
            g_ScenarioState.sub_step = 0;
            return Scene_ShowMessage(MSG_SCENA03_018);
        }
    next_step:
        if (entry_y == TO_COORD(2) + COORD_HALF) {
            if (((entry_x >> 0x10) - 31) >= 2U) {
                goto after_check;
            }
            g_ScenarioState.step     = 5;
            g_ScenarioState.sub_step = 0;
            return Scene_ShowMessage(MSG_SCENA03_018);
        }
    after_check:
        if (entry_y == TO_COORD(76) + COORD_HALF) {
            if (((entry_x >> 0x10) - 31) < 2U) {
                g_ScenarioState.step     = 5;
                g_ScenarioState.sub_step = 0;
                return Scene_ShowMessage(MSG_SCENA03_018);
            }
            /* Duplicate return node #11. Try simplifying control flow for better match */
            return 0;
        }
        /* Duplicate return node #11. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}

/* func_801FCAB8 */
MATCH static s8 Scene_CheckGenmelExit(s32 entry_x, s32 entry_y) {
    if (SYS_TestFlag(g_SceneFlags, 26) != 0) {
        if ((entry_x >> 0x10) == 21) {
            if (((entry_y >> 0x10) - 52) < 2U) {
                g_ScenarioState.step     = 5;
                g_ScenarioState.sub_step = 0x10;
                return Scene_ShowMessage(MSG_SCENA03_031);
            }
        }
    }
    return 0;
}

/* func_801FCB4C */
MATCH static s8 Scene_MountBoumoreFirstBegin(s32 entry_x, s32 entry_y) {
    if (SYS_TestFlag(g_SceneFlags, 0x1B) == 0) {
        if (g_GameArea.cell_type != 2) {
            return 0;
        }
        if (entry_x != TO_COORD(10) + COORD_HALF) {
            return 0;
        }
        if ((FIX_INT(entry_y) - 36) >= 2U) {
            return 0;
        }
        g_ScriptVars[1]          = 1;
        g_ScenarioState.step     = 6;
        g_ScenarioState.sub_step = 5;
        return Scene_ShowMessage(MSG_SCENA03_012);
    }
    if (g_GameArea.cell_type == 3 && entry_y == TO_COORD(11) + COORD_HALF && (FIX_INT(entry_x) - 5) < 2U) {
        if (SYS_TestFlag(g_SceneFlags, 0x1C) == 0) {
            Game_SetScriptActive();
            g_ScenarioState.sub_step = 0xF;
            g_ScenarioState.step     = 6;
            return 1;
        } else {
            g_ScenarioState.sub_step = 0xD;
            g_ScenarioState.step     = 6;
            return Scene_ShowMessage(MSG_SCENA03_017);
        }
    }
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_ShowMessage.inc.c"

/* func_801FCCDC */
MATCH s8 Scene_CheckWyndiaArrive(s32 x, s32 y) {
    if (g_GameArea.area_id == AREA_ID_MOUNT_BOUMORE_SECOND) {
        return Scene_MountBoumoreSecondBegin(x, y);
    }
    return 0;
}

/* func_801FCD1C */
MATCH static s8 Scene_MountBoumoreSecondBegin(s32 x, s32 y) {
    if (SYS_TestFlag(g_SceneFlags, 30) == 0) {
        if (y == TO_COORD(73)) {
            if ((FIX_INT(x) - 14) < 4U) {
                Game_SetScriptActive();
                g_ScenarioState.step     = 8;
                g_ScenarioState.sub_step = 2;
                g_ScenarioState.timer    = 30;
                return 1;
            }
        }
    }
    return 0;
}

/* needs: D_801FD030 and g_SceneScenario3TestCellTriggerHandlers declarations. */
/* func_801FCDB4 */
MATCH s8 Scene_CheckWyndiaCell(s32 entry_x, s32 entry_y) {
    s8  index;
    s32 result;

    index = Game_FindAreaTrigger(g_SceneWyndiaCellTriggers, 1, entry_x, entry_y);
    if (index >= 0) {
        SYS_DISPATCH_BYTE(g_SceneWyndiaCellHandlers, index);
        result = 1;
    } else {
        result = -1;
    }
    return result;
}

/* func_801FCE18 */
MATCH void Scene_PromptBoumoreBurst(void) {
    MESSAGE_START_WAIT(MSG_SCENA03_025);
    Game_SetScriptActive();
    g_ScenarioState.timer    = 30;
    g_ScenarioState.step     = 7;
    g_ScenarioState.sub_step = 0;
}

/* func_801FCE6C */
MATCH void Party_ResetToRyuYoung(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_GARR, EMI_FAMILY_PL);
    g_SaveData.party.order[PARTY_ORDER_FIELD][0]  = GAME_NONE;
    D_80144F5B                                    = 255;
    D_80144F5C                                    = 255;
    g_SaveData.party.order[PARTY_ORDER_BATTLE][0] = GAME_NONE;
    D_80144F5E                                    = 255;
    D_80144F5F                                    = 255;
    g_Game.party_size                             = 0;
    Party_MemberJoin(CHAR_ID_RYU_YOUNG);
}

/* func_801FCEDC */
MATCH void Party_JoinNinaYoung(void) {
    Party_MemberJoin(CHAR_ID_NINA_YOUNG);
}

#include "overlays/scenario/shared/Scene_RemoveNina.inc.c"
