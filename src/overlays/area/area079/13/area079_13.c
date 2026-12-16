/* area079: one source file; the bytes show no boundary inside this image. */
#include "area079_13.h"

#define AREA079_EXITS_BYTES           288
#define AREA079_UNK_2_C_BYTES         32
#define AREA079_SETUP_STREAM_BYTES    1232
#define AREA079_SCRIPT_0_BYTES        4
#define AREA079_SCRIPT_1_BYTES        4
#define AREA079_SCRIPT_2_BYTES        4
#define AREA079_SCRIPT_3_BYTES        4
#define AREA079_SCRIPT_4_BYTES        4
#define AREA079_SCRIPT_5_BYTES        4
#define AREA079_SCRIPT_6_BYTES        4
#define AREA079_SCRIPT_7_BYTES        4
#define AREA079_SCRIPT_8_BYTES        8
#define AREA079_SCRIPT_9_BYTES        32
#define AREA079_SCRIPT_10_BYTES       4
#define AREA079_SCRIPT_11_BYTES       4
#define AREA079_SCRIPT_12_BYTES       20
#define AREA079_SCRIPT_13_BYTES       4
#define AREA079_SCRIPT_14_BYTES       4
#define AREA079_SCRIPT_15_BYTES       4
#define AREA079_SCRIPT_16_BYTES       20
#define AREA079_SCRIPT_17_BYTES       20
#define AREA079_SCRIPT_18_BYTES       28
#define AREA079_SCRIPT_19_BYTES       4
#define AREA079_SCRIPT_20_BYTES       4
#define AREA079_SCRIPT_21_BYTES       4
#define AREA079_SCRIPT_22_BYTES       4
#define AREA079_SCRIPT_23_BYTES       40
#define AREA079_SCRIPT_24_BYTES       8
#define AREA079_SCRIPT_25_BYTES       8
#define AREA079_SCRIPT_26_BYTES       24
#define AREA079_SCRIPT_27_BYTES       4
#define AREA079_SCRIPT_28_BYTES       44
#define AREA079_SCRIPT_29_BYTES       8
#define AREA079_SCRIPT_30_BYTES       8
#define AREA079_SCRIPT_31_BYTES       24
#define AREA079_SCRIPT_32_BYTES       44
#define AREA079_SCRIPT_33_BYTES       8
#define AREA079_SCRIPT_34_BYTES       8
#define AREA079_SCRIPT_35_BYTES       16
#define AREA079_SCRIPTS_COUNT         36
#define AREA079_SCRIPT_14_0_BYTES     8
#define AREA079_SCRIPT_14_1_BYTES     8
#define AREA079_SCRIPT_14_2_BYTES     8
#define AREA079_SCRIPT_14_3_BYTES     8
#define AREA079_SCRIPT_14_4_BYTES     8
#define AREA079_SCRIPT_14_5_BYTES     8
#define AREA079_SCRIPT_14_6_BYTES     8
#define AREA079_SCRIPT_14_7_BYTES     8
#define AREA079_SCRIPT_14_8_BYTES     8
#define AREA079_SCRIPT_14_9_BYTES     8
#define AREA079_SCRIPT_14_10_BYTES    4
#define AREA079_SCRIPT_14_11_BYTES    4
#define AREA079_SCRIPT_14_12_BYTES    4
#define AREA079_SCRIPT_14_13_BYTES    4
#define AREA079_SCRIPT_14_14_BYTES    4
#define AREA079_SCRIPT_14_15_BYTES    8
#define AREA079_SCRIPT_14_16_BYTES    8
#define AREA079_SCRIPT_14_17_BYTES    8
#define AREA079_SCRIPT_14_18_BYTES    8
#define AREA079_SCRIPT_14_19_BYTES    4
#define AREA079_SCRIPT_14_20_BYTES    8
#define AREA079_SCRIPT_14_21_BYTES    8
#define AREA079_SCRIPT_14_22_BYTES    8
#define AREA079_SCRIPT_14_23_BYTES    8
#define AREA079_SCRIPT_14_24_BYTES    8
#define AREA079_SCRIPT_14_25_BYTES    8
#define AREA079_SCRIPT_14_26_BYTES    8
#define AREA079_SCRIPT_14_27_BYTES    8
#define AREA079_SCRIPT_14_28_BYTES    8
#define AREA079_SCRIPT_14_29_BYTES    8
#define AREA079_SCRIPT_14_30_BYTES    8
#define AREA079_SCRIPT_14_31_BYTES    8
#define AREA079_SCRIPT_14_32_BYTES    8
#define AREA079_SCRIPT_14_33_BYTES    8
#define AREA079_SCRIPT_14_34_BYTES    8
#define AREA079_SCRIPT_14_35_BYTES    8
#define AREA079_SCRIPT_14_36_BYTES    8
#define AREA079_SCRIPT_14_37_BYTES    8
#define AREA079_SCRIPT_14_38_BYTES    8
#define AREA079_SCRIPT_14_39_BYTES    8
#define AREA079_SCRIPT_14_40_BYTES    8
#define AREA079_SCRIPT_14_41_BYTES    8
#define AREA079_SCRIPT_14_42_BYTES    8
#define AREA079_SCRIPT_14_43_BYTES    8
#define AREA079_SCRIPT_14_44_BYTES    4
#define AREA079_SCRIPT_14_45_BYTES    4
#define AREA079_SCRIPT_14_46_BYTES    4
#define AREA079_SCRIPT_14_47_BYTES    4
#define AREA079_SCRIPT_14_48_BYTES    4
#define AREA079_SCRIPT_14_49_BYTES    4
#define AREA079_SCRIPT_14_50_BYTES    4
#define AREA079_SCRIPT_14_51_BYTES    4
#define AREA079_SCRIPT_14_52_BYTES    4
#define AREA079_SCRIPT_14_53_BYTES    4
#define AREA079_SCRIPT_14_54_BYTES    4
#define AREA079_SCRIPT_14_55_BYTES    4
#define AREA079_SCRIPT_14_56_BYTES    4
#define AREA079_SCRIPT_14_57_BYTES    4
#define AREA079_SCRIPT_14_58_BYTES    4
#define AREA079_SCRIPT_14_59_BYTES    4
#define AREA079_SCRIPT_14_60_BYTES    4
#define AREA079_SCRIPT_14_61_BYTES    72
#define AREA079_SCRIPT_14_62_BYTES    36
#define AREA079_SCRIPT_14_63_BYTES    16
#define AREA079_SCRIPT_14_64_BYTES    24
#define AREA079_SCRIPT_14_65_BYTES    56
#define AREA079_SCRIPT_14_66_BYTES    16
#define AREA079_SCRIPT_14_67_BYTES    28
#define AREA079_SCRIPT_14_68_BYTES    24
#define AREA079_SCRIPT_14_69_BYTES    48
#define AREA079_SCRIPT_14_70_BYTES    72
#define AREA079_SCRIPT_14_71_BYTES    36
#define AREA079_SCRIPT_14_72_BYTES    16
#define AREA079_SCRIPT_14_73_BYTES    24
#define AREA079_SCRIPT_14_74_BYTES    56
#define AREA079_SCRIPT_14_75_BYTES    16
#define AREA079_SCRIPT_14_76_BYTES    40
#define AREA079_SCRIPT_14_77_BYTES    36
#define AREA079_SCRIPT_14_78_BYTES    92
#define AREA079_SCRIPT_14_79_BYTES    64
#define AREA079_SCRIPT_14_80_BYTES    64
#define AREA079_SCRIPT_14_81_BYTES    64
#define AREA079_SCRIPT_14_82_BYTES    64
#define AREA079_SCRIPT_14_83_BYTES    12
#define AREA079_SCRIPT_14_84_BYTES    12
#define AREA079_SCRIPT_14_85_BYTES    12
#define AREA079_SCRIPT_14_86_BYTES    76
#define AREA079_SCRIPT_14_87_BYTES    108
#define AREA079_SCRIPT_14_88_BYTES    76
#define AREA079_SCRIPT_14_89_BYTES    76
#define AREA079_SCRIPT_14_90_BYTES    108
#define AREA079_SCRIPT_14_91_BYTES    76
#define AREA079_SCRIPT_14_92_BYTES    4
#define AREA079_SCRIPT_14_93_BYTES    4
#define AREA079_SCRIPT_14_94_BYTES    4
#define AREA079_SCRIPT_14_95_BYTES    4
#define AREA079_SCRIPT_14_96_BYTES    4
#define AREA079_SCRIPT_14_97_BYTES    4
#define AREA079_SCRIPT_14_98_BYTES    4
#define AREA079_SCRIPT_14_99_BYTES    16
#define AREA079_SCRIPT_14_100_BYTES   56
#define AREA079_SCRIPT_14_101_BYTES   16
#define AREA079_SCRIPT_14_102_BYTES   16
#define AREA079_SCRIPT_14_103_BYTES   24
#define AREA079_SCRIPT_14_104_BYTES   48
#define AREA079_SCRIPT_14_105_BYTES   72
#define AREA079_SCRIPT_14_106_BYTES   24
#define AREA079_SCRIPT_14_107_BYTES   16
#define AREA079_SCRIPT_14_108_BYTES   32
#define AREA079_SCRIPT_14_109_BYTES   16
#define AREA079_SCRIPT_14_110_BYTES   48
#define AREA079_SCRIPT_14_111_BYTES   72
#define AREA079_SCRIPT_14_112_BYTES   36
#define AREA079_SCRIPT_14_113_BYTES   16
#define AREA079_SCRIPT_14_114_BYTES   24
#define AREA079_SCRIPT_14_115_BYTES   56
#define AREA079_SCRIPT_14_116_BYTES   16
#define AREA079_SCRIPT_14_117_BYTES   16
#define AREA079_SCRIPT_14_118_BYTES   56
#define AREA079_SCRIPT_14_119_BYTES   16
#define AREA079_SCRIPT_14_120_BYTES   16
#define AREA079_SCRIPT_14_121_BYTES   36
#define AREA079_SCRIPT_14_122_BYTES   92
#define AREA079_SCRIPT_14_123_BYTES   72
#define AREA079_SCRIPT_14_124_BYTES   24
#define AREA079_SCRIPT_14_125_BYTES   16
#define AREA079_SCRIPT_14_126_BYTES   44
#define AREA079_SCRIPT_14_127_BYTES   16
#define AREA079_SCRIPT_14_128_BYTES   92
#define AREA079_SCRIPT_14_129_BYTES   72
#define AREA079_SCRIPT_14_130_BYTES   36
#define AREA079_SCRIPT_14_131_BYTES   16
#define AREA079_SCRIPT_14_132_BYTES   24
#define AREA079_SCRIPT_14_133_BYTES   56
#define AREA079_SCRIPT_14_134_BYTES   16
#define AREA079_SCRIPT_14_135_BYTES   16
#define AREA079_SCRIPT_14_136_BYTES   16
#define AREA079_SCRIPT_14_137_BYTES   40
#define AREA079_SCRIPT_14_138_BYTES   16
#define AREA079_SCRIPT_14_139_BYTES   56
#define AREA079_SCRIPT_14_140_BYTES   16
#define AREA079_SCRIPT_14_141_BYTES   16
#define AREA079_SCRIPT_14_142_BYTES   16
#define AREA079_SCRIPT_14_143_BYTES   40
#define AREA079_SCRIPT_14_144_BYTES   72
#define AREA079_SCRIPT_14_145_BYTES   24
#define AREA079_SCRIPT_14_146_BYTES   16
#define AREA079_SCRIPT_14_147_BYTES   16
#define AREA079_SCRIPT_14_148_BYTES   56
#define AREA079_SCRIPT_14_149_BYTES   16
#define AREA079_SCRIPT_14_150_BYTES   72
#define AREA079_SCRIPT_14_151_BYTES   24
#define AREA079_SCRIPT_14_152_BYTES   16
#define AREA079_SCRIPT_14_153_BYTES   16
#define AREA079_SCRIPT_14_154_BYTES   16
#define AREA079_SCRIPT_14_155_BYTES   80
#define AREA079_SCRIPT_14_156_BYTES   16
#define AREA079_SCRIPT_14_157_BYTES   56
#define AREA079_SCRIPT_14_158_BYTES   16
#define AREA079_SCRIPT_14_159_BYTES   16
#define AREA079_SCRIPT_14_160_BYTES   16
#define AREA079_SCRIPT_14_161_BYTES   80
#define AREA079_SCRIPT_14_162_BYTES   72
#define AREA079_SCRIPT_14_163_BYTES   16
#define AREA079_SCRIPT_14_164_BYTES   16
#define AREA079_SCRIPT_14_165_BYTES   16
#define AREA079_SCRIPT_14_166_BYTES   56
#define AREA079_SCRIPT_14_167_BYTES   16
#define AREA079_SCRIPT_14_168_BYTES   72
#define AREA079_SCRIPT_14_169_BYTES   16
#define AREA079_SCRIPT_14_170_BYTES   16
#define AREA079_SCRIPT_14_171_BYTES   12
#define AREA079_SCRIPT_14_172_BYTES   12
#define AREA079_SCRIPT_14_173_BYTES   12
#define AREA079_SCRIPT_14_174_BYTES   12
#define AREA079_SCRIPT_14_175_BYTES   4
#define AREA079_SCRIPTS_14_COUNT      176
#define AREA079_CAMERA_SCRIPT_0_BYTES 12
#define AREA079_CAMERA_SCRIPT_1_BYTES 12
#define AREA079_CAMERA_SCRIPT_2_BYTES 24
#define AREA079_CAMERA_SCRIPTS_COUNT  3
#define AREA079_STEPS_COUNT           6
#define AREA079_SETUP_CHAIN_0_BYTES   12
#define AREA079_SETUP_LISTS_COUNT     1
#define AREA079_AREA_SCRIPTS_COUNT    1

/* func_801F2C34 */
MATCH static void Area_AnswerSetChoiceResult(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(1, 0x14);
}

/* func_801F2C74 */
MATCH static void Area_AnswerChoiceResultAlt(void) {
    AREA_SET_MESSAGE_CHOICE_RESULT(1, 0x14);
}

/* func_801F2CB4 */
MATCH static void Area_AnswerPickScript(void) {
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[3] = 1;
            break;
        case 1:
            g_ScriptVars[3] = 2;
            break;
        case 2:
            g_ScriptVars[3] = 3;
            break;
        case 3:
            g_ScriptVars[3] = 4;
            break;
        case 4:
            g_ScriptVars[3] = 5;
            break;
        case 5:
            g_ScriptVars[3] = 6;
            break;
    }
}

/* func_801F2D20 */
MATCH static void Area_AnswerContestPickRow(void) {
    s8 choice = g_UIMessageChoice;

    g_UIMessageState.request = g_AreaContestRowPickMessages[choice];
    switch (choice) {
        case 0:
            g_ScriptVars[3] = 11;
            break;
        case 1:
            g_ScriptVars[3] = 12;
            break;
        case 2:
            g_ScriptVars[3] = 13;
            break;
        case 3:
            g_ScriptVars[3] = 14;
            break;
        case 4:
            g_ScriptVars[3] = 15;
            break;
        case 5:
            g_ScriptVars[3] = 16;
            break;
    }
}

/* func_801F2DA4 */
MATCH static void Area_AnswerPickScript8(void) {
    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 8;
            break;
        case 1:
            g_ScriptVars[0] = 9;
            break;
    }
}

/* func_801F2DE4 */
MATCH static void Area_AnswerPickScript5(void) {
    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 5;
            break;
        case 1:
            g_ScriptVars[0] = 0xA;
            break;
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2E24 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

/* func_801F2E68 */
MATCH void Area_ContestStartShake(void) {
    AREA_SLIDE_BACK_STEP();
}

/* func_801F2EA8 */
MATCH static void Area_ContestStepShake(void) {
    Actor* work;

    work = SELF(Actor);
    if (work->counter != 0) {
        work->pos.x.fixed += g_AreaContestShakeOffsets[work->counter & 0xF] << 11;
        work->pos.y.fixed -= g_AreaContestShakeOffsets[work->counter & 0xF] << 11;
        work->counter -= 1;
        g_GameState->u.field.slide_counter -= 2;
    } else {
        work->vars[1] = 0;
    }
}

u8 g_AreaExits[AREA079_EXITS_BYTES] = {
    4,   22, 79, 0, 0,   110, 128, 15,  1, 2, 7, 0, 13,  5,  79, 0, 0,   67,  128, 30,  1, 2, 7, 0,
    14,  1,  79, 0, 128, 171, 0,   32,  0, 2, 1, 0, 36,  3,  79, 0, 0,   36,  128, 30,  1, 2, 3, 0,
    56,  7,  79, 0, 0,   159, 128, 18,  1, 2, 3, 0, 71,  14, 79, 0, 128, 105, 0,   30,  0, 2, 5, 0,
    68,  7,  79, 0, 0,   206, 128, 15,  1, 2, 7, 0, 94,  7,  79, 0, 0,   187, 128, 15,  1, 2, 3, 0,
    94,  15, 79, 0, 0,   82,  128, 31,  1, 2, 3, 0, 129, 1,  79, 0, 128, 59,  0,   32,  0, 2, 1, 0,
    35,  30, 80, 0, 0,   35,  128, 3,   1, 2, 7, 0, 64,  28, 78, 0, 128, 10,  0,   149, 0, 2, 1, 0,
    59,  33, 80, 0, 128, 129, 0,   2,   0, 2, 5, 0, 68,  30, 79, 0, 0,   14,  128, 5,   1, 2, 3, 0,
    81,  31, 79, 0, 0,   93,  128, 15,  1, 2, 7, 0, 105, 29, 79, 0, 128, 71,  0,   13,  0, 2, 1, 0,
    113, 31, 78, 0, 0,   6,   128, 176, 1, 2, 3, 0, 111, 15, 79, 0, 0,   5,   128, 22,  1, 2, 3, 0,
    131, 29, 81, 0, 0,   93,  128, 15,  1, 2, 7, 0, 171, 33, 79, 0, 128, 14,  0,   2,   0, 2, 5, 0,
    165, 14, 78, 0, 128, 7,   0,   132, 0, 2, 5, 0, 158, 18, 81, 0, 0,   55,  128, 7,   1, 2, 7, 0,
    186, 15, 79, 0, 0,   93,  128, 7,   1, 2, 7, 0, 207, 15, 79, 0, 0,   69,  128, 7,   1, 2, 3, 0};

u8 g_AreaUnk2C[AREA079_UNK_2_C_BYTES] = {69, 2, 135, 2, 70, 44, 3, 0, 69, 11, 135, 2, 1, 128, 0, 0,
                                         88, 6, 135, 2, 71, 3,  0, 0, 88, 8,  135, 2, 1, 128, 0, 0};

u8 g_AreaSetupStream[AREA079_SETUP_STREAM_BYTES] = {
    244, 8,   246, 0,   83,  1,   53,  1,   1,   0,   7,   0,   17,  6,   0,   0,   64,  0,   10,  0,   0,   10,  80,
    0,   235, 1,   1,   0,   7,   0,   14,  6,   0,   0,   72,  0,   11,  0,   0,   11,  83,  0,   5,   1,   1,   0,
    7,   0,   11,  6,   0,   0,   64,  0,   12,  0,   0,   12,  80,  0,   233, 1,   1,   0,   5,   0,   18,  6,   0,
    0,   88,  0,   145, 0,   1,   10,  19,  1,   53,  0,   1,   1,   0,   10,  0,   22,  6,   0,   0,   64,  0,   13,
    19,  1,   53,  0,   1,   1,   0,   14,  0,   9,   6,   0,   0,   64,  0,   14,  248, 246, 2,   3,   1,   53,  0,
    1,   1,   0,   50,  5,   7,   4,   2,   0,   64,  0,   160, 11,  241, 2,   60,  0,   0,   235, 0,   1,   1,   0,
    50,  5,   7,   4,   2,   0,   72,  255, 255, 10,  253, 254, 248, 246, 3,   241, 2,   29,  0,   0,   235, 0,   3,
    3,   0,   69,  5,   7,   4,   2,   0,   72,  128, 0,   12,  253, 241, 2,   33,  0,   0,   235, 0,   3,   3,   0,
    69,  0,   9,   4,   2,   0,   72,  255, 255, 13,  253, 241, 2,   60,  16,  0,   235, 0,   3,   3,   0,   69,  5,
    7,   6,   0,   0,   72,  0,   5,   253, 241, 2,   61,  19,  1,   53,  0,   3,   3,   0,   69,  5,   7,   6,   0,
    0,   64,  0,   167, 16,  0,   235, 0,   3,   3,   0,   69,  5,   9,   6,   0,   0,   72,  0,   168, 253, 19,  1,
    53,  0,   3,   3,   0,   69,  5,   7,   6,   0,   0,   64,  0,   227, 254, 254, 254, 254, 248, 246, 4,   241, 2,
    34,  7,   1,   53,  0,   3,   3,   0,   93,  5,   7,   4,   2,   0,   64,  0,   161, 15,  241, 2,   30,  0,   1,
    34,  0,   1,   1,   0,   91,  5,   6,   4,   2,   0,   88,  0,   162, 16,  254, 241, 2,   31,  0,   1,   20,  0,
    1,   1,   0,   90,  5,   2,   4,   2,   0,   72,  0,   164, 17,  254, 241, 2,   32,  0,   1,   43,  0,   1,   1,
    0,   90,  0,   8,   4,   2,   0,   72,  0,   163, 18,  254, 253, 241, 2,   60,  16,  1,   57,  0,   3,   3,   0,
    89,  0,   6,   6,   0,   0,   72,  0,   21,  16,  1,   58,  0,   3,   3,   0,   89,  0,   8,   6,   0,   0,   88,
    0,   40,  0,   1,   63,  0,   3,   3,   0,   91,  5,   5,   4,   2,   0,   72,  0,   41,  8,   16,  0,   235, 0,
    3,   3,   0,   88,  0,   11,  6,   0,   0,   72,  0,   42,  23,  1,   53,  0,   3,   3,   5,   93,  5,   7,   6,
    0,   0,   64,  0,   43,  253, 241, 2,   61,  16,  0,   235, 0,   3,   3,   5,   93,  5,   7,   6,   0,   0,   72,
    0,   169, 16,  1,   57,  0,   3,   3,   0,   89,  0,   6,   6,   0,   0,   72,  0,   170, 253, 23,  1,   53,  0,
    3,   3,   5,   93,  5,   7,   6,   0,   0,   64,  0,   227, 16,  0,   235, 0,   3,   3,   0,   88,  0,   13,  6,
    0,   0,   72,  0,   228, 254, 254, 254, 248, 246, 5,   241, 2,   60,  3,   1,   53,  0,   3,   3,   0,   127, 5,
    7,   4,   2,   0,   64,  0,   160, 20,  253, 241, 2,   61,  0,   0,   235, 0,   3,   3,   0,   127, 5,   7,   4,
    2,   0,   72,  255, 255, 19,  253, 254, 254, 248, 246, 6,   241, 2,   59,  17,  0,   247, 0,   3,   3,   0,   38,
    0,   29,  6,   0,   0,   72,  0,   29,  18,  0,   243, 0,   3,   3,   5,   38,  0,   29,  6,   0,   0,   72,  0,
    30,  254, 248, 246, 7,   241, 2,   59,  16,  1,   19,  0,   1,   1,   5,   88,  5,   30,  6,   0,   0,   88,  0,
    6,   16,  1,   19,  0,   1,   1,   5,   90,  5,   30,  6,   0,   0,   88,  0,   7,   16,  1,   19,  0,   1,   1,
    5,   95,  5,   30,  6,   0,   0,   88,  0,   8,   16,  1,   19,  0,   1,   1,   5,   97,  5,   30,  6,   0,   0,
    88,  0,   9,   253, 241, 2,   60,  21,  0,   169, 0,   1,   1,   0,   103, 0,   30,  6,   0,   0,   0,   0,   37,
    16,  1,   19,  0,   1,   1,   5,   88,  5,   30,  6,   0,   0,   88,  0,   6,   16,  1,   19,  0,   1,   1,   5,
    90,  5,   30,  6,   0,   0,   88,  0,   7,   16,  1,   19,  0,   1,   1,   5,   95,  5,   30,  6,   0,   0,   88,
    0,   38,  16,  1,   19,  0,   1,   1,   5,   97,  5,   30,  6,   0,   0,   88,  0,   39,  253, 241, 2,   60,  16,
    1,   19,  0,   1,   1,   5,   88,  5,   30,  6,   0,   0,   88,  0,   6,   16,  1,   19,  0,   1,   1,   5,   90,
    5,   30,  6,   0,   0,   88,  0,   165, 16,  1,   19,  0,   1,   1,   5,   95,  5,   30,  6,   0,   0,   88,  0,
    38,  16,  1,   19,  0,   1,   1,   5,   97,  5,   30,  6,   0,   0,   88,  0,   166, 253, 254, 254, 254, 248, 246,
    8,   241, 2,   59,  253, 241, 2,   60,  17,  0,   247, 0,   3,   3,   0,   156, 0,   29,  6,   0,   0,   72,  0,
    221, 18,  0,   243, 0,   3,   3,   5,   156, 0,   29,  6,   0,   0,   72,  0,   220, 254, 254, 248, 246, 9,   241,
    2,   34,  241, 2,   30,  1,   0,   233, 0,   3,   3,   0,   200, 0,   20,  4,   2,   0,   88,  255, 255, 23,  112,
    1,   34,  3,   3,   0,   192, 5,   15,  4,   2,   0,   200, 255, 255, 26,  0,   241, 2,   52,  114, 1,   19,  3,
    3,   5,   193, 5,   15,  4,   2,   0,   216, 255, 255, 29,  3,   253, 115, 1,   19,  3,   3,   5,   193, 5,   15,
    4,   2,   0,   216, 255, 255, 29,  3,   254, 241, 2,   51,  114, 1,   19,  3,   3,   5,   199, 5,   15,  4,   2,
    0,   216, 255, 255, 30,  4,   253, 115, 1,   19,  3,   3,   5,   199, 5,   15,  4,   2,   0,   216, 255, 255, 30,
    4,   254, 253, 241, 2,   31,  1,   0,   233, 0,   3,   3,   0,   200, 0,   20,  4,   2,   0,   88,  255, 255, 28,
    112, 1,   20,  3,   3,   0,   192, 5,   15,  4,   2,   0,   200, 255, 255, 31,  1,   241, 2,   52,  114, 1,   19,
    3,   3,   5,   193, 5,   15,  4,   2,   0,   216, 255, 255, 29,  3,   253, 115, 1,   19,  3,   3,   5,   193, 5,
    15,  4,   2,   0,   216, 255, 255, 29,  3,   254, 241, 2,   51,  114, 1,   19,  3,   3,   5,   199, 5,   15,  4,
    2,   0,   216, 255, 255, 30,  4,   253, 115, 1,   19,  3,   3,   5,   199, 5,   15,  4,   2,   0,   216, 255, 255,
    30,  4,   254, 253, 241, 2,   32,  1,   0,   233, 0,   1,   1,   0,   200, 0,   20,  4,   2,   0,   88,  255, 255,
    32,  112, 1,   43,  3,   3,   0,   192, 5,   15,  4,   2,   0,   200, 255, 255, 35,  2,   241, 2,   52,  114, 1,
    19,  3,   3,   5,   193, 5,   15,  4,   2,   0,   216, 255, 255, 33,  3,   253, 115, 1,   19,  3,   3,   5,   193,
    5,   15,  4,   2,   0,   216, 255, 255, 33,  3,   254, 241, 2,   51,  114, 1,   19,  3,   3,   5,   199, 5,   15,
    4,   2,   0,   216, 255, 255, 34,  4,   253, 115, 1,   19,  3,   3,   5,   199, 5,   15,  4,   2,   0,   216, 255,
    255, 34,  4,   254, 253, 254, 254, 254, 253, 254, 248, 245, 255};

u8 g_AreaScript0[AREA079_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA079_SCRIPT_1_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript2[AREA079_SCRIPT_2_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript3[AREA079_SCRIPT_3_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript4[AREA079_SCRIPT_4_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript5[AREA079_SCRIPT_5_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript6[AREA079_SCRIPT_6_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript7[AREA079_SCRIPT_7_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript8[AREA079_SCRIPT_8_BYTES] = {244, 4, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript9[AREA079_SCRIPT_9_BYTES] = {95,  95,  95,  95,  227, 105, 227, 110, 95,  227, 106,
                                            227, 111, 95,  95,  227, 107, 162, 161, 2,   40,  162,
                                            161, 5,   227, 114, 227, 115, 95,  162, 255, 0};

u8 g_AreaScript10[AREA079_SCRIPT_10_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript11[AREA079_SCRIPT_11_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript12[AREA079_SCRIPT_12_BYTES] = {161, 10,  95, 95,  14, 1,   0,   0, 253, 251,
                                              95,  235, 95, 252, 95, 162, 255, 0, 0,   0};

u8 g_AreaScript13[AREA079_SCRIPT_13_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript14[AREA079_SCRIPT_14_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript15[AREA079_SCRIPT_15_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript16[AREA079_SCRIPT_16_BYTES] = {201, 1,   161, 10, 95,  95, 95,  14, 2, 1,
                                              0,   253, 95,  95, 160, 20, 255, 0,  0, 0};

u8 g_AreaScript17[AREA079_SCRIPT_17_BYTES] = {201, 1,   161, 11, 95,  95, 95,  14, 3, 0,
                                              0,   253, 95,  95, 160, 20, 255, 0,  0, 0};

u8 g_AreaScript18[AREA079_SCRIPT_18_BYTES] = {201, 1,  161, 12, 95, 95, 95, 24,  95, 95, 14,  1,  0,   0,
                                              253, 95, 95,  14, 3,  0,  0,  253, 95, 95, 160, 20, 255, 0};

u8 g_AreaScript19[AREA079_SCRIPT_19_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript20[AREA079_SCRIPT_20_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript21[AREA079_SCRIPT_21_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript22[AREA079_SCRIPT_22_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript23[AREA079_SCRIPT_23_BYTES] = {161, 21, 14, 6,   0,   0,  253, 14, 4,   0,  0,   253, 162, 14,
                                              1,   1,  0,  253, 178, 10, 95,  95, 95,  95, 95,  178, 10,  95,
                                              95,  95, 95, 95,  178, 10, 161, 26, 178, 9,  255, 0};

u8 g_AreaScript24[AREA079_SCRIPT_24_BYTES] = {244, 0, 0, 0, 161, 26, 255, 0};

u8 g_AreaScript25[AREA079_SCRIPT_25_BYTES] = {244, 0, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript26[AREA079_SCRIPT_26_BYTES] = {161, 24, 14,  1,   0, 1,  201, 3,   43,  238, 14, 0,
                                              0,   0,  253, 201, 0, 95, 95,  162, 255, 0,   0,  0};

u8 g_AreaScript27[AREA079_SCRIPT_27_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript28[AREA079_SCRIPT_28_BYTES] = {178, 8,  161, 21, 14,  6,   0,   0,  253, 14, 4,   0,  0,   253, 162,
                                              14,  1,  1,   0,  253, 178, 10,  95, 95,  95, 95,  95, 178, 10,  95,
                                              95,  95, 95,  95, 178, 10,  161, 26, 178, 9,  255, 0,  0,   0};

u8 g_AreaScript29[AREA079_SCRIPT_29_BYTES] = {244, 0, 0, 0, 161, 26, 255, 0};

u8 g_AreaScript30[AREA079_SCRIPT_30_BYTES] = {244, 0, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript31[AREA079_SCRIPT_31_BYTES] = {161, 24, 14,  1,   0, 1,  201, 3,   43,  238, 14, 0,
                                              0,   0,  253, 201, 0, 95, 95,  162, 255, 0,   0,  0};

u8 g_AreaScript32[AREA079_SCRIPT_32_BYTES] = {178, 8,  161, 21, 14,  6,   0,   0,  253, 14, 4,   0,  0,   253, 162,
                                              14,  1,  1,   0,  253, 178, 10,  95, 95,  95, 95,  95, 178, 10,  95,
                                              95,  95, 95,  95, 178, 10,  161, 26, 178, 9,  255, 0,  0,   0};

u8 g_AreaScript33[AREA079_SCRIPT_33_BYTES] = {244, 0, 0, 0, 161, 26, 255, 0};

u8 g_AreaScript34[AREA079_SCRIPT_34_BYTES] = {244, 0, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript35[AREA079_SCRIPT_35_BYTES] = {161, 24, 14, 2, 0, 1, 201, 3, 43, 238, 201, 0, 95, 95, 162, 255};

u8* g_AreaScripts[AREA079_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,
    g_AreaScript6,  g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11,
    g_AreaScript12, g_AreaScript13, g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17,
    g_AreaScript18, g_AreaScript19, g_AreaScript20, g_AreaScript21, g_AreaScript22, g_AreaScript23,
    g_AreaScript24, g_AreaScript25, g_AreaScript26, g_AreaScript27, g_AreaScript28, g_AreaScript29,
    g_AreaScript30, g_AreaScript31, g_AreaScript32, g_AreaScript33, g_AreaScript34, g_AreaScript35};

u8 g_AreaScript14_0[AREA079_SCRIPT_14_0_BYTES] = {3, 0, 1, 6, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA079_SCRIPT_14_1_BYTES] = {3, 0, 1, 5, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA079_SCRIPT_14_2_BYTES] = {3, 0, 1, 6, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA079_SCRIPT_14_3_BYTES] = {3, 0, 1, 5, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA079_SCRIPT_14_4_BYTES] = {3, 0, 1, 6, 12, 13, 14, 0};

u8 g_AreaScript14_5[AREA079_SCRIPT_14_5_BYTES] = {3, 0, 1, 6, 15, 16, 17, 0};

u8 g_AreaScript14_6[AREA079_SCRIPT_14_6_BYTES] = {3, 0, 1, 6, 18, 19, 20, 0};

u8 g_AreaScript14_7[AREA079_SCRIPT_14_7_BYTES] = {3, 0, 1, 5, 21, 22, 23, 0};

u8 g_AreaScript14_8[AREA079_SCRIPT_14_8_BYTES] = {3, 0, 1, 5, 24, 25, 26, 0};

u8 g_AreaScript14_9[AREA079_SCRIPT_14_9_BYTES] = {3, 0, 1, 5, 27, 28, 29, 0};

u8 g_AreaScript14_10[AREA079_SCRIPT_14_10_BYTES] = {1, 0, 30, 0};

u8 g_AreaScript14_11[AREA079_SCRIPT_14_11_BYTES] = {1, 1, 31, 0};

u8 g_AreaScript14_12[AREA079_SCRIPT_14_12_BYTES] = {1, 5, 32, 0};

u8 g_AreaScript14_13[AREA079_SCRIPT_14_13_BYTES] = {1, 6, 33, 0};

u8 g_AreaScript14_14[AREA079_SCRIPT_14_14_BYTES] = {131, 34, 35, 36};

u8 g_AreaScript14_15[AREA079_SCRIPT_14_15_BYTES] = {3, 0, 1, 6, 37, 38, 39, 0};

u8 g_AreaScript14_16[AREA079_SCRIPT_14_16_BYTES] = {3, 0, 1, 5, 40, 41, 42, 0};

u8 g_AreaScript14_17[AREA079_SCRIPT_14_17_BYTES] = {3, 0, 1, 6, 43, 44, 45, 0};

u8 g_AreaScript14_18[AREA079_SCRIPT_14_18_BYTES] = {3, 0, 1, 5, 46, 47, 48, 0};

u8 g_AreaScript14_19[AREA079_SCRIPT_14_19_BYTES] = {129, 49, 0, 0};

u8 g_AreaScript14_20[AREA079_SCRIPT_14_20_BYTES] = {3, 0, 1, 6, 50, 51, 52, 0};

u8 g_AreaScript14_21[AREA079_SCRIPT_14_21_BYTES] = {3, 0, 1, 6, 53, 54, 55, 0};

u8 g_AreaScript14_22[AREA079_SCRIPT_14_22_BYTES] = {3, 0, 1, 6, 56, 57, 58, 0};

u8 g_AreaScript14_23[AREA079_SCRIPT_14_23_BYTES] = {3, 0, 1, 6, 59, 60, 61, 0};

u8 g_AreaScript14_24[AREA079_SCRIPT_14_24_BYTES] = {3, 0, 1, 6, 62, 63, 64, 0};

u8 g_AreaScript14_25[AREA079_SCRIPT_14_25_BYTES] = {3, 0, 1, 6, 65, 66, 67, 0};

u8 g_AreaScript14_26[AREA079_SCRIPT_14_26_BYTES] = {3, 0, 1, 5, 68, 69, 70, 0};

u8 g_AreaScript14_27[AREA079_SCRIPT_14_27_BYTES] = {3, 0, 1, 5, 71, 72, 73, 0};

u8 g_AreaScript14_28[AREA079_SCRIPT_14_28_BYTES] = {3, 0, 1, 5, 74, 75, 76, 0};

u8 g_AreaScript14_29[AREA079_SCRIPT_14_29_BYTES] = {3, 0, 1, 5, 77, 78, 79, 0};

u8 g_AreaScript14_30[AREA079_SCRIPT_14_30_BYTES] = {3, 0, 1, 5, 80, 81, 82, 0};

u8 g_AreaScript14_31[AREA079_SCRIPT_14_31_BYTES] = {3, 0, 1, 5, 83, 84, 85, 0};

u8 g_AreaScript14_32[AREA079_SCRIPT_14_32_BYTES] = {3, 0, 1, 6, 86, 87, 88, 0};

u8 g_AreaScript14_33[AREA079_SCRIPT_14_33_BYTES] = {3, 0, 1, 6, 89, 90, 91, 0};

u8 g_AreaScript14_34[AREA079_SCRIPT_14_34_BYTES] = {3, 0, 1, 6, 92, 93, 94, 0};

u8 g_AreaScript14_35[AREA079_SCRIPT_14_35_BYTES] = {3, 0, 1, 6, 95, 96, 97, 0};

u8 g_AreaScript14_36[AREA079_SCRIPT_14_36_BYTES] = {3, 0, 1, 6, 98, 99, 100, 0};

u8 g_AreaScript14_37[AREA079_SCRIPT_14_37_BYTES] = {3, 0, 1, 6, 101, 102, 103, 0};

u8 g_AreaScript14_38[AREA079_SCRIPT_14_38_BYTES] = {3, 0, 1, 5, 104, 105, 106, 0};

u8 g_AreaScript14_39[AREA079_SCRIPT_14_39_BYTES] = {3, 0, 1, 5, 107, 108, 109, 0};

u8 g_AreaScript14_40[AREA079_SCRIPT_14_40_BYTES] = {3, 0, 1, 5, 110, 111, 112, 0};

u8 g_AreaScript14_41[AREA079_SCRIPT_14_41_BYTES] = {3, 0, 1, 5, 113, 114, 115, 0};

u8 g_AreaScript14_42[AREA079_SCRIPT_14_42_BYTES] = {3, 0, 1, 5, 116, 117, 118, 0};

u8 g_AreaScript14_43[AREA079_SCRIPT_14_43_BYTES] = {3, 0, 1, 5, 119, 120, 121, 0};

u8 g_AreaScript14_44[AREA079_SCRIPT_14_44_BYTES] = {1, 0, 122, 0};

u8 g_AreaScript14_45[AREA079_SCRIPT_14_45_BYTES] = {1, 1, 123, 0};

u8 g_AreaScript14_46[AREA079_SCRIPT_14_46_BYTES] = {1, 5, 124, 0};

u8 g_AreaScript14_47[AREA079_SCRIPT_14_47_BYTES] = {1, 6, 125, 0};

u8 g_AreaScript14_48[AREA079_SCRIPT_14_48_BYTES] = {129, 126, 0, 0};

u8 g_AreaScript14_49[AREA079_SCRIPT_14_49_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_50[AREA079_SCRIPT_14_50_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_51[AREA079_SCRIPT_14_51_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_52[AREA079_SCRIPT_14_52_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_53[AREA079_SCRIPT_14_53_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_54[AREA079_SCRIPT_14_54_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_55[AREA079_SCRIPT_14_55_BYTES] = {161, 19, 239, 0};

u8 g_AreaScript14_56[AREA079_SCRIPT_14_56_BYTES] = {161, 19, 239, 0};

u8 g_AreaScript14_57[AREA079_SCRIPT_14_57_BYTES] = {161, 19, 239, 0};

u8 g_AreaScript14_58[AREA079_SCRIPT_14_58_BYTES] = {161, 19, 239, 0};

u8 g_AreaScript14_59[AREA079_SCRIPT_14_59_BYTES] = {161, 19, 239, 0};

u8 g_AreaScript14_60[AREA079_SCRIPT_14_60_BYTES] = {161, 19, 239, 0};

u8 g_AreaScript14_61[AREA079_SCRIPT_14_61_BYTES] = {
    13, 69, 0,  4, 0, 56, 14, 81, 0,  1, 95, 95, 95, 95, 178, 10,  178, 8,   161, 1,   95, 14,  33,  0,
    0,  88, 14, 5, 0, 0,  84, 14, 33, 0, 0,  88, 14, 5,  0,   0,   84,  95,  95,  228, 63, 72,  162, 161,
    3,  14, 35, 0, 0, 88, 14, 7,  0,  0, 88, 14, 19, 0,  0,   253, 251, 160, 10,  161, 99, 239, 0,   0};

u8 g_AreaScript14_62[AREA079_SCRIPT_14_62_BYTES] = {13, 73, 0,  7,  0, 56,  14,  33,  0,  0,   253, 161,
                                                    2,  14, 49, 0,  0, 253, 227, 55,  14, 5,   0,   0,
                                                    95, 95, 14, 33, 0, 0,   162, 161, 99, 239, 0,   0};

u8 g_AreaScript14_63[AREA079_SCRIPT_14_63_BYTES] = {13, 73, 0, 9, 0, 40, 14, 74, 0, 1, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_64[AREA079_SCRIPT_14_64_BYTES] = {13, 69, 0,   4,  0,   56, 14,  81, 0,   1, 95, 95,
                                                    95, 95, 178, 10, 178, 8,  161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_65[AREA079_SCRIPT_14_65_BYTES] = {13,  73, 0,  7,   0,   56,  14,  33, 0,   0,  161, 1,  95, 95,
                                                    14,  5,  0,  0,   253, 228, 76,  76, 95,  95, 64,  56, 48, 40,
                                                    227, 56, 14, 107, 0,   0,   253, 95, 228, 48, 56,  64, 72, 95,
                                                    14,  19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_66[AREA079_SCRIPT_14_66_BYTES] = {13, 73, 0, 9, 0, 40, 14, 31, 0, 0, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_67[AREA079_SCRIPT_14_67_BYTES] = {13,  69, 0,   4, 0,   56, 14,  81, 0,  1,   95,  95, 95,  95,
                                                    178, 10, 178, 8, 161, 2,  146, 0,  28, 159, 161, 99, 239, 0};

u8 g_AreaScript14_68[AREA079_SCRIPT_14_68_BYTES] = {13,  73, 0,  7,   0,  56, 14,  33,  0,  0,   161, 2,
                                                    146, 0,  28, 159, 95, 95, 162, 161, 99, 239, 0,   0};

u8 g_AreaScript14_69[AREA079_SCRIPT_14_69_BYTES] = {
    13, 73, 0,  9,   0, 40,  14, 74, 0,  1,  161, 1,  95, 95, 95, 162, 161, 3,   14,  75, 0,   0,  253, 227,
    60, 95, 95, 232, 4, 228, 19, 77, 95, 95, 227, 61, 14, 19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0};

u8 g_AreaScript14_70[AREA079_SCRIPT_14_70_BYTES] = {
    13, 69, 0,  4, 0, 56, 14, 81, 0,  1, 95, 95, 95, 95, 178, 10,  178, 8,   161, 1,   95, 14,  33,  0,
    0,  88, 14, 5, 0, 0,  84, 14, 33, 0, 0,  88, 14, 5,  0,   0,   84,  95,  95,  228, 63, 72,  162, 161,
    3,  14, 35, 0, 0, 88, 14, 7,  0,  0, 88, 14, 19, 0,  0,   253, 251, 160, 10,  161, 99, 239, 0,   0};

u8 g_AreaScript14_71[AREA079_SCRIPT_14_71_BYTES] = {13, 73, 0,  7,  0, 56,  14,  33,  0,  0,   253, 161,
                                                    2,  14, 49, 0,  0, 253, 227, 55,  14, 5,   0,   0,
                                                    95, 95, 14, 33, 0, 0,   162, 161, 99, 239, 0,   0};

u8 g_AreaScript14_72[AREA079_SCRIPT_14_72_BYTES] = {13, 73, 0, 9, 0, 40, 14, 89, 0, 1, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_73[AREA079_SCRIPT_14_73_BYTES] = {13, 69, 0,   4,  0,   56, 14,  81, 0,   1, 95, 95,
                                                    95, 95, 178, 10, 178, 8,  161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_74[AREA079_SCRIPT_14_74_BYTES] = {13,  73, 0,  7,   0,   56,  14,  33, 0,   0,  161, 1,  95, 95,
                                                    14,  5,  0,  0,   253, 228, 76,  76, 95,  95, 64,  56, 48, 40,
                                                    227, 56, 14, 107, 0,   0,   253, 95, 228, 48, 56,  64, 72, 95,
                                                    14,  19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_75[AREA079_SCRIPT_14_75_BYTES] = {13, 73, 0, 9, 0, 40, 14, 89, 0, 1, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_76[AREA079_SCRIPT_14_76_BYTES] = {13,  69, 0,   4, 0,   56, 14, 81,  0,   1,  95,  95, 95, 95,
                                                    178, 10, 178, 8, 161, 2,  14, 33,  0,   0,  88,  14, 5,  0,
                                                    0,   84, 161, 4, 147, 0,  28, 159, 161, 99, 239, 0};

u8 g_AreaScript14_77[AREA079_SCRIPT_14_77_BYTES] = {13, 73,  0, 7,  0,   56,  14,  33, 0,   0,  161, 2,
                                                    14, 33,  0, 0,  88,  14,  5,   0,  0,   84, 162, 161,
                                                    4,  147, 0, 28, 159, 162, 161, 99, 239, 0,  0,   0};

u8 g_AreaScript14_78[AREA079_SCRIPT_14_78_BYTES] = {
    13,  73,  0,  9,   0,  40, 14,  89, 0,  1,  161, 1,  95, 95,  95,  95,  145, 0,   40,  159, 14, 47,  0,
    0,   88,  14, 3,   0,  0,  84,  14, 39, 0,  0,   88, 14, 3,   0,   0,   84,  14,  47,  0,   0,  88,  14,
    3,   0,   0,  84,  14, 39, 0,   0,  88, 14, 3,   0,  0,  84,  227, 57,  95,  95,  162, 161, 3,  227, 58,
    162, 161, 5,  228, 19, 77, 227, 59, 95, 14, 19,  0,  0,  253, 251, 160, 10,  161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_79[AREA079_SCRIPT_14_79_BYTES] = {
    13, 202, 0,  16, 0,   72, 95, 95, 74, 95,  95,  95, 95,  162, 161, 23,  227, 66,  95, 95, 162, 161,
    25, 147, 0,  28, 159, 74, 17, 72, 95, 162, 222, 0,  162, 161, 28,  14,  51,  0,   0,  84, 14,  7,
    0,  0,   82, 14, 43,  0,  0,  84, 14, 7,   0,   0,  82,  160, 29,  161, 99,  239, 0,  0};

u8 g_AreaScript14_80[AREA079_SCRIPT_14_80_BYTES] = {
    13, 202, 0,  16, 0,   72, 95, 95, 74, 95,  95,  95, 95,  162, 161, 23,  227, 66,  95, 95, 162, 161,
    25, 147, 0,  28, 159, 74, 17, 72, 95, 162, 222, 0,  162, 161, 28,  14,  51,  0,   0,  84, 14,  7,
    0,  0,   82, 14, 43,  0,  0,  84, 14, 7,   0,   0,  82,  160, 29,  161, 99,  239, 0,  0};

u8 g_AreaScript14_81[AREA079_SCRIPT_14_81_BYTES] = {
    13, 202, 0,  16, 0,   72, 95, 95, 74, 95,  95,  95, 95,  162, 161, 23,  227, 66,  95, 95, 162, 161,
    25, 147, 0,  40, 159, 74, 17, 72, 95, 162, 222, 0,  162, 161, 28,  14,  51,  0,   0,  84, 14,  7,
    0,  0,   82, 14, 43,  0,  0,  84, 14, 7,   0,   0,  82,  160, 29,  161, 99,  239, 0,  0};

u8 g_AreaScript14_82[AREA079_SCRIPT_14_82_BYTES] = {
    13, 202, 0,  16, 0,   72, 95, 95, 74, 95,  95,  95, 95,  162, 161, 23,  227, 66,  95, 95, 162, 161,
    25, 147, 0,  20, 159, 74, 17, 72, 95, 162, 222, 0,  162, 161, 28,  14,  51,  0,   0,  84, 14,  7,
    0,  0,   82, 14, 43,  0,  0,  84, 14, 7,   0,   0,  82,  160, 29,  161, 99,  239, 0,  0};

u8 g_AreaScript14_83[AREA079_SCRIPT_14_83_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_84[AREA079_SCRIPT_14_84_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_85[AREA079_SCRIPT_14_85_BYTES] = {13, 0, 0, 0, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_86[AREA079_SCRIPT_14_86_BYTES] = {
    13, 71, 0,   8,  0,   40, 161, 1,   14, 31, 0,  0,  88,  14, 3,   0, 0,  84,  14,  31, 0,   0,   88,  14, 3,  0,
    0,  84, 161, 2,  145, 0,  28,  228, 32, 24, 16, 72, 161, 3,  147, 0, 28, 159, 161, 5,  40,  162, 161, 8,  14, 31,
    0,  0,  88,  14, 3,   0,  0,   84,  14, 31, 0,  0,  88,  14, 3,   0, 0,  84,  161, 9,  239, 0,   0,   0};

u8 g_AreaScript14_87[AREA079_SCRIPT_14_87_BYTES] = {
    13,  73, 0,  7,   0,  56,  95, 95, 95,  95,  14,  88, 0,   0,  253, 228, 56, 227, 1,  162, 161, 2,
    228, 64, 72, 161, 3,  147, 0,  28, 159, 161, 4,   14, 35,  0,  0,   88,  14, 7,   0,  0,   84,  14,
    35,  0,  0,  88,  14, 7,   0,  0,  84,  162, 161, 7,  228, 64, 56,  95,  14, 49,  0,  0,   84,  14,
    5,   0,  0,  82,  14, 41,  0,  0,  84,  14,  5,   0,  0,   82, 14,  49,  0,  0,   84, 14,  5,   0,
    0,   82, 14, 41,  0,  0,   84, 14, 5,   0,   0,   82, 227, 4,  162, 161, 9,  239, 0,  0};

u8 g_AreaScript14_88[AREA079_SCRIPT_14_88_BYTES] = {
    13, 73, 0,   9,   0,  24, 161, 1,  14,  29,  0, 0,  88,  14,  1, 0,   0,   84,  14,  29, 0,   0,   88, 14, 1,  0,
    0,  88, 162, 228, 16, 72, 227, 2,  162, 147, 0, 20, 159, 227, 3, 162, 161, 6,   16,  24, 162, 161, 8,  14, 29, 0,
    0,  88, 14,  1,   0,  0,  84,  14, 29,  0,   0, 88, 14,  1,   0, 0,   84,  162, 161, 9,  239, 0,   0,  0};

u8 g_AreaScript14_89[AREA079_SCRIPT_14_89_BYTES] = {
    13, 71, 0,   8,  0,   40, 161, 1,   14, 31, 0,  0,  88,  14, 3,   0, 0,  84,  14,  31, 0,   0,   88,  14, 3,  0,
    0,  84, 161, 2,  145, 0,  28,  228, 32, 24, 16, 72, 161, 3,  147, 0, 28, 159, 161, 5,  40,  162, 161, 8,  14, 31,
    0,  0,  88,  14, 3,   0,  0,   84,  14, 31, 0,  0,  88,  14, 3,   0, 0,  84,  161, 9,  239, 0,   0,   0};

u8 g_AreaScript14_90[AREA079_SCRIPT_14_90_BYTES] = {
    13,  73, 0,  7,   0,  56,  95, 95, 95,  95,  14,  88, 0,   0,  253, 228, 56, 227, 1,  162, 161, 2,
    228, 64, 72, 161, 3,  147, 0,  28, 159, 161, 4,   14, 35,  0,  0,   88,  14, 7,   0,  0,   84,  14,
    35,  0,  0,  88,  14, 7,   0,  0,  84,  162, 161, 7,  228, 64, 56,  95,  14, 49,  0,  0,   84,  14,
    5,   0,  0,  82,  14, 41,  0,  0,  84,  14,  5,   0,  0,   82, 14,  49,  0,  0,   84, 14,  5,   0,
    0,   82, 14, 41,  0,  0,   84, 14, 5,   0,   0,   82, 227, 4,  162, 161, 9,  239, 0,  0};

u8 g_AreaScript14_91[AREA079_SCRIPT_14_91_BYTES] = {
    13, 73, 0,   9,   0,  24, 161, 1,  14,  29,  0, 0,  88,  14,  1, 0,   0,   84,  14,  29, 0,   0,   88, 14, 1,  0,
    0,  88, 162, 228, 16, 72, 227, 2,  162, 147, 0, 44, 159, 227, 3, 162, 161, 6,   16,  24, 162, 161, 8,  14, 29, 0,
    0,  88, 14,  1,   0,  0,  84,  14, 29,  0,   0, 88, 14,  1,   0, 0,   84,  162, 161, 9,  239, 0,   0,  0};

u8 g_AreaScript14_92[AREA079_SCRIPT_14_92_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_93[AREA079_SCRIPT_14_93_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_94[AREA079_SCRIPT_14_94_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_95[AREA079_SCRIPT_14_95_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_96[AREA079_SCRIPT_14_96_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_97[AREA079_SCRIPT_14_97_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_98[AREA079_SCRIPT_14_98_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_99[AREA079_SCRIPT_14_99_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_100[AREA079_SCRIPT_14_100_BYTES] = {13,  73, 0,  7,   0,   56,  14,  33, 0,   0,  161, 1,  95, 95,
                                                      14,  5,  0,  0,   253, 228, 76,  76, 95,  95, 64,  56, 48, 40,
                                                      227, 56, 14, 107, 0,   0,   253, 95, 228, 48, 56,  64, 72, 95,
                                                      14,  19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_101[AREA079_SCRIPT_14_101_BYTES] = {13, 73, 0, 9, 0, 40, 14, 74, 0, 1, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_102[AREA079_SCRIPT_14_102_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_103[AREA079_SCRIPT_14_103_BYTES] = {13,  73, 0,  7,   0,  56, 14,  33,  0,  0,   161, 2,
                                                      146, 0,  28, 159, 95, 95, 162, 161, 99, 239, 0,   0};

u8 g_AreaScript14_104[AREA079_SCRIPT_14_104_BYTES] = {
    13, 73, 0,  9,   0, 40,  14, 74, 0,  1,  161, 1,  95, 95, 95, 162, 161, 3,   14,  75, 0,   0,  253, 227,
    60, 95, 95, 232, 4, 228, 19, 77, 95, 95, 227, 61, 14, 19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0};

u8 g_AreaScript14_105[AREA079_SCRIPT_14_105_BYTES] = {
    13, 69, 0,  4, 0, 56, 14, 81, 0,  1, 95, 95, 95, 95, 178, 10,  178, 8,   161, 1,   95, 14,  33,  0,
    0,  88, 14, 5, 0, 0,  84, 14, 33, 0, 0,  88, 14, 5,  0,   0,   84,  95,  95,  228, 63, 72,  162, 161,
    3,  14, 35, 0, 0, 88, 14, 7,  0,  0, 88, 14, 19, 0,  0,   253, 251, 160, 10,  161, 99, 239, 0,   0};

u8 g_AreaScript14_106[AREA079_SCRIPT_14_106_BYTES] = {13, 73,  0,  7,  0,  56,  14,  102, 0,   0, 253, 161,
                                                      2,  227, 55, 95, 95, 162, 161, 99,  239, 0, 0,   0};

u8 g_AreaScript14_107[AREA079_SCRIPT_14_107_BYTES] = {13, 73, 0, 9, 0, 40, 14, 33, 0, 0, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_108[AREA079_SCRIPT_14_108_BYTES] = {13, 69,  0,  4,   0,   56,  14, 81,  0, 1,   95,
                                                      95, 95,  95, 178, 10,  178, 8,  161, 2, 146, 0,
                                                      28, 159, 95, 95,  162, 161, 99, 239, 0, 0};

u8 g_AreaScript14_109[AREA079_SCRIPT_14_109_BYTES] = {13, 73, 0, 7, 0, 56, 14, 102, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_110[AREA079_SCRIPT_14_110_BYTES] = {
    13, 73, 0,  9,   0, 40,  14, 74, 0,  1,  161, 1,  95, 95, 95,  162, 161, 3,  14,  75, 0,   0, 253, 227,
    60, 95, 95, 232, 4, 228, 19, 77, 95, 95, 14,  19, 0,  0,  253, 251, 160, 10, 161, 99, 239, 0, 0,   0};

u8 g_AreaScript14_111[AREA079_SCRIPT_14_111_BYTES] = {
    13, 69, 0,  4, 0, 56, 14, 81, 0,  1, 95, 95, 95, 95, 178, 10,  178, 8,   161, 1,   95, 14,  33,  0,
    0,  88, 14, 5, 0, 0,  84, 14, 33, 0, 0,  88, 14, 5,  0,   0,   84,  95,  95,  228, 63, 72,  162, 161,
    3,  14, 35, 0, 0, 88, 14, 7,  0,  0, 88, 14, 19, 0,  0,   253, 251, 160, 10,  161, 99, 239, 0,   0};

u8 g_AreaScript14_112[AREA079_SCRIPT_14_112_BYTES] = {13, 73, 0,  7,  0, 56,  14,  33,  0,  0,   253, 161,
                                                      2,  14, 49, 0,  0, 253, 227, 55,  14, 5,   0,   0,
                                                      95, 95, 14, 33, 0, 0,   162, 161, 99, 239, 0,   0};

u8 g_AreaScript14_113[AREA079_SCRIPT_14_113_BYTES] = {13, 73, 0, 9, 0, 40, 14, 76, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_114[AREA079_SCRIPT_14_114_BYTES] = {13, 69, 0,   4,  0,   56, 14,  81, 0,   1, 95, 95,
                                                      95, 95, 178, 10, 178, 8,  161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_115[AREA079_SCRIPT_14_115_BYTES] = {13,  73, 0,  7,   0,   56,  14,  33, 0,   0,  161, 1,  95, 95,
                                                      14,  5,  0,  0,   253, 228, 76,  76, 95,  95, 64,  56, 48, 40,
                                                      227, 56, 14, 107, 0,   0,   253, 95, 228, 48, 56,  64, 72, 95,
                                                      14,  19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_116[AREA079_SCRIPT_14_116_BYTES] = {13, 73, 0, 9, 0, 40, 14, 76, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_117[AREA079_SCRIPT_14_117_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_118[AREA079_SCRIPT_14_118_BYTES] = {13,  73, 0,  7,   0,   56,  14,  33, 0,   0,  161, 1,  95, 95,
                                                      14,  5,  0,  0,   253, 228, 76,  76, 95,  95, 64,  56, 48, 40,
                                                      227, 56, 14, 107, 0,   0,   253, 95, 228, 48, 56,  64, 72, 95,
                                                      14,  19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_119[AREA079_SCRIPT_14_119_BYTES] = {13, 73, 0, 9, 0, 40, 14, 89, 0, 1, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_120[AREA079_SCRIPT_14_120_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_121[AREA079_SCRIPT_14_121_BYTES] = {13, 73,  0, 7,  0,   56,  14,  33, 0,   0,  161, 2,
                                                      14, 33,  0, 0,  88,  14,  5,   0,  0,   84, 162, 161,
                                                      4,  147, 0, 28, 159, 162, 161, 99, 239, 0,  0,   0};

u8 g_AreaScript14_122[AREA079_SCRIPT_14_122_BYTES] = {
    13,  73,  0,  9,   0,  40, 14,  89, 0,  1,  161, 1,  95, 95,  95,  95,  145, 0,   40,  159, 14, 47,  0,
    0,   88,  14, 3,   0,  0,  84,  14, 39, 0,  0,   88, 14, 3,   0,   0,   84,  14,  47,  0,   0,  88,  14,
    3,   0,   0,  84,  14, 39, 0,   0,  88, 14, 3,   0,  0,  84,  227, 57,  95,  95,  162, 161, 3,  227, 58,
    162, 161, 5,  228, 19, 77, 227, 59, 95, 14, 19,  0,  0,  253, 251, 160, 10,  161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_123[AREA079_SCRIPT_14_123_BYTES] = {
    13, 69, 0,  4, 0, 56, 14, 81, 0,  1, 95, 95, 95, 95, 178, 10,  178, 8,   161, 1,   95, 14,  33,  0,
    0,  88, 14, 5, 0, 0,  84, 14, 33, 0, 0,  88, 14, 5,  0,   0,   84,  95,  95,  228, 63, 72,  162, 161,
    3,  14, 35, 0, 0, 88, 14, 7,  0,  0, 88, 14, 19, 0,  0,   253, 251, 160, 10,  161, 99, 239, 0,   0};

u8 g_AreaScript14_124[AREA079_SCRIPT_14_124_BYTES] = {13, 73,  0,  7,  0,  56,  14,  102, 0,   0, 253, 161,
                                                      2,  227, 55, 95, 95, 162, 161, 99,  239, 0, 0,   0};

u8 g_AreaScript14_125[AREA079_SCRIPT_14_125_BYTES] = {13, 73, 0, 9, 0, 40, 14, 89, 0, 1, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_126[AREA079_SCRIPT_14_126_BYTES] = {13,  69,  0, 4,   0, 56, 14,  81,  0,   1,  95,  95, 95, 95, 178,
                                                      10,  178, 8, 161, 2, 14, 33,  0,   0,   88, 14,  5,  0,  0,  84,
                                                      162, 161, 4, 147, 0, 28, 159, 162, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_127[AREA079_SCRIPT_14_127_BYTES] = {13, 73, 0, 7, 0, 56, 14, 102, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_128[AREA079_SCRIPT_14_128_BYTES] = {
    13,  73,  0,  9,   0,  40, 14,  89, 0,  1,  161, 1,  95, 95,  95,  95,  145, 0,   40,  159, 14, 47,  0,
    0,   88,  14, 3,   0,  0,  84,  14, 39, 0,  0,   88, 14, 3,   0,   0,   84,  14,  47,  0,   0,  88,  14,
    3,   0,   0,  84,  14, 39, 0,   0,  88, 14, 3,   0,  0,  84,  227, 57,  95,  95,  162, 161, 3,  227, 58,
    162, 161, 5,  228, 19, 77, 227, 59, 95, 14, 19,  0,  0,  253, 251, 160, 10,  161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_129[AREA079_SCRIPT_14_129_BYTES] = {
    13, 69, 0,  4, 0, 56, 14, 81, 0,  1, 95, 95, 95, 95, 178, 10,  178, 8,   161, 1,   95, 14,  33,  0,
    0,  88, 14, 5, 0, 0,  84, 14, 33, 0, 0,  88, 14, 5,  0,   0,   84,  95,  95,  228, 63, 72,  162, 161,
    3,  14, 35, 0, 0, 88, 14, 7,  0,  0, 88, 14, 19, 0,  0,   253, 251, 160, 10,  161, 99, 239, 0,   0};

u8 g_AreaScript14_130[AREA079_SCRIPT_14_130_BYTES] = {13, 73, 0,  7,  0, 56,  14,  33,  0,  0,   253, 161,
                                                      2,  14, 49, 0,  0, 253, 227, 55,  14, 5,   0,   0,
                                                      95, 95, 14, 33, 0, 0,   162, 161, 99, 239, 0,   0};

u8 g_AreaScript14_131[AREA079_SCRIPT_14_131_BYTES] = {13, 73, 0, 9, 0, 40, 14, 93, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_132[AREA079_SCRIPT_14_132_BYTES] = {13, 69, 0,   4,  0,   56, 14,  81, 0,   1, 95, 95,
                                                      95, 95, 178, 10, 178, 8,  161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_133[AREA079_SCRIPT_14_133_BYTES] = {13,  73, 0,  7,   0,   56,  14,  33, 0,   0,  161, 1,  95, 95,
                                                      14,  5,  0,  0,   253, 228, 76,  76, 95,  95, 64,  56, 48, 40,
                                                      227, 56, 14, 107, 0,   0,   253, 95, 228, 48, 56,  64, 72, 95,
                                                      14,  19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_134[AREA079_SCRIPT_14_134_BYTES] = {13, 73, 0, 9, 0, 40, 14, 93, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_135[AREA079_SCRIPT_14_135_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_136[AREA079_SCRIPT_14_136_BYTES] = {13, 73, 0, 7, 0, 56, 14, 102, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_137[AREA079_SCRIPT_14_137_BYTES] = {13, 73, 0,   9,   0,   40,  14,  74,  0,   1,   161, 1,  14, 75,
                                                      0,  0,  253, 227, 60,  95,  95,  232, 4,   228, 19,  77, 95, 95,
                                                      14, 19, 0,   0,   253, 251, 160, 10,  161, 99,  239, 0};

u8 g_AreaScript14_138[AREA079_SCRIPT_14_138_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_139[AREA079_SCRIPT_14_139_BYTES] = {13,  73, 0,  7,   0,   56,  14,  33, 0,   0,  161, 1,  95, 95,
                                                      14,  5,  0,  0,   253, 228, 76,  76, 95,  95, 64,  56, 48, 40,
                                                      227, 56, 14, 107, 0,   0,   253, 95, 228, 48, 56,  64, 72, 95,
                                                      14,  19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_140[AREA079_SCRIPT_14_140_BYTES] = {13, 73, 0, 9, 0, 40, 14, 76, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_141[AREA079_SCRIPT_14_141_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_142[AREA079_SCRIPT_14_142_BYTES] = {13, 73, 0, 7, 0, 56, 14, 102, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_143[AREA079_SCRIPT_14_143_BYTES] = {13, 73, 0,   9,   0,   40,  14,  74,  0,   1,   161, 1,  14, 75,
                                                      0,  0,  253, 227, 60,  95,  95,  232, 4,   228, 19,  77, 95, 95,
                                                      14, 19, 0,   0,   253, 251, 160, 10,  161, 99,  239, 0};

u8 g_AreaScript14_144[AREA079_SCRIPT_14_144_BYTES] = {
    13, 69, 0,  4, 0, 56, 14, 81, 0,  1, 95, 95, 95, 95, 178, 10,  178, 8,   161, 1,   95, 14,  33,  0,
    0,  88, 14, 5, 0, 0,  84, 14, 33, 0, 0,  88, 14, 5,  0,   0,   84,  95,  95,  228, 63, 72,  162, 161,
    3,  14, 35, 0, 0, 88, 14, 7,  0,  0, 88, 14, 19, 0,  0,   253, 251, 160, 10,  161, 99, 239, 0,   0};

u8 g_AreaScript14_145[AREA079_SCRIPT_14_145_BYTES] = {13, 73,  0,  7,  0,  56,  14,  102, 0,   0, 253, 161,
                                                      2,  227, 55, 95, 95, 162, 161, 99,  239, 0, 0,   0};

u8 g_AreaScript14_146[AREA079_SCRIPT_14_146_BYTES] = {13, 73, 0, 9, 0, 40, 14, 76, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_147[AREA079_SCRIPT_14_147_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_148[AREA079_SCRIPT_14_148_BYTES] = {13,  73, 0,  7,   0,   56,  14,  33, 0,   0,  161, 1,  95, 95,
                                                      14,  5,  0,  0,   253, 228, 76,  76, 95,  95, 64,  56, 48, 40,
                                                      227, 56, 14, 107, 0,   0,   253, 95, 228, 48, 56,  64, 72, 95,
                                                      14,  19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_149[AREA079_SCRIPT_14_149_BYTES] = {13, 73, 0, 9, 0, 40, 14, 76, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_150[AREA079_SCRIPT_14_150_BYTES] = {
    13, 69, 0,  4, 0, 56, 14, 81, 0,  1, 95, 95, 95, 95, 178, 10,  178, 8,   161, 1,   95, 14,  33,  0,
    0,  88, 14, 5, 0, 0,  84, 14, 33, 0, 0,  88, 14, 5,  0,   0,   84,  95,  95,  228, 63, 72,  162, 161,
    3,  14, 35, 0, 0, 88, 14, 7,  0,  0, 88, 14, 19, 0,  0,   253, 251, 160, 10,  161, 99, 239, 0,   0};

u8 g_AreaScript14_151[AREA079_SCRIPT_14_151_BYTES] = {13, 73,  0,  7,  0,  56,  14,  102, 0,   0, 253, 161,
                                                      2,  227, 55, 95, 95, 162, 161, 99,  239, 0, 0,   0};

u8 g_AreaScript14_152[AREA079_SCRIPT_14_152_BYTES] = {13, 73, 0, 9, 0, 40, 14, 76, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_153[AREA079_SCRIPT_14_153_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_154[AREA079_SCRIPT_14_154_BYTES] = {13, 73, 0, 7, 0, 56, 14, 102, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_155[AREA079_SCRIPT_14_155_BYTES] = {
    13, 73, 0,  9,  0,  40, 14,  89, 0,  1,  161, 1,  95,  95, 95, 95, 145, 0,  40, 159, 14,  47,  0,  0,   88, 14, 3,
    0,  0,  84, 14, 39, 0,  0,   88, 14, 3,  0,   0,  84,  14, 47, 0,  0,   88, 14, 3,   0,   0,   84, 14,  39, 0,  0,
    88, 14, 3,  0,  0,  84, 227, 57, 95, 95, 227, 58, 228, 19, 77, 14, 19,  0,  0,  253, 251, 160, 10, 161, 99, 239};

u8 g_AreaScript14_156[AREA079_SCRIPT_14_156_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_157[AREA079_SCRIPT_14_157_BYTES] = {13,  73, 0,  7,   0,   56,  14,  33, 0,   0,  161, 1,  95, 95,
                                                      14,  5,  0,  0,   253, 228, 76,  76, 95,  95, 64,  56, 48, 40,
                                                      227, 56, 14, 107, 0,   0,   253, 95, 228, 48, 56,  64, 72, 95,
                                                      14,  19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_158[AREA079_SCRIPT_14_158_BYTES] = {13, 73, 0, 9, 0, 40, 14, 93, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_159[AREA079_SCRIPT_14_159_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_160[AREA079_SCRIPT_14_160_BYTES] = {13, 73, 0, 7, 0, 56, 14, 102, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_161[AREA079_SCRIPT_14_161_BYTES] = {
    13, 73, 0,  9,  0,  40, 14,  89, 0,  1,  161, 1,  95,  95, 95, 95, 145, 0,  40, 159, 14,  47,  0,  0,   88, 14, 3,
    0,  0,  84, 14, 39, 0,  0,   88, 14, 3,  0,   0,  84,  14, 47, 0,  0,   88, 14, 3,   0,   0,   84, 14,  39, 0,  0,
    88, 14, 3,  0,  0,  84, 227, 57, 95, 95, 227, 58, 228, 19, 77, 14, 19,  0,  0,  253, 251, 160, 10, 161, 99, 239};

u8 g_AreaScript14_162[AREA079_SCRIPT_14_162_BYTES] = {
    13, 69, 0,  4, 0,  56, 14, 81, 0,  1,  95, 95, 95, 95, 178, 10,  178, 8,  161, 1,   95,  14, 33,  0,
    0,  88, 14, 5, 0,  0,  84, 14, 33, 0,  0,  88, 14, 5,  0,   0,   84,  95, 95,  228, 63,  72, 227, 55,
    14, 35, 0,  0, 88, 14, 7,  0,  0,  88, 14, 19, 0,  0,  253, 251, 160, 10, 161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_163[AREA079_SCRIPT_14_163_BYTES] = {13, 73, 0, 7, 0, 56, 14, 102, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_164[AREA079_SCRIPT_14_164_BYTES] = {13, 73, 0, 9, 0, 40, 14, 93, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_165[AREA079_SCRIPT_14_165_BYTES] = {13, 69, 0, 4, 0, 56, 14, 86, 0, 0, 201, 1, 253, 161, 99, 239};

u8 g_AreaScript14_166[AREA079_SCRIPT_14_166_BYTES] = {13,  73, 0,  7,   0,   56,  14,  33, 0,   0,  161, 1,  95, 95,
                                                      14,  5,  0,  0,   253, 228, 76,  76, 95,  95, 64,  56, 48, 40,
                                                      227, 56, 14, 107, 0,   0,   253, 95, 228, 48, 56,  64, 72, 95,
                                                      14,  19, 0,  0,   253, 251, 160, 10, 161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_167[AREA079_SCRIPT_14_167_BYTES] = {13, 73, 0, 9, 0, 40, 14, 93, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_168[AREA079_SCRIPT_14_168_BYTES] = {
    13, 69, 0,  4, 0,  56, 14, 81, 0,  1,  95, 95, 95, 95, 178, 10,  178, 8,  161, 1,   95,  14, 33,  0,
    0,  88, 14, 5, 0,  0,  84, 14, 33, 0,  0,  88, 14, 5,  0,   0,   84,  95, 95,  228, 63,  72, 227, 55,
    14, 35, 0,  0, 88, 14, 7,  0,  0,  88, 14, 19, 0,  0,  253, 251, 160, 10, 161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_169[AREA079_SCRIPT_14_169_BYTES] = {13, 73, 0, 7, 0, 56, 14, 102, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_170[AREA079_SCRIPT_14_170_BYTES] = {13, 73, 0, 9, 0, 40, 14, 93, 0, 0, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_171[AREA079_SCRIPT_14_171_BYTES] = {14, 96, 0, 0, 201, 1, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_172[AREA079_SCRIPT_14_172_BYTES] = {14, 103, 0, 0, 201, 1, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_173[AREA079_SCRIPT_14_173_BYTES] = {14, 106, 0, 0, 201, 1, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_174[AREA079_SCRIPT_14_174_BYTES] = {14, 77, 0, 0, 201, 1, 253, 161, 99, 239, 0, 0};

u8 g_AreaScript14_175[AREA079_SCRIPT_14_175_BYTES] = {72, 161, 99, 239};

u8* g_AreaScripts14[AREA079_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,   g_AreaScript14_1,   g_AreaScript14_2,   g_AreaScript14_3,   g_AreaScript14_4,
    g_AreaScript14_5,   g_AreaScript14_6,   g_AreaScript14_7,   g_AreaScript14_8,   g_AreaScript14_9,
    g_AreaScript14_10,  g_AreaScript14_11,  g_AreaScript14_12,  g_AreaScript14_13,  g_AreaScript14_14,
    g_AreaScript14_15,  g_AreaScript14_16,  g_AreaScript14_17,  g_AreaScript14_18,  g_AreaScript14_19,
    g_AreaScript14_20,  g_AreaScript14_21,  g_AreaScript14_22,  g_AreaScript14_23,  g_AreaScript14_24,
    g_AreaScript14_25,  g_AreaScript14_26,  g_AreaScript14_27,  g_AreaScript14_28,  g_AreaScript14_29,
    g_AreaScript14_30,  g_AreaScript14_31,  g_AreaScript14_32,  g_AreaScript14_33,  g_AreaScript14_34,
    g_AreaScript14_35,  g_AreaScript14_36,  g_AreaScript14_37,  g_AreaScript14_38,  g_AreaScript14_39,
    g_AreaScript14_40,  g_AreaScript14_41,  g_AreaScript14_42,  g_AreaScript14_43,  g_AreaScript14_44,
    g_AreaScript14_45,  g_AreaScript14_46,  g_AreaScript14_47,  g_AreaScript14_48,  g_AreaScript14_49,
    g_AreaScript14_50,  g_AreaScript14_51,  g_AreaScript14_52,  g_AreaScript14_53,  g_AreaScript14_54,
    g_AreaScript14_55,  g_AreaScript14_56,  g_AreaScript14_57,  g_AreaScript14_58,  g_AreaScript14_59,
    g_AreaScript14_60,  g_AreaScript14_61,  g_AreaScript14_62,  g_AreaScript14_63,  g_AreaScript14_64,
    g_AreaScript14_65,  g_AreaScript14_66,  g_AreaScript14_67,  g_AreaScript14_68,  g_AreaScript14_69,
    g_AreaScript14_70,  g_AreaScript14_71,  g_AreaScript14_72,  g_AreaScript14_73,  g_AreaScript14_74,
    g_AreaScript14_75,  g_AreaScript14_76,  g_AreaScript14_77,  g_AreaScript14_78,  g_AreaScript14_79,
    g_AreaScript14_80,  g_AreaScript14_81,  g_AreaScript14_82,  g_AreaScript14_83,  g_AreaScript14_84,
    g_AreaScript14_85,  g_AreaScript14_86,  g_AreaScript14_87,  g_AreaScript14_88,  g_AreaScript14_89,
    g_AreaScript14_90,  g_AreaScript14_91,  g_AreaScript14_92,  g_AreaScript14_93,  g_AreaScript14_94,
    g_AreaScript14_95,  g_AreaScript14_96,  g_AreaScript14_97,  g_AreaScript14_98,  g_AreaScript14_99,
    g_AreaScript14_100, g_AreaScript14_101, g_AreaScript14_102, g_AreaScript14_103, g_AreaScript14_104,
    g_AreaScript14_105, g_AreaScript14_106, g_AreaScript14_107, g_AreaScript14_108, g_AreaScript14_109,
    g_AreaScript14_110, g_AreaScript14_111, g_AreaScript14_112, g_AreaScript14_113, g_AreaScript14_114,
    g_AreaScript14_115, g_AreaScript14_116, g_AreaScript14_117, g_AreaScript14_118, g_AreaScript14_119,
    g_AreaScript14_120, g_AreaScript14_121, g_AreaScript14_122, g_AreaScript14_123, g_AreaScript14_124,
    g_AreaScript14_125, g_AreaScript14_126, g_AreaScript14_127, g_AreaScript14_128, g_AreaScript14_129,
    g_AreaScript14_130, g_AreaScript14_131, g_AreaScript14_132, g_AreaScript14_133, g_AreaScript14_134,
    g_AreaScript14_135, g_AreaScript14_136, g_AreaScript14_137, g_AreaScript14_138, g_AreaScript14_139,
    g_AreaScript14_140, g_AreaScript14_141, g_AreaScript14_142, g_AreaScript14_143, g_AreaScript14_144,
    g_AreaScript14_145, g_AreaScript14_146, g_AreaScript14_147, g_AreaScript14_148, g_AreaScript14_149,
    g_AreaScript14_150, g_AreaScript14_151, g_AreaScript14_152, g_AreaScript14_153, g_AreaScript14_154,
    g_AreaScript14_155, g_AreaScript14_156, g_AreaScript14_157, g_AreaScript14_158, g_AreaScript14_159,
    g_AreaScript14_160, g_AreaScript14_161, g_AreaScript14_162, g_AreaScript14_163, g_AreaScript14_164,
    g_AreaScript14_165, g_AreaScript14_166, g_AreaScript14_167, g_AreaScript14_168, g_AreaScript14_169,
    g_AreaScript14_170, g_AreaScript14_171, g_AreaScript14_172, g_AreaScript14_173, g_AreaScript14_174,
    g_AreaScript14_175};

u8 g_AreaCameraScript0[AREA079_CAMERA_SCRIPT_0_BYTES] = {232, 4, 13, 94, 0, 31, 0, 131, 162, 239, 0, 0};

u8 g_AreaCameraScript1[AREA079_CAMERA_SCRIPT_1_BYTES] = {232, 2, 13, 104, 0, 32, 0, 131, 162, 239, 0, 0};

u8 g_AreaCameraScript2[AREA079_CAMERA_SCRIPT_2_BYTES] = {232, 2, 244, 5,  0,   120, 178, 10, 227, 69, 95, 95,
                                                         244, 2, 0,   60, 160, 28,  178, 10, 239, 0,  0,  0};

u8* g_AreaCameraScripts[AREA079_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2};

PORT(const)
Callback g_AreaSteps[AREA079_STEPS_COUNT] = {Area_AnswerSetChoiceResult, Area_AnswerChoiceResultAlt,
                                             Area_AnswerPickScript,      Area_AnswerContestPickRow,
                                             Area_AnswerPickScript8,     Area_AnswerPickScript5};

u8 g_AreaSetupChain0[AREA079_SETUP_CHAIN_0_BYTES] = {208, 0, 0, 35, 208, 8, 128, 5, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA079_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

PORT(const) Callback g_AreaAreaScripts[AREA079_AREA_SCRIPTS_COUNT] = {Area_RunSubStep};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[49],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       23,
                       3,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F4C70 */
u16 g_AreaContestRowPickMessages[AREA079_CONTEST_ROW_PICK_MESSAGES_COUNT] = {65535, 65535, 65535, 65535, 65535, 65535};

/* D_801F4C7C */
PORT(const)
Callback g_AreaSubStepHandlers[AREA079_SUB_STEP_HANDLERS_COUNT] = {Area_ContestStartShake, Area_ContestStepShake};

/* D_801F4C84 */
s8 g_AreaContestShakeOffsets[AREA079_CONTEST_SHAKE_OFFSETS_BYTES] = {-1, 0, 1, 0, -1, 0, 1, 0,
                                                                     -1, 0, 1, 0, -1, 0, 1, 0};
