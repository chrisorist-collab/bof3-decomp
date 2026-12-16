/* area131: one source file; the bytes show no boundary inside this image. */
#include "area131_13.h"

#define AREA131_EXITS_BYTES           92
#define AREA131_EXIT_COUNTS_BYTES     4
#define AREA131_EXIT_LISTS_COUNT      1
#define AREA131_UNK_2_C_BYTES         8
#define AREA131_SETUP_STREAM_BYTES    880
#define AREA131_SCRIPT_0_BYTES        4
#define AREA131_SCRIPT_1_BYTES        8
#define AREA131_SCRIPT_2_BYTES        16
#define AREA131_SCRIPT_3_BYTES        32
#define AREA131_SCRIPT_4_BYTES        32
#define AREA131_SCRIPT_5_BYTES        32
#define AREA131_SCRIPT_6_BYTES        16
#define AREA131_SCRIPT_7_BYTES        12
#define AREA131_SCRIPT_8_BYTES        24
#define AREA131_SCRIPT_9_BYTES        92
#define AREA131_SCRIPT_10_BYTES       112
#define AREA131_SCRIPT_11_BYTES       12
#define AREA131_SCRIPT_19_BYTES       8
#define AREA131_SCRIPT_20_BYTES       12
#define AREA131_SCRIPT_12_BYTES       52
#define AREA131_SCRIPT_13_BYTES       88
#define AREA131_SCRIPT_14_BYTES       4
#define AREA131_SCRIPT_15_BYTES       368
#define AREA131_SCRIPT_21_BYTES       24
#define AREA131_SCRIPT_16_BYTES       84
#define AREA131_SCRIPT_17_BYTES       16
#define AREA131_SCRIPT_18_BYTES       8
#define AREA131_SCRIPTS_COUNT         22
#define AREA131_SCRIPT_14_0_BYTES     4
#define AREA131_SCRIPT_14_1_BYTES     4
#define AREA131_SCRIPT_14_2_BYTES     4
#define AREA131_SCRIPT_14_3_BYTES     8
#define AREA131_SCRIPT_14_4_BYTES     8
#define AREA131_SCRIPT_14_5_BYTES     8
#define AREA131_SCRIPT_14_6_BYTES     8
#define AREA131_SCRIPT_14_7_BYTES     8
#define AREA131_SCRIPT_14_8_BYTES     8
#define AREA131_SCRIPT_14_9_BYTES     8
#define AREA131_SCRIPT_14_10_BYTES    8
#define AREA131_SCRIPT_14_11_BYTES    8
#define AREA131_SCRIPT_14_12_BYTES    12
#define AREA131_SCRIPT_14_13_BYTES    4
#define AREA131_SCRIPT_14_14_BYTES    32
#define AREA131_SCRIPT_14_15_BYTES    44
#define AREA131_SCRIPT_14_16_BYTES    44
#define AREA131_SCRIPT_14_17_BYTES    12
#define AREA131_SCRIPT_14_18_BYTES    8
#define AREA131_SCRIPT_14_19_BYTES    40
#define AREA131_SCRIPT_14_20_BYTES    12
#define AREA131_SCRIPT_14_21_BYTES    12
#define AREA131_SCRIPT_14_22_BYTES    12
#define AREA131_SCRIPT_14_23_BYTES    104
#define AREA131_SCRIPT_14_24_BYTES    12
#define AREA131_SCRIPT_14_25_BYTES    68
#define AREA131_SCRIPT_14_26_BYTES    40
#define AREA131_SCRIPT_14_27_BYTES    48
#define AREA131_SCRIPT_14_28_BYTES    4
#define AREA131_SCRIPTS_14_COUNT      29
#define AREA131_SETUP_CHAIN_0_BYTES   12
#define AREA131_SETUP_CHAIN_1_BYTES   24
#define AREA131_SETUP_CHAIN_2_BYTES   12
#define AREA131_SETUP_CHAIN_3_BYTES   12
#define AREA131_SETUP_CHAIN_4_BYTES   12
#define AREA131_SETUP_CHAIN_5_BYTES   12
#define AREA131_SETUP_CHAIN_6_BYTES   12
#define AREA131_SETUP_CHAIN_7_BYTES   20
#define AREA131_SETUP_CHAIN_8_BYTES   28
#define AREA131_SETUP_LISTS_COUNT     9
#define AREA131_STEPS_COUNT           4
#define AREA131_CAMERA_SCRIPT_0_BYTES 20
#define AREA131_CAMERA_SCRIPT_1_BYTES 16
#define AREA131_CAMERA_SCRIPT_2_BYTES 12
#define AREA131_CAMERA_SCRIPTS_COUNT  3
#define AREA131_AREA_SCRIPTS_COUNT    11

/* area131's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static void Area_DoNothing(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

/* func_801F2C40 */
MATCH void Area_AnswerBoatDestination(void) {
    if (g_UIMessageChoice == 0) {
        Game_SetScriptActive();
        g_ScenarioState.step         = 7;
        g_ScenarioState.sub_step     = 10;
        g_ScriptVars[0]              = 0;
        g_ScriptActor->header.mode   = 4;
        g_ScriptActor->move_mode     = 2;
        g_ScriptActor->script_index  = 4;
        g_ScriptActor->script_cursor = 0;
        g_UIMessageState.request     = MSG_AREA131_ASK_DESTINATION;
    } else {
        g_UIMessageState.request = MESSAGE_NONE;
    }
}

/* func_801F2CE0 */
MATCH static void Area_AnswerBoatDepart(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 0) {
        Game_SetScriptActive();
        g_ScenarioState.step         = 7;
        g_ScriptVars[0]              = 0;
        g_ScenarioState.sub_step     = 0;
        g_ScriptActor->header.mode   = 4;
        g_ScriptActor->move_mode     = 2;
        g_ScriptActor->script_index  = 2;
        g_ScriptActor->script_cursor = 0;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_CameraOffsetY10.inc.c"

#include "overlays/area/shared/Area_SubCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

/* func_801F2E18 */
MATCH static void Area_ZigBoatSubCameraOffsetY30(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY - 0x1E;
}

/* func_801F2E40 */
MATCH static void Area_ZigBoatAddCameraOffsetY30(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY + 0x1E;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SubCameraOffsetY2.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY2.inc.c"

/* func_801F2EB8 */
#include "overlays/area/shared/Area_SaveLeaderFacing.inc.c"

/* func_801F2ED0 */
MATCH static void Area_ZigBoatShiftActorLeft(void) {
    s32* counter;

    counter = (s32*)&g_Actors[0].pos.x.fixed;
    *counter -= 0x800;
}

/* func_801F2EEC */
MATCH void Area_ZigBoatShiftActorRight(void) {
    s32* counter;

    counter = (s32*)&g_Actors[0].pos.x.fixed;
    *counter += 0x800;
}

/* func_801F2F08 */
MATCH static void Area_ZigBoatStartEvent22(void) {
    g_SaveData.scene_event.mode = 0x22;
}

/* Shared code, placed here for link order. */
#include "shared/Scene_ClearEventState.inc.c"

/* func_801F2F54 */
MATCH void Area_ZigBoatDepartEvent(void) {
    s8* state;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            Game_SetScriptActive();
            MESSAGE_START_WAIT(MSG_AREA131_ASK_READY_TO_GO);
            *state = (u8)*state + 1;
            break;

        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Scene_ClearEventState();
            }
            break;

        case 2:
            if (g_GameRequest != *state) {
                *state = 3;
            }
            break;

        case 3:
            g_GameFlags ^= 0x16;
            Scene_ClearEventState();
            g_SaveData.return_point.pending = 0;
            SYS_ClearFlag(state + 0x63C, 119);
            Game_RequestAreaChange(AREA_ID_STEEL_BEACH_MAP, 0x1A0000, 0x350000, FACING_RIGHT);
            break;
    }
}

u8 g_AreaExits[AREA131_EXITS_BYTES] = {
    44, 43, 131, 0,   0,   39, 128, 91,  1,  2,  23, 0, 40, 91, 255, 255, 0,   0,   0,   0,   1,  2,  0,
    0,  8,  93,  131, 0,   0,  36,  128, 93, 1,  2,  3, 0,  35, 93,  131, 0,   0,   7,   128, 93, 1,  2,
    7,  0,  28,  94,  131, 0,  128, 58,  0,  93, 0,  2, 5,  0,  58,  92,  131, 0,   128, 28,  0,  93, 0,
    2,  1,  0,   131, 0,   0,  45,  128, 43, 10, 18, 3, 0,  94, 0,   0,   58,  128, 23,  0,   0,  3,  0};

u8 g_AreaExitCounts[AREA131_EXIT_COUNTS_BYTES] = {1, 0, 0, 0};

u8* g_AreaExitLists[AREA131_EXIT_LISTS_COUNT] = {g_AreaExits + 0x48};

u8 g_AreaUnk2C[AREA131_UNK_2_C_BYTES] = {32, 95, 135, 1, 62, 128, 1, 0};

u8 g_AreaSetupStream[AREA131_SETUP_STREAM_BYTES] = {
    244, 0,   246, 10,  244, 8,   246, 0,   240, 2,   18,  22,  2,   9,   0,   3,   3,   0,   35,  0,   45,  6,   0,
    0,   72,  128, 2,   16,  2,   11,  0,   1,   1,   0,   46,  0,   42,  6,   0,   0,   88,  128, 6,   254, 248, 246,
    1,   241, 2,   18,  19,  1,   244, 0,   3,   3,   0,   5,   0,   93,  6,   0,   0,   64,  128, 1,   253, 241, 2,
    24,  7,   1,   244, 0,   3,   3,   0,   5,   0,   93,  4,   2,   0,   64,  255, 255, 3,   253, 22,  1,   244, 0,
    3,   3,   0,   5,   0,   93,  6,   0,   0,   72,  128, 1,   254, 254, 248, 246, 2,   240, 2,   18,  16,  2,   13,
    0,   1,   1,   5,   30,  5,   90,  6,   0,   0,   88,  128, 3,   16,  2,   10,  0,   1,   1,   0,   28,  0,   92,
    6,   0,   0,   88,  128, 4,   254, 248, 246, 3,   240, 2,   18,  17,  2,   12,  0,   1,   1,   0,   59,  0,   95,
    6,   0,   0,   66,  128, 5,   254, 248, 245, 248, 246, 11,  244, 8,   246, 1,   241, 2,   16,  241, 2,   1,   7,
    1,   244, 0,   3,   3,   0,   5,   0,   93,  4,   2,   0,   64,  255, 255, 5,   253, 241, 2,   2,   7,   1,   244,
    0,   3,   3,   0,   5,   0,   93,  4,   2,   0,   64,  255, 255, 6,   224, 177, 0,   0,   0,   0,   0,   253, 241,
    2,   4,   7,   1,   244, 0,   3,   3,   0,   5,   0,   93,  4,   2,   0,   64,  255, 255, 9,   0,   2,   9,   0,
    1,   1,   0,   7,   0,   95,  4,   2,   0,   72,  255, 255, 10,  253, 17,  1,   214, 0,   3,   3,   0,   5,   0,
    93,  6,   0,   0,   72,  192, 0,   16,  2,   9,   0,   1,   1,   0,   7,   0,   95,  6,   0,   0,   72,  0,   31,
    254, 254, 254, 253, 241, 2,   18,  0,   1,   244, 0,   1,   1,   0,   5,   0,   93,  4,   2,   0,   72,  255, 255,
    12,  4,   2,   9,   0,   1,   1,   5,   6,   0,   91,  4,   2,   0,   72,  255, 255, 13,  253, 6,   1,   244, 0,
    1,   1,   0,   5,   0,   93,  4,   2,   0,   72,  128, 8,   16,  8,   2,   9,   0,   1,   1,   5,   6,   0,   91,
    4,   2,   0,   72,  0,   43,  17,  254, 254, 248, 246, 0,   241, 2,   16,  241, 2,   2,   17,  2,   10,  0,   1,
    1,   5,   36,  0,   46,  6,   0,   0,   8,   255, 255, 17,  2,   11,  0,   1,   1,   5,   45,  0,   42,  6,   0,
    0,   24,  255, 255, 0,   1,   95,  0,   1,   1,   0,   32,  0,   48,  4,   2,   0,   152, 255, 255, 7,   0,   1,
    95,  0,   1,   1,   0,   32,  0,   48,  4,   2,   0,   152, 255, 255, 8,   253, 241, 2,   4,   253, 17,  2,   10,
    0,   1,   1,   5,   36,  0,   46,  6,   0,   0,   72,  0,   32,  17,  2,   11,  0,   1,   1,   5,   45,  0,   42,
    6,   0,   0,   88,  0,   33,  254, 254, 253, 241, 2,   17,  0,   2,   13,  0,   1,   1,   5,   35,  5,   43,  4,
    2,   0,   8,   255, 255, 11,  2,   2,   10,  0,   1,   1,   5,   45,  0,   45,  4,   2,   0,   8,   255, 255, 19,
    1,   2,   12,  0,   1,   1,   0,   44,  0,   46,  4,   2,   0,   88,  255, 255, 20,  253, 241, 2,   18,  253, 3,
    2,   10,  0,   1,   1,   0,   46,  0,   42,  4,   2,   0,   72,  0,   44,  21,  0,   2,   12,  0,   1,   1,   5,
    46,  0,   46,  4,   2,   0,   72,  128, 7,   15,  16,  2,   13,  0,   1,   1,   5,   35,  5,   43,  6,   0,   0,
    72,  0,   46,  254, 254, 254, 248, 246, 2,   241, 2,   16,  241, 2,   4,   253, 16,  2,   13,  0,   1,   1,   5,
    30,  5,   90,  6,   0,   0,   88,  0,   35,  254, 253, 241, 2,   18,  253, 16,  2,   11,  0,   3,   3,   5,   28,
    5,   90,  6,   0,   0,   88,  255, 255, 48,  2,   11,  0,   3,   3,   5,   28,  5,   90,  4,   2,   0,   9,   0,
    47,  18,  1,   254, 254, 248, 246, 3,   241, 2,   16,  241, 2,   4,   253, 19,  2,   12,  0,   1,   1,   0,   59,
    0,   95,  6,   0,   0,   72,  0,   34,  254, 253, 254, 248, 245, 248, 246, 12,  244, 8,   246, 1,   6,   1,   244,
    0,   1,   1,   0,   5,   0,   93,  4,   2,   0,   72,  128, 8,   16,  8,   2,   9,   0,   1,   1,   5,   6,   0,
    91,  4,   2,   0,   72,  0,   43,  17,  248, 246, 0,   3,   2,   10,  0,   1,   1,   0,   46,  0,   42,  4,   2,
    0,   72,  0,   44,  21,  0,   2,   12,  0,   1,   1,   5,   46,  0,   46,  4,   2,   0,   72,  128, 7,   15,  16,
    2,   13,  0,   1,   1,   5,   35,  5,   43,  6,   0,   0,   72,  0,   46,  248, 246, 2,   16,  2,   11,  0,   3,
    3,   5,   28,  5,   90,  6,   0,   0,   88,  255, 255, 48,  2,   11,  0,   3,   3,   5,   28,  5,   90,  4,   2,
    0,   9,   0,   47,  18,  1,   248, 246, 3,   248, 245, 248, 247, 85,  0,   2,   3,   3,   0,   32,  0,   95,  4,
    2,   0,   65,  0,   1,   1,   1,   0,   17,  1,   214, 0,   3,   3,   0,   5,   0,   93,  6,   0,   0,   8,   192,
    0,   248, 245, 255, 0,   0};

u8 g_AreaScript0[AREA131_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA131_SCRIPT_1_BYTES] = {244, 1, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript2[AREA131_SCRIPT_2_BYTES] = {161, 1, 200, 7, 130, 14, 6, 0, 1, 227, 213, 162, 255, 0, 0, 0};

u8 g_AreaScript3[AREA131_SCRIPT_3_BYTES] = {218, 178, 2, 14,  6, 0,   1,  95, 95, 72, 228, 200, 3,   130, 227, 3,
                                            162, 161, 2, 200, 7, 130, 14, 6,  0,  1,  162, 226, 128, 1,   255, 0};

u8 g_AreaScript4[AREA131_SCRIPT_4_BYTES] = {72, 161, 1,  200, 3, 130, 14,  5, 0,  0,  161, 3,  227, 16,  228, 200,
                                            7,  130, 14, 6,   0, 1,   178, 2, 95, 95, 227, 17, 162, 255, 0,   0};

u8 g_AreaScript5[AREA131_SCRIPT_5_BYTES] = {14, 6,   0,  1,  222, 0,   222, 1,  2,   252, 30, 222, 2,  80, 222, 3,
                                            2,  251, 30, 10, 0,   222, 4,   80, 222, 5,   2,  251, 30, 1,  64,  0};

u8 g_AreaScript6[AREA131_SCRIPT_6_BYTES] = {14, 6, 0, 1, 161, 1, 148, 0, 40, 159, 227, 19, 162, 255, 0, 0};

u8 g_AreaScript7[AREA131_SCRIPT_7_BYTES] = {244, 4, 152, 0, 232, 2, 250, 3, 52, 4, 152, 255};

u8 g_AreaScript8[AREA131_SCRIPT_8_BYTES] = {192, 0,   0, 0,   1,   194, 31, 31, 31, 244, 1,   0,
                                            0,   232, 2, 238, 211, 250, 3,  52, 1,  0,   255, 0};

u8 g_AreaScript9[AREA131_SCRIPT_9_BYTES] = {
    14,  6,   0,  1,   95,  95,  95,  95,  95, 160, 0,   201, 1,   14,  0,  0,   0,   253, 227, 20,  162, 161, 2,
    238, 14,  7,  0,   1,   227, 21,  14,  0,  0,   0,   253, 162, 161, 7,  238, 14,  7,   0,   1,   227, 24,  14,
    0,   0,   0,  253, 162, 161, 9,   147, 0,  46,  159, 238, 14,  7,   0,  1,   227, 26,  14,  0,   0,   0,   253,
    162, 161, 12, 147, 0,   46,  159, 227, 28, 162, 161, 16,  145, 0,   44, 159, 227, 30,  162, 226, 192, 0,   255};

u8 g_AreaScript10[AREA131_SCRIPT_10_BYTES] = {
    161, 3,  145, 0,   38, 159, 14,  5,  0,   0,   253, 227, 22,  162, 161, 5,  14,  0,   0,   0,  253, 14,  3,
    0,   0,  84,  14,  2,  0,   0,   82, 14,  3,   0,   0,   84,  14,  2,   0,  0,   82,  227, 23, 162, 161, 8,
    145, 0,  38,  159, 14, 3,   0,   0,  95,  95,  14,  2,   0,   0,   227, 25, 162, 161, 10,  14, 3,   0,   0,
    95,  95, 14,  2,   0,  0,   227, 27, 162, 161, 13,  14,  1,   0,   0,   80, 14,  0,   0,   0,  162, 161, 15,
    14,  0,  0,   0,   84, 14,  2,   0,  0,   82,  227, 29,  162, 226, 0,   31, 255, 0,   0,   0};

u8 g_AreaScript11[AREA131_SCRIPT_11_BYTES] = {95, 95, 82, 227, 36, 161, 1, 217, 227, 37, 162, 255};

u8 g_AreaScript19[AREA131_SCRIPT_19_BYTES] = {161, 1, 14, 4, 0, 0, 253, 255};

u8 g_AreaScript20[AREA131_SCRIPT_20_BYTES] = {161, 1, 178, 17, 14, 15, 1, 0, 253, 255, 0, 0};

u8 g_AreaScript12[AREA131_SCRIPT_12_BYTES] = {
    201, 1, 161, 6, 14,  6,   0,  1,   95,  238, 162, 14, 2, 0, 0,   253, 161, 9, 238, 14, 5,   0,  1,   162, 161, 11,
    14,  2, 0,   0, 253, 227, 42, 162, 161, 14,  14,  4,  1, 0, 253, 238, 14,  6, 0,   1,  160, 20, 226, 0,   48,  255};

u8 g_AreaScript13[AREA131_SCRIPT_13_BYTES] = {
    95,  95, 162, 14, 8,  0,  0,   253, 14,  9,  0,  0,  253, 161, 2,   14,  8,   0, 0,  253, 162, 161,
    4,   14, 11,  0,  0,  84, 14,  8,   0,   0,  82, 14, 10,  0,   0,   84,  14,  8, 0,  0,   82,  14,
    11,  0,  0,   84, 14, 8,  0,   0,   82,  14, 10, 0,  0,   84,  14,  8,   0,   0, 82, 227, 39,  162,
    161, 8,  14,  7,  0,  0,  253, 162, 161, 12, 14, 8,  0,   0,   253, 162, 226, 0, 43, 255, 0,   0};

u8 g_AreaScript14[AREA131_SCRIPT_14_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript15[AREA131_SCRIPT_15_BYTES] = {
    14, 16,  0,  0,  253, 161, 1,  227, 45,  88,  162, 161, 3,   145, 0,   40, 159, 222, 8,   4,  0,   4,   64,
    10, 64,  11, 10, 10,  14,  0,  0,   0,   253, 1,   64,  29,  10,  11,  4,  1,   4,   64,  12, 64,  13,  10,
    12, 14,  1,  0,  0,   253, 1,  64,  29,  10,  13,  4,   2,   4,   64,  14, 64,  15,  10,  14, 14,  2,   0,
    0,  253, 1,  64, 29,  10,  15, 4,   3,   4,   64,  16,  64,  17,  10,  16, 14,  3,   0,   0,  253, 1,   64,
    29, 10,  17, 4,  4,   4,   64, 18,  64,  19,  10,  18,  14,  4,   0,   0,  253, 1,   64,  29, 10,  19,  4,
    5,  4,   64, 20, 64,  21,  10, 20,  14,  3,   1,   0,   253, 1,   64,  29, 10,  21,  4,   6,  4,   64,  22,
    64, 23,  10, 22, 14,  2,   1,  0,   253, 1,   64,  29,  10,  23,  4,   7,  4,   64,  24,  64, 29,  10,  24,
    14, 1,   1,  0,  253, 10,  29, 227, 49,  162, 161, 5,   4,   0,   4,   64, 30,  64,  31,  10, 30,  14,  10,
    0,  0,   84, 14, 0,   0,   0,  253, 1,   64,  49,  10,  31,  4,   1,   4,  64,  32,  64,  33, 10,  32,  14,
    11, 0,   0,  84, 14,  1,   0,  0,   253, 1,   64,  49,  10,  33,  4,   2,  4,   64,  34,  64, 35,  10,  34,
    14, 12,  0,  0,  84,  14,  2,  0,   0,   253, 1,   64,  49,  10,  35,  4,  3,   4,   64,  36, 64,  37,  10,
    36, 14,  13, 0,  0,   84,  14, 3,   0,   0,   253, 1,   64,  49,  10,  37, 4,   4,   4,   64, 38,  64,  39,
    10, 38,  14, 14, 0,   0,   84, 14,  4,   0,   0,   253, 1,   64,  49,  10, 39,  4,   5,   4,  64,  40,  64,
    41, 10,  40, 14, 13,  1,   0,  84,  14,  3,   1,   0,   253, 1,   64,  49, 10,  41,  4,   6,  4,   64,  42,
    64, 43,  10, 42, 14,  12,  1,  0,   84,  14,  2,   1,   0,   253, 1,   64, 49,  10,  43,  4,  7,   4,   64,
    44, 64,  49, 10, 44,  14,  11, 1,   0,   84,  14,  1,   1,   0,   253, 10, 49,  162, 226, 0,  51,  255, 0};

u8 g_AreaScript21[AREA131_SCRIPT_21_BYTES] = {95, 95, 95, 95,  95, 95, 203, 2, 70, 0, 0, 95,
                                              95, 95, 95, 203, 2,  10, 3,   0, 11, 0, 0, 0};

u8 g_AreaScript16[AREA131_SCRIPT_16_BYTES] = {
    201, 1,   161, 1,   14,  2,   0,   0, 253, 227, 52,  162, 161, 3,   145, 0,   46,  159, 227, 53,  95,
    95,  222, 9,   222, 10,  2,   252, 6, 162, 161, 5,   238, 14,  5,   0,   1,   227, 54,  162, 161, 7,
    14,  6,   0,   0,   253, 238, 14,  6, 0,   1,   95,  95,  162, 161, 9,   145, 0,   46,  159, 14,  2,
    0,   0,   253, 227, 56,  14,  6,   0, 0,   253, 238, 14,  6,   0,   1,   160, 15,  255, 0,   0,   0};

u8 g_AreaScript17[AREA131_SCRIPT_17_BYTES] = {161, 6, 148, 0, 30, 159, 161, 14, 0, 0, 0, 253, 255, 0, 0, 0};

u8 g_AreaScript18[AREA131_SCRIPT_18_BYTES] = {244, 1, 0, 0, 255, 0, 0, 0};

u8* g_AreaScripts[AREA131_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,
    g_AreaScript6,  g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11,
    g_AreaScript12, g_AreaScript13, g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17,
    g_AreaScript18, g_AreaScript19, g_AreaScript20, g_AreaScript21};

u8 g_AreaScript14_0[AREA131_SCRIPT_14_0_BYTES] = {131, 0, 1, 1};

u8 g_AreaScript14_1[AREA131_SCRIPT_14_1_BYTES] = {1, 7, 2, 0};

u8 g_AreaScript14_2[AREA131_SCRIPT_14_2_BYTES] = {1, 7, 3, 0};

u8 g_AreaScript14_3[AREA131_SCRIPT_14_3_BYTES] = {3, 7, 128, 128, 4, 5, 5, 0};

u8 g_AreaScript14_4[AREA131_SCRIPT_14_4_BYTES] = {3, 7, 128, 128, 7, 6, 6, 0};

u8 g_AreaScript14_5[AREA131_SCRIPT_14_5_BYTES] = {3, 7, 128, 128, 8, 9, 10, 0};

u8 g_AreaScript14_6[AREA131_SCRIPT_14_6_BYTES] = {3, 7, 128, 128, 11, 6, 6, 0};

u8 g_AreaScript14_7[AREA131_SCRIPT_14_7_BYTES] = {3, 7, 128, 128, 12, 6, 6, 0};

u8 g_AreaScript14_8[AREA131_SCRIPT_14_8_BYTES] = {3, 7, 128, 128, 13, 6, 6, 0};

u8 g_AreaScript14_9[AREA131_SCRIPT_14_9_BYTES] = {3, 7, 128, 128, 14, 6, 6, 0};

u8 g_AreaScript14_10[AREA131_SCRIPT_14_10_BYTES] = {3, 7, 128, 128, 15, 6, 6, 0};

u8 g_AreaScript14_11[AREA131_SCRIPT_14_11_BYTES] = {3, 7, 128, 128, 16, 6, 6, 0};

u8 g_AreaScript14_12[AREA131_SCRIPT_14_12_BYTES] = {217, 98, 82, 228, 82, 88, 227, 212, 162, 239, 0, 0};

u8 g_AreaScript14_13[AREA131_SCRIPT_14_13_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_14[AREA131_SCRIPT_14_14_BYTES] = {160, 0,   13, 7,   0,   92,  0,   14, 7,   0,  0,
                                                    72,  161, 1,  140, 148, 159, 98,  82, 228, 82, 227,
                                                    4,   98,  82, 228, 82,  162, 161, 0,  216, 0};

u8 g_AreaScript14_15[AREA131_SCRIPT_14_15_BYTES] = {
    217, 98, 82, 228, 82, 2,   252, 1,   95,  95,  227, 13,  140, 147, 159, 227, 14,  140, 147, 159, 98, 82,
    228, 82, 2,  252, 1,  227, 15,  162, 140, 145, 159, 162, 161, 4,   140, 148, 159, 162, 255, 0,   0,  0};

u8 g_AreaScript14_16[AREA131_SCRIPT_14_16_BYTES] = {13,  8, 0,  95,  0,  14, 7, 0, 0,  95,  95, 95,  95, 227, 18,
                                                    156, 0, 30, 159, 14, 35, 0, 0, 84, 14,  7,  0,   0,  82,  14,
                                                    35,  0, 0,  84,  14, 7,  0, 0, 82, 160, 1,  161, 99, 239};

u8 g_AreaScript14_17[AREA131_SCRIPT_14_17_BYTES] = {13, 4, 0, 90, 0, 40, 235, 161, 99, 239, 0, 0};

u8 g_AreaScript14_18[AREA131_SCRIPT_14_18_BYTES] = {13, 0, 0, 0, 0, 40, 235, 239};

u8 g_AreaScript14_19[AREA131_SCRIPT_14_19_BYTES] = {13,  8,   0,  95, 0, 14,  7,   0,   0,  201, 1,  14, 84, 0,
                                                    0,   253, 14, 85, 0, 0,   253, 162, 10, 60,  14, 84, 0,  0,
                                                    253, 14,  85, 0,  0, 253, 1,   64,  60, 0,   0,  0};

u8 g_AreaScript14_20[AREA131_SCRIPT_14_20_BYTES] = {13, 0, 0, 0, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_21[AREA131_SCRIPT_14_21_BYTES] = {13, 0, 0, 0, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_22[AREA131_SCRIPT_14_22_BYTES] = {13, 0, 0, 0, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_23[AREA131_SCRIPT_14_23_BYTES] = {
    13,  7,  0,  92,  0,   72, 201, 1,  161, 1,   148, 0,  30,  159, 95,  162, 161, 4,  148, 0,  30,
    159, 64, 56, 162, 161, 6,  64,  72, 162, 161, 8,   14, 51,  0,   0,   95,  95,  14, 7,   0,  0,
    161, 10, 14, 51,  0,   0,  95,  95, 14,  7,   0,   0,  161, 11,  14,  35,  0,   0,  84,  14, 7,
    0,   0,  82, 14,  35,  0,  0,   84, 14,  7,   0,   0,  82,  162, 161, 14,  228, 64, 56,  14, 33,
    0,   0,  84, 14,  5,   0,  0,   82, 162, 228, 64,  72, 161, 17,  201, 0,   160, 20, 239, 0};

u8 g_AreaScript14_24[AREA131_SCRIPT_14_24_BYTES] = {13, 7, 0, 92, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_25[AREA131_SCRIPT_14_25_BYTES] = {
    13, 7,  0,   95,  0,   72, 161, 1,  16, 24, 227, 38,  162, 161, 3,   14, 29, 0,   0,   84,  14,  1,  0,
    0,  82, 95,  162, 161, 5,  14,  29, 0,  0,  84,  162, 161, 7,   228, 16, 72, 227, 40,  162, 161, 10, 147,
    0,  38, 159, 227, 41,  95, 95,  14, 35, 0,  0,   84,  14,  7,   0,   0,  82, 162, 161, 20,  162, 239};

u8 g_AreaScript14_26[AREA131_SCRIPT_14_26_BYTES] = {161, 2,   147, 0,  36,  159, 88, 162, 161, 4,   100, 84, 96, 82,
                                                    99,  84,  96,  82, 100, 84,  96, 82,  99,  84,  96,  82, 95, 227,
                                                    50,  162, 161, 6,  147, 0,   36, 159, 162, 239, 0,   0};

u8 g_AreaScript14_27[AREA131_SCRIPT_14_27_BYTES] = {
    161, 2,  148, 0, 32,  159, 98, 84,  96,  82,  162, 161, 4,  148, 0,  32,  159, 162, 100, 84, 96,  82,  99, 84,
    96,  82, 161, 6, 148, 0,   34, 159, 162, 161, 8,   228, 72, 227, 55, 147, 0,   38,  159, 95, 162, 161, 99, 239};

u8 g_AreaScript14_28[AREA131_SCRIPT_14_28_BYTES] = {161, 99, 239, 0};

u8* g_AreaScripts14[AREA131_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28};

u8 g_AreaSetupChain0[AREA131_SETUP_CHAIN_0_BYTES] = {208, 0, 255, 255, 208, 8, 128, 15, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA131_SETUP_CHAIN_1_BYTES] = {241, 2, 18, 208, 0,   0, 211, 253, 241, 2,   25,  208,
                                                     0,   0, 5,  253, 208, 0, 0,   6,   254, 254, 255, 0};

u8 g_AreaSetupChain2[AREA131_SETUP_CHAIN_2_BYTES] = {208, 0, 0, 7, 208, 8, 128, 9, 255, 0, 0, 0};

u8 g_AreaSetupChain3[AREA131_SETUP_CHAIN_3_BYTES] = {208, 0, 0, 8, 208, 8, 128, 9, 255, 0, 0, 0};

u8 g_AreaSetupChain4[AREA131_SETUP_CHAIN_4_BYTES] = {208, 0, 0, 9, 208, 8, 128, 9, 255, 0, 0, 0};

u8 g_AreaSetupChain5[AREA131_SETUP_CHAIN_5_BYTES] = {208, 0, 0, 10, 208, 8, 128, 9, 255, 0, 0, 0};

u8 g_AreaSetupChain6[AREA131_SETUP_CHAIN_6_BYTES] = {208, 0, 0, 11, 208, 8, 128, 9, 255, 0, 0, 0};

u8 g_AreaSetupChain7[AREA131_SETUP_CHAIN_7_BYTES] = {241, 2,   19,  208, 0, 255, 255, 208, 8, 128,
                                                     7,   253, 208, 0,   0, 51,  254, 255, 0, 0};

u8 g_AreaSetupChain8[AREA131_SETUP_CHAIN_8_BYTES] = {241, 2,   19, 208, 0, 0,   48,  253, 241, 2, 20,  208, 0,   255,
                                                     255, 208, 8,  128, 8, 253, 208, 0,   0,   2, 254, 254, 255, 0};

u8* g_AreaSetupLists[AREA131_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3, g_AreaSetupChain4, g_AreaSetupChain5,
                                                   g_AreaSetupChain6, g_AreaSetupChain7, g_AreaSetupChain8};

PORT(const)
Callback g_AreaSteps[AREA131_STEPS_COUNT] = {Area_DoNothing, UI_MessageClearOnCancel, Area_AnswerBoatDestination,
                                             Area_AnswerBoatDepart};

u8 g_AreaCameraScript0[AREA131_CAMERA_SCRIPT_0_BYTES] = {232, 2, 161, 1, 250, 3,   20,  4, 152, 162,
                                                         250, 3, 22,  4, 152, 162, 239, 0, 0,   0};

u8 g_AreaCameraScript1[AREA131_CAMERA_SCRIPT_1_BYTES] = {232, 2, 250, 3, 20, 0, 0, 162, 250, 3, 16, 0, 0, 239, 0, 0};

u8 g_AreaCameraScript2[AREA131_CAMERA_SCRIPT_2_BYTES] = {161, 13, 13, 7, 0, 95, 0, 131, 162, 239, 0, 0};

u8* g_AreaCameraScripts[AREA131_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2};

PORT(const)
Callback g_AreaAreaScripts[AREA131_AREA_SCRIPTS_COUNT] = {
    Area_SubCameraOffsetY10,        Area_AddCameraOffsetY10,        Area_SubCameraOffsetY20,    Area_AddCameraOffsetY20,
    Area_ZigBoatSubCameraOffsetY30, Area_ZigBoatAddCameraOffsetY30, Area_SubCameraOffsetY2,     Area_AddCameraOffsetY2,
    Area_SaveLeaderFacing,          Area_ZigBoatShiftActorLeft,     Area_ZigBoatShiftActorRight};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaSetupChain0,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[12],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       (u8*)g_AreaExitLists,
                       g_AreaExitCounts,
                       g_AreaUnk2C,
                       5,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
