/* scena14: caer xhan lift. */
#include "scena14_00.h"
#include "menu/save_data.h"

/* func_801F924C */
static void Scene_WrapLiftScroll(void);

/* func_801F8CE4 */
MATCH void Scene_CaerXhanLiftRun(void) {
    u8* mode;
    u8  slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            g_ScriptVars[0] = 0;
            SYS_SetFlag(g_SceneFlags, 0x10);
            Game_RequestAreaChange(AREA_ID_CAER_XHAN_LIFT_AREA, TO_COORD(24), TO_COORD_HALF(38),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            if ((u8)Scene_SpawnActor(0x13, -0x344, g_AreaCameraAngle.vy, 0x284, 0x98, 0)) {
                g_ScenarioState.sub_step = 2;
            }
            break;
        case 2:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            if ((u8)Scene_SpawnActor(0x13, -0x2AA, g_AreaCameraAngle.vy, ANGLE_45, 0x98, 0)) {
                goto clear_step;
            }
            break;
        case 10:
            Scene_SetupParty(3);
            g_ScenarioState.sub_step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[3] != 0x18) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12:
            if (g_SysThreads[2].state) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_020, 0xD);
            break;
        case 13:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0xE;
            break;
        case 14:
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x46);
            Game_RequestAreaChange(AREA_ID_CAER_XHAN_LIFT_RIDE, TO_COORD(28), TO_COORD(12),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_LEFT);
            g_GameEntryMode          = GAME_NONE;
            g_GameRequestType        = GAME_NONE;
            g_GamePrevSelection      = 0x27;
            g_ScenarioState.sub_step = 0xF;
            break;
        case 15:
            if (g_SysThreads[2].state) {
                break;
            }
            g_SceneActorSlot = Actor_FindFreeSpawned();
            if (g_SceneActorSlot != GAME_NONE) {
                g_SpawnedActors[g_SceneActorSlot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[g_SceneActorSlot].type         = 0x8D;
            }
            Scene_WrapLiftScroll();
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step = 0x10;
            break;
        case 16:
            if (g_SysThreads[2].state) {
                break;
            }
            Scene_WrapLiftScroll();
            MESSAGE_START_WAIT(MSG_SCENA14_001);
            g_SpawnedActors[g_SceneActorSlot].header.mode = 2;
            g_ScenarioState.sub_step                      = 0x11;
            break;
        case 17:
            Scene_WrapLiftScroll();
            break;
        case 18:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                if ((u8)Scene_SpawnActor(0x13, -0x4BA, g_AreaCameraAngle.vy, 0x360, 0x78, 0)) {
                    g_ScenarioState.timer    = 80;
                    g_ScenarioState.sub_step = 0x13;
                    g_AreaCameraSpeed /= 2;
                }
            }
            Scene_WrapLiftScroll();
            break;
        case 19:
            g_ScenarioState.timer--;
            if (g_ScenarioState.timer == 0) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 0x14;
            }
            Scene_WrapLiftScroll();
            break;
        case 20:
            if (g_SysThreads[2].state) {
                break;
            }
            g_AreaDrawFlags = 0;
            SCENARIO_MESSAGE_WAIT(MSG_SCENA14_002, 0x15);
            break;
        case 21:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScenarioState.sub_step = 0x16;
            break;
        case 22:
            g_ScriptVars[3] = 0x20;
            Game_RequestAreaChange(AREA_ID_MYRIA_STATION_WORKERS, TO_COORD(40), TO_COORD(99), 0x8A);
            g_GameEntryMode          = GAME_NONE;
            g_GameRequestType        = GAME_NONE;
            g_GamePrevSelection      = GAME_NONE;
            g_ScenarioState.sub_step = 0x17;
            break;
        case 23:
            if (g_SysThreads[2].state) {
                break;
            }
            UI_ModeSet(UI_MODE_FADE_IN);
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            SND_BGMRequest(0x8C);
            g_ScenarioState.sub_step = 0x18;
            break;
        case 24:
            mode = &g_ScriptVars[3];
            if (*mode != 0x31) {
                break;
            }
            if (EMI_IsReady() == 0) {
                break;
            }
            (*mode)++;
            SYS_SetFlag(g_SceneFlags, 0x11);
        clear_step:
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* func_801F924C */
MATCH static void Scene_WrapLiftScroll(void) {
    s32* scroll;
    s32* party;
    s32* focus;
    u16  height;

    if (g_AreaCameraX == 0x77FF) {
        g_AreaCameraX = 0x63FF;
        scroll        = &g_AreaScrollTargetX;
        party         = &g_PartyPos.x.fixed;
        focus         = &g_PartyActors[0].pos.x.fixed;
        g_AreaTileOriginX += 20;
        *scroll += TO_COORD(20);
        *party += TO_COORD(20);
        height                  = Area_HeightSample(g_AreaScrollTargetX, g_AreaScrollTargetY);
        COORD_INT(g_PartyPos.z) = height;
        Area_ScrollAdvance(height);
        Area_CellRefreshGrid();
        *focus += TO_COORD(20);
        COORD_INT(g_AreaFocus.z) = Area_HeightSample(*focus, g_AreaFocus.y.fixed);
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6DA0[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};
