/* area170: code that recurs in other area overlays. */
#include "area170_13.h"
#include "hooks/mods.h"

#define AREA170_EXITS_BYTES         292
#define AREA170_EXIT_COUNTS_BYTES   4
#define AREA170_EXIT_LISTS_COUNT    2
#define AREA170_UNK_2_C_BYTES       96
#define AREA170_SETUP_STREAM_BYTES  400
#define AREA170_SCRIPT_0_BYTES      4
#define AREA170_SCRIPT_1_BYTES      36
#define AREA170_SCRIPT_2_BYTES      20
#define AREA170_SCRIPT_3_BYTES      16
#define AREA170_SCRIPT_4_BYTES      28
#define AREA170_SCRIPT_5_BYTES      36
#define AREA170_SCRIPT_6_BYTES      20
#define AREA170_SCRIPT_7_BYTES      20
#define AREA170_SCRIPT_8_BYTES      28
#define AREA170_SCRIPT_9_BYTES      36
#define AREA170_SCRIPT_10_BYTES     20
#define AREA170_SCRIPT_11_BYTES     20
#define AREA170_SCRIPT_12_BYTES     28
#define AREA170_SCRIPTS_COUNT       13
#define AREA170_SCRIPT_14_0_BYTES   4
#define AREA170_SCRIPT_14_1_BYTES   4
#define AREA170_SCRIPT_14_2_BYTES   4
#define AREA170_SCRIPT_14_3_BYTES   4
#define AREA170_SCRIPT_14_4_BYTES   4
#define AREA170_SCRIPT_14_5_BYTES   4
#define AREA170_SCRIPT_14_6_BYTES   4
#define AREA170_SCRIPT_14_7_BYTES   4
#define AREA170_SCRIPT_14_8_BYTES   4
#define AREA170_SCRIPT_14_9_BYTES   4
#define AREA170_SCRIPT_14_10_BYTES  4
#define AREA170_SCRIPT_14_11_BYTES  4
#define AREA170_SCRIPT_14_12_BYTES  4
#define AREA170_SCRIPT_14_13_BYTES  4
#define AREA170_SCRIPT_14_14_BYTES  16
#define AREA170_SCRIPT_14_15_BYTES  12
#define AREA170_SCRIPT_14_16_BYTES  12
#define AREA170_SCRIPT_14_17_BYTES  20
#define AREA170_SCRIPT_14_18_BYTES  24
#define AREA170_SCRIPT_14_19_BYTES  20
#define AREA170_SCRIPT_14_20_BYTES  20
#define AREA170_SCRIPT_14_21_BYTES  24
#define AREA170_SCRIPT_14_22_BYTES  20
#define AREA170_SCRIPT_14_23_BYTES  20
#define AREA170_SCRIPT_14_24_BYTES  16
#define AREA170_SCRIPT_14_25_BYTES  12
#define AREA170_SCRIPT_14_26_BYTES  12
#define AREA170_SCRIPT_14_27_BYTES  20
#define AREA170_SCRIPT_14_28_BYTES  24
#define AREA170_SCRIPT_14_29_BYTES  20
#define AREA170_SCRIPT_14_30_BYTES  20
#define AREA170_SCRIPT_14_31_BYTES  24
#define AREA170_SCRIPT_14_32_BYTES  20
#define AREA170_SCRIPT_14_33_BYTES  20
#define AREA170_SCRIPT_14_34_BYTES  16
#define AREA170_SCRIPT_14_35_BYTES  12
#define AREA170_SCRIPT_14_36_BYTES  12
#define AREA170_SCRIPT_14_37_BYTES  20
#define AREA170_SCRIPT_14_38_BYTES  24
#define AREA170_SCRIPT_14_39_BYTES  20
#define AREA170_SCRIPT_14_40_BYTES  20
#define AREA170_SCRIPT_14_41_BYTES  24
#define AREA170_SCRIPT_14_42_BYTES  20
#define AREA170_SCRIPT_14_43_BYTES  20
#define AREA170_SCRIPT_14_44_BYTES  8
#define AREA170_SCRIPT_14_45_BYTES  12
#define AREA170_SCRIPT_14_46_BYTES  12
#define AREA170_SCRIPT_14_47_BYTES  4
#define AREA170_SCRIPT_14_48_BYTES  4
#define AREA170_SCRIPTS_14_COUNT    49
#define AREA170_SETUP_CHAIN_0_BYTES 20
#define AREA170_SETUP_CHAIN_1_BYTES 20
#define AREA170_SETUP_CHAIN_2_BYTES 20
#define AREA170_SETUP_CHAIN_3_BYTES 20
#define AREA170_SETUP_CHAIN_4_BYTES 12
#define AREA170_SETUP_LISTS_COUNT   5
#define AREA170_DEF_TARGET_0_COUNT  15
#define AREA170_DEF_ROWS_COUNT      1
#define AREA170_ROUTE_POINTS_BYTES  20
#define AREA170_STEPS_COUNT         6

static void Area_HeShellsDrawGate(s32 sample_height);

/* func_801F44F8 */
MATCH static void Area_HeShellsGateUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaHeShellsGateStepHandlers, SELF(Actor)->header.step);
}

/* func_801F453C */
MATCH static void Area_HeShellsGateStart(void) {
    SELF(Actor)->screen_y = 0;
    SELF(Actor)->header.step++;
    Area_HeShellsDrawGate(0);
}

/* func_801F4574 */
MATCH static void Area_HeShellsGateWaitFlag(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 103) != 0) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
        }
        SELF(Actor)->header.step++;
    }
    Area_HeShellsDrawGate(1);
}

/* func_801F45E4 */
MATCH static void Area_HeShellsGateRise(void) {
    u16 value;

    value                 = SELF(Actor)->screen_y + 0x20;
    SELF(Actor)->screen_y = value;
    if ((s16)value >= 0x100) {
        Area_CellSetPalette(9, 15);
        Actor_Clear();
    }
    Area_HeShellsDrawGate(0);
}

/* func_801F4640 */
MATCH static void Area_HeShellsDrawGate(s32 sample_height) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       x;
    s32       y;

    i                         = 0;
    g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = SELF(Actor)->screen_y - 0x3BC0;
    g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = SELF(Actor)->screen_y - 0x3AC0;
    for (; i < 2; i++) {
        SetDrawMode((DR_MODE*)g_GfxPrimCursor, 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 2, sizeof(DR_MODE));
        prim = (POLY_FT4*)g_GfxPrimCursor;
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = -0x3880 - (i << 4);
        g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy = -0x3880;
        if (sample_height != 0) {
            y                         = ((s16)(-0x3880 - (i << 4)) + 0x4000) << 9;
            x                         = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
            g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2;
            g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 + (i == 0 ? 0x180 : 0);
            x                         = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
            y                         = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
            g_ScratchPadVectors[1].vz = -Area_HeightSample(x, y) / 2;
            g_ScratchPadVectors[3].vz = -Area_HeightSample(x, y) / 2 + (i == 0 ? 0x180 : 0);
        } else {
            g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = -0x480;
            g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = (i == 0) ? -0x300 : -0x480;
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad(g_AreaHeShellsGateTiles[i], prim, 1);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 2, sizeof(POLY_FT4));
    }
}

/* func_801F4950 */
MATCH static void Area_StartEvent25Step5(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x25, 5);
    }
}

/* func_801F49A4 */
MATCH static void Area_StartEvent25StepF(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x25, 0xF);
    }
}

/* func_801F49F8 */
MATCH static void Area_StartEvent25Step19(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x25, 0x19);
    }
}

/* func_801F4A4C */
MATCH static void Area_AnswerPickStep(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_SaveData.scene_event.step = 0x37;
    } else {
        g_SaveData.scene_event.step = 0x34;
    }
}

/* Set the shared game work word's 0x1000 and 0x10 flags. */
/* func_801F4A7C */
MATCH static void Area_HeShellsSetGameFlags1010(void) {
    g_GameFlags |= 0x1010; /* 0x1000 is set by Game_SpawnParty; Game_LeaderSwitchRequest reads 0x10 */
}

/* func_801F4A9C */
MATCH static void Area_HeShellsClearGameFlags1010(void) {
    g_GameFlags &= 0xEFEF;
}

/* func_801F4ABC */
MATCH static void Area_HeShellsInit(void) {
    s8* mode;

    mode = &g_SaveData.scene_event.mode;
    if (*mode == 0x33) {
        *mode = 0x25;
    }
    Area_HeShellsSetMap();
    if (g_GameLastCellType == 2) {
        if (g_GameCellType == 1) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0C));
        }
    }
    if (g_GameLastCellType == 3) {
        if (g_GameCellType == 2) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0C));
        }
    }
}

/* func_801F4B58 */
MATCH void Area_HeShellsEvent(void) {
    u8   slot;
    u16* countdown;

    switch (g_SaveData.scene_event.step) {
        case 0:
            Scene_SetupParty(0);
            g_SaveData.scene_event.step = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x24) {
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x55);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(6), TO_COORD(63),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                g_SaveData.scene_event.step = 0x1E;
            }
            break;
        case 5:
            Scene_SetupParty(1);
            g_SaveData.scene_event.step = 6;
            break;
        case 6:
            if (g_ScriptVars[3] == 0x24) {
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x55);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(4), TO_COORD(117),
                                       AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                g_SaveData.scene_event.step = 0x1E;
            }
            break;
        case 10:
            Scene_SetupParty(4);
            g_SaveData.scene_event.step = 0xB;
            break;
        case 11:
            if (g_ScriptVars[3] == 0x44) {
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x56);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(16), TO_COORD(93),
                                       AREA_ENTRY_MAP_LOADING | FACING_DOWN_LEFT);
                g_SaveData.scene_event.step = 0x1E;
            }
            break;
        case 15:
            Scene_SetupParty(5);
            g_SaveData.scene_event.step = 0x10;
            break;
        case 16:
            if (g_ScriptVars[3] == 0x44) {
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x56);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(10), TO_COORD(147),
                                       AREA_ENTRY_MAP_LOADING | FACING_LEFT);
                g_SaveData.scene_event.step = 0x1E;
            }
            break;
        case 20:
            Scene_SetupParty(8);
            g_SaveData.scene_event.step = 0x15;
            break;
        case 21:
            if (g_ScriptVars[3] == 0x64) {
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x57);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(23), TO_COORD(93),
                                       AREA_ENTRY_MAP_LOADING | 10);
                g_SaveData.scene_event.step = 0x1E;
            }
            break;
        case 25:
            Scene_SetupParty(9);
            g_SaveData.scene_event.step = 0x1A;
            break;
        case 26:
            if (g_ScriptVars[3] == 0x64) {
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x57);
                Game_RequestAreaChange(AREA_ID_MYRIA_STATION_HE_SHELLS, TO_COORD(17), TO_COORD(147),
                                       AREA_ENTRY_MAP_LOADING | 11);
                g_SaveData.scene_event.step = 0x1E;
            }
            break;
        case 29:
            if (g_ScriptVars[3] == 0) {
                g_GameFlags |= 0x1010;
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x57);
                g_SaveData.scene_event.step = 0x35;
            }
            break;
        case 30:
            if (g_ScriptVars[3] == 0) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x55);
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x56);
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x57);
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 40:
            slot = Actor_FindFreeSpawned();
            if (slot != GAME_NONE) {
                g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[slot].type         = 0x7D;
                g_SpawnedActors[slot].screen_x     = 100;
                g_SpawnedActors[slot].screen_y     = 100;
                /* FAKE: barrier keeps the message byte load after the slot stores. */
                FAKE_ORDER_FENCE();
                g_SpawnedActors[slot].area_slot = LOBU(g_UIMessageState.request) - 0xB;
            }
            g_SaveData.scene_event_timer = 0;
            g_SaveData.scene_event.step  = 0x29;
            break;
        case 41:
            if (LOHU(g_SaveData.scene_event_timer) == 1) {
                g_AreaScrollTargetX         = TO_COORD(26);
                g_AreaScrollTargetY         = TO_COORD(145);
                g_AreaCameraSpeed           = g_RouteSpeedScale[2] << 3;
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = 0;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x70;
                }
                g_SaveData.scene_event.step = 0x2A;
            }
            if (LOHU(g_SaveData.scene_event_timer) == 0xFF) {
                g_SaveData.scene_event.step = 0x2D;
            }
            break;
        case 42:
            if (!g_AreaCameraMoving) {
                g_SaveData.scene_event_timer = 30;
                g_SaveData.scene_event.step  = 0x2B;
            }
            break;
        case 43:
            countdown = &g_SaveData.scene_event_timer;
            if (--*countdown == 0) {
                *countdown                  = 0x1E;
                g_SaveData.scene_event.step = 0x2C;
            }
            break;
        case 44:
            countdown = &g_SaveData.scene_event_timer;
            if (--*countdown == 0) {
                g_AreaCameraSpeed           = g_RouteSpeedScale[3] << 3;
                g_AreaScrollTargetX         = g_Game.members[0].pos.x.fixed;
                g_AreaScrollTargetY         = g_Game.members[0].pos.y.fixed;
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -682;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 512;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x38;
                }
                g_SaveData.scene_event.step = 0x2D;
            }
            break;
        case 45:
            if (!g_AreaCameraMoving) {
                Game_ClearScriptActive();
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 50:
            MESSAGE_START_WAIT(MSG_AREA170_ASK_ENTER_SPARK_FLOOR);
            g_SaveData.scene_event.step = 0x33;
            break;
        case 52:
            Game_ClearScriptActive();
            Scene_SetupParty(0xC);
            g_SaveData.scene_event.step = 0x35;
            break;
        case 53:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                u16* input;
                u16  held;

                input                        = &g_PadStates[0].held;
                held                         = *input;
                g_ScratchPad.cells.halves[0] = held;
                *input                       = held & 0xFFF;
                *input |= g_AreaHeShellsReversedDirections[held >> 12] << 12;
            }
            break;
        case 55:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            Game_ClearScriptActive();
            g_SaveData.scene_event.mode = 0;
            g_SaveData.scene_event.step = 0;
            break;
        case 60:
            Game_ClearScriptActive();
            g_Game.members[1].u.field.slide_counter++;
            g_SaveData.scene_event.mode = 0;
            g_SaveData.scene_event.step = 0;
            /* FAKE: block boundary keeps the second counter below the mode stores. */
            do {
                g_Game.members[2].u.field.slide_counter++;
                g_GameFlags &= 0xEFEF;
            } while (0);
            break;
    }
}

/* func_801F53A4 */
MATCH s32 Area_HeShellsStepHook(s32 x, s32 y) {
    /* FAKE: retail addresses the scene flags (g_SceneEventFlags) from the mode byte. */
    u8* mode;

    if (g_GameCellType == 4) {
        if (((y == 0x708000 || y == 0x738000) && (u32)(FIX_INT(x) - 3) < 3U) ||
            (x == 0x28000 && (u32)(FIX_INT(y) - 0x71) < 3U) || (x == 0x58000 && (u32)(FIX_INT(y) - 0x71) < 3U)) {
            Game_SetScriptActive();
            g_SaveData.scene_event.mode = 0x25;
            g_SaveData.scene_event.step = 0;
            return 1;
        }
    }
    if (g_GameCellType != 5) {
        return 0;
    }
    if (((y == 0x8E8000 || y == 0x918000) && (u32)(FIX_INT(x) - 9) < 3U) ||
        (x == 0x88000 && (u32)(FIX_INT(y) - 0x8F) < 3U) || (x == 0xB8000 && (u32)(FIX_INT(y) - 0x8F) < 3U)) {
        Game_SetScriptActive();
        g_SaveData.scene_event.mode = 0x25;
        g_SaveData.scene_event.step = 0xA;
        return 1;
    }
    if (((y == 0x8E8000 || y == 0x918000) && (u32)(FIX_INT(x) - 0x10) < 3U) ||
        (x == 0xF8000 && (u32)(FIX_INT(y) - 0x8F) < 3U) || (x == 0x128000 && (u32)(FIX_INT(y) - 0x8F) < 3U)) {
        Game_SetScriptActive();
        mode                        = &g_SaveData.scene_event.mode;
        *mode                       = 0x25;
        g_SaveData.scene_event.step = 0x14;
        SYS_SetFlag(mode + 0x63D, 0x7E);
        g_GameFlags &= 0xEFEF;
        return 1;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x7E) != 0) {
        return 0;
    }
    if (x == 0x208000 && y == 0x900000 && g_Game.members[0].facing == FACING_LEFT) {
        Game_SetScriptActive();
        g_SaveData.scene_event.mode = 0x25;
        g_SaveData.scene_event.step = 0x32;
        return 1;
    }
    if (x == 0x218000 && y == 0x900000 && g_Game.members[0].facing == FACING_RIGHT) {
        g_SaveData.scene_event.mode = 0x25;
        g_SaveData.scene_event.step = 0x3C;
    }
    return 0;
}

/* func_801F5698 */
MATCH s32 Area_HeShellsOpenDialEvent(void) {
    s8* flags;

    Game_SetScriptActive();
    flags                       = &g_SaveData.scene_event.mode;
    *flags                      = 0x25;
    g_SaveData.scene_event.step = 0x28;
    SYS_ClearFlag(flags + 0x63D, 126U);
    return 1;
}

/* func_801F56E0 */
MATCH static void Area_HeShellsSetEventFlag103(void) {
    SYS_SetFlag(g_SaveData.scene_event_flags, 103);
}

/* func_801F5708 */
MATCH void Area_HeShellsOpenChest(void) {
    Actor* work;
    s32    request;

    work = SELF(Actor);
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 121) != 0) {
        request = 1;
    } else if (Item_Add(ITEM_CATEGORY_WEAPON, WEAPON_HE_SHELLS,
                        HOOK_VALUE(HOOK_REWARD_ITEM_COUNT, 1, SOURCE_EVENT, ITEM_CATEGORY_WEAPON, WEAPON_HE_SHELLS),
                        0) == 0) {
        request = 3;
    } else {
        SYS_SetFlag(g_SaveData.scene_event_flags, 121);
        Script_Select(1);
        UI_MessageStartArea(MSG_AREA170_FOUND_HE_SHELLS);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        goto done;
    }
    UI_MessageRequest(request);
done:
    Scene_SetupParty(13);
    g_GameRequest = GAME_REQUEST_MESSAGE;
    SELF_SET(work);
}

/* D_801F57BC */
PORT(const)
Callback g_AreaHeShellsDialModeHandlers[AREA170_HE_SHELLS_DIAL_MODE_HANDLERS_COUNT] = {
    Area_HeShellsDialStart, Area_HeShellsDialInput, Area_HeShellsDialApply, Area_ClearActor};

/* D_801F57CC */
u8 g_AreaHeShellsBridgeTiles[AREA170_HE_SHELLS_BRIDGE_TILES_ROWS][AREA170_HE_SHELLS_BRIDGE_TILES_BYTES]
                            [AREA170_HE_SHELLS_BRIDGE_TILES_DIM2] = {
                                {
                                 {238, 239, 238, 239, 238, 239, 238, 239, 238},
                                 {254, 255, 254, 255, 254, 255, 254, 255, 254},
                                 {238, 239, 238, 239, 238, 239, 238, 239, 238},
                                 {254, 255, 254, 255, 254, 255, 254, 255, 254},
                                 {238, 239, 238, 239, 238, 239, 238, 239, 238},
                                 {254, 255, 254, 255, 254, 255, 254, 255, 254},
                                 {238, 239, 238, 239, 238, 239, 238, 239, 238},
                                 },
                                {
                                 {76, 75, 74, 75, 74, 77, 76, 75, 74},
                                 {90, 91, 90, 93, 92, 91, 90, 91, 90},
                                 {74, 75, 74, 77, 76, 75, 74, 75, 74},
                                 {92, 93, 92, 91, 90, 93, 92, 93, 92},
                                 {76, 77, 76, 75, 74, 77, 76, 77, 76},
                                 {92, 91, 90, 93, 92, 91, 90, 91, 90},
                                 {76, 75, 74, 77, 76, 75, 74, 75, 74},
                                 },
};

/* D_801F584C */
u8 g_AreaHeShellsBridgeCellCodes[AREA170_HE_SHELLS_BRIDGE_CELL_CODES_ROWS][AREA170_HE_SHELLS_BRIDGE_CELL_CODES_BYTES] =
    {
        {131, 131, 132, 133, 135, 135, 132, 130, 130},
        {131, 131, 132, 133, 135, 135, 132, 130, 130},
        {131, 131, 132, 133, 135, 135, 132, 130, 130},
        {131, 131, 132, 133, 135, 135, 132, 130, 130},
        {131, 131, 132, 133, 135, 135, 132, 130, 130},
        {131, 131, 132, 133, 135, 135, 132, 130, 130},
        {131, 131, 132, 133, 135, 135, 132, 130, 130},
};

/* D_801F588C */
PORT(const)
Callback g_AreaHeShellsLiftStepHandlers[AREA170_HE_SHELLS_LIFT_STEP_HANDLERS_COUNT] = {
    Area_HeShellsLiftStart, Area_ActorAdvanceWhenPartyNear, Area_SlideScreenX, Area_ActorAdvanceOutsidePartyCell,
    Area_SlideScreenDown16};

/* D_801F58A0 */
u8 g_AreaHeShellsLiftPlacements[AREA170_HE_SHELLS_LIFT_PLACEMENTS_BYTES] = {
    128, 250, 128, 250, 128, 250, 128, 250, 0, 3, 0, 0, 2, 4, 14, 2, 30, 2, 44, 2, 1, 143, 0, 0};

/* D_801F58B8 */
u8 g_AreaHeShellsLiftRowScales[AREA170_HE_SHELLS_LIFT_ROW_SCALES_BYTES] = {1, 255, 0, 0};

/* D_801F58BC */
PORT(const)
Callback g_AreaHeShellsGateStepHandlers[AREA170_HE_SHELLS_GATE_STEP_HANDLERS_COUNT] = {
    Area_HeShellsGateStart, Area_HeShellsGateWaitFlag, Area_HeShellsGateRise};

/* D_801F58C8 */
u32 g_AreaHeShellsGateTiles[AREA170_HE_SHELLS_GATE_TILES_COUNT] = {0x1278010Du, 0x12800123u};

/* D_801F58D0 */
s8 g_AreaHeShellsDialGlyphs[AREA170_HE_SHELLS_DIAL_GLYPHS_ROWS][AREA170_HE_SHELLS_DIAL_GLYPHS_BYTES]
                           [AREA170_HE_SHELLS_DIAL_GLYPHS_DIM2] = {
                               {
                                {-1, 1, 0, 0, 0, 0, -1, -1, -1},
                                {0, -1, -1, -1, -1, -1, 0, 0, 0},
                                {0, 0, 0, 0, 0, 0, -1, -1, 0},
                                {0, -1, -1, 0, -1, 1, 0, 0, -1},
                                {0, 0, 1, 1, 1, 1, 1, 1, 0},
                                {1, 1, 1, 0, 0, 0, 0, 0, 1},
                                {-1, -1, -1, 0, 0, 0, 0, -1, -1},
                                },
                               {
                                {0, 0, 1, 1, 1, 1, 0, 0, 0},
                                {0, 0, -1, -1, -1, -1, 0, 0, 0},
                                {-1, -1, 1, 1, 0, 0, 0, -1, -1},
                                {0, 0, -1, -1, -1, -1, 0, -1, 0},
                                {0, 0, -1, -1, -1, 0, 0, 0, 0},
                                {-1, -1, -1, -1, 0, 0, 0, -1, -1},
                                {0, 0, 0, 0, -1, -1, 0, 1, 0},
                                },
                               {
                                {-1, 1, 1, 1, 1, 0, 0, 0, 0},
                                {1, 0, 0, 0, 0, 1, 1, 1, 1},
                                {1, 0, 0, 0, 0, 0, 0, 1, 1},
                                {1, 0, 0, 1, 1, 1, 1, 1, 1},
                                {-1, 1, 1, 1, 1, 0, 0, -1, -1},
                                {0, 0, 1, 1, 1, 1, 1, 0, 0},
                                {0, 0, 0, 0, 0, 0, 1, 0, 0},
                                },
};

/* D_801F5990 */
u8 g_AreaHeShellsDialPhases[AREA170_HE_SHELLS_DIAL_PHASES_BYTES] = {0, 0, 0, 0};

u8 g_AreaExits[AREA170_EXITS_BYTES] = {
    44,  2,   169, 0,   128, 4,   0,   59,  0,   2,   1,   0,   30,  2,   170, 0,   128, 28,  0,   156, 0,   2,   1,
    0,   28,  157, 170, 0,   128, 30,  0,   3,   0,   2,   5,   0,   13,  157, 170, 0,   128, 14,  0,   3,   0,   2,
    5,   0,   14,  2,   170, 0,   128, 13,  0,   156, 0,   2,   1,   0,   5,   9,   170, 0,   0,   46,  128, 45,  1,
    2,   23,  0,   47,  45,  170, 0,   0,   6,   128, 9,   1,   2,   3,   0,   31,  40,  170, 0,   128, 5,   0,   71,
    0,   2,   17,  0,   5,   72,  170, 0,   128, 31,  0,   41,  0,   2,   5,   0,   30,  66,  170, 0,   128, 15,  0,
    94,  0,   2,   17,  0,   15,  95,  170, 0,   128, 30,  0,   67,  0,   2,   5,   0,   36,  78,  170, 0,   128, 19,
    0,   8,   0,   2,   5,   0,   19,  7,   170, 0,   128, 36,  0,   77,  0,   2,   17,  0,   32,  106, 170, 0,   128,
    29,  0,   8,   0,   2,   5,   0,   29,  7,   170, 0,   128, 32,  0,   105, 0,   2,   17,  0,   42,  106, 170, 0,
    128, 39,  0,   8,   0,   2,   5,   0,   39,  7,   170, 0,   128, 42,  0,   105, 0,   2,   17,  0,   14,  113, 170,
    0,   0,   2,   128, 143, 1,   2,   3,   0,   14,  129, 170, 0,   0,   3,   128, 4,   1,   2,   3,   0,   1,   143,
    255, 255, 0,   0,   0,   0,   1,   2,   4,   0,   2,   4,   255, 255, 1,   0,   0,   0,   1,   2,   4,   0,   170,
    0,   0,   13,  128, 113, 14,  15,  7,   0,   197, 0,   0,   13,  128, 113, 14,  0,   7,   0,   170, 0,   0,   13,
    128, 129, 14,  15,  7,   0,   197, 0,   0,   13,  128, 129, 14,  0,   7,   0};

u8 g_AreaExitCounts[AREA170_EXIT_COUNTS_BYTES] = {1, 1, 0, 0};

u8* g_AreaExitLists[AREA170_EXIT_LISTS_COUNT] = {g_AreaExits + 0xFC, g_AreaExits + 0x110};

u8 g_AreaUnk2C[AREA170_UNK_2_C_BYTES] = {
    2,  131, 135, 2, 98, 29,  0, 0, 2,  154, 135, 2, 99, 14,  0, 0, 26, 154, 135, 2, 1, 128, 0, 0,
    35, 141, 1,   1, 14, 128, 1, 0, 3,  59,  1,   1, 1,  128, 1, 0, 13, 87,  1,   1, 2, 128, 1, 0,
    26, 87,  1,   1, 3,  128, 1, 0, 16, 151, 1,   1, 0,  192, 2, 0, 19, 151, 1,   1, 1, 192, 2, 0,
    28, 151, 1,   1, 2,  192, 2, 0, 9,  15,  5,   2, 3,  192, 2, 0, 1,  143, 135, 2, 5, 128, 1, 0};

u8 g_AreaSetupStream[AREA170_SETUP_STREAM_BYTES] = {
    240, 8,   0,   224, 24,  0,   0,   0,   1,   42,  224, 24,  0,   1,   0,   0,   42,  224, 24,  0,   2,   0,   0,
    42,  224, 24,  0,   3,   0,   0,   42,  241, 12,  103, 224, 24,  0,   9,   0,   15,  60,  254, 254, 240, 8,   1,
    240, 0,   14,  241, 12,  121, 0,   1,   2,   0,   2,   2,   0,   36,  0,   44,  4,   2,   0,   24,  192, 4,   0,
    253, 1,   1,   2,   0,   2,   2,   0,   36,  0,   44,  4,   2,   0,   24,  192, 4,   0,   254, 254, 254, 240, 8,
    2,   241, 12,  85,  177, 0,   6,   0,   60,  4,   2,   0,   0,   0,   1,   0,   255, 255, 253, 177, 0,   6,   0,
    60,  4,   2,   0,   0,   0,   4,   0,   255, 255, 254, 254, 240, 8,   3,   241, 12,  86,  177, 0,   16,  0,   88,
    4,   2,   0,   0,   0,   5,   1,   255, 255, 253, 177, 0,   16,  0,   88,  4,   2,   0,   0,   0,   8,   1,   255,
    255, 254, 241, 12,  87,  177, 0,   23,  0,   88,  4,   2,   0,   0,   0,   9,   2,   255, 255, 253, 177, 0,   23,
    0,   88,  4,   2,   0,   0,   0,   12,  2,   255, 255, 254, 254, 240, 8,   4,   241, 12,  85,  177, 0,   4,   0,
    114, 4,   2,   0,   0,   0,   2,   0,   255, 255, 253, 177, 0,   4,   0,   114, 4,   2,   0,   0,   0,   3,   0,
    255, 255, 254, 254, 240, 8,   5,   241, 12,  86,  177, 0,   10,  0,   144, 4,   2,   0,   0,   0,   6,   1,   255,
    255, 253, 177, 0,   10,  0,   144, 4,   2,   0,   0,   0,   7,   1,   255, 255, 254, 241, 12,  87,  177, 0,   17,
    0,   144, 4,   2,   0,   0,   0,   10,  2,   255, 255, 253, 177, 0,   17,  0,   144, 4,   2,   0,   0,   0,   11,
    2,   255, 255, 254, 249, 14,  240, 2,   14,  224, 24,  0,   4,   0,   1,   42,  254, 250, 254, 144, 0,   75,  0,
    0,   36,  0,   22,  129, 88,  0,   0,   0,   144, 0,   75,  0,   0,   2,   0,   148, 130, 67,  1,   0,   0,   144,
    0,   75,  0,   0,   6,   0,   16,  131, 63,  2,   0,   0,   144, 0,   75,  0,   0,   10,  0,   19,  132, 49,  2,
    0,   0,   144, 0,   75,  0,   0,   8,   0,   19,  133, 65,  2,   0,   0,   144, 0,   75,  0,   0,   14,  0,   59,
    160, 33,  0,   0,   0,   255, 0,   0,   0};

u8 g_AreaScript0[AREA170_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA170_SCRIPT_1_BYTES] = {235, 244, 9,   96, 1,   173, 4,   235, 178, 2,  244, 1,
                                            96,  64,  178, 3,  227, 4,   172, 6,   173, 16, 178, 2,
                                            244, 3,   96,  16, 172, 36,  244, 5,   96,  16, 255, 0};

u8 g_AreaScript2[AREA170_SCRIPT_2_BYTES] = {244, 254, 96,  1,  173, 16,  178, 2,  244, 252,
                                            96,  16,  172, 36, 244, 250, 96,  16, 255, 0};

u8 g_AreaScript3[AREA170_SCRIPT_3_BYTES] = {244, 250, 96, 1, 244, 254, 96, 32, 178, 3, 172, 40, 173, 0, 134, 2};

u8 g_AreaScript4[AREA170_SCRIPT_4_BYTES] = {244, 5, 96,  1,  244, 1,  96,  64, 178, 3,   172, 40, 173, 0,
                                            178, 2, 244, 21, 96,  64, 178, 3,  240, 134, 1,   0,  0,   0};

u8 g_AreaScript5[AREA170_SCRIPT_5_BYTES] = {235, 244, 5,   96, 1,   173, 52,  235, 178, 2,  244, 253,
                                            96,  64,  178, 3,  227, 4,   172, 54,  173, 64, 178, 2,
                                            244, 255, 96,  16, 172, 68,  244, 1,   96,  16, 255, 0};

u8 g_AreaScript6[AREA170_SCRIPT_6_BYTES] = {244, 249, 96,  1,  173, 64,  178, 2,  244, 247,
                                            96,  16,  172, 68, 244, 245, 96,  16, 255, 0};

u8 g_AreaScript7[AREA170_SCRIPT_7_BYTES] = {244, 245, 96,  1, 244, 249, 96,  32, 178, 3,
                                            172, 72,  173, 0, 134, 6,   255, 0,  0,   0};

u8 g_AreaScript8[AREA170_SCRIPT_8_BYTES] = {244, 1, 96,  1,  244, 253, 96,  64, 178, 3,   172, 72,  173, 0,
                                            178, 2, 244, 13, 96,  64,  178, 3,  240, 134, 5,   255, 0,   0};

u8 g_AreaScript9[AREA170_SCRIPT_9_BYTES] = {235, 244, 5,   96, 1,   173, 84,  235, 178, 2,  244, 253,
                                            96,  64,  178, 3,  227, 4,   172, 86,  173, 96, 178, 2,
                                            244, 255, 96,  16, 172, 100, 244, 1,   96,  16, 255, 0};

u8 g_AreaScript10[AREA170_SCRIPT_10_BYTES] = {244, 249, 96,  1,   173, 96,  178, 2,  244, 247,
                                              96,  16,  172, 100, 244, 245, 96,  16, 255, 0};

u8 g_AreaScript11[AREA170_SCRIPT_11_BYTES] = {244, 245, 96,  1, 244, 249, 96,  32, 178, 3,
                                              172, 104, 173, 0, 134, 10,  255, 0,  0,   0};

u8 g_AreaScript12[AREA170_SCRIPT_12_BYTES] = {244, 1, 96,  1,  244, 253, 96,  64, 178, 3,   172, 104, 173, 0,
                                              178, 2, 244, 13, 96,  64,  178, 3,  240, 134, 9,   0,   0,   0};

u8* g_AreaScripts[AREA170_SCRIPTS_COUNT] = {g_AreaScript0,  g_AreaScript1,  g_AreaScript2, g_AreaScript3, g_AreaScript4,
                                            g_AreaScript5,  g_AreaScript6,  g_AreaScript7, g_AreaScript8, g_AreaScript9,
                                            g_AreaScript10, g_AreaScript11, g_AreaScript12};

u8 g_AreaScript14_0[AREA170_SCRIPT_14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA170_SCRIPT_14_1_BYTES] = {195, 3, 1, 2};

u8 g_AreaScript14_2[AREA170_SCRIPT_14_2_BYTES] = {227, 4, 5, 6};

u8 g_AreaScript14_3[AREA170_SCRIPT_14_3_BYTES] = {227, 7, 8, 9};

u8 g_AreaScript14_4[AREA170_SCRIPT_14_4_BYTES] = {195, 10, 11, 12};

u8 g_AreaScript14_5[AREA170_SCRIPT_14_5_BYTES] = {195, 13, 11, 12};

u8 g_AreaScript14_6[AREA170_SCRIPT_14_6_BYTES] = {227, 14, 15, 16};

u8 g_AreaScript14_7[AREA170_SCRIPT_14_7_BYTES] = {227, 17, 18, 19};

u8 g_AreaScript14_8[AREA170_SCRIPT_14_8_BYTES] = {195, 20, 21, 22};

u8 g_AreaScript14_9[AREA170_SCRIPT_14_9_BYTES] = {195, 23, 21, 22};

u8 g_AreaScript14_10[AREA170_SCRIPT_14_10_BYTES] = {227, 24, 25, 26};

u8 g_AreaScript14_11[AREA170_SCRIPT_14_11_BYTES] = {227, 27, 28, 29};

u8 g_AreaScript14_12[AREA170_SCRIPT_14_12_BYTES] = {195, 30, 31, 32};

u8 g_AreaScript14_13[AREA170_SCRIPT_14_13_BYTES] = {195, 33, 34, 34};

u8 g_AreaScript14_14[AREA170_SCRIPT_14_14_BYTES] = {248, 7, 0, 0, 16, 56, 172, 8, 95, 95, 172, 16, 255, 0, 0, 0};

u8 g_AreaScript14_15[AREA170_SCRIPT_14_15_BYTES] = {130, 248, 7, 0, 1, 16, 56, 173, 8, 131, 255, 0};

u8 g_AreaScript14_16[AREA170_SCRIPT_14_16_BYTES] = {130, 248, 7, 0, 2, 16, 56, 173, 8, 131, 255, 0};

u8 g_AreaScript14_17[AREA170_SCRIPT_14_17_BYTES] = {172, 4,   40, 173, 6,  248, 7,  0,   0, 16,
                                                    56,  172, 8,  95,  95, 172, 16, 255, 0, 0};

u8 g_AreaScript14_18[AREA170_SCRIPT_14_18_BYTES] = {248, 7,  0, 0,  1, 56, 173, 40, 248, 4,   247, 6,
                                                    0,   62, 0, 32, 5, 58, 172, 0,  133, 219, 216, 0};

u8 g_AreaScript14_19[AREA170_SCRIPT_14_19_BYTES] = {248, 7, 0, 1,  1, 56, 173, 40, 248, 4,
                                                    247, 6, 0, 62, 0, 32, 5,   58, 219, 239};

u8 g_AreaScript14_20[AREA170_SCRIPT_14_20_BYTES] = {248, 7, 0, 2,  1, 56, 173, 40, 248, 4,
                                                    247, 6, 0, 62, 0, 32, 5,   58, 219, 239};

u8 g_AreaScript14_21[AREA170_SCRIPT_14_21_BYTES] = {248, 7,   0, 0,  1, 56, 173, 40, 248, 4,   247, 4,
                                                    0,   116, 0, 32, 5, 58, 172, 0,  133, 219, 240, 216};

u8 g_AreaScript14_22[AREA170_SCRIPT_14_22_BYTES] = {248, 7, 0, 1,   1, 56, 173, 40, 248, 4,
                                                    247, 4, 0, 116, 0, 32, 5,   58, 219, 239};

u8 g_AreaScript14_23[AREA170_SCRIPT_14_23_BYTES] = {248, 7, 0, 2,   1, 56, 173, 40, 248, 4,
                                                    247, 4, 0, 116, 0, 32, 5,   58, 219, 239};

u8 g_AreaScript14_24[AREA170_SCRIPT_14_24_BYTES] = {248, 7, 1, 0, 16, 56, 172, 56, 95, 95, 172, 64, 255, 0, 0, 0};

u8 g_AreaScript14_25[AREA170_SCRIPT_14_25_BYTES] = {130, 248, 7, 1, 1, 16, 56, 173, 56, 131, 255, 0};

u8 g_AreaScript14_26[AREA170_SCRIPT_14_26_BYTES] = {130, 248, 7, 1, 2, 16, 56, 173, 56, 131, 255, 0};

u8 g_AreaScript14_27[AREA170_SCRIPT_14_27_BYTES] = {172, 52,  40, 173, 54, 248, 7,  1,   0, 16,
                                                    56,  172, 56, 95,  95, 172, 64, 255, 0, 0};

u8 g_AreaScript14_28[AREA170_SCRIPT_14_28_BYTES] = {248, 7,  1, 0,  1, 56, 173, 72, 248, 4,   247, 16,
                                                    0,   92, 0, 32, 5, 58, 172, 0,  133, 219, 216, 0};

u8 g_AreaScript14_29[AREA170_SCRIPT_14_29_BYTES] = {248, 7,  1, 1,  1, 56, 173, 72, 248, 4,
                                                    247, 16, 0, 92, 0, 32, 5,   58, 219, 239};

u8 g_AreaScript14_30[AREA170_SCRIPT_14_30_BYTES] = {248, 7,  1, 2,  1, 56, 173, 72, 248, 4,
                                                    247, 16, 0, 92, 0, 32, 5,   58, 219, 239};

u8 g_AreaScript14_31[AREA170_SCRIPT_14_31_BYTES] = {248, 7,   1, 0,  1, 56, 173, 72, 248, 4,   247, 10,
                                                    0,   146, 0, 32, 5, 58, 172, 0,  133, 219, 240, 216};

u8 g_AreaScript14_32[AREA170_SCRIPT_14_32_BYTES] = {248, 7,  1, 1,   1, 56, 173, 72, 248, 4,
                                                    247, 10, 0, 146, 0, 32, 5,   58, 219, 239};

u8 g_AreaScript14_33[AREA170_SCRIPT_14_33_BYTES] = {248, 7,  1, 2,   1, 56, 173, 72, 248, 4,
                                                    247, 10, 0, 146, 0, 32, 5,   58, 219, 239};

u8 g_AreaScript14_34[AREA170_SCRIPT_14_34_BYTES] = {248, 7, 2, 0, 16, 56, 172, 88, 95, 95, 172, 96, 255, 0, 0, 0};

u8 g_AreaScript14_35[AREA170_SCRIPT_14_35_BYTES] = {130, 248, 7, 2, 1, 16, 56, 173, 88, 131, 255, 0};

u8 g_AreaScript14_36[AREA170_SCRIPT_14_36_BYTES] = {130, 248, 7, 2, 2, 16, 56, 173, 88, 131, 255, 0};

u8 g_AreaScript14_37[AREA170_SCRIPT_14_37_BYTES] = {172, 84,  72, 173, 86, 248, 7,  2,   0, 16,
                                                    56,  172, 88, 95,  95, 172, 96, 255, 0, 0};

u8 g_AreaScript14_38[AREA170_SCRIPT_14_38_BYTES] = {248, 7,  2, 0,  1, 56, 173, 104, 248, 4,   247, 23,
                                                    0,   92, 0, 32, 5, 58, 172, 0,   133, 219, 216, 0};

u8 g_AreaScript14_39[AREA170_SCRIPT_14_39_BYTES] = {248, 7,  2, 1,  1, 56, 173, 104, 248, 4,
                                                    247, 23, 0, 92, 0, 32, 5,   58,  219, 239};

u8 g_AreaScript14_40[AREA170_SCRIPT_14_40_BYTES] = {248, 7,  2, 2,  1, 56, 173, 104, 248, 4,
                                                    247, 23, 0, 92, 0, 32, 5,   58,  219, 239};

u8 g_AreaScript14_41[AREA170_SCRIPT_14_41_BYTES] = {248, 7,   2, 0,  1, 56, 173, 104, 248, 4,   247, 17,
                                                    0,   146, 0, 32, 5, 58, 172, 0,   133, 219, 240, 216};

u8 g_AreaScript14_42[AREA170_SCRIPT_14_42_BYTES] = {248, 7,  2, 1,   1, 56, 173, 104, 248, 4,
                                                    247, 17, 0, 146, 0, 32, 5,   58,  219, 239};

u8 g_AreaScript14_43[AREA170_SCRIPT_14_43_BYTES] = {248, 7,  2, 2,   1, 56, 173, 104, 248, 4,
                                                    247, 17, 0, 146, 0, 32, 5,   58,  219, 239};

u8 g_AreaScript14_44[AREA170_SCRIPT_14_44_BYTES] = {222, 1, 74, 222, 0, 239, 0, 0};

u8 g_AreaScript14_45[AREA170_SCRIPT_14_45_BYTES] = {130, 13, 34, 128, 144, 128, 72, 131, 255, 239, 0, 0};

u8 g_AreaScript14_46[AREA170_SCRIPT_14_46_BYTES] = {130, 13, 34, 128, 143, 128, 72, 131, 255, 239, 0, 0};

u8 g_AreaScript14_47[AREA170_SCRIPT_14_47_BYTES] = {101, 217, 228, 239};

u8 g_AreaScript14_48[AREA170_SCRIPT_14_48_BYTES] = {239, 0, 0, 0};

u8* g_AreaScripts14[AREA170_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41,
    g_AreaScript14_42, g_AreaScript14_43, g_AreaScript14_44, g_AreaScript14_45, g_AreaScript14_46, g_AreaScript14_47,
    g_AreaScript14_48};

u8 g_AreaSetupChain0[AREA170_SETUP_CHAIN_0_BYTES] = {241, 12,  126, 208, 0,   0,   11,  208, 8, 128,
                                                     19,  253, 208, 0,   255, 255, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA170_SETUP_CHAIN_1_BYTES] = {241, 12,  126, 208, 0,   0,   12,  208, 8, 128,
                                                     19,  253, 208, 0,   255, 255, 254, 255, 0, 0};

u8 g_AreaSetupChain2[AREA170_SETUP_CHAIN_2_BYTES] = {241, 12,  126, 208, 0,   0,   13,  208, 8, 128,
                                                     19,  253, 208, 0,   255, 255, 254, 255, 0, 0};

u8 g_AreaSetupChain3[AREA170_SETUP_CHAIN_3_BYTES] = {241, 11,  4,   208, 0,   0,  0,   253, 208, 0,
                                                     255, 255, 208, 8,   128, 20, 254, 255, 0,   0};

u8 g_AreaSetupChain4[AREA170_SETUP_CHAIN_4_BYTES] = {208, 0, 255, 255, 208, 8, 128, 56, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA170_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3, g_AreaSetupChain4};

PanelPiece g_AreaDefTarget0[AREA170_DEF_TARGET_0_COUNT] = {
    {4,
     {{64, -64, -80}, {64, -176, -80}, {176, -64, -80}, {176, -176, -80}},
     {0, 0, -ONE},
     {0xE00E, 0xEF0E, 0xE000, 0xEF00}},
    {4,
     {{64, -176, 0}, {176, -176, 0}, {64, -176, -80}, {176, -176, -80}},
     {0, -ONE, 0},
     {0xFB0D, 0xFB00, 0xF00D, 0xF000}},
    {4,
     {{-64, -64, -80}, {-176, -64, -80}, {-64, -176, -80}, {-176, -176, -80}},
     {0, 0, -ONE},
     {0xE020, 0xE02F, 0xEF20, 0xEF2F}},
    {4,
     {{-64, -176, 0}, {-64, -176, -80}, {-176, -176, 0}, {-176, -176, -80}},
     {0, -ONE, 0},
     {0xFB21, 0xF021, 0xFB2F, 0xF02F}},
    {4,
     {{-64, -64, -80}, {-64, -176, -80}, {64, -64, -80}, {64, -176, -80}},
     {0, 0, -ONE},
     {0xE020, 0xEF20, 0xE00E, 0xEF0E}},
    {4,
     {{176, 64, -80}, {64, 64, -80}, {176, -64, -80}, {64, -64, -80}},
     {0, 0, -ONE},
     {0xD000, 0xD00E, 0xE000, 0xE00E}},
    {4,
     {{-176, 64, -80}, {-176, -64, -80}, {-64, 64, -80}, {-64, -64, -80}},
     {0, 0, -ONE},
     {0xD02F, 0xE02F, 0xD020, 0xE020}},
    {4,
     {{-176, -176, 0}, {-176, -176, -80}, {-176, -64, 0}, {-176, -64, -80}},
     {-ONE, 0, 0},
     {0xFB30, 0xF030, 0xFB3F, 0xF03F}},
    {4,
     {{-64, -176, 0}, {64, -176, 0}, {-64, -176, -80}, {64, -176, -80}},
     {0, -ONE, 0},
     {0xFB21, 0xFB0D, 0xF021, 0xF00D}},
    {4,
     {{64, 64, -80}, {-64, 64, -80}, {64, -64, -80}, {-64, -64, -80}},
     {0, 0, -ONE},
     {0xD00E, 0xD020, 0xE00E, 0xE020}},
    {4,
     {{-176, 64, 0}, {-176, -64, 0}, {-176, 64, -80}, {-176, -64, -80}},
     {-ONE, 0, 0},
     {0xFB4F, 0xFB3F, 0xF04F, 0xF03F}},
    {4,
     {{64, 176, -80}, {64, 64, -80}, {176, 176, -80}, {176, 64, -80}},
     {0, 0, -ONE},
     {0xC00E, 0xD00E, 0xC000, 0xD000}},
    {4,
     {{-64, 176, -80}, {-176, 176, -80}, {-64, 64, -80}, {-176, 64, -80}},
     {0, 0, -ONE},
     {0xC020, 0xC02F, 0xD020, 0xD02F}},
    {4,
     {{-64, 176, -80}, {-64, 64, -80}, {64, 176, -80}, {64, 64, -80}},
     {0, 0, -ONE},
     {0xC020, 0xD020, 0xC00E, 0xD00E}},
    {4,
     {{-176, 64, 0}, {-176, 64, -80}, {-176, 176, 0}, {-176, 176, -80}},
     {-ONE, 0, 0},
     {0xFB4F, 0xF04F, 0xFB5F, 0xF05F}},
};

AreaDefRow g_AreaDefRows[AREA170_DEF_ROWS_COUNT] = {
    {{15, 0, 1, 32}, g_AreaDefTarget0}
};

u8 g_AreaRoutePoints[AREA170_ROUTE_POINTS_BYTES] = {0,   0,   192, 255, 192, 255, 176, 255, 96, 0,
                                                    192, 255, 80,  0,   96,  0,   192, 255, 0,  0};

PORT(const)
Callback g_AreaSteps[AREA170_STEPS_COUNT] = {Area_StartEvent25Step5,        Area_StartEvent25StepF,
                                             Area_StartEvent25Step19,       Area_AnswerPickStep,
                                             Area_HeShellsSetGameFlags1010, Area_HeShellsClearGameFlags1010};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[14],
                       NULL,
                       g_AreaExits,
                       (u8*)g_AreaExitLists,
                       g_AreaExitCounts,
                       g_AreaUnk2C,
                       20,
                       11,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[4],
                       Area_HeShellsInit};

/* D_801F64B8 */
u8 g_AreaHeShellsReversedDirections[AREA170_HE_SHELLS_REVERSED_DIRECTIONS_BYTES] = {0, 3, 6, 3, 12, 0, 6, 0,
                                                                                    9, 9, 0, 0, 12, 0, 0, 0};
