#include "area008_13.h"

#define AREA008_EXITS_BYTES           108
#define AREA008_UNK_2_C_BYTES         48
#define AREA008_SETUP_STREAM_BYTES    460
#define AREA008_SCRIPT_0_BYTES        8
#define AREA008_SCRIPT_5_BYTES        16
#define AREA008_SCRIPT_1_BYTES        20
#define AREA008_SCRIPT_2_BYTES        196
#define AREA008_SCRIPT_3_BYTES        220
#define AREA008_SCRIPT_4_BYTES        208
#define AREA008_SCRIPT_6_BYTES        84
#define AREA008_SCRIPT_7_BYTES        156
#define AREA008_SCRIPT_8_BYTES        132
#define AREA008_SCRIPT_9_BYTES        152
#define AREA008_SCRIPT_10_BYTES       4
#define AREA008_SCRIPT_11_BYTES       108
#define AREA008_SCRIPT_12_BYTES       16
#define AREA008_SCRIPT_13_BYTES       4
#define AREA008_SCRIPTS_COUNT         14
#define AREA008_SETUP_CHAIN_0_BYTES   16
#define AREA008_SETUP_CHAIN_1_BYTES   16
#define AREA008_SETUP_CHAIN_2_BYTES   16
#define AREA008_SETUP_LISTS_COUNT     3
#define AREA008_SCRIPT_14_0_BYTES     8
#define AREA008_SCRIPT_14_1_BYTES     8
#define AREA008_SCRIPT_14_2_BYTES     8
#define AREA008_SCRIPT_14_3_BYTES     8
#define AREA008_SCRIPT_14_4_BYTES     8
#define AREA008_SCRIPT_14_5_BYTES     8
#define AREA008_SCRIPT_14_6_BYTES     8
#define AREA008_SCRIPT_14_7_BYTES     8
#define AREA008_SCRIPT_14_8_BYTES     4
#define AREA008_SCRIPT_14_9_BYTES     4
#define AREA008_SCRIPT_14_10_BYTES    128
#define AREA008_SCRIPT_14_11_BYTES    4
#define AREA008_SCRIPT_14_12_BYTES    4
#define AREA008_SCRIPT_14_13_BYTES    200
#define AREA008_SCRIPT_14_14_BYTES    4
#define AREA008_SCRIPT_14_15_BYTES    4
#define AREA008_SCRIPT_14_16_BYTES    72
#define AREA008_SCRIPT_14_17_BYTES    144
#define AREA008_SCRIPT_14_18_BYTES    72
#define AREA008_SCRIPT_14_19_BYTES    76
#define AREA008_SCRIPT_14_20_BYTES    76
#define AREA008_SCRIPT_14_21_BYTES    24
#define AREA008_SCRIPT_14_22_BYTES    24
#define AREA008_SCRIPT_14_23_BYTES    44
#define AREA008_SCRIPT_14_24_BYTES    48
#define AREA008_SCRIPTS_14_COUNT      25
#define AREA008_CAMERA_SCRIPT_0_BYTES 8
#define AREA008_CAMERA_SCRIPT_1_BYTES 8
#define AREA008_CAMERA_SCRIPT_2_BYTES 16
#define AREA008_CAMERA_SCRIPTS_COUNT  3
#define AREA008_STEPS_COUNT           14

/* func_801F42D4 */
MATCH static void Area_AnswerPickMessageScript(void) {
    s8 state;

    state                    = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaAnswerScriptMessages[state];
    switch (state) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 0;
            break;
        default:
            return;
    }
}

/* func_801F4334 */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(51, 21, 0);
    Area_CellSetCode(51, 22, 0);
    Area_CellSetCode(50, 22, 0x51);
}

/* func_801F437C */
MATCH static void Area_ShowMasterTestFailed(void) {
    TEXT_Format(g_TextVariables[0], g_AreaScoreFormat, g_ScriptVars[3] & AREA_TRIAL_SCORE_MASK);
    MESSAGE_START_WAIT(MSG_AREA008_MASTER_TEST_FAILED);
}

/* func_801F43C8 */
MATCH static void Area_ShowMasterTestPassed(void) {
    TEXT_Format(g_TextVariables[0], g_AreaScoreFormat, g_ScriptVars[3] & AREA_TRIAL_SCORE_MASK);
    MESSAGE_START_WAIT(MSG_AREA008_MASTER_TEST_PASSED);
    SND_BGMPlay(0xA, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
}

/* Retail passes no mode argument (the etc/game/00 revision ignores it), so the
 * callee is declared arg-less. */

/* Entry table at 0x80143FC8 with its byte-field views: flag at `+0x00`, type at
 * `+0x05`, derived byte at `+0x0B`, stride 0x74. */

/* Scratchpad byte cell that holds the staged slot index; the shipped code takes
 * its symbol address. */

/* Work-record pointer cell immediately before the record array g_Actors:
 * its byte distance past the array base, divided by the record stride, is the
 * slot index of the record it selects, which this function files at the
 * entry's `+0x0B` byte. */

/* func_801F4424 */
MATCH static void Area_SpawnTrialTarget(void) {
    u8 actor_slot;

    actor_slot                  = Actor_FindFreeSpawned();
    g_ScratchPad.cells.bytes[0] = actor_slot;
    if (actor_slot == GAME_NONE) {
        return;
    }
    g_SpawnedActors[actor_slot].header.flags          = ACTOR_FLAG_IN_USE;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type = 0x54;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].link = g_CurrentActor - g_Actors;
}

/* func_801F450C */
MATCH static void Area_PanCameraRight(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetX      = g_AreaCameraOffsetX + 0x14;
}

/* func_801F4534 */
MATCH static void Area_PanCameraLeft(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetX      = g_AreaCameraOffsetX - 0x14;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ResetCameraOffsetX.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_SubCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* func_801F45E4 */
MATCH static void Area_StepChopperRight(void) {
    s32* counter;

    counter = &g_Actors[6].pos.x.fixed;
    *counter += 0x800;
}

/* func_801F4600 */
MATCH static void Area_StepChopperLeft(void) {
    s32* counter;

    counter = &g_Actors[6].pos.x.fixed;
    *counter -= 0x800;
}

#include "overlays/area/shared/Area_ClearCellCodes.inc.c"

u8 g_AreaExits[AREA008_EXITS_BYTES] = {
    1,   48, 10, 0,   0,  58, 0,  33, 1,  2,  7,  0,  27,  58, 9,  0,   128, 78, 0, 19, 0,  2,  5,  0,  50, 21, 8,
    0,   0,  84, 128, 28, 1,  2,  7,  0,  85, 28, 8,  0,   0,  51, 128, 21,  1,  2, 3,  0,  75, 25, 8,  0,  0,  74,
    128, 50, 1,  2,   3,  0,  73, 50, 8,  0,  0,  74, 128, 25, 1,  2,   7,   0,  1, 10, 33, 0,  0,  22, 0,  24, 1,
    3,   4,  0,  23,  1,  33, 0,  0,  27, 0,  20, 0,  2,   4,  0,  57,  36,  33, 0, 0,  31, 0,  27, 1,  3,  4,  0};

u8 g_AreaUnk2C[AREA008_UNK_2_C_BYTES] = {79, 49, 1,   2, 4,   39,  0, 0, 73, 29, 135, 2, 1,   128, 0, 0,
                                         4,  9,  135, 1, 253, 128, 1, 0, 20, 4,  129, 1, 254, 128, 1, 0,
                                         25, 56, 135, 1, 255, 128, 1, 0, 42, 45, 5,   1, 255, 9,   0, 0};

u8 g_AreaSetupStream[AREA008_SETUP_STREAM_BYTES] = {
    22,  0,   2,   0,   3,   3,   0,   39,  0,   43,  3,   0,   1,   64,  128, 0,   16,  0,   128, 0,   1,   1,   0,
    43,  0,   44,  6,   0,   0,   72,  128, 1,   129, 0,   72,  0,   0,   79,  0,   56,  6,   0,   0,   72,  129, 0,
    72,  0,   0,   80,  0,   56,  6,   0,   0,   72,  129, 0,   72,  0,   0,   81,  0,   56,  6,   0,   0,   72,  240,
    2,   5,   241, 2,   7,   3,   0,   51,  0,   1,   1,   0,   50,  0,   18,  4,   2,   0,   64,  255, 255, 11,  128,
    0,   72,  0,   0,   51,  0,   20,  6,   0,   0,   72,  128, 0,   72,  0,   0,   53,  0,   20,  6,   0,   0,   72,
    128, 1,   163, 0,   0,   52,  0,   18,  6,   0,   0,   72,  128, 0,   72,  0,   0,   51,  0,   21,  6,   0,   0,
    72,  128, 0,   72,  0,   0,   52,  0,   21,  6,   0,   0,   72,  128, 0,   72,  0,   0,   53,  0,   21,  6,   0,
    0,   72,  128, 0,   72,  0,   0,   54,  0,   21,  6,   0,   0,   72,  1,   1,   163, 0,   1,   1,   0,   52,  0,
    18,  4,   2,   0,   73,  255, 255, 12,  253, 19,  0,   51,  0,   1,   1,   0,   50,  0,   18,  6,   0,   0,   64,
    0,   91,  254, 253, 240, 2,   3,   244, 4,   246, 0,   0,   0,   128, 0,   1,   1,   0,   50,  0,   19,  4,   2,
    0,   201, 255, 255, 10,  9,   0,   3,   0,   3,   3,   0,   80,  0,   29,  4,   2,   0,   200, 255, 255, 1,   103,
    4,   3,   3,   0,   84,  0,   28,  4,   2,   0,   64,  0,   50,  3,   1,   103, 3,   3,   3,   0,   85,  0,   28,
    4,   2,   0,   64,  0,   51,  4,   2,   248, 246, 1,   240, 8,   1,   99,  4,   3,   3,   0,   74,  1,   50,  4,
    2,   0,   193, 0,   50,  8,   1,   101, 3,   3,   3,   0,   74,  1,   50,  4,   2,   0,   193, 0,   51,  9,   2,
    253, 99,  4,   3,   3,   0,   79,  0,   29,  4,   2,   0,   64,  0,   50,  6,   1,   101, 3,   3,   3,   0,   78,
    0,   27,  4,   2,   0,   64,  0,   51,  7,   2,   254, 248, 246, 3,   3,   0,   51,  0,   1,   1,   0,   78,  0,
    24,  4,   2,   0,   65,  255, 255, 13,  3,   0,   51,  0,   3,   3,   0,   51,  0,   20,  4,   2,   0,   64,  128,
    2,   2,   248, 245, 253, 0,   0,   51,  0,   2,   2,   0,   52,  0,   22,  4,   2,   0,   72,  128, 2,   0,   0,
    0,   51,  0,   3,   3,   0,   52,  0,   22,  4,   2,   0,   137, 0,   39,  5,   128, 0,   72,  0,   0,   51,  0,
    23,  6,   0,   0,   72,  129, 0,   72,  0,   1,   52,  0,   21,  6,   0,   0,   72,  254, 254, 255, 0,   0,   0};

u8 g_AreaScript0[AREA008_SCRIPT_0_BYTES] = {14, 14, 0, 1, 255, 0, 0, 0};

u8 g_AreaScript5[AREA008_SCRIPT_5_BYTES] = {14, 14, 0, 1, 10, 10, 209, 18, 0, 18, 6, 1, 64, 10, 0, 0};

u8 g_AreaScript1[AREA008_SCRIPT_1_BYTES] = {161, 13, 65,  222, 10, 222, 11, 2,   252, 4,
                                            161, 14, 201, 3,   65, 160, 20, 161, 21,  230};

u8 g_AreaScript2[AREA008_SCRIPT_2_BYTES] = {
    161, 1,   14,  8,   0,   1,   10, 0,   254, 5,   10,  4,   10,  10,  64,  1,   64,  0,   10,  1,   88,  162,
    95,  95,  95,  95,  14,  7,   1,  0,   95,  95,  95,  95,  13,  52,  0,   21,  5,   162, 161, 4,   14,  13,
    1,   0,   10,  2,   254, 4,   8,  4,   10,  10,  64,  3,   64,  2,   10,  3,   254, 4,   16,  4,   18,  10,
    64,  4,   64,  3,   10,  4,   14, 7,   1,   0,   227, 63,  162, 161, 6,   95,  14,  12,  1,   1,   253, 14,
    12,  1,   1,   253, 14,  7,   1,  0,   253, 227, 66,  162, 161, 9,   211, 228, 56,  57,  14,  10,  1,   0,
    253, 227, 69,  162, 161, 11,  14, 7,   1,   0,   253, 227, 70,  162, 161, 13,  14,  12,  1,   1,   253, 14,
    12,  1,   1,   253, 14,  7,   1,  0,   253, 227, 71,  228, 211, 27,  74,  40,  162, 161, 17,  14,  12,  0,
    0,   253, 228, 40,  95,  227, 73, 162, 161, 20,  14,  12,  0,   0,   253, 14,  1,   0,   0,   253, 162, 161,
    23,  228, 42,  56,  162, 161, 25, 14,  9,   1,   0,   253, 228, 56,  227, 77,  160, 26,  255, 0};

u8 g_AreaScript3[AREA008_SCRIPT_3_BYTES] = {
    13, 84,  0,  28,  0,   72,  161, 2,   14, 43, 0,   0,   90,  14,  7,   0,   0,   90,  14,  51,  0,   0,
    90, 14,  7,  0,   0,   227, 44,  228, 18, 88, 74,  88,  74,  88,  162, 14,  43,  0,   0,   90,  14,  7,
    0,  0,   90, 14,  51,  0,   0,   90,  14, 7,  0,   0,   161, 5,   228, 64,  56,  48,  162, 161, 7,   74,
    88, 74,  88, 58,  88,  58,  88,  14,  41, 0,  0,   90,  14,  5,   0,   0,   90,  14,  49,  0,   0,   90,
    14, 5,   0,  0,   227, 47,  14,  65,  0,  0,  253, 228, 162, 161, 10,  64,  162, 72,  161, 12,  162, 178,
    2,  16,  95, 162, 161, 20,  228, 72,  64, 56, 48,  14,  32,  0,   0,   227, 48,  162, 226, 0,   50,  161,
    22, 228, 66, 66,  66,  66,  14,  55,  0,  1,  95,  95,  228, 74,  16,  14,  53,  0,   1,   95,  95,  228,
    42, 30,  14, 37,  0,   0,   90,  14,  1,  0,  0,   90,  14,  45,  0,   0,   90,  228, 74,  14,  37,  0,
    0,  90,  14, 1,   0,   0,   90,  14,  45, 0,  0,   90,  228, 26,  72,  14,  54,  0,   1,   95,  95,  228,
    45, 45,  14, 39,  0,   0,   90,  14,  3,  0,  0,   90,  14,  47,  0,   0,   90,  228, 1,   255, 174, 0};

u8 g_AreaScript4[AREA008_SCRIPT_4_BYTES] = {
    13, 85, 0,   28,  0,   72,  161, 3,   228, 78, 64,  56,  48, 162, 161, 6,  40, 32, 24, 16,  227, 46, 162, 88,
    26, 88, 26,  88,  26,  88,  74,  88,  74,  88, 14,  43,  0,  0,   90,  14, 7,  0,  0,  90,  14,  51, 0,   0,
    90, 14, 7,   0,   0,   81,  161, 8,   228, 88, 162, 74,  88, 74,  88,  58, 88, 58, 88, 161, 20,  48, 14,  32,
    0,  0,  226, 0,   51,  161, 22,  228, 48,  42, 88,  42,  88, 42,  88,  42, 88, 14, 39, 0,   0,   86, 14,  47,
    0,  0,  86,  228, 58,  86,  58,  86,  58,  86, 14,  41,  0,  0,   86,  14, 49, 0,  0,  86,  228, 74, 86,  74,
    86, 14, 43,  0,   0,   86,  14,  51,  0,   0,  86,  228, 58, 86,  58,  86, 58, 86, 14, 41,  0,   0,  86,  14,
    49, 0,  0,   86,  228, 42,  88,  42,  88,  42, 88,  42,  88, 14,  39,  0,  0,  86, 14, 47,  0,   0,  86,  228,
    18, 88, 26,  88,  26,  88,  26,  88,  26,  88, 26,  88,  14, 37,  0,   0,  86, 14, 45, 0,   0,   86, 228, 18,
    88, 74, 88,  74,  88,  74,  88,  74,  88,  58, 88,  228, 1,  255, 129, 0};

u8 g_AreaScript6[AREA008_SCRIPT_6_BYTES] = {66, 66, 66,  66,  14, 55, 0,  1,  95, 95, 228, 74, 16,  14,  53, 0,  1,
                                            95, 95, 228, 42,  30, 14, 37, 0,  0,  90, 14,  1,  0,   0,   90, 14, 45,
                                            0,  0,  90,  228, 74, 14, 37, 0,  0,  90, 14,  1,  0,   0,   90, 14, 45,
                                            0,  0,  90,  228, 26, 72, 14, 54, 0,  1,  95,  95, 228, 45,  45, 14, 39,
                                            0,  0,  88,  14,  3,  0,  0,  90, 14, 47, 0,   0,  88,  228, 11, 0};

u8 g_AreaScript7[AREA008_SCRIPT_7_BYTES] = {
    48, 42, 90, 42, 90, 42, 90, 42, 90,  14, 39,  0,  0,  90, 14,  3,  0,  0,  90, 14, 47,  0,  0,  90, 228, 58,
    84, 58, 84, 58, 84, 14, 41, 0,  0,   90, 14,  5,  0,  0,  90,  14, 49, 0,  0,  90, 228, 74, 84, 74, 84,  14,
    43, 0,  0,  90, 14, 7,  0,  0,  90,  14, 51,  0,  0,  90, 228, 58, 90, 58, 90, 58, 90,  14, 41, 0,  0,   90,
    14, 5,  0,  0,  90, 14, 49, 0,  0,   90, 228, 42, 90, 42, 90,  42, 90, 42, 90, 14, 39,  0,  0,  90, 14,  3,
    0,  0,  90, 14, 47, 0,  0,  90, 228, 18, 90,  26, 90, 26, 90,  26, 90, 26, 90, 26, 90,  14, 37, 0,  0,   90,
    14, 1,  0,  0,  90, 14, 45, 0,  0,   90, 228, 18, 90, 74, 90,  74, 90, 74, 90, 74, 90,  58, 90, 11, 0,   0};

u8 g_AreaScript8[AREA008_SCRIPT_8_BYTES] = {
    244, 4,   128, 0,   161, 5,   235, 14,  60,  0,   1,  244, 0,   0,  30, 14,  7, 0,   0,   245, 228, 16,
    80,  24,  80,  32,  80,  40,  46,  162, 14,  31,  0,  0,   227, 53, 14, 3,   0, 0,   162, 161, 12,  145,
    0,   48,  159, 14,  23,  0,   0,   161, 13,  147, 0,  48,  159, 14, 3,  0,   0, 227, 56,  162, 161, 15,
    48,  162, 161, 17,  14,  48,  0,   0,   90,  14,  4,  0,   0,   90, 14, 40,  0, 0,   90,  14,  4,   0,
    0,   90,  227, 57,  162, 161, 19,  228, 40,  14,  23, 0,   0,   90, 14, 3,   0, 0,   90,  228, 88,  32,
    24,  16,  78,  162, 16,  24,  32,  40,  162, 161, 22, 14,  60,  0,  1,  244, 4, 128, 30,  162, 230, 0};

u8 g_AreaScript9[AREA008_SCRIPT_9_BYTES] = {
    244, 4,   128, 0,   161, 6,   235, 14, 60,  0,   1,  244, 0,  0,   30,  14, 7,   0,   0,   245, 228, 16,
    80,  24,  80,  32,  80,  40,  161, 8,  232, 4,   50, 44,  14, 47,  0,   0,  227, 54,  14,  3,   0,   0,
    162, 161, 12,  145, 0,   28,  159, 14, 23,  0,   0,  161, 13, 147, 0,   28, 159, 161, 14,  147, 0,   28,
    159, 161, 16,  14,  3,   0,   0,   24, 162, 161, 18, 147, 0,  28,  159, 32, 161, 21,  14,  46,  0,   0,
    90,  227, 58,  162, 161, 23,  24,  16, 72,  14,  27, 0,   0,  90,  161, 25, 147, 0,   28,  159, 232, 2,
    228, 34,  162, 161, 27,  147, 0,   28, 159, 161, 28, 79,  73, 162, 161, 30, 227, 61,  162, 161, 32,  14,
    35,  0,   0,   90,  14,  7,   0,   0,  90,  228, 14, 60,  0,  1,   244, 4,  128, 30,  162, 230};

u8 g_AreaScript10[AREA008_SCRIPT_10_BYTES] = {222, 0, 255, 0};

u8 g_AreaScript11[AREA008_SCRIPT_11_BYTES] = {
    95,  95, 95,  227, 78,  161, 4,  14,  12, 0,   0,   253, 228, 40,  227, 82,  160, 5,   10,  30,  80,  6,
    6,   3,  64,  30,  64,  31,  10, 31,  6,  7,   3,   64,  32,  64,  33,  10,  32,  227, 83,  162, 161, 8,
    222, 2,  217, 162, 161, 10,  14, 12,  0,  0,   253, 14,  12,  0,   0,   253, 228, 40,  227, 88,  162, 161,
    12,  14, 12,  0,   0,   253, 14, 12,  0,  0,   253, 228, 40,  162, 226, 0,   91,  255, 10,  33,  161, 21,
    14,  12, 0,   0,   253, 228, 40, 222, 1,  217, 162, 161, 32,  160, 0,   1,   64,  30,  255, 0};

u8 g_AreaScript12[AREA008_SCRIPT_12_BYTES] = {201, 1, 161, 5, 10, 70, 222, 3, 161, 31, 162, 1, 64, 70, 0, 0};

u8 g_AreaScript13[AREA008_SCRIPT_13_BYTES] = {222, 12, 230, 0};

u8* g_AreaScripts[AREA008_SCRIPTS_COUNT] = {
    g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7, g_AreaScript8, g_AreaScript9, g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13};

u8 g_AreaSetupChain0[AREA008_SETUP_CHAIN_0_BYTES] = {240, 2, 2, 208, 0, 0, 4, 253, 208, 0, 0, 2, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA008_SETUP_CHAIN_1_BYTES] = {240, 2, 2, 208, 0, 0, 5, 253, 208, 0, 0, 3, 254, 255, 0, 0};

u8 g_AreaSetupChain2[AREA008_SETUP_CHAIN_2_BYTES] = {241, 2, 28, 208, 0, 0, 1, 253, 208, 0, 0, 6, 254, 255, 0, 0};

u8* g_AreaSetupLists[AREA008_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2};

u8 g_AreaScript14_0[AREA008_SCRIPT_14_0_BYTES] = {3, 4, 0, 3, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA008_SCRIPT_14_1_BYTES] = {3, 0, 4, 3, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA008_SCRIPT_14_2_BYTES] = {3, 0, 4, 3, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA008_SCRIPT_14_3_BYTES] = {3, 0, 4, 3, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA008_SCRIPT_14_4_BYTES] = {2, 0, 3, 12, 13, 0, 0, 0};

u8 g_AreaScript14_5[AREA008_SCRIPT_14_5_BYTES] = {2, 0, 3, 14, 15, 0, 0, 0};

u8 g_AreaScript14_6[AREA008_SCRIPT_14_6_BYTES] = {2, 0, 3, 16, 17, 0, 0, 0};

u8 g_AreaScript14_7[AREA008_SCRIPT_14_7_BYTES] = {14, 19, 0, 0, 253, 161, 99, 239};

u8 g_AreaScript14_8[AREA008_SCRIPT_14_8_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_9[AREA008_SCRIPT_14_9_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_10[AREA008_SCRIPT_14_10_BYTES] = {
    13, 84, 0,   29, 0,   72,  161, 4,   14, 27,  0,   0,   227, 45,  14,  7,  0,   0,   162, 161, 7,   14,
    43, 0,  0,   90, 14,  51,  0,   0,   90, 14,  7,   0,   0,   161, 9,   14, 43,  0,   0,   88,  14,  7,
    0,  0,  82,  14, 51,  0,   0,   88,  14, 7,   0,   0,   82,  14,  43,  0,  0,   88,  14,  7,   0,   0,
    82, 14, 51,  0,  0,   88,  14,  7,   0,  0,   162, 161, 11,  147, 0,   30, 159, 232, 4,   228, 66,  162,
    76, 14, 130, 0,  0,   178, 9,   201, 1,  233, 254, 0,   0,   96,  242, 0,  130, 0,   178, 10,  161, 21,
    14, 62, 0,   0,  253, 14,  7,   0,   0,  253, 147, 0,   28,  159, 227, 49, 162, 239};

u8 g_AreaScript14_11[AREA008_SCRIPT_14_11_BYTES] = {235, 161, 99, 239};

u8 g_AreaScript14_12[AREA008_SCRIPT_14_12_BYTES] = {235, 161, 99, 239};

u8 g_AreaScript14_13[AREA008_SCRIPT_14_13_BYTES] = {
    161, 5,   16,  72,  14,  27,  0,   0,   95,  95,  14,  7,   0,   0,   161, 7,  14,  35,  0,   0,   90,  14,  7,
    0,   0,   90,  14,  35,  0,   0,   90,  14,  7,   0,   0,   162, 161, 9,   14, 35,  0,   0,   90,  14,  7,   0,
    0,   227, 55,  162, 80,  162, 80,  162, 80,  161, 12,  145, 0,   28,  159, 14, 27,  0,   0,   95,  95,  178, 1,
    95,  162, 147, 0,   28,  159, 161, 14,  147, 0,   28,  159, 162, 161, 16,  14, 7,   0,   0,   161, 18,  147, 0,
    28,  159, 64,  178, 2,   162, 161, 23,  72,  16,  14,  27,  0,   0,   95,  95, 95,  95,  178, 3,   222, 4,   222,
    5,   2,   252, 16,  222, 6,   160, 25,  147, 0,   28,  159, 161, 26,  14,  51, 0,   0,   90,  227, 59,  178, 6,
    95,  95,  95,  95,  162, 147, 252, 28,  159, 14,  27,  0,   0,   90,  227, 60, 162, 161, 29,  162, 161, 31,  14,
    35,  0,   0,   90,  14,  7,   0,   0,   90,  162, 161, 33,  14,  27,  0,   0,  90,  178, 3,   222, 7,   222, 8,
    2,   252, 16,  222, 9,   147, 252, 30,  159, 88,  160, 35,  239, 0,   0,   0};

u8 g_AreaScript14_14[AREA008_SCRIPT_14_14_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_15[AREA008_SCRIPT_14_15_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_16[AREA008_SCRIPT_14_16_BYTES] = {
    13, 51, 0,  21, 5,  40,  160, 0,  232, 2,  88, 14,  39,  0,   0,   88,  145, 0,  30,  159, 14,  3,   0, 0,
    82, 14, 47, 0,  0,  162, 161, 3,  13,  51, 0,  23,  0,   14,  131, 0,   0,   95, 227, 62,  162, 161, 8, 147,
    0,  26, 95, 95, 82, 162, 161, 15, 147, 0,  20, 159, 162, 161, 19,  148, 0,   18, 159, 161, 99,  239, 0, 0};

u8 g_AreaScript14_17[AREA008_SCRIPT_14_17_BYTES] = {
    13,  52,  0,   23,  0,   72,  14,  132, 1,   0,   80,  161, 7,  146, 0,   28,  95, 95,  88,  227, 67,
    227, 68,  162, 161, 10,  14,  133, 1,   0,   253, 162, 14,  1,  0,   0,   253, 14, 37,  0,   0,   161,
    12,  146, 0,   48,  159, 162, 161, 14,  228, 201, 1,   28,  28, 32,  40,  48,  56, 14,  91,  0,   0,
    253, 227, 72,  162, 161, 16,  14,  41,  0,   0,   162, 161, 18, 14,  95,  0,   0,  253, 227, 74,  14,
    5,   0,   0,   162, 161, 21,  14,  33,  0,   0,   84,  14,  5,  0,   0,   82,  14, 33,  0,   0,   84,
    14,  5,   0,   0,   82,  14,  33,  0,   0,   84,  14,  5,   0,  0,   82,  14,  33, 0,   0,   84,  14,
    5,   0,   0,   82,  227, 75,  162, 232, 4,   228, 30,  30,  23, 162, 235, 161, 99, 239};

u8 g_AreaScript14_18[AREA008_SCRIPT_14_18_BYTES] = {
    13,  53, 0,   23,  0,   72,  14,  78, 1,   0,   80, 161, 5,   178, 11,  233, 0,  0,   0,  128, 243, 0,   255, 0,
    227, 64, 162, 161, 8,   147, 0,   28, 159, 161, 15, 147, 0,   28,  159, 161, 19, 148, 0,  14,  159, 162, 161, 22,
    148, 0,  14,  159, 161, 24,  178, 11, 233, 0,   0,  0,   128, 242, 0,   255, 0,  227, 76, 162, 161, 99,  239, 0};

u8 g_AreaScript14_19[AREA008_SCRIPT_14_19_BYTES] = {
    13, 52,  0,  16,  5,   72, 201, 1,  161, 2,   14, 35,  0,   0,   84, 14,  7,   0,  0,
    82, 161, 3,  228, 64,  56, 227, 81, 162, 10,  40, 80,  6,   6,   3,  64,  40,  64, 41,
    10, 41,  6,  7,   3,   64, 42,  64, 43,  10,  42, 161, 99,  239, 10, 43,  227, 83, 160,
    20, 228, 64, 72,  161, 23, 64,  56, 162, 147, 0,  28,  159, 161, 99, 239, 0,   0,  0};

u8 g_AreaScript14_20[AREA008_SCRIPT_14_20_BYTES] = {
    13, 52,  0,  18,  5,   72, 161, 2,   14, 35,  0,   0,  84,  14, 7,   0,  0,   82,  227,
    80, 228, 16, 24,  162, 10, 50,  80,  6,  6,   3,   64, 50,  64, 51,  10, 51,  6,   7,
    3,  64,  52, 64,  53,  10, 52,  161, 99, 239, 10,  53, 161, 20, 228, 16, 72,  162, 161,
    22, 16,  24, 162, 161, 24, 147, 0,   28, 159, 227, 85, 160, 30, 161, 99, 239, 0,   0};

u8 g_AreaScript14_21[AREA008_SCRIPT_14_21_BYTES] = {161, 7,   228, 227, 83, 160, 20,  64, 72,  161, 23, 64,
                                                    56,  162, 147, 0,   28, 159, 161, 99, 239, 0,   0,  0};

u8 g_AreaScript14_22[AREA008_SCRIPT_14_22_BYTES] = {161, 20,  228, 16, 72,  162, 161, 22,  16, 24,  162, 161,
                                                    24,  147, 0,   28, 159, 227, 85,  160, 30, 161, 99,  239};

u8 g_AreaScript14_23[AREA008_SCRIPT_14_23_BYTES] = {228, 161, 7,   64, 72, 161, 9,  14, 35,  0,   0, 84,  14,  7,  0,
                                                    0,   82,  14,  35, 0,  0,   84, 14, 7,   0,   0, 82,  227, 87, 162,
                                                    161, 11,  228, 64, 56, 149, 0,  28, 159, 201, 0, 161, 15,  239};

u8 g_AreaScript14_24[AREA008_SCRIPT_14_24_BYTES] = {
    228, 161, 7,   16, 72, 162, 161, 9,   14, 35,  0,   0,  84,  14, 7,  0,   0,  82,  161, 11, 177, 1, 14, 69,
    0,   0,   253, 14, 7,  0,   0,   227, 89, 162, 161, 13, 228, 16, 24, 227, 90, 162, 161, 15, 239, 0, 0,  0};

u8* g_AreaScripts14[AREA008_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,
    g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,
    g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14,
    g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17, g_AreaScript14_18, g_AreaScript14_19,
    g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23, g_AreaScript14_24};

u8 g_AreaCameraScript0[AREA008_CAMERA_SCRIPT_0_BYTES] = {232, 2, 161, 7, 78, 74, 58, 239};

u8 g_AreaCameraScript1[AREA008_CAMERA_SCRIPT_1_BYTES] = {13, 51, 0, 21, 0, 131, 239, 0};

u8 g_AreaCameraScript2[AREA008_CAMERA_SCRIPT_2_BYTES] = {232, 2, 161, 14, 13, 52, 0, 16, 5, 131, 160, 15, 239, 0, 0, 0};

u8* g_AreaCameraScripts[AREA008_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2};

Callback g_AreaSteps[AREA008_STEPS_COUNT] = {
    Area_AnswerPickMessageScript, Area_SetCellCodes,       Area_ShowMasterTestFailed, Area_ShowMasterTestPassed,
    Area_SpawnTrialTarget,        Area_PanCameraRight,     Area_PanCameraLeft,        Area_ResetCameraOffsetX,
    Area_AddCameraOffsetY20,      Area_SubCameraOffsetY20, Area_ResetCameraOffsetY,   Area_StepChopperRight,
    Area_StepChopperLeft,         Area_ClearCellCodes};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaScript14_0,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[7],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       8,
                       5,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[1],
                       NULL};
