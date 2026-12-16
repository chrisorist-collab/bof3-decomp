/* area078: one source file; the bytes show no boundary inside this image. */
#include "area078_13.h"

#define AREA078_EXITS_BYTES           168
#define AREA078_SETUP_STREAM_BYTES    1288
#define AREA078_SCRIPT_0_BYTES        16
#define AREA078_SCRIPT_1_BYTES        296
#define AREA078_SCRIPT_2_BYTES        144
#define AREA078_SCRIPT_3_BYTES        4
#define AREA078_SCRIPT_4_BYTES        4
#define AREA078_SCRIPT_8_BYTES        4
#define AREA078_SCRIPT_7_BYTES        4
#define AREA078_SCRIPT_9_BYTES        4
#define AREA078_SCRIPT_5_BYTES        20
#define AREA078_SCRIPT_6_BYTES        52
#define AREA078_SCRIPT_10_BYTES       48
#define AREA078_SCRIPT_11_BYTES       4
#define AREA078_SCRIPT_12_BYTES       56
#define AREA078_SCRIPT_13_BYTES       60
#define AREA078_SCRIPT_14_BYTES       4
#define AREA078_SCRIPT_15_BYTES       8
#define AREA078_SCRIPT_16_BYTES       8
#define AREA078_SCRIPT_17_BYTES       20
#define AREA078_SCRIPT_18_BYTES       64
#define AREA078_SCRIPT_19_BYTES       52
#define AREA078_SCRIPT_20_BYTES       44
#define AREA078_SCRIPTS_COUNT         21
#define AREA078_SCRIPT_14_0_BYTES     8
#define AREA078_SCRIPT_14_1_BYTES     8
#define AREA078_SCRIPT_14_2_BYTES     8
#define AREA078_SCRIPT_14_3_BYTES     8
#define AREA078_SCRIPT_14_4_BYTES     8
#define AREA078_SCRIPT_14_5_BYTES     8
#define AREA078_SCRIPT_14_6_BYTES     8
#define AREA078_SCRIPT_14_7_BYTES     8
#define AREA078_SCRIPT_14_8_BYTES     4
#define AREA078_SCRIPT_14_9_BYTES     8
#define AREA078_SCRIPT_14_10_BYTES    8
#define AREA078_SCRIPT_14_11_BYTES    8
#define AREA078_SCRIPT_14_12_BYTES    8
#define AREA078_SCRIPT_14_13_BYTES    8
#define AREA078_SCRIPT_14_14_BYTES    8
#define AREA078_SCRIPT_14_15_BYTES    8
#define AREA078_SCRIPT_14_16_BYTES    8
#define AREA078_SCRIPT_14_17_BYTES    32
#define AREA078_SCRIPT_14_18_BYTES    32
#define AREA078_SCRIPT_14_19_BYTES    72
#define AREA078_SCRIPT_14_20_BYTES    32
#define AREA078_SCRIPT_14_21_BYTES    32
#define AREA078_SCRIPT_14_22_BYTES    72
#define AREA078_SCRIPT_14_23_BYTES    32
#define AREA078_SCRIPT_14_24_BYTES    68
#define AREA078_SCRIPT_14_25_BYTES    32
#define AREA078_SCRIPT_14_26_BYTES    24
#define AREA078_SCRIPT_14_27_BYTES    12
#define AREA078_SCRIPT_14_28_BYTES    12
#define AREA078_SCRIPT_14_29_BYTES    24
#define AREA078_SCRIPT_14_30_BYTES    12
#define AREA078_SCRIPT_14_31_BYTES    12
#define AREA078_SCRIPT_14_32_BYTES    4
#define AREA078_SCRIPT_14_33_BYTES    4
#define AREA078_SCRIPT_14_34_BYTES    4
#define AREA078_SCRIPT_14_35_BYTES    24
#define AREA078_SCRIPT_14_36_BYTES    44
#define AREA078_SCRIPT_14_37_BYTES    28
#define AREA078_SCRIPT_14_38_BYTES    24
#define AREA078_SCRIPT_14_39_BYTES    44
#define AREA078_SCRIPT_14_40_BYTES    28
#define AREA078_SCRIPT_14_41_BYTES    12
#define AREA078_SCRIPT_14_42_BYTES    12
#define AREA078_SCRIPT_14_43_BYTES    12
#define AREA078_SCRIPT_14_44_BYTES    36
#define AREA078_SCRIPT_14_45_BYTES    12
#define AREA078_SCRIPT_14_46_BYTES    12
#define AREA078_SCRIPT_14_47_BYTES    36
#define AREA078_SCRIPT_14_48_BYTES    12
#define AREA078_SCRIPT_14_49_BYTES    12
#define AREA078_SCRIPT_14_50_BYTES    32
#define AREA078_SCRIPT_14_51_BYTES    20
#define AREA078_SCRIPT_14_52_BYTES    20
#define AREA078_SCRIPT_14_53_BYTES    32
#define AREA078_SCRIPT_14_54_BYTES    20
#define AREA078_SCRIPT_14_55_BYTES    20
#define AREA078_SCRIPT_14_56_BYTES    40
#define AREA078_SCRIPT_14_57_BYTES    36
#define AREA078_SCRIPT_14_58_BYTES    12
#define AREA078_SCRIPT_14_59_BYTES    40
#define AREA078_SCRIPT_14_60_BYTES    36
#define AREA078_SCRIPT_14_61_BYTES    12
#define AREA078_SCRIPT_14_62_BYTES    24
#define AREA078_SCRIPT_14_63_BYTES    16
#define AREA078_SCRIPT_14_64_BYTES    16
#define AREA078_SCRIPT_14_65_BYTES    24
#define AREA078_SCRIPT_14_66_BYTES    16
#define AREA078_SCRIPT_14_67_BYTES    16
#define AREA078_SCRIPTS_14_COUNT      68
#define AREA078_CAMERA_SCRIPT_0_BYTES 4
#define AREA078_CAMERA_SCRIPTS_COUNT  1
#define AREA078_SETUP_CHAIN_0_BYTES   32
#define AREA078_SETUP_CHAIN_1_BYTES   32
#define AREA078_SETUP_CHAIN_2_BYTES   32
#define AREA078_SETUP_CHAIN_3_BYTES   32
#define AREA078_SETUP_CHAIN_4_BYTES   16
#define AREA078_SETUP_CHAIN_5_BYTES   32
#define AREA078_SETUP_CHAIN_6_BYTES   32
#define AREA078_SETUP_CHAIN_7_BYTES   32
#define AREA078_SETUP_CHAIN_8_BYTES   12
#define AREA078_SETUP_CHAIN_9_BYTES   12
#define AREA078_SETUP_CHAIN_10_BYTES  32
#define AREA078_SETUP_CHAIN_11_BYTES  32
#define AREA078_SETUP_CHAIN_12_BYTES  32
#define AREA078_SETUP_CHAIN_13_BYTES  32
#define AREA078_SETUP_CHAIN_14_BYTES  32
#define AREA078_SETUP_CHAIN_15_BYTES  32
#define AREA078_SETUP_CHAIN_16_BYTES  32
#define AREA078_SETUP_CHAIN_17_BYTES  32
#define AREA078_SETUP_CHAIN_18_BYTES  16
#define AREA078_SETUP_LISTS_COUNT     19
#define AREA078_STEPS_COUNT           9

/* area078's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH void Area_AnswerContestBracket(void) {
    s32 bit;

    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            bit = 0x16;
            break;
        case 1:
            bit = 0x17;
            break;
        default:
            return;
    }
    g_ScriptVars[0] = 0x1E;
    SYS_SetFlag(g_SceneFlags, bit);
}

/* func_801F2C68 */
MATCH static void Area_DoNothing(void) {
}

/* func_801F2C70 */
MATCH static void Area_DoNothing2(void) {
}

/* func_801F2C78 */
MATCH static void Area_AnswerSetChoiceResult(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(0x2B, 0x2C);
}

/* func_801F2CB8 */
MATCH static void Area_AnswerContestChoiceAlt(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(0x2B, 0x2C);
}

/* func_801F2CF8 */
MATCH static void Area_AnswerContestResult(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(0xA, 2);
}

/* func_801F2D38 */
MATCH static void Area_AnswerContestResultAlt(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(0xA, 2);
}

/* func_801F2D78 */
MATCH void Area_AnswerContestEnter(void) {
    s8 choice;

    choice                   = g_UIMessageChoice;
    g_UIMessageState.request = g_AreaContestOuterChoiceMessages[choice];
    switch (choice) {
        case 0:
            Game_SetScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScriptVars[1]          = 0;
            g_ScriptVars[2]          = 0;
            g_ScriptVars[3]          = 0;
            g_ScenarioState.sub_step = 0;
            g_ScenarioState.timer    = 0;
            g_ScenarioState.step     = 14;
            break;
        case 1:
            g_ScriptVars[0] = 0;
            break;
    }
}

#include "overlays/area/shared/Area_ActorSpawn.inc.c"

u8 g_AreaExits[AREA078_EXITS_BYTES] = {
    1,  170, 78, 0, 0,   40,  128, 12,  1, 4, 7, 0, 41, 11,  78, 0, 0,   2,   128, 171, 1, 4, 3, 0,
    8,  154, 78, 0, 0,   40,  128, 47,  1, 4, 7, 0, 41, 46,  78, 0, 0,   9,   128, 155, 1, 4, 3, 0,
    1,  137, 78, 0, 0,   40,  128, 83,  1, 4, 7, 0, 41, 82,  78, 0, 0,   2,   128, 138, 1, 4, 3, 0,
    5,  176, 79, 0, 0,   112, 128, 31,  1, 2, 7, 0, 7,  131, 79, 0, 128, 165, 0,   13,  0, 2, 1, 0,
    10, 150, 79, 0, 128, 64,  0,   29,  0, 2, 5, 0, 27, 154, 78, 0, 0,   31,  128, 127, 1, 4, 3, 0,
    30, 126, 78, 0, 0,   26,  128, 155, 1, 4, 7, 0, 41, 173, 78, 0, 0,   31,  128, 113, 1, 2, 3, 0,
    30, 113, 78, 0, 0,   40,  128, 173, 1, 2, 7, 0, 41, 126, 50, 0, 0,   8,   128, 38,  1, 4, 3, 0};

u8 g_AreaSetupStream[AREA078_SETUP_STREAM_BYTES] = {
    244, 8,   246, 0,   241, 2,   61,  16,  0,   151, 0,   1,   1,   0,   12,  0,   160, 6,   0,   0,   72,  0,   160,
    17,  0,   18,  0,   1,   1,   0,   12,  0,   162, 6,   0,   0,   64,  0,   161, 23,  0,   2,   0,   3,   3,   0,
    14,  0,   161, 3,   2,   1,   64,  128, 2,   16,  0,   224, 0,   1,   1,   0,   14,  0,   163, 6,   0,   0,   72,
    128, 3,   16,  0,   229, 0,   1,   1,   0,   11,  0,   160, 6,   0,   0,   88,  128, 4,   16,  0,   232, 0,   1,
    1,   0,   11,  0,   167, 6,   0,   0,   8,   128, 5,   16,  0,   231, 0,   1,   1,   0,   13,  0,   167, 6,   0,
    0,   72,  128, 6,   16,  0,   233, 0,   1,   1,   0,   9,   0,   164, 6,   0,   0,   72,  128, 7,   16,  0,   151,
    0,   1,   1,   0,   3,   0,   136, 6,   0,   0,   72,  0,   204, 21,  0,   2,   0,   1,   1,   0,   32,  0,   123,
    6,   0,   0,   0,   128, 17,  16,  0,   233, 0,   1,   1,   0,   34,  5,   127, 6,   0,   0,   72,  0,   206, 16,
    0,   223, 0,   1,   1,   0,   35,  0,   122, 6,   0,   0,   72,  0,   207, 16,  0,   222, 0,   1,   1,   0,   35,
    0,   119, 6,   0,   0,   88,  0,   208, 253, 19,  1,   53,  0,   1,   1,   0,   3,   0,   136, 6,   0,   0,   0,
    0,   64,  16,  0,   229, 0,   1,   1,   0,   11,  0,   160, 6,   0,   0,   72,  0,   65,  16,  0,   233, 0,   1,
    1,   0,   9,   0,   164, 6,   0,   0,   72,  0,   66,  21,  0,   2,   0,   1,   1,   0,   32,  0,   123, 6,   0,
    0,   0,   0,   67,  16,  0,   233, 0,   1,   1,   0,   34,  5,   127, 6,   0,   0,   72,  0,   68,  16,  0,   223,
    0,   1,   1,   0,   35,  0,   122, 6,   0,   0,   72,  0,   69,  16,  0,   222, 0,   1,   1,   0,   35,  0,   119,
    6,   0,   0,   88,  0,   70,  254, 241, 2,   26,  21,  1,   53,  0,   3,   3,   5,   9,   0,   139, 6,   0,   0,
    64,  0,   166, 17,  1,   53,  0,   3,   3,   5,   11,  0,   146, 6,   0,   0,   64,  0,   193, 19,  1,   53,  0,
    3,   3,   5,   9,   5,   171, 6,   0,   0,   64,  0,   194, 253, 241, 2,   59,  21,  1,   53,  0,   3,   3,   5,
    9,   0,   139, 6,   0,   0,   64,  0,   195, 17,  1,   53,  0,   3,   3,   5,   11,  0,   146, 6,   0,   0,   64,
    0,   196, 253, 241, 2,   60,  17,  1,   53,  0,   3,   3,   5,   11,  0,   146, 6,   0,   0,   64,  0,   197, 19,
    1,   53,  0,   3,   3,   5,   9,   5,   171, 6,   0,   0,   64,  0,   198, 253, 241, 2,   61,  21,  1,   53,  0,
    3,   3,   5,   9,   0,   139, 6,   0,   0,   64,  0,   200, 19,  1,   53,  0,   3,   3,   5,   9,   5,   171, 6,
    0,   0,   64,  0,   199, 253, 254, 254, 254, 254, 241, 2,   49,  253, 241, 2,   50,  0,   0,   168, 0,   1,   1,
    5,   37,  0,   114, 4,   2,   0,   8,   255, 255, 20,  253, 254, 254, 248, 246, 3,   241, 2,   61,  16,  0,   229,
    0,   3,   3,   0,   33,  0,   87,  6,   0,   0,   88,  0,   165, 16,  0,   234, 0,   3,   3,   0,   32,  0,   77,
    6,   0,   0,   72,  0,   201, 16,  0,   232, 0,   3,   3,   0,   6,   0,   84,  6,   0,   0,   88,  128, 15,  16,
    0,   231, 0,   3,   3,   0,   6,   0,   85,  6,   0,   0,   88,  128, 16,  253, 16,  0,   234, 0,   3,   3,   0,
    32,  0,   77,  6,   0,   0,   72,  0,   71,  254, 248, 246, 4,   241, 2,   61,  16,  0,   151, 0,   1,   1,   0,
    13,  0,   38,  6,   0,   0,   88,  0,   164, 16,  0,   234, 0,   1,   1,   0,   33,  0,   49,  6,   0,   0,   72,
    0,   153, 16,  0,   234, 0,   1,   1,   0,   33,  0,   46,  6,   0,   0,   72,  0,   154, 19,  0,   5,   0,   1,
    1,   0,   32,  0,   56,  6,   0,   0,   64,  128, 13,  23,  0,   35,  0,   3,   3,   0,   5,   0,   50,  3,   2,
    1,   64,  128, 14,  253, 16,  0,   234, 0,   1,   1,   0,   33,  0,   46,  6,   0,   0,   72,  0,   72,  19,  1,
    53,  0,   3,   3,   0,   33,  0,   49,  3,   2,   1,   64,  0,   73,  254, 248, 246, 5,   241, 2,   61,  16,  1,
    0,   0,   1,   1,   0,   27,  5,   2,   6,   0,   0,   88,  128, 0,   17,  0,   2,   0,   1,   1,   0,   19,  0,
    20,  6,   0,   0,   64,  128, 1,   19,  0,   18,  0,   3,   3,   0,   12,  0,   3,   3,   2,   1,   64,  128, 10,
    16,  0,   234, 0,   1,   1,   0,   30,  0,   14,  6,   0,   0,   72,  0,   158, 16,  0,   234, 0,   1,   1,   0,
    30,  0,   11,  6,   0,   0,   72,  0,   157, 23,  0,   5,   0,   1,   1,   0,   32,  0,   12,  6,   0,   0,   64,
    128, 11,  19,  1,   90,  0,   1,   1,   5,   6,   0,   10,  6,   0,   0,   64,  128, 12,  253, 16,  0,   234, 0,
    1,   1,   0,   30,  0,   14,  6,   0,   0,   72,  0,   74,  16,  0,   234, 0,   1,   1,   0,   30,  0,   11,  6,
    0,   0,   72,  0,   75,  254, 248, 245, 241, 2,   24,  241, 2,   19,  253, 3,   0,   185, 0,   1,   1,   0,   39,
    0,   176, 4,   2,   0,   88,  255, 255, 0,   3,   1,   48,  0,   1,   1,   0,   35,  0,   173, 4,   2,   0,   64,
    0,   40,  1,   7,   1,   49,  0,   1,   1,   0,   38,  0,   172, 4,   2,   0,   64,  0,   26,  2,   254, 253, 241,
    2,   61,  241, 2,   60,  241, 2,   26,  241, 2,   25,  3,   1,   48,  0,   1,   1,   0,   35,  0,   173, 4,   2,
    0,   64,  255, 255, 5,   3,   1,   48,  0,   1,   1,   0,   35,  0,   173, 4,   2,   0,   64,  0,   40,  10,  253,
    3,   1,   48,  0,   1,   1,   0,   35,  0,   173, 4,   2,   0,   64,  128, 18,  10,  254, 253, 3,   1,   48,  0,
    1,   1,   0,   35,  0,   173, 4,   2,   0,   64,  128, 18,  11,  254, 7,   1,   49,  0,   1,   1,   0,   38,  0,
    172, 4,   2,   0,   64,  128, 9,   6,   253, 241, 2,   44,  3,   1,   48,  0,   1,   1,   0,   35,  0,   173, 4,
    2,   0,   64,  255, 255, 13,  7,   1,   49,  0,   1,   1,   0,   40,  5,   173, 4,   2,   0,   64,  255, 255, 12,
    253, 3,   1,   48,  0,   1,   1,   0,   35,  0,   173, 4,   2,   0,   64,  0,   41,  11,  7,   1,   49,  0,   1,
    1,   0,   38,  0,   173, 4,   2,   0,   64,  128, 9,   6,   254, 254, 253, 241, 2,   48,  0,   0,   168, 0,   1,
    1,   0,   38,  0,   171, 4,   2,   0,   72,  255, 255, 14,  7,   1,   48,  0,   1,   1,   0,   40,  0,   172, 4,
    2,   0,   64,  255, 255, 15,  7,   1,   49,  0,   1,   1,   0,   40,  5,   170, 4,   2,   0,   64,  255, 255, 16,
    253, 241, 2,   49,  0,   0,   168, 0,   1,   1,   0,   38,  0,   171, 4,   2,   0,   200, 255, 255, 17,  3,   1,
    48,  0,   1,   1,   0,   40,  0,   172, 4,   2,   0,   192, 255, 255, 18,  3,   1,   49,  0,   1,   1,   0,   40,
    5,   170, 4,   2,   0,   192, 255, 255, 19,  253, 254, 254, 254, 241, 2,   48,  241, 2,   22,  253, 49,  0,   186,
    0,   1,   1,   5,   33,  5,   176, 6,   0,   0,   88,  0,   28,  8,   1,   254, 241, 2,   23,  253, 49,  0,   185,
    0,   1,   1,   5,   33,  5,   176, 6,   0,   0,   72,  0,   29,  8,   1,   254, 253, 254, 254, 255, 0,   0,   0};

u8 g_AreaScript0[AREA078_SCRIPT_0_BYTES] = {161, 9, 145, 0, 20, 159, 161, 18, 147, 0, 20, 159, 255, 0, 0, 0};

u8 g_AreaScript1[AREA078_SCRIPT_1_BYTES] = {
    95,  95,  95, 95,  14,  14,  0,   0,  88,  14,  15, 0,   0,   84,  14,  14,  0,   0,  88,  14,  15,  0,   0,
    84,  227, 0,  162, 161, 2,   14,  14, 0,   0,   84, 14,  15,  0,   0,   82,  14,  14, 0,   0,   84,  14,  15,
    0,   0,   82, 227, 2,   162, 161, 4,  146, 0,   52, 159, 88,  162, 161, 8,   14,  14, 0,   0,   84,  14,  15,
    0,   0,   82, 14,  14,  0,   0,   84, 14,  15,  0,  0,   82,  227, 5,   14,  14,  0,  0,   84,  14,  15,  0,
    0,   82,  14, 14,  0,   0,   84,  14, 15,  0,   0,  82,  14,  14,  0,   0,   84,  14, 15,  0,   0,   82,  14,
    14,  0,   0,  84,  14,  15,  0,   0,  82,  14,  14, 0,   0,   84,  14,  15,  0,   0,  82,  227, 6,   227, 7,
    162, 161, 11, 14,  14,  0,   0,   84, 95,  95,  95, 95,  162, 161, 13,  14,  14,  0,  0,   84,  88,  227, 9,
    162, 161, 15, 14,  14,  0,   0,   84, 14,  15,  0,  0,   82,  14,  14,  0,   0,   84, 14,  15,  0,   0,   82,
    14,  14,  0,  0,   84,  14,  15,  0,  0,   82,  14, 14,  0,   0,   84,  14,  15,  0,  0,   82,  227, 11,  178,
    1,   14,  10, 0,   0,   253, 228, 40, 162, 161, 17, 56,  227, 17,  162, 161, 19,  40, 10,  0,   80,  6,   25,
    3,   64,  0,  64,  1,   10,  1,   4,  25,  3,   64, 2,   64,  3,   10,  2,   14,  14, 0,   0,   84,  14,  15,
    0,   0,   82, 14,  14,  0,   0,   84, 14,  15,  0,  0,   82,  1,   64,  0,   10,  3,  95,  14,  14,  0,   0,
    84,  14,  15, 0,   0,   82,  14,  14, 0,   0,   84, 14,  15,  0,   0,   82,  160, 35, 255, 0};

u8 g_AreaScript2[AREA078_SCRIPT_2_BYTES] = {
    161, 1,   14,  22,  1,   0,   84,  14,  23,  1,   0,   82, 14,  22,  1,   0,   84,  14,  23,  1,   0,
    82,  227, 1,   162, 161, 4,   146, 0,   52,  159, 161, 6,  14,  8,   1,   0,   253, 95,  228, 56,  227,
    4,   162, 161, 10,  14,  18,  1,   0,   84,  14,  19,  1,  0,   82,  95,  95,  146, 0,   52,  159, 95,
    95,  14,  8,   1,   0,   253, 95,  228, 56,  227, 8,   95, 162, 161, 12,  14,  19,  1,   0,   253, 146,
    0,   52,  159, 162, 161, 14,  145, 0,   52,  159, 14,  18, 1,   0,   253, 227, 10,  162, 161, 16,  228,
    56,  227, 16,  162, 161, 19,  10,  4,   227, 18,  4,   25, 3,   64,  5,   64,  6,   10,  5,   14,  18,
    1,   0,   84,  14,  19,  1,   0,   82,  227, 19,  80,  1,  64,  4,   10,  6,   255, 0};

u8 g_AreaScript3[AREA078_SCRIPT_3_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript4[AREA078_SCRIPT_4_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript8[AREA078_SCRIPT_8_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript7[AREA078_SCRIPT_7_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript9[AREA078_SCRIPT_9_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript5[AREA078_SCRIPT_5_BYTES] = {161, 1, 14, 14,  0,   0,  253, 95,  95, 14,
                                            15,  0, 0,  253, 227, 22, 162, 230, 0,  0};

u8 g_AreaScript6[AREA078_SCRIPT_6_BYTES] = {
    10, 20, 80, 6, 45, 3,   64, 20,  64, 21,  10,  21, 4,  45, 3,  64, 22, 64, 23, 10,  22,  14, 22,  1,   0, 84,
    14, 23, 1,  0, 82, 227, 42, 160, 46, 226, 128, 9,  11, 10, 23, 14, 11, 0,  0,  253, 160, 51, 226, 128, 9, 11};

u8 g_AreaScript10[AREA078_SCRIPT_10_BYTES] = {161, 10, 14, 14, 0,   0,   88,  14,  15, 0,   0,  84, 14,  14, 0, 0,
                                              88,  14, 15, 0,  0,   84,  227, 40,  95, 95,  95, 14, 14,  0,  0, 95,
                                              14,  10, 0,  0,  253, 228, 40,  160, 20, 226, 0,  41, 255, 0,  0, 0};

u8 g_AreaScript11[AREA078_SCRIPT_11_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript12[AREA078_SCRIPT_12_BYTES] = {95,  95, 160, 0,   162, 76, 227, 53,  162, 161, 3,   14,  22, 1,
                                              0,   84, 14,  23,  1,   0,  82,  14,  22,  1,   0,   84,  14, 23,
                                              1,   0,  82,  227, 56,  95, 95,  162, 161, 5,   145, 0,   52, 159,
                                              227, 58, 162, 178, 2,   14, 7,   0,   0,   253, 95,  228, 40, 255};

u8 g_AreaScript13[AREA078_SCRIPT_13_BYTES] = {161, 2,   40, 227, 54, 227, 55, 95,  14,  14, 0,   0,  84,  14,  15,
                                              0,   0,   82, 14,  14, 0,   0,  84,  14,  15, 0,   0,  82,  162, 161,
                                              4,   178, 1,  14,  10, 0,   0,  253, 228, 40, 227, 57, 95,  162, 161,
                                              6,   178, 1,  14,  10, 0,   0,  253, 228, 40, 160, 10, 255, 0,   0};

u8 g_AreaScript14[AREA078_SCRIPT_14_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript15[AREA078_SCRIPT_15_BYTES] = {14, 20, 1, 1, 255, 0, 0, 0};

u8 g_AreaScript16[AREA078_SCRIPT_16_BYTES] = {14, 24, 1, 1, 255, 0, 0, 0};

u8 g_AreaScript17[AREA078_SCRIPT_17_BYTES] = {161, 4, 14, 2, 1, 1, 61, 14, 2, 0, 1, 45, 235, 95, 160, 5, 255, 0, 0, 0};

u8 g_AreaScript18[AREA078_SCRIPT_18_BYTES] = {
    161, 5,   14, 12, 0,   0,   253, 227, 138, 95, 95,  160, 6,  14,  14,  0,   0,   84,  14, 15, 0,  0,
    82,  14,  14, 0,  0,   84,  14,  15,  0,   0,  82,  14,  14, 0,   0,   84,  14,  15,  0,  0,  82, 161,
    7,   228, 59, 40, 227, 139, 95,  95,  160, 8,  161, 9,   24, 227, 141, 227, 142, 160, 10, 255};

u8 g_AreaScript19[AREA078_SCRIPT_19_BYTES] = {
    161, 5, 14, 16, 0,  0, 253, 161, 6,  14, 18, 0, 0,  84,  14, 16,  0, 0,   82, 14,  18,  0,   0, 84,  14, 16,
    0,   0, 82, 14, 18, 0, 0,   84,  14, 16, 0,  0, 82, 160, 7,  161, 8, 228, 56, 227, 140, 160, 9, 255, 0,  0};

u8 g_AreaScript20[AREA078_SCRIPT_20_BYTES] = {161, 1,   14,  1,   1,   0,   14, 0,  1, 0,  14,  2,  1,   1, 58,
                                              238, 227, 148, 160, 2,   161, 3,  14, 4, 1,  0,   88, 14,  0, 1,
                                              0,   84,  227, 149, 238, 14,  2,  1,  1, 62, 160, 4,  230, 0};

u8* g_AreaScripts[AREA078_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13,
    g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17, g_AreaScript18, g_AreaScript19, g_AreaScript20};

u8 g_AreaScript14_0[AREA078_SCRIPT_14_0_BYTES] = {3, 0, 5, 1, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA078_SCRIPT_14_1_BYTES] = {3, 0, 6, 1, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA078_SCRIPT_14_2_BYTES] = {3, 0, 5, 6, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA078_SCRIPT_14_3_BYTES] = {3, 0, 5, 1, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA078_SCRIPT_14_4_BYTES] = {3, 0, 6, 1, 12, 13, 14, 0};

u8 g_AreaScript14_5[AREA078_SCRIPT_14_5_BYTES] = {3, 0, 5, 6, 15, 16, 17, 0};

u8 g_AreaScript14_6[AREA078_SCRIPT_14_6_BYTES] = {3, 0, 1, 6, 18, 19, 20, 0};

u8 g_AreaScript14_7[AREA078_SCRIPT_14_7_BYTES] = {3, 0, 1, 5, 21, 22, 23, 0};

u8 g_AreaScript14_8[AREA078_SCRIPT_14_8_BYTES] = {131, 24, 25, 26};

u8 g_AreaScript14_9[AREA078_SCRIPT_14_9_BYTES] = {3, 0, 1, 6, 27, 28, 29, 0};

u8 g_AreaScript14_10[AREA078_SCRIPT_14_10_BYTES] = {3, 0, 1, 5, 30, 31, 32, 0};

u8 g_AreaScript14_11[AREA078_SCRIPT_14_11_BYTES] = {3, 0, 1, 6, 33, 34, 35, 0};

u8 g_AreaScript14_12[AREA078_SCRIPT_14_12_BYTES] = {3, 0, 1, 5, 36, 37, 38, 0};

u8 g_AreaScript14_13[AREA078_SCRIPT_14_13_BYTES] = {3, 0, 1, 6, 39, 40, 41, 0};

u8 g_AreaScript14_14[AREA078_SCRIPT_14_14_BYTES] = {3, 0, 1, 5, 42, 43, 44, 0};

u8 g_AreaScript14_15[AREA078_SCRIPT_14_15_BYTES] = {3, 0, 1, 6, 45, 46, 47, 0};

u8 g_AreaScript14_16[AREA078_SCRIPT_14_16_BYTES] = {3, 0, 1, 5, 48, 49, 50, 0};

u8 g_AreaScript14_17[AREA078_SCRIPT_14_17_BYTES] = {13, 39, 0, 173, 0,   72, 14,  35, 0,  0,   161, 9,  145, 0, 28, 159,
                                                    14, 7,  0, 0,   161, 18, 147, 0,  28, 159, 161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_18[AREA078_SCRIPT_14_18_BYTES] = {13, 39,  0, 174, 0,   72,  14, 35,  0, 0,   161,
                                                    9,  145, 0, 40,  159, 14,  7,  0,   0, 162, 161,
                                                    18, 147, 0, 40,  159, 161, 99, 239, 0, 0};

u8 g_AreaScript14_19[AREA078_SCRIPT_14_19_BYTES] = {
    13, 39, 0,  175, 0,  72,  14, 35, 0,   0,   161, 3,   145, 0,   28, 159, 14,  7,  0,   0,   95, 162, 161, 5,
    14, 27, 0,  0,   90, 227, 3,  95, 162, 161, 7,   14,  35,  0,   0,  88,  14,  7,  0,   0,   84, 14,  35,  0,
    0,  88, 14, 7,   0,  0,   84, 95, 95,  95,  162, 161, 18,  147, 0,  28,  159, 88, 162, 161, 99, 239, 0,   0};

u8 g_AreaScript14_20[AREA078_SCRIPT_14_20_BYTES] = {13, 39, 0, 173, 0,   72, 14,  35, 0,  0,   161, 9,  145, 0, 28, 159,
                                                    14, 7,  0, 0,   161, 18, 147, 0,  28, 159, 161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_21[AREA078_SCRIPT_14_21_BYTES] = {13, 39,  0, 174, 0,   72,  14, 35,  0, 0,   161,
                                                    9,  145, 0, 20,  159, 14,  7,  0,   0, 162, 161,
                                                    18, 147, 0, 20,  159, 161, 99, 239, 0, 0};

u8 g_AreaScript14_22[AREA078_SCRIPT_14_22_BYTES] = {
    13, 39, 0,  175, 0,  72,  14, 35, 0,   0,   161, 3,   145, 0,   28, 159, 14,  7,  0,   0,   95, 162, 161, 5,
    14, 27, 0,  0,   90, 227, 3,  95, 162, 161, 7,   14,  35,  0,   0,  88,  14,  7,  0,   0,   84, 14,  35,  0,
    0,  88, 14, 7,   0,  0,   84, 95, 95,  95,  162, 161, 18,  147, 0,  28,  159, 88, 162, 161, 99, 239, 0,   0};

u8 g_AreaScript14_23[AREA078_SCRIPT_14_23_BYTES] = {13, 39, 0, 173, 0,   72, 14,  35, 0,  0,   161, 9,  145, 0, 28, 159,
                                                    14, 7,  0, 0,   161, 18, 147, 0,  28, 159, 161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_24[AREA078_SCRIPT_14_24_BYTES] = {
    13, 39, 0,  174, 0,  72, 14, 35,  0,  0,   161, 3,  145, 0,   40, 159, 14, 7,  0,   0,   95, 162, 161,
    5,  14, 27, 0,   0,  90, 95, 227, 3,  162, 161, 7,  14,  35,  0,  0,   88, 14, 7,   0,   0,  84,  14,
    35, 0,  0,  88,  14, 7,  0,  0,   84, 95,  95,  95, 162, 161, 18, 147, 0,  40, 159, 161, 99, 239};

u8 g_AreaScript14_25[AREA078_SCRIPT_14_25_BYTES] = {13, 39,  0, 175, 0,   72, 14,  35,  0,  0,   161,
                                                    9,  145, 0, 20,  159, 14, 7,   0,   0,  162, 161,
                                                    18, 147, 0, 20,  159, 88, 162, 161, 99, 239};

u8 g_AreaScript14_26[AREA078_SCRIPT_14_26_BYTES] = {13, 39,  0, 173, 0,   72,  95,  95, 227, 21, 162, 161,
                                                    2,  147, 0, 28,  159, 162, 161, 3,  239, 0,  0,   0};

u8 g_AreaScript14_27[AREA078_SCRIPT_14_27_BYTES] = {13, 39, 0, 174, 0, 72, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_28[AREA078_SCRIPT_14_28_BYTES] = {13, 39, 0, 175, 0, 72, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_29[AREA078_SCRIPT_14_29_BYTES] = {13, 39,  0, 173, 0,   72,  95,  95, 227, 21, 162, 161,
                                                    2,  147, 0, 28,  159, 162, 161, 3,  239, 0,  0,   0};

u8 g_AreaScript14_30[AREA078_SCRIPT_14_30_BYTES] = {13, 39, 0, 174, 0, 72, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_31[AREA078_SCRIPT_14_31_BYTES] = {13, 39, 0, 175, 0, 72, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_32[AREA078_SCRIPT_14_32_BYTES] = {161, 3, 239, 0};

u8 g_AreaScript14_33[AREA078_SCRIPT_14_33_BYTES] = {161, 3, 239, 0};

u8 g_AreaScript14_34[AREA078_SCRIPT_14_34_BYTES] = {161, 3, 239, 0};

u8 g_AreaScript14_35[AREA078_SCRIPT_14_35_BYTES] = {13,  11, 0,  161, 0,   72, 160, 0,  95,  95,  95, 95,
                                                    227, 48, 95, 95,  227, 49, 95,  95, 162, 161, 3,  239};

u8 g_AreaScript14_36[AREA078_SCRIPT_14_36_BYTES] = {13, 11, 0, 162, 0,   72, 161, 1,  147, 0,   28, 159, 95, 95, 14,
                                                    51, 0,  0, 88,  14,  7,  0,   0,  84,  14,  43, 0,   0,  88, 14,
                                                    7,  0,  0, 84,  227, 50, 95,  95, 162, 161, 3,  239, 0,  0};

u8 g_AreaScript14_37[AREA078_SCRIPT_14_37_BYTES] = {13,  11, 0,  163, 0,  72, 161, 2,   147, 0, 20,  159, 95, 95,
                                                    227, 51, 95, 227, 52, 95, 95,  162, 161, 3, 239, 0,   0,  0};

u8 g_AreaScript14_38[AREA078_SCRIPT_14_38_BYTES] = {13,  11, 0,  161, 0,   72, 160, 0,  95,  95,  95, 95,
                                                    227, 48, 95, 95,  227, 49, 95,  95, 162, 161, 3,  239};

u8 g_AreaScript14_39[AREA078_SCRIPT_14_39_BYTES] = {13, 11, 0, 162, 0,   72, 161, 1,  147, 0,   28, 159, 95, 95, 14,
                                                    51, 0,  0, 88,  14,  7,  0,   0,  84,  14,  43, 0,   0,  88, 14,
                                                    7,  0,  0, 84,  227, 50, 95,  95, 162, 161, 3,  239, 0,  0};

u8 g_AreaScript14_40[AREA078_SCRIPT_14_40_BYTES] = {13,  11, 0,  163, 0,  72, 161, 2,   147, 0, 40,  159, 95, 95,
                                                    227, 51, 95, 227, 52, 95, 95,  162, 161, 3, 239, 0,   0,  0};

u8 g_AreaScript14_41[AREA078_SCRIPT_14_41_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_42[AREA078_SCRIPT_14_42_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_43[AREA078_SCRIPT_14_43_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_44[AREA078_SCRIPT_14_44_BYTES] = {13, 40, 0,  173, 5,   72,  14,  43, 0,   0,  160, 0,
                                                    95, 95, 95, 95,  227, 133, 232, 4,  228, 70, 76,  14,
                                                    19, 0,  0,  178, 0,   88,  160, 1,  161, 99, 239, 0};

u8 g_AreaScript14_45[AREA078_SCRIPT_14_45_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_46[AREA078_SCRIPT_14_46_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_47[AREA078_SCRIPT_14_47_BYTES] = {13, 40, 0,  173, 5,   72,  14,  43,  0,   0,   160, 0,
                                                    95, 95, 95, 95,  227, 133, 232, 4,   228, 70,  76,  14,
                                                    19, 0,  0,  178, 0,   95,  95,  160, 1,   161, 99,  239};

u8 g_AreaScript14_48[AREA078_SCRIPT_14_48_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_49[AREA078_SCRIPT_14_49_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_50[AREA078_SCRIPT_14_50_BYTES] = {13,  38,  0,   175, 0,   24, 160, 0, 95, 95, 95,
                                                    227, 134, 160, 1,   161, 3,  232, 4, 34, 44, 235,
                                                    227, 137, 160, 4,   161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_51[AREA078_SCRIPT_14_51_BYTES] = {13, 39, 0,   175, 0, 24,  161, 2,   232, 4,
                                                    34, 42, 235, 160, 3, 161, 99,  239, 0,   0};

u8 g_AreaScript14_52[AREA078_SCRIPT_14_52_BYTES] = {13, 40, 0,   175, 0, 24,  161, 1,   232, 4,
                                                    26, 42, 235, 160, 2, 161, 99,  239, 0,   0};

u8 g_AreaScript14_53[AREA078_SCRIPT_14_53_BYTES] = {13,  38,  0,   175, 0,   24, 160, 0, 95, 95, 95,
                                                    227, 134, 160, 1,   161, 3,  232, 4, 34, 44, 235,
                                                    227, 137, 160, 4,   161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_54[AREA078_SCRIPT_14_54_BYTES] = {13, 39, 0,   175, 0, 24,  161, 2,   232, 4,
                                                    34, 42, 235, 160, 3, 161, 99,  239, 0,   0};

u8 g_AreaScript14_55[AREA078_SCRIPT_14_55_BYTES] = {13, 40, 0,   175, 0, 24,  161, 1,   232, 4,
                                                    26, 42, 235, 160, 2, 161, 99,  239, 0,   0};

u8 g_AreaScript14_56[AREA078_SCRIPT_14_56_BYTES] = {13, 34, 0, 114, 0,  40, 160, 0,   161, 2,   145, 0,  28, 159,
                                                    14, 31, 0, 0,   88, 14, 3,   0,   0,   84,  14,  31, 0,  0,
                                                    88, 14, 3, 0,   0,  84, 95,  160, 3,   161, 5,   239};

u8 g_AreaScript14_57[AREA078_SCRIPT_14_57_BYTES] = {13, 32, 0,  115, 0,   40,  95, 95,  95,  14,  31,  0,
                                                    0,  88, 14, 3,   0,   0,   84, 227, 145, 90,  227, 146,
                                                    95, 95, 95, 227, 147, 160, 1,  161, 5,   239, 0,   0};

u8 g_AreaScript14_58[AREA078_SCRIPT_14_58_BYTES] = {13, 32, 0, 113, 0, 40, 161, 5, 239, 0, 0, 0};

u8 g_AreaScript14_59[AREA078_SCRIPT_14_59_BYTES] = {13, 34, 0, 114, 0,  40, 160, 0,   161, 2,   145, 0,  28, 159,
                                                    14, 31, 0, 0,   88, 14, 3,   0,   0,   84,  14,  31, 0,  0,
                                                    88, 14, 3, 0,   0,  84, 95,  160, 3,   161, 5,   239};

u8 g_AreaScript14_60[AREA078_SCRIPT_14_60_BYTES] = {13, 32, 0,  115, 0,   40,  95, 95,  95,  14,  31,  0,
                                                    0,  88, 14, 3,   0,   0,   84, 227, 145, 90,  227, 146,
                                                    95, 95, 95, 227, 147, 160, 1,  161, 5,   239, 0,   0};

u8 g_AreaScript14_61[AREA078_SCRIPT_14_61_BYTES] = {13, 32, 0, 113, 0, 40, 227, 148, 161, 5, 239, 0};

u8 g_AreaScript14_62[AREA078_SCRIPT_14_62_BYTES] = {13, 39,  0, 173, 0,   72,  95, 95,  95, 227, 33, 160,
                                                    1,  147, 0, 28,  159, 160, 2,  161, 2,  239, 0,  0};

u8 g_AreaScript14_63[AREA078_SCRIPT_14_63_BYTES] = {13, 39, 0, 174, 0, 72, 161, 1, 147, 0, 28, 159, 161, 2, 239, 0};

u8 g_AreaScript14_64[AREA078_SCRIPT_14_64_BYTES] = {13, 39, 0, 175, 0, 72, 161, 1, 147, 0, 20, 159, 161, 2, 239, 0};

u8 g_AreaScript14_65[AREA078_SCRIPT_14_65_BYTES] = {13, 39,  0, 173, 0,   72,  95, 95,  95, 227, 33, 160,
                                                    1,  147, 0, 28,  159, 160, 2,  161, 2,  239, 0,  0};

u8 g_AreaScript14_66[AREA078_SCRIPT_14_66_BYTES] = {13, 39, 0, 174, 0, 72, 161, 1, 147, 0, 28, 159, 161, 2, 239, 0};

u8 g_AreaScript14_67[AREA078_SCRIPT_14_67_BYTES] = {13, 39, 0, 175, 0, 72, 161, 1, 147, 0, 40, 159, 161, 2, 239, 0};

u8* g_AreaScripts14[AREA078_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41,
    g_AreaScript14_42, g_AreaScript14_43, g_AreaScript14_44, g_AreaScript14_45, g_AreaScript14_46, g_AreaScript14_47,
    g_AreaScript14_48, g_AreaScript14_49, g_AreaScript14_50, g_AreaScript14_51, g_AreaScript14_52, g_AreaScript14_53,
    g_AreaScript14_54, g_AreaScript14_55, g_AreaScript14_56, g_AreaScript14_57, g_AreaScript14_58, g_AreaScript14_59,
    g_AreaScript14_60, g_AreaScript14_61, g_AreaScript14_62, g_AreaScript14_63, g_AreaScript14_64, g_AreaScript14_65,
    g_AreaScript14_66, g_AreaScript14_67};

u8 g_AreaCameraScript0[AREA078_CAMERA_SCRIPT_0_BYTES] = {78, 239, 0, 0};

u8* g_AreaCameraScripts[AREA078_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA078_SETUP_CHAIN_0_BYTES] = {241, 2,   59,  208, 0,   0,   162, 253, 241, 2,  60,
                                                     208, 0,   0,   214, 253, 241, 2,   61,  208, 0,  0,
                                                     184, 253, 208, 0,   0,   184, 254, 254, 254, 255};

u8 g_AreaSetupChain1[AREA078_SETUP_CHAIN_1_BYTES] = {241, 2,   59,  208, 0,   0,   163, 253, 241, 2,  60,
                                                     208, 0,   0,   215, 253, 241, 2,   61,  208, 0,  0,
                                                     185, 253, 208, 0,   0,   185, 254, 254, 254, 255};

u8 g_AreaSetupChain2[AREA078_SETUP_CHAIN_2_BYTES] = {241, 2,   59,  208, 0,   0,   167, 253, 241, 2,  60,
                                                     208, 0,   0,   173, 253, 241, 2,   61,  208, 0,  0,
                                                     179, 253, 208, 0,   0,   179, 254, 254, 254, 255};

u8 g_AreaSetupChain3[AREA078_SETUP_CHAIN_3_BYTES] = {241, 2,   59,  208, 0,   0,   168, 253, 241, 2,  60,
                                                     208, 0,   0,   174, 253, 241, 2,   61,  208, 0,  0,
                                                     180, 253, 208, 0,   0,   180, 254, 254, 254, 255};

u8 g_AreaSetupChain4[AREA078_SETUP_CHAIN_4_BYTES] = {241, 2, 59, 208, 0, 0, 169, 253, 208, 0, 0, 175, 254, 255, 0, 0};

u8 g_AreaSetupChain5[AREA078_SETUP_CHAIN_5_BYTES] = {241, 2,   59,  208, 0,   0,   170, 253, 241, 2,  60,
                                                     208, 0,   0,   176, 253, 241, 2,   61,  208, 0,  0,
                                                     181, 253, 208, 0,   0,   191, 254, 254, 254, 255};

u8 g_AreaSetupChain6[AREA078_SETUP_CHAIN_6_BYTES] = {241, 2,   59,  208, 0,   0,   171, 253, 241, 2,  60,
                                                     208, 0,   0,   177, 253, 241, 2,   61,  208, 0,  0,
                                                     182, 253, 208, 0,   0,   182, 254, 254, 254, 255};

u8 g_AreaSetupChain7[AREA078_SETUP_CHAIN_7_BYTES] = {241, 2,   59,  208, 0,   0,   172, 253, 241, 2,  60,
                                                     208, 0,   0,   178, 253, 241, 2,   61,  208, 0,  0,
                                                     183, 253, 208, 0,   0,   192, 254, 254, 254, 255};

u8 g_AreaSetupChain8[AREA078_SETUP_CHAIN_8_BYTES] = {208, 0, 0, 39, 208, 8, 128, 3, 255, 0, 0, 0};

u8 g_AreaSetupChain9[AREA078_SETUP_CHAIN_9_BYTES] = {208, 0, 0, 26, 208, 8, 128, 8, 255, 0, 0, 0};

u8 g_AreaSetupChain10[AREA078_SETUP_CHAIN_10_BYTES] = {241, 2,   59,  208, 0,   0,   159, 253, 241, 2,  60,
                                                       208, 0,   0,   216, 253, 241, 2,   61,  208, 0,  0,
                                                       186, 253, 208, 0,   0,   186, 254, 254, 254, 255};

u8 g_AreaSetupChain11[AREA078_SETUP_CHAIN_11_BYTES] = {241, 2,   59,  208, 0,   0,   156, 253, 241, 2,  60,
                                                       208, 0,   0,   217, 253, 241, 2,   61,  208, 0,  0,
                                                       187, 253, 208, 0,   0,   187, 254, 254, 254, 255};

u8 g_AreaSetupChain12[AREA078_SETUP_CHAIN_12_BYTES] = {241, 2,   59,  208, 0,   0,   155, 253, 241, 2,  60,
                                                       208, 0,   0,   218, 253, 241, 2,   61,  208, 0,  0,
                                                       188, 253, 208, 0,   0,   188, 254, 254, 254, 255};

u8 g_AreaSetupChain13[AREA078_SETUP_CHAIN_13_BYTES] = {241, 2,   59,  208, 0,   0,   152, 253, 241, 2,  60,
                                                       208, 0,   0,   209, 253, 241, 2,   61,  208, 0,  0,
                                                       219, 253, 208, 0,   0,   219, 254, 254, 254, 255};

u8 g_AreaSetupChain14[AREA078_SETUP_CHAIN_14_BYTES] = {241, 2,   59,  208, 0,   0,   151, 253, 241, 2,  60,
                                                       208, 0,   0,   210, 253, 241, 2,   61,  208, 0,  0,
                                                       220, 253, 208, 0,   0,   220, 254, 254, 254, 255};

u8 g_AreaSetupChain15[AREA078_SETUP_CHAIN_15_BYTES] = {241, 2,   59,  208, 0,   0,   202, 253, 241, 2,  60,
                                                       208, 0,   0,   211, 253, 241, 2,   61,  208, 0,  0,
                                                       221, 253, 208, 0,   0,   221, 254, 254, 254, 255};

u8 g_AreaSetupChain16[AREA078_SETUP_CHAIN_16_BYTES] = {241, 2,   59,  208, 0,   0,   203, 253, 241, 2,  60,
                                                       208, 0,   0,   212, 253, 241, 2,   61,  208, 0,  0,
                                                       222, 253, 208, 0,   0,   222, 254, 254, 254, 255};

u8 g_AreaSetupChain17[AREA078_SETUP_CHAIN_17_BYTES] = {241, 2,   59,  208, 0,   0,   205, 253, 241, 2,  60,
                                                       208, 0,   0,   213, 253, 241, 2,   61,  208, 0,  0,
                                                       223, 253, 208, 0,   0,   223, 254, 254, 254, 255};

u8 g_AreaSetupChain18[AREA078_SETUP_CHAIN_18_BYTES] = {241, 2, 59, 208, 0, 0, 40, 253, 208, 0, 0, 41, 254, 255, 0, 0};

u8* g_AreaSetupLists[AREA078_SETUP_LISTS_COUNT] = {
    g_AreaSetupChain0,  g_AreaSetupChain1,  g_AreaSetupChain2,  g_AreaSetupChain3,  g_AreaSetupChain4,
    g_AreaSetupChain5,  g_AreaSetupChain6,  g_AreaSetupChain7,  g_AreaSetupChain8,  g_AreaSetupChain9,
    g_AreaSetupChain10, g_AreaSetupChain11, g_AreaSetupChain12, g_AreaSetupChain13, g_AreaSetupChain14,
    g_AreaSetupChain15, g_AreaSetupChain16, g_AreaSetupChain17, g_AreaSetupChain18};

PORT(const)
Callback g_AreaSteps[AREA078_STEPS_COUNT] = {Area_AnswerContestBracket,
                                             Area_DoNothing,
                                             Area_DoNothing2,
                                             Area_AnswerSetChoiceResult,
                                             Area_AnswerContestChoiceAlt,
                                             Area_AnswerContestResult,
                                             Area_AnswerContestResultAlt,
                                             Area_AnswerContestEnter,
                                             Area_ActorSpawn};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaSteps,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[17],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       13,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[8],
                       NULL};

/* D_801F4184 */
u16 g_AreaContestOuterChoiceMessages[AREA078_CONTEST_OUTER_CHOICE_MESSAGES_COUNT] = {65535, 34};
