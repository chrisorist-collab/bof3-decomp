/* area081: one source file; the bytes show no boundary inside this image. */
#include "area081_13.h"

#define AREA081_EXITS_BYTES         72
#define AREA081_UNK_2_C_BYTES       32
#define AREA081_SETUP_STREAM_BYTES  644
#define AREA081_SCRIPT_0_BYTES      8
#define AREA081_SCRIPT_1_BYTES      8
#define AREA081_SCRIPT_2_BYTES      4
#define AREA081_SCRIPT_3_BYTES      4
#define AREA081_SCRIPT_4_BYTES      20
#define AREA081_SCRIPT_5_BYTES      12
#define AREA081_SCRIPT_6_BYTES      48
#define AREA081_SCRIPT_7_BYTES      32
#define AREA081_SCRIPT_8_BYTES      24
#define AREA081_SCRIPT_9_BYTES      28
#define AREA081_SCRIPT_10_BYTES     4
#define AREA081_SCRIPT_11_BYTES     4
#define AREA081_SCRIPT_12_BYTES     64
#define AREA081_SCRIPT_13_BYTES     56
#define AREA081_SCRIPT_14_BYTES     20
#define AREA081_SCRIPT_15_BYTES     20
#define AREA081_SCRIPT_16_BYTES     4
#define AREA081_SCRIPT_17_BYTES     44
#define AREA081_SCRIPTS_COUNT       18
#define AREA081_SCRIPT_14_0_BYTES   8
#define AREA081_SCRIPT_14_1_BYTES   8
#define AREA081_SCRIPT_14_2_BYTES   8
#define AREA081_SCRIPT_14_3_BYTES   8
#define AREA081_SCRIPT_14_4_BYTES   4
#define AREA081_SCRIPT_14_5_BYTES   8
#define AREA081_SCRIPT_14_6_BYTES   8
#define AREA081_SCRIPT_14_7_BYTES   8
#define AREA081_SCRIPT_14_8_BYTES   8
#define AREA081_SCRIPT_14_9_BYTES   8
#define AREA081_SCRIPT_14_10_BYTES  8
#define AREA081_SCRIPT_14_11_BYTES  8
#define AREA081_SCRIPT_14_12_BYTES  8
#define AREA081_SCRIPT_14_13_BYTES  76
#define AREA081_SCRIPT_14_14_BYTES  60
#define AREA081_SCRIPT_14_15_BYTES  52
#define AREA081_SCRIPT_14_16_BYTES  76
#define AREA081_SCRIPT_14_17_BYTES  60
#define AREA081_SCRIPT_14_18_BYTES  52
#define AREA081_SCRIPT_14_19_BYTES  32
#define AREA081_SCRIPT_14_20_BYTES  16
#define AREA081_SCRIPT_14_21_BYTES  24
#define AREA081_SCRIPT_14_22_BYTES  32
#define AREA081_SCRIPT_14_23_BYTES  16
#define AREA081_SCRIPT_14_24_BYTES  24
#define AREA081_SCRIPT_14_25_BYTES  12
#define AREA081_SCRIPT_14_26_BYTES  12
#define AREA081_SCRIPT_14_27_BYTES  12
#define AREA081_SCRIPT_14_28_BYTES  12
#define AREA081_SCRIPT_14_29_BYTES  4
#define AREA081_SCRIPT_14_30_BYTES  4
#define AREA081_SCRIPT_14_31_BYTES  12
#define AREA081_SCRIPT_14_32_BYTES  4
#define AREA081_SCRIPT_14_33_BYTES  4
#define AREA081_SCRIPT_14_34_BYTES  16
#define AREA081_SCRIPT_14_35_BYTES  16
#define AREA081_SCRIPT_14_36_BYTES  20
#define AREA081_SCRIPT_14_37_BYTES  16
#define AREA081_SCRIPT_14_38_BYTES  16
#define AREA081_SCRIPT_14_39_BYTES  20
#define AREA081_SCRIPT_14_40_BYTES  32
#define AREA081_SCRIPT_14_41_BYTES  48
#define AREA081_SCRIPT_14_42_BYTES  24
#define AREA081_SCRIPT_14_43_BYTES  32
#define AREA081_SCRIPT_14_44_BYTES  48
#define AREA081_SCRIPT_14_45_BYTES  24
#define AREA081_SCRIPT_14_46_BYTES  36
#define AREA081_SCRIPT_14_47_BYTES  16
#define AREA081_SCRIPT_14_48_BYTES  16
#define AREA081_SCRIPT_14_49_BYTES  36
#define AREA081_SCRIPT_14_50_BYTES  16
#define AREA081_SCRIPT_14_51_BYTES  16
#define AREA081_SCRIPTS_14_COUNT    52
#define AREA081_STEPS_COUNT         2
#define AREA081_SETUP_CHAIN_0_BYTES 12
#define AREA081_SETUP_LISTS_COUNT   1
#define AREA081_AREA_SCRIPTS_COUNT  4

/* area081's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static void Area_AnswerPickScript(void) {
    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 2;
            break;
    }
}

/* func_801F2C44 */
MATCH static void Area_AnswerPickMessageScript(void) {
    g_UIMessageState.request = g_AreaAnswerScriptMessages[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 3;
            break;
        case 1:
            g_ScriptVars[0] = 4;
            break;
    }
}

/* func_801F2C94 */
MATCH static void Area_SpawnEffectAtActor(void) {
    SpawnedActor* slot;
    u8            index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x27;
        slot->pos.x.fixed  = SELF(Actor)->pos.x.fixed;
        slot->pos.y.fixed  = SELF(Actor)->pos.y.fixed;
    }
}

/* func_801F2D14 */
MATCH static void Area_ContestSubCameraOffsetY15(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY - 0xF;
}

/* func_801F2D3C */
MATCH static void Area_ContestAddCameraOffsetY15(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY + 0xF;
}

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

u8 g_AreaExits[AREA081_EXITS_BYTES] = {49,  7,  81, 0, 0, 208, 128, 15, 1,  2, 7, 0,   56,  7,  79, 0, 0, 159,
                                       128, 18, 1,  2, 3, 0,   94,  7,  81, 0, 0, 188, 128, 15, 1,  2, 3, 0,
                                       94,  15, 79, 0, 0, 132, 128, 29, 1,  2, 3, 0,   187, 15, 81, 0, 0, 93,
                                       128, 7,  1,  2, 7, 0,   209, 15, 81, 0, 0, 50,  128, 7,  1,  2, 3, 0};

u8 g_AreaUnk2C[AREA081_UNK_2_C_BYTES] = {50, 2, 135, 2, 1,  128, 0,   0, 50, 11, 135, 2, 1, 128, 0, 0,
                                         88, 6, 135, 2, 73, 1,   255, 0, 88, 8,  135, 2, 1, 128, 0, 0};

u8 g_AreaSetupStream[AREA081_SETUP_STREAM_BYTES] = {
    244, 8,   246, 2,   241, 2,   59,  3,   1,   53,  0,   3,   3,   0,   50,  5,   7,   4,   2,   0,   64,  0,   160,
    16,  16,  1,   57,  0,   3,   3,   0,   52,  0,   8,   6,   0,   0,   72,  0,   21,  16,  1,   58,  0,   3,   3,
    0,   51,  0,   10,  6,   0,   0,   88,  0,   22,  0,   1,   63,  0,   3,   3,   0,   53,  5,   6,   4,   2,   0,
    72,  0,   23,  1,   16,  0,   235, 0,   3,   3,   0,   51,  0,   2,   6,   0,   0,   88,  0,   24,  253, 241, 2,
    60,  241, 2,   40,  0,   0,   235, 0,   3,   3,   0,   50,  5,   7,   4,   2,   0,   72,  128, 0,   5,   253, 241,
    2,   41,  1,   1,   35,  0,   1,   1,   0,   55,  5,   7,   4,   2,   0,   73,  255, 255, 6,   0,   0,   246, 0,
    1,   1,   0,   54,  0,   7,   4,   2,   0,   73,  255, 255, 7,   0,   0,   246, 0,   1,   1,   0,   54,  0,   8,
    4,   2,   0,   73,  255, 255, 8,   253, 254, 254, 253, 241, 2,   61,  19,  1,   53,  0,   3,   3,   0,   50,  5,
    7,   6,   0,   0,   64,  0,   176, 241, 2,   43,  7,   0,   68,  0,   1,   1,   0,   56,  5,   7,   4,   2,   0,
    65,  255, 255, 17,  253, 254, 253, 19,  1,   53,  0,   3,   3,   0,   50,  5,   7,   6,   0,   0,   64,  0,   231,
    254, 254, 254, 248, 246, 4,   241, 2,   59,  16,  1,   59,  0,   3,   3,   0,   89,  0,   5,   6,   0,   0,   72,
    0,   25,  16,  1,   60,  0,   3,   3,   0,   89,  0,   7,   6,   0,   0,   72,  0,   26,  16,  1,   61,  0,   3,
    3,   0,   89,  0,   9,   6,   0,   0,   72,  0,   27,  16,  0,   235, 0,   3,   3,   5,   93,  5,   7,   6,   0,
    0,   72,  0,   28,  253, 241, 2,   42,  17,  1,   35,  0,   1,   1,   0,   92,  0,   7,   6,   0,   0,   72,  0,
    217, 17,  0,   246, 0,   1,   1,   0,   90,  0,   6,   6,   0,   0,   72,  0,   218, 17,  0,   246, 0,   1,   1,
    0,   90,  0,   8,   6,   0,   0,   72,  0,   219, 23,  1,   53,  0,   1,   1,   5,   93,  5,   7,   6,   0,   0,
    64,  0,   47,  16,  0,   235, 0,   1,   1,   0,   88,  0,   13,  6,   0,   0,   72,  0,   48,  253, 241, 2,   60,
    1,   1,   35,  0,   1,   1,   0,   92,  0,   7,   4,   2,   0,   72,  255, 255, 9,   1,   0,   246, 0,   1,   1,
    0,   90,  0,   6,   4,   2,   0,   72,  255, 255, 10,  1,   0,   246, 0,   1,   1,   0,   90,  0,   8,   4,   2,
    0,   72,  255, 255, 11,  253, 241, 2,   61,  7,   1,   35,  0,   3,   3,   0,   91,  5,   5,   4,   2,   0,   72,
    0,   171, 0,   0,   0,   247, 0,   3,   3,   0,   91,  0,   7,   4,   2,   0,   72,  0,   172, 4,   17,  0,   243,
    0,   3,   3,   0,   90,  0,   7,   6,   0,   0,   72,  0,   173, 16,  0,   235, 0,   3,   3,   0,   88,  0,   13,
    6,   0,   0,   72,  0,   174, 23,  1,   53,  0,   3,   3,   5,   93,  5,   7,   6,   0,   0,   64,  0,   175, 253,
    17,  1,   53,  0,   3,   3,   0,   93,  0,   8,   6,   0,   0,   64,  0,   232, 16,  0,   235, 0,   3,   3,   0,
    93,  0,   7,   6,   0,   0,   88,  0,   233, 254, 254, 254, 254, 248, 246, 9,   241, 2,   60,  0,   0,   235, 0,
    3,   3,   0,   198, 0,   10,  4,   2,   0,   88,  255, 255, 12,  112, 1,   35,  3,   3,   0,   191, 0,   14,  4,
    2,   0,   73,  255, 255, 13,  0,   112, 0,   7,   3,   3,   0,   194, 0,   12,  4,   2,   0,   73,  255, 255, 14,
    1,   112, 0,   7,   3,   3,   0,   194, 0,   16,  4,   2,   0,   73,  255, 255, 15,  2,   253, 254, 248, 245, 255};

u8 g_AreaScript0[AREA081_SCRIPT_0_BYTES] = {244, 4, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript1[AREA081_SCRIPT_1_BYTES] = {244, 4, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript2[AREA081_SCRIPT_2_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript3[AREA081_SCRIPT_3_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript4[AREA081_SCRIPT_4_BYTES] = {10, 0, 80, 4, 14, 10, 64, 1, 64, 0, 10, 1, 157, 4, 32, 159, 11, 0, 0, 0};

u8 g_AreaScript5[AREA081_SCRIPT_5_BYTES] = {160, 0, 161, 5, 14, 1, 0, 0, 253, 160, 6, 230};

u8 g_AreaScript6[AREA081_SCRIPT_6_BYTES] = {161, 3,   177, 3,  235, 130, 227, 86, 95,  85,  162, 161, 9,   14, 2, 0,
                                            0,   253, 227, 91, 95,  95,  95,  14, 3,   0,   0,   253, 162, 14, 1, 0,
                                            0,   253, 161, 13, 14,  2,   0,   0,  253, 227, 95,  162, 255, 0,  0, 0};

u8 g_AreaScript7[AREA081_SCRIPT_7_BYTES] = {161, 10, 235, 192, 0,   0,   0,  1,  193, 31, 0, 0,   95, 194, 31,  0,
                                            0,   95, 227, 92,  162, 161, 11, 14, 2,   0,  1, 227, 93, 162, 255, 0};

u8 g_AreaScript8[AREA081_SCRIPT_8_BYTES] = {161, 10,  235, 192, 0, 0,   0,  2,  193, 31, 0, 0,
                                            95,  194, 31,  0,   0, 161, 11, 14, 2,   0,  1, 255};

u8 g_AreaScript9[AREA081_SCRIPT_9_BYTES] = {14, 2, 0,   0,   253, 95, 95, 95, 227, 208, 178, 4,   14, 3,
                                            0,  0, 253, 222, 0,   95, 95, 95, 95,  160, 16,  255, 0,  0};

u8 g_AreaScript10[AREA081_SCRIPT_10_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript11[AREA081_SCRIPT_11_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript12[AREA081_SCRIPT_12_BYTES] = {
    161, 1,   147, 0,   48, 159, 14, 5,   0,   0,   253, 14,  3, 0,   0,   253, 14,  1, 0,   0, 253, 227,
    209, 95,  146, 0,   46, 159, 95, 178, 5,   222, 1,   222, 2, 2,   252, 55,  222, 3, 178, 6, 160, 3,
    227, 222, 162, 161, 5,  147, 0,  54,  159, 14,  0,   1,   1, 227, 211, 95,  160, 6, 255, 0};

u8 g_AreaScript13[AREA081_SCRIPT_13_BYTES] = {161, 4,   178, 7,   178, 10, 235, 130, 95, 85,  227, 210, 95, 162,
                                              161, 10,  223, 95,  95,  14, 4,   0,   1,  227, 212, 232, 1,  41,
                                              95,  41,  95,  162, 161, 13, 14,  5,   0,  0,   253, 14,  6,  0,
                                              0,   253, 178, 10,  95,  95, 95,  95,  95, 162, 255, 0,   0,  0};

u8 g_AreaScript14[AREA081_SCRIPT_14_BYTES] = {161, 4, 235, 192, 0, 0,  0, 1,   193, 0,
                                              31,  0, 88,  194, 0, 31, 0, 205, 255, 0};

u8 g_AreaScript15[AREA081_SCRIPT_15_BYTES] = {161, 4, 235, 192, 0, 0,  0, 2,   193, 0,
                                              31,  0, 88,  194, 0, 31, 0, 205, 255, 0};

u8 g_AreaScript16[AREA081_SCRIPT_16_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript17[AREA081_SCRIPT_17_BYTES] = {161, 15, 235, 177, 3,   74, 227, 98,  162, 161, 17,  227, 100, 95, 95,
                                              95,  95, 95,  227, 101, 42, 56,  227, 102, 162, 161, 19,  178, 2,  14,
                                              7,   1,  0,   253, 228, 40, 95,  177, 3,   235, 162, 230, 0,   0};

u8* g_AreaScripts[AREA081_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,
    g_AreaScript6,  g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11,
    g_AreaScript12, g_AreaScript13, g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17};

u8 g_AreaScript14_0[AREA081_SCRIPT_14_0_BYTES] = {3, 0, 1, 6, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA081_SCRIPT_14_1_BYTES] = {3, 0, 1, 5, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA081_SCRIPT_14_2_BYTES] = {3, 0, 1, 6, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA081_SCRIPT_14_3_BYTES] = {3, 0, 1, 5, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA081_SCRIPT_14_4_BYTES] = {131, 12, 13, 14};

u8 g_AreaScript14_5[AREA081_SCRIPT_14_5_BYTES] = {3, 0, 1, 6, 15, 16, 17, 0};

u8 g_AreaScript14_6[AREA081_SCRIPT_14_6_BYTES] = {3, 0, 1, 5, 18, 19, 20, 0};

u8 g_AreaScript14_7[AREA081_SCRIPT_14_7_BYTES] = {3, 0, 1, 6, 21, 22, 23, 0};

u8 g_AreaScript14_8[AREA081_SCRIPT_14_8_BYTES] = {3, 0, 1, 5, 24, 25, 26, 0};

u8 g_AreaScript14_9[AREA081_SCRIPT_14_9_BYTES] = {3, 0, 1, 6, 27, 28, 29, 0};

u8 g_AreaScript14_10[AREA081_SCRIPT_14_10_BYTES] = {3, 0, 1, 5, 30, 31, 32, 0};

u8 g_AreaScript14_11[AREA081_SCRIPT_14_11_BYTES] = {3, 0, 1, 6, 33, 34, 35, 0};

u8 g_AreaScript14_12[AREA081_SCRIPT_14_12_BYTES] = {3, 0, 1, 5, 36, 37, 38, 0};

u8 g_AreaScript14_13[AREA081_SCRIPT_14_13_BYTES] = {
    13,  50,  0,   4,   0,   56,  14,  33,  0,  0,   95, 95,  95,  227, 85,  162, 14,  5,   0,
    0,   146, 0,   28,  159, 161, 2,   228, 48, 161, 4,  145, 0,   28,  159, 227, 87,  162, 95,
    95,  95,  227, 88,  162, 95,  227, 89,  95, 228, 48, 56,  162, 161, 8,   48,  227, 90,  95,
    162, 161, 12,  147, 0,   32,  159, 161, 14, 147, 0,  32,  159, 161, 99,  239, 0,   0,   0};

u8 g_AreaScript14_14[AREA081_SCRIPT_14_14_BYTES] = {
    13, 50,  0, 6,  0,   24,  161, 1,  146, 0,   28,  159, 161, 2,  32,  40,  95,  95, 162, 161,
    4,  145, 0, 28, 159, 161, 7,   32, 24,  95,  95,  162, 32,  40, 161, 12,  147, 0,  32,  159,
    14, 91,  0, 0,  253, 227, 94,  95, 95,  162, 161, 14,  147, 0,  32,  159, 161, 99, 239, 0};

u8 g_AreaScript14_15[AREA081_SCRIPT_14_15_BYTES] = {
    13,  53, 0,   9, 0,  40,  14,  23, 0,   0, 161, 1,   14,  3,  0,   0, 146, 0,   20, 159, 95,  95, 84,  162, 228, 32,
    161, 4,  145, 0, 20, 159, 161, 12, 147, 0, 20,  159, 161, 14, 147, 0, 20,  159, 95, 95,  160, 15, 161, 99,  239, 0};

u8 g_AreaScript14_16[AREA081_SCRIPT_14_16_BYTES] = {
    13,  50,  0,   4,   0,   56,  14,  33,  0,  0,   95, 95,  95,  227, 85,  162, 14,  5,   0,
    0,   146, 0,   28,  159, 161, 2,   228, 48, 161, 4,  145, 0,   28,  159, 227, 87,  162, 95,
    95,  95,  227, 88,  162, 95,  227, 89,  95, 228, 48, 56,  162, 161, 8,   48,  227, 90,  95,
    162, 161, 12,  147, 0,   32,  159, 161, 14, 147, 0,  32,  159, 161, 99,  239, 0,   0,   0};

u8 g_AreaScript14_17[AREA081_SCRIPT_14_17_BYTES] = {13, 50,  0,  6,   0,   24, 161, 1, 146, 0,   28,  159, 161, 2,  32,
                                                    40, 95,  95, 162, 161, 4,  145, 0, 28,  159, 161, 7,   32,  24, 95,
                                                    95, 162, 32, 40,  161, 12, 147, 0, 32,  159, 14,  91,  0,   0,  227,
                                                    94, 95,  95, 162, 161, 14, 147, 0, 32,  159, 161, 99,  239, 0,  0};

u8 g_AreaScript14_18[AREA081_SCRIPT_14_18_BYTES] = {
    13,  53, 0,   9, 0,  56,  14,  89, 0,   1, 161, 1,   14,  3,  0,   0, 146, 0,   40, 159, 95,  95, 84,  162, 228, 32,
    161, 4,  145, 0, 40, 159, 161, 12, 147, 0, 44,  159, 161, 14, 147, 0, 44,  159, 95, 95,  160, 15, 161, 99,  239, 0};

u8 g_AreaScript14_19[AREA081_SCRIPT_14_19_BYTES] = {13,  52, 0,  8,   0,   40,  14,  31, 0,  0,   95,
                                                    95,  95, 95, 178, 3,   227, 96,  95, 95, 160, 16,
                                                    147, 0,  32, 159, 161, 99,  239, 0,  0,  0};

u8 g_AreaScript14_20[AREA081_SCRIPT_14_20_BYTES] = {13, 54, 0, 9, 0, 72, 14, 35, 0, 0, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_21[AREA081_SCRIPT_14_21_BYTES] = {13,  54, 0,  7,   0,  72, 14,  35, 0,   0,  161, 16,
                                                    147, 0,  20, 159, 95, 95, 160, 17, 161, 99, 239, 0};

u8 g_AreaScript14_22[AREA081_SCRIPT_14_22_BYTES] = {13,  52, 0,  8,   0,   40,  14,  31, 0,  0,   95,
                                                    95,  95, 95, 178, 3,   227, 96,  95, 95, 160, 16,
                                                    147, 0,  32, 159, 161, 99,  239, 0,  0,  0};

u8 g_AreaScript14_23[AREA081_SCRIPT_14_23_BYTES] = {13, 54, 0, 9, 0, 72, 14, 35, 0, 0, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_24[AREA081_SCRIPT_14_24_BYTES] = {13,  54, 0,  7,   0,  72, 14,  35, 0,   0,  161, 16,
                                                    147, 0,  44, 159, 95, 95, 160, 17, 161, 99, 239, 0};

u8 g_AreaScript14_25[AREA081_SCRIPT_14_25_BYTES] = {13, 0, 0, 0, 0, 40, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_26[AREA081_SCRIPT_14_26_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_27[AREA081_SCRIPT_14_27_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_28[AREA081_SCRIPT_14_28_BYTES] = {95, 95, 95, 95, 95, 95, 95, 160, 1, 161, 99, 239};

u8 g_AreaScript14_29[AREA081_SCRIPT_14_29_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_30[AREA081_SCRIPT_14_30_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_31[AREA081_SCRIPT_14_31_BYTES] = {95, 95, 95, 95, 95, 95, 95, 160, 1, 161, 99, 239};

u8 g_AreaScript14_32[AREA081_SCRIPT_14_32_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_33[AREA081_SCRIPT_14_33_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_34[AREA081_SCRIPT_14_34_BYTES] = {161, 11, 16, 24, 32, 227, 213, 160, 12, 14, 30, 0, 0, 161, 99, 239};

u8 g_AreaScript14_35[AREA081_SCRIPT_14_35_BYTES] = {161, 11, 16, 24, 32, 161, 12, 14, 30, 0, 0, 161, 99, 239, 0, 0};

u8 g_AreaScript14_36[AREA081_SCRIPT_14_36_BYTES] = {161, 11, 16,  24, 32,  161, 12,  14, 30, 0,
                                                    0,   95, 160, 13, 161, 99,  239, 0,  0,  0};

u8 g_AreaScript14_37[AREA081_SCRIPT_14_37_BYTES] = {161, 11, 16, 24, 32, 227, 213, 160, 12, 14, 30, 0, 0, 161, 99, 239};

u8 g_AreaScript14_38[AREA081_SCRIPT_14_38_BYTES] = {161, 11, 16, 24, 32, 161, 12, 14, 30, 0, 0, 161, 99, 239, 0, 0};

u8 g_AreaScript14_39[AREA081_SCRIPT_14_39_BYTES] = {161, 11, 16,  24, 32,  161, 12,  14, 30, 0,
                                                    0,   95, 160, 13, 161, 99,  239, 0,  0,  0};

u8 g_AreaScript14_40[AREA081_SCRIPT_14_40_BYTES] = {13, 52,  0,  7,  0,   40,  14, 31,  0,   0,  95,
                                                    95, 95,  95, 95, 227, 97,  95, 95,  160, 15, 161,
                                                    18, 145, 0,  28, 159, 161, 99, 239, 0,   0};

u8 g_AreaScript14_41[AREA081_SCRIPT_14_41_BYTES] = {
    13, 52,  0, 11, 0,   56,  14, 33, 0,  0, 161, 16,  228, 64, 72, 14, 35,  0,  0,   227, 99,  95, 162, 161,
    18, 145, 0, 28, 159, 161, 20, 14, 99, 0, 1,   227, 135, 95, 95, 95, 160, 21, 161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_42[AREA081_SCRIPT_14_42_BYTES] = {13,  54, 0,  10,  0,  72,  14,  35, 0,   0, 161, 18,
                                                    145, 0,  20, 159, 88, 162, 161, 99, 239, 0, 0,   0};

u8 g_AreaScript14_43[AREA081_SCRIPT_14_43_BYTES] = {13, 52,  0,  7,  0,   40,  14, 31,  0,   0,  95,
                                                    95, 95,  95, 95, 227, 97,  95, 95,  160, 15, 161,
                                                    18, 145, 0,  28, 159, 161, 99, 239, 0,   0};

u8 g_AreaScript14_44[AREA081_SCRIPT_14_44_BYTES] = {
    13, 52,  0, 11, 0,   56,  14, 33, 0,  0, 161, 16,  228, 64, 72, 14, 35,  0,  0,   227, 99,  95, 162, 161,
    18, 145, 0, 28, 159, 161, 20, 14, 99, 0, 1,   227, 135, 95, 95, 95, 160, 21, 161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_45[AREA081_SCRIPT_14_45_BYTES] = {13,  54, 0,  10,  0,  72,  14,  35, 0,   0, 161, 18,
                                                    145, 0,  40, 159, 88, 162, 161, 99, 239, 0, 0,   0};

u8 g_AreaScript14_46[AREA081_SCRIPT_14_46_BYTES] = {13, 52, 0,  7,  0,   40, 14,  31,  0,   0,   160, 0,
                                                    95, 95, 95, 95, 95,  95, 147, 206, 68,  159, 227, 103,
                                                    95, 95, 95, 95, 160, 1,  161, 1,   239, 0,   0,   0};

u8 g_AreaScript14_47[AREA081_SCRIPT_14_47_BYTES] = {13, 52, 0, 11, 0, 72, 14, 99, 0, 1, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_48[AREA081_SCRIPT_14_48_BYTES] = {13, 54, 0, 10, 0, 40, 14, 31, 0, 0, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_49[AREA081_SCRIPT_14_49_BYTES] = {13, 52, 0,  7,  0,   40, 14,  31,  0,   0,   160, 0,
                                                    95, 95, 95, 95, 95,  95, 147, 206, 52,  159, 227, 103,
                                                    95, 95, 95, 95, 160, 1,  161, 1,   239, 0,   0,   0};

u8 g_AreaScript14_50[AREA081_SCRIPT_14_50_BYTES] = {13, 52, 0, 11, 0, 72, 14, 99, 0, 1, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_51[AREA081_SCRIPT_14_51_BYTES] = {13, 54, 0, 10, 0, 40, 14, 31, 0, 0, 161, 1, 239, 0, 0, 0};

u8* g_AreaScripts14[AREA081_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41,
    g_AreaScript14_42, g_AreaScript14_43, g_AreaScript14_44, g_AreaScript14_45, g_AreaScript14_46, g_AreaScript14_47,
    g_AreaScript14_48, g_AreaScript14_49, g_AreaScript14_50, g_AreaScript14_51};

Callback g_AreaSteps[AREA081_STEPS_COUNT] = {Area_AnswerPickScript, Area_AnswerPickMessageScript};

u8 g_AreaSetupChain0[AREA081_SETUP_CHAIN_0_BYTES] = {208, 0, 0, 31, 208, 8, 128, 6, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA081_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

Callback g_AreaAreaScripts[AREA081_AREA_SCRIPTS_COUNT] = {Area_SpawnEffectAtActor, Area_ContestSubCameraOffsetY15,
                                                          Area_ContestAddCameraOffsetY15, Area_ResetCameraOffsetY};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[13],
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       5,
                       3,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F37FC */
u16 g_AreaAnswerScriptMessages[AREA081_ANSWER_SCRIPT_MESSAGES_COUNT] = {50, 33};
