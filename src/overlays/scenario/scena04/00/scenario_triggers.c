/* scena04: scenario triggers. */
#include "scena04_00.h"
#include "menu/save_data.h"

static s32  Scene_ShowMessage(s32 message_index);
static void Scene_ShakeRocketCamera(void);

/* Spawns one actor of type 0x13 at the camera angle (angle_x, angle_y, angle_z) on layer_id. */
#define SCENE_SPAWN_AT(angle_x, angle_y, angle_z, layer_id)                       \
    g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();                        \
    if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {                               \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = 1;          \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;       \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = (angle_x);  \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = (angle_y);  \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = (angle_z);  \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = (layer_id); \
    }

/* The scena04 opening: the map flyover, the camera actors and the area change that follows it. */
/* func_801F8F98 */
MATCH void Scene_RunRocketLaunch(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScriptVars[0] = 0;
            Scene_SetupParty(4);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 0xC) {
                break;
            }
            SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] != 0xF) {
                break;
            }
            g_AreaSceneMode          = 1;
            g_ScenarioState.timer    = 96;
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            g_AreaScrollTargetX = TO_COORD(78);
            g_AreaScrollTargetY = TO_COORD(40);
            Area_InitMapRenderer();
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] != 0x11) {
                break;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            g_AreaScrollTargetX = TO_COORD(133);
            g_AreaScrollTargetY = TO_COORD(10);
            Area_InitMapRenderer();
            SND_BGMRequest(0x41);
            g_ScenarioState.sub_step = 30;
            break;
        case 30:
            if (!EMI_IsReady()) {
                break;
            }
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_AreaDrawFlags      = AREA_DRAW_ALL_FLAGS;
            g_AreaCameraAngle.vx = -0x35A;
            g_AreaCameraAngle.vz = 0x74;
            g_AreaCameraOffsetZ  = 0x400;
            Area_ScrollAdvance(0x100);
            g_ScriptVars[0]++;
            SND_BGMStart(0x41, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            Scene_SetupParty(5);
            SCENE_SPAWN_AT(g_AreaCameraAngle.vx, g_AreaCameraAngle.vy, 0x192, 0x3C);
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (--g_ScenarioState.timer != 0) {
                g_AreaCameraOffsetZ -= 0x22;
                CLAMP_MIN(g_AreaCameraOffsetZ, 0);
                break;
            }
            g_AreaCameraOffsetZ   = 0;
            g_ScenarioState.timer = 30;
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 10;
            break;
        case 10:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            SCENE_SPAWN_AT(-0x2D6, g_AreaCameraAngle.vy, 0x2B0, 0x3C);
            g_ScenarioState.timer    = 15;
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScenarioState.timer = 15;
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScenarioState.timer = 30;
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 13;
            break;
        case 13:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            Area_ScrollAdvance(0x180);
            g_ScenarioState.sub_step = 14;
            break;
        case 14:
            if (g_ScriptVars[0] != 0x22) {
                break;
            }
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type         = 0x2C;
            g_ScenarioState.sub_step                                  = 15;
            break;
        case 15:
            if (g_ScriptVars[0] != 0x23) {
                break;
            }
            SCENE_SPAWN_AT(-0x3B2, g_AreaCameraAngle.vy, g_AreaCameraAngle.vz, 0x1E);
            g_ScenarioState.timer    = 160;
            g_ScenarioState.sub_step = 16;
            break;
        case 16:
            if (g_ScenarioState.timer != 0) {
                g_AreaCameraOffsetZ += 9;
                if (g_AreaCameraOffsetZ > 0x400) {
                    g_AreaCameraOffsetZ = 0x400;
                }
                g_ScenarioState.timer--;
                break;
            }
            g_GameFlags |= 0x80;
            Game_RequestAreaChange(AREA_ID_MOMO_TOWER_WORLD_MAP, TO_COORD(46), TO_COORD(33), FACING_UP);
            g_GameRequestType = GAME_NONE;
            SYS_SetFlag(g_SceneFlags, 7);
            g_ScenarioState.sub_step = 17;
            break;
        case 17:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            SND_StartDecrescendo(0, 1, 0x6E, 0x10);
            g_ScenarioState.timer    = 31;
            g_ScenarioState.sub_step = 18;
            break;
        case 18:
            if (--g_ScenarioState.timer != 12) {
                break;
            }
            SCENE_SPAWN_AT(-0x58, g_AreaCameraAngle.vy, g_AreaCameraAngle.vz, 0xA);
            g_ScenarioState.sub_step = 19;
            break;
        case 19:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            SCENE_SPAWN_AT(g_AreaCameraAngle.vx, g_AreaCameraAngle.vy, -0x262, 0x20);
            g_ScenarioState.sub_step = 20;
            break;
        case 20:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (--g_ScenarioState.timer >= 19) {
                Scene_ShakeRocketCamera();
            }
            if (g_ScenarioState.timer != 0) {
                break;
            }
            g_GameFlags &= ~0x80;
            Game_RequestAreaChange(AREA_ID_ROCKET_LANDING, TO_COORD(14), TO_COORD(16), AREA_ENTRY_MAP_LOADING);
            g_GameEntryMode          = UI_MODE_FADE_OUT;
            g_ScenarioState.sub_step = 22;
            break;
        case 22:
            if (g_ScriptVars[0] != 0x11) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[0] = 0;
            SYS_SetFlag(g_SceneFlags, 0xC);
            Scene_RequestChapterAdvance();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
    if (g_ScenarioState.sub_step >= 2 && g_ScenarioState.sub_step <= 12) {
        Scene_ShakeRocketCamera();
    }
}

/* func_801F9CFC */
MATCH static void Scene_ShakeRocketCamera(void) {
    s32 offset = g_SceneRocketTremors[(g_FrameCount >> 1) & 0x3];

    g_AreaCameraRefreshCount = 2;
    g_AreaCameraHeight += offset * 4;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

static s8 Scene_CheckTowerFloor(s32 x, s32 y);

/* func_801F9D88 */
MATCH s32 Scene_MarkTowerIntro(void* entity, void* flags) {
    SYS_SetFlag(flags, 0);
    return 0;
}

/* func_801F9DAC */
MATCH s8 Scene_CheckNever(s32 x, s32 y) {
    return 0;
}

/* func_801F9DB4 */
MATCH s8 Scene_CheckTowerStep(s32 x, s32 y) {
    if (g_GameArea.area_id == AREA_ID_MOMO_TOWER_FIRST_FLOOR) {
        return Scene_CheckTowerFloor(x, y);
    }
    return 0;
}

/* Momo Tower first floor: start the scripted event for the cell the party steps on, from its facing and the scene flags. */
/* func_801F9DF4 */
MATCH static s8 Scene_CheckTowerFloor(s32 x, s32 y) {
    if (SYS_TestFlag(g_SceneFlags, 2) == 0) {
        if ((FIX_INT(x) - 0x57) < 4U && (FIX_INT(y) - 0x13) < 3U) {
            g_ScratchPad.cells.bytes[0] = g_Game.members[0].facing;
            if ((u8)(g_ScratchPad.cells.bytes[0] - 5) >= 2U && g_ScratchPad.cells.bytes[0] != 4) {
                Game_SetScriptActive();
                SYS_SetFlag(g_SceneFlags, 2);
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
                g_ScenarioState.timer    = 30;
                g_ScenarioState.step     = 1;
                g_ScenarioState.sub_step = 1;
                return 1;
            }
        }
        return 0;
    }
    if (SYS_TestFlag(g_SceneFlags, 3) == 0) {
        if ((FIX_INT(x) - 0x57) < 4U && (FIX_INT(y) - 0xB) < 6U) {
            g_ScratchPad.cells.bytes[0] = g_Game.members[0].facing;
            if ((u8)(g_ScratchPad.cells.bytes[0] - 5) >= 2U && g_ScratchPad.cells.bytes[0] != 4) {
                g_ScenarioState.step     = 1;
                g_ScenarioState.sub_step = 0;
                return Scene_ShowMessage(MSG_SCENA04_002);
            }
        }
        if ((FIX_INT(y) - 0x18) < 2U && x == TO_COORD_HALF(77)) {
            g_ScenarioState.step     = 1;
            g_ScenarioState.sub_step = 0;
            return Scene_ShowMessage(MSG_SCENA04_003);
        }
        return 0;
    }
    if (SYS_TestFlag(g_SceneFlags, 7) == 0 && (FIX_INT(x) - 0x1F) < 3U && y == TO_COORD_HALF(36)) {
        g_ScenarioState.step     = 1;
        g_ScenarioState.sub_step = 0;
        return Scene_ShowMessage(MSG_SCENA04_038);
    }
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_ShowMessage.inc.c"

#include "overlays/scenario/shared/Scene_DispatchByPosition.inc.c"

/* func_801FA074 */
MATCH void Scene_BeginRocketLaunch(void) {
    Game_SetScriptActive();
    g_ScenarioState.timer    = 10;
    g_ScenarioState.step     = 2;
    g_ScenarioState.sub_step = 0;
}

/* func_801FA0B4 */
MATCH void Party_ResetToRyuNinaYoung(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_MOMO, EMI_FAMILY_PL);
    g_SaveData.party.order[PARTY_ORDER_FIELD][0]  = GAME_NONE;
    D_80144F5B                                    = 255;
    D_80144F5C                                    = 255;
    g_SaveData.party.order[PARTY_ORDER_BATTLE][0] = GAME_NONE;
    D_80144F5E                                    = 255;
    D_80144F5F                                    = 255;
    g_Game.party_size                             = 0;
    Party_MemberJoin(CHAR_ID_RYU_YOUNG);
    Party_MemberJoin(CHAR_ID_NINA_YOUNG);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SetPartyRyuYoungNinaYoungMomo.inc.c"

/* func_801FA178 */
MATCH void Scene_ModeIdle_801FA178(void) {
}
