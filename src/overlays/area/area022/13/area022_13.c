/* area022: one source file; the bytes show no boundary inside this image. */
#include "area022_13.h"

#define AREA022_EXITS_BYTES           132
#define AREA022_UNK_2_C_BYTES         8
#define AREA022_SETUP_STREAM_BYTES    452
#define AREA022_SCRIPT_0_BYTES        24
#define AREA022_SCRIPT_1_BYTES        24
#define AREA022_SCRIPT_2_BYTES        24
#define AREA022_SCRIPT_3_BYTES        16
#define AREA022_SCRIPT_4_BYTES        16
#define AREA022_SCRIPT_5_BYTES        16
#define AREA022_SCRIPT_6_BYTES        12
#define AREA022_SCRIPT_7_BYTES        12
#define AREA022_SCRIPT_8_BYTES        12
#define AREA022_SCRIPT_12_BYTES       24
#define AREA022_SCRIPT_13_BYTES       104
#define AREA022_SCRIPT_14_BYTES       12
#define AREA022_SCRIPT_18_BYTES       8
#define AREA022_SCRIPT_9_BYTES        16
#define AREA022_SCRIPT_10_BYTES       16
#define AREA022_SCRIPT_11_BYTES       16
#define AREA022_SCRIPT_15_BYTES       8
#define AREA022_SCRIPT_16_BYTES       8
#define AREA022_SCRIPT_17_BYTES       8
#define AREA022_SCRIPT_19_BYTES       4
#define AREA022_SCRIPTS_COUNT         20
#define AREA022_SCRIPT_14_0_BYTES     8
#define AREA022_SCRIPT_14_1_BYTES     8
#define AREA022_SCRIPT_14_2_BYTES     8
#define AREA022_SCRIPT_14_3_BYTES     8
#define AREA022_SCRIPT_14_4_BYTES     8
#define AREA022_SCRIPT_14_5_BYTES     4
#define AREA022_SCRIPT_14_6_BYTES     4
#define AREA022_SCRIPT_14_7_BYTES     8
#define AREA022_SCRIPT_14_8_BYTES     4
#define AREA022_SCRIPT_14_9_BYTES     8
#define AREA022_SCRIPT_14_10_BYTES    8
#define AREA022_SCRIPT_14_11_BYTES    8
#define AREA022_SCRIPT_14_12_BYTES    4
#define AREA022_SCRIPT_14_13_BYTES    4
#define AREA022_SCRIPT_14_14_BYTES    8
#define AREA022_SCRIPT_14_15_BYTES    32
#define AREA022_SCRIPT_14_16_BYTES    44
#define AREA022_SCRIPT_14_17_BYTES    36
#define AREA022_SCRIPT_14_18_BYTES    32
#define AREA022_SCRIPT_14_19_BYTES    28
#define AREA022_SCRIPT_14_20_BYTES    16
#define AREA022_SCRIPT_14_21_BYTES    32
#define AREA022_SCRIPT_14_22_BYTES    32
#define AREA022_SCRIPT_14_23_BYTES    12
#define AREA022_SCRIPT_14_26_BYTES    8
#define AREA022_SCRIPT_14_25_BYTES    4
#define AREA022_SCRIPT_14_24_BYTES    4
#define AREA022_SCRIPT_14_27_BYTES    20
#define AREA022_SCRIPT_14_28_BYTES    12
#define AREA022_SCRIPT_14_29_BYTES    16
#define AREA022_SCRIPT_14_30_BYTES    56
#define AREA022_SCRIPT_14_31_BYTES    68
#define AREA022_SCRIPT_14_32_BYTES    64
#define AREA022_SCRIPT_14_33_BYTES    28
#define AREA022_SCRIPT_14_34_BYTES    24
#define AREA022_SCRIPT_14_35_BYTES    28
#define AREA022_SCRIPT_14_36_BYTES    48
#define AREA022_SCRIPT_14_37_BYTES    40
#define AREA022_SCRIPT_14_38_BYTES    48
#define AREA022_SCRIPT_14_39_BYTES    96
#define AREA022_SCRIPT_14_40_BYTES    64
#define AREA022_SCRIPT_14_41_BYTES    64
#define AREA022_SCRIPT_14_42_BYTES    28
#define AREA022_SCRIPT_14_43_BYTES    24
#define AREA022_SCRIPT_14_44_BYTES    24
#define AREA022_SCRIPT_14_45_BYTES    36
#define AREA022_SCRIPT_14_46_BYTES    36
#define AREA022_SCRIPT_14_47_BYTES    36
#define AREA022_SCRIPT_14_48_BYTES    8
#define AREA022_SCRIPT_14_49_BYTES    68
#define AREA022_SCRIPT_14_50_BYTES    20
#define AREA022_SCRIPT_14_51_BYTES    12
#define AREA022_SCRIPT_14_52_BYTES    12
#define AREA022_SCRIPT_14_53_BYTES    12
#define AREA022_SCRIPT_14_54_BYTES    8
#define AREA022_SCRIPT_14_55_BYTES    8
#define AREA022_SCRIPT_14_56_BYTES    8
#define AREA022_SCRIPT_14_57_BYTES    28
#define AREA022_SCRIPT_14_58_BYTES    24
#define AREA022_SCRIPT_14_59_BYTES    20
#define AREA022_SCRIPTS_14_COUNT      60
#define AREA022_CAMERA_SCRIPT_0_BYTES 12
#define AREA022_CAMERA_SCRIPT_1_BYTES 8
#define AREA022_CAMERA_SCRIPTS_COUNT  2
#define AREA022_STEPS_COUNT           3
#define AREA022_SETUP_CHAIN_0_BYTES   12
#define AREA022_SETUP_CHAIN_1_BYTES   12
#define AREA022_SETUP_LISTS_COUNT     2
#define AREA022_AREA_SCRIPTS_COUNT    1

/* func_801F2C04 */
MATCH static void Area_AnswerSelectValue(void) {
    Area_WorldMapSelectAnswerValue(0xFFFFu, 30, 50);
}

/* func_801F2C44 */
MATCH static void Area_AnswerValueAlt(void) {
    Area_WorldMapSelectAnswerValue(0xFFFFu, 60, 70);
}

/* func_801F2C84 */
MATCH static void Area_AnswerPickValue(void) {
    Area_WorldMapSelectAnswerValue(0xFFFFu, 11, 20);
}

/* func_801F2CC4 */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(3, 7, 0);
    Area_CellSetCode(3, 8, 0);
    Area_CellSetCode(4, 7, 0);
    Area_CellSetCode(4, 8, 0);
}

u8 g_AreaExits[AREA022_EXITS_BYTES] = {
    3,   41,  22, 0,  0,  96, 128, 68, 1,  2,  7,  0,  97,  68,  22, 0,  0,   4,  128, 41,  1,  2, 3,   0,  5, 19, 22,
    0,   128, 81, 0,  31, 0,  2,   1,  0,  81, 32, 22, 0,   128, 5,  0,  20,  0,  2,   5,   0,  3, 7,   22, 0, 0,  69,
    128, 11,  1,  2,  7,  0,  70,  11, 22, 0,  0,  4,  128, 7,   1,  2,  3,   0,  83,  9,   22, 0, 128, 62, 0, 71, 0,
    3,   1,   0,  62, 73, 22, 0,   0,  84, 0,  10, 0,  2,   5,   0,  61, 41,  22, 0,   128, 42, 0, 76,  0,  3, 1,  0,
    42,  77,  22, 0,  0,  63, 0,   45, 0,  2,  5,  0,  22,  77,  23, 0,  128, 8,  0,   8,   0,  2, 5,   0};

u8 g_AreaUnk2C[AREA022_UNK_2_C_BYTES] = {82, 65, 135, 7, 9, 28, 1, 0};

u8 g_AreaSetupStream[AREA022_SETUP_STREAM_BYTES] = {
    240, 0,   1,   241, 2,   16,  244, 8,   246, 1,  0,   0,   88,  0,   1,   1,   0,   56,  0,   10,  4,   2,   0,
    137, 255, 255, 0,   0,   0,   88,  0,   1,   1,  0,   57,  0,   11,  4,   2,   0,   137, 255, 255, 1,   0,   0,
    88,  0,   1,   1,   0,   57,  0,   10,  4,   2,  0,   137, 255, 255, 2,   248, 246, 0,   241, 2,   12,  253, 241,
    2,   15,  1,   0,   88,  0,   1,   1,   0,   3,  0,   9,   4,   2,   0,   137, 255, 255, 19,  254, 254, 248, 245,
    253, 244, 8,   246, 2,   0,   0,   88,  0,   1,  1,   0,   84,  0,   1,   4,   2,   0,   137, 255, 255, 3,   0,
    0,   88,  0,   1,   1,   0,   84,  0,   1,   4,  2,   0,   137, 255, 255, 4,   0,   0,   88,  0,   1,   1,   0,
    84,  0,   0,   4,   2,   0,   137, 255, 255, 5,  0,   0,   88,  0,   1,   1,   0,   85,  0,   12,  4,   2,   0,
    137, 255, 255, 6,   0,   0,   88,  0,   1,   1,  0,   84,  0,   12,  4,   2,   0,   137, 255, 255, 7,   0,   0,
    88,  0,   1,   1,   0,   83,  0,   12,  4,   2,  0,   137, 255, 255, 8,   1,   0,   88,  0,   1,   1,   0,   85,
    0,   12,  4,   2,   0,   137, 255, 255, 9,   1,  0,   88,  0,   1,   1,   0,   84,  0,   12,  4,   2,   0,   137,
    255, 255, 10,  1,   0,   88,  0,   1,   1,   0,  83,  0,   12,  4,   2,   0,   137, 255, 255, 11,  248, 246, 3,
    0,   0,   73,  0,   1,   1,   0,   42,  0,   61, 4,   2,   0,   24,  128, 0,   15,  0,   0,   73,  0,   1,   1,
    0,   41,  0,   59,  4,   2,   0,   24,  128, 0,  16,  0,   0,   73,  0,   1,   1,   0,   43,  0,   59,  4,   2,
    0,   24,  128, 0,   17,  248, 245, 241, 2,   18, 244, 8,   246, 4,   0,   0,   73,  0,   1,   1,   5,   62,  0,
    41,  4,   2,   0,   137, 255, 255, 12,  112, 0,  47,  1,   1,   0,   62,  0,   42,  4,   2,   0,   216, 255, 255,
    13,  0,   0,   0,   47,  0,   1,   1,   0,   62, 0,   41,  4,   2,   0,   137, 128, 1,   14,  248, 245, 253, 0,
    0,   47,  0,   1,   1,   0,   62,  0,   41,  4,  2,   0,   24,  128, 1,   18,  254, 254, 254, 244, 8,   246, 0,
    144, 0,   85,  0,   0,   38,  0,   43,  7,   2,  1,   0,   0,   144, 0,   85,  0,   0,   35,  0,   9,   8,   13,
    3,   0,   0,   248, 246, 2,   144, 0,   85,  0,  0,   91,  0,   10,  14,  5,   255, 0,   0,   248, 246, 5,   144,
    0,   79,  0,   0,   78,  0,   72,  6,   24,  0,  0,   1,   248, 245, 255};

u8 g_AreaScript0[AREA022_SCRIPT_0_BYTES] = {161, 61, 235, 14, 0,   0,  0,  253, 162, 235, 14, 1,
                                            0,   1,  161, 63, 235, 63, 63, 63,  63,  230, 0,  0};

u8 g_AreaScript1[AREA022_SCRIPT_1_BYTES] = {161, 64, 235, 14, 0,   0,  0,  253, 162, 235, 14, 1,
                                            0,   1,  161, 65, 235, 63, 63, 63,  63,  230, 0,  0};

u8 g_AreaScript2[AREA022_SCRIPT_2_BYTES] = {161, 64,  235, 14,  0,  0,  0,  253, 235, 14, 1, 0,
                                            1,   161, 65,  235, 63, 63, 63, 63,  230, 0,  0, 0};

u8 g_AreaScript3[AREA022_SCRIPT_3_BYTES] = {14, 1, 0, 1, 161, 1, 235, 61, 61, 61, 14, 2, 0, 1, 230, 0};

u8 g_AreaScript4[AREA022_SCRIPT_4_BYTES] = {14, 1, 0, 1, 161, 3, 235, 61, 61, 61, 14, 2, 0, 1, 230, 0};

u8 g_AreaScript5[AREA022_SCRIPT_5_BYTES] = {14, 1, 0, 1, 161, 3, 235, 61, 61, 61, 14, 2, 0, 1, 230, 0};

u8 g_AreaScript6[AREA022_SCRIPT_6_BYTES] = {161, 14, 235, 14, 0, 0, 0, 253, 230, 0, 0, 0};

u8 g_AreaScript7[AREA022_SCRIPT_7_BYTES] = {161, 14, 235, 14, 0, 0, 0, 253, 230, 0, 0, 0};

u8 g_AreaScript8[AREA022_SCRIPT_8_BYTES] = {161, 14, 235, 14, 0, 0, 0, 253, 162, 230, 0, 0};

u8 g_AreaScript12[AREA022_SCRIPT_12_BYTES] = {161, 102, 14, 3,   1, 0, 235, 162, 161, 105, 192, 0,
                                              0,   0,   1,  194, 1, 1, 1,   2,   252, 30,  162, 230};

u8 g_AreaScript13[AREA022_SCRIPT_13_BYTES] = {
    232, 4,   235, 192, 0,  0,   0,   1,   194, 31,  31,  31,  14,  0,   1, 1,   161, 106, 235, 193, 1,
    1,   1,   2,   252, 30, 178, 2,   14,  5,   1,   0,   178, 7,   233, 0, 8,   0,   112, 248, 0,   6,
    1,   14,  7,   1,   0,  253, 178, 9,   162, 95,  95,  14,  6,   1,   0, 178, 8,   233, 0,   250, 0,
    96,  248, 0,   6,   1,  14,  7,   1,   0,   253, 178, 9,   238, 14,  0, 1,   1,   227, 17,  227, 18,
    162, 161, 111, 14,  2,  1,   0,   253, 14,  4,   1,   0,   13,  62,  0, 41,  0,   162, 230, 0};

u8 g_AreaScript14[AREA022_SCRIPT_14_BYTES] = {14, 4, 1, 0, 161, 112, 235, 211, 255, 0, 0, 0};

u8 g_AreaScript18[AREA022_SCRIPT_18_BYTES] = {14, 4, 1, 0, 255, 0, 0, 0};

u8 g_AreaScript9[AREA022_SCRIPT_9_BYTES] = {161, 15, 84, 14, 1, 0, 1, 235, 161, 18, 61, 60, 255, 0, 0, 0};

u8 g_AreaScript10[AREA022_SCRIPT_10_BYTES] = {161, 15, 84, 14, 1, 0, 1, 235, 161, 18, 61, 60, 255, 0, 0, 0};

u8 g_AreaScript11[AREA022_SCRIPT_11_BYTES] = {161, 15, 84, 14, 1, 0, 1, 235, 161, 18, 61, 60, 255, 0, 0, 0};

u8 g_AreaScript15[AREA022_SCRIPT_15_BYTES] = {14, 0, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript16[AREA022_SCRIPT_16_BYTES] = {14, 1, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript17[AREA022_SCRIPT_17_BYTES] = {14, 2, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript19[AREA022_SCRIPT_19_BYTES] = {222, 0, 255, 0};

u8* g_AreaScripts[AREA022_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13,
    g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17, g_AreaScript18, g_AreaScript19};

u8 g_AreaScript14_0[AREA022_SCRIPT_14_0_BYTES] = {3, 3, 4, 0, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA022_SCRIPT_14_1_BYTES] = {3, 3, 4, 0, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA022_SCRIPT_14_2_BYTES] = {3, 3, 4, 0, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA022_SCRIPT_14_3_BYTES] = {3, 0, 4, 3, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA022_SCRIPT_14_4_BYTES] = {3, 3, 4, 0, 12, 13, 14, 0};

u8 g_AreaScript14_5[AREA022_SCRIPT_14_5_BYTES] = {131, 15, 16, 17};

u8 g_AreaScript14_6[AREA022_SCRIPT_14_6_BYTES] = {163, 18, 19, 20};

u8 g_AreaScript14_7[AREA022_SCRIPT_14_7_BYTES] = {3, 0, 4, 3, 21, 22, 23, 0};

u8 g_AreaScript14_8[AREA022_SCRIPT_14_8_BYTES] = {131, 24, 25, 26};

u8 g_AreaScript14_9[AREA022_SCRIPT_14_9_BYTES] = {3, 0, 4, 3, 27, 28, 29, 0};

u8 g_AreaScript14_10[AREA022_SCRIPT_14_10_BYTES] = {3, 0, 4, 3, 30, 31, 32, 0};

u8 g_AreaScript14_11[AREA022_SCRIPT_14_11_BYTES] = {3, 0, 4, 3, 33, 34, 35, 0};

u8 g_AreaScript14_12[AREA022_SCRIPT_14_12_BYTES] = {131, 36, 37, 38};

u8 g_AreaScript14_13[AREA022_SCRIPT_14_13_BYTES] = {131, 39, 40, 41};

u8 g_AreaScript14_14[AREA022_SCRIPT_14_14_BYTES] = {3, 0, 4, 3, 42, 43, 44, 0};

u8 g_AreaScript14_15[AREA022_SCRIPT_14_15_BYTES] = {232, 2,  13,  5,   5, 20,  0,   56,  60,  48, 40,
                                                    32,  24, 162, 161, 3, 227, 3,   162, 161, 5,  14,
                                                    29,  0,  0,   227, 6, 162, 161, 7,   239, 0};

u8 g_AreaScript14_16[AREA022_SCRIPT_14_16_BYTES] = {
    235, 161, 1, 235, 232, 2, 13, 5,   5, 20, 0,  58, 162, 161, 4,  146, 0,   48, 159, 14, 33, 0,
    0,   227, 4, 14,  95,  0, 0,  227, 5, 14, 33, 0,  0,   95,  95, 162, 161, 7,  239, 0,  0,  0};

u8 g_AreaScript14_17[AREA022_SCRIPT_14_17_BYTES] = {235, 161, 2,   235, 232, 2,   13,  5,   5,  20,  0, 42,
                                                    58,  162, 161, 4,   146, 0,   28,  159, 14, 41,  0, 0,
                                                    161, 6,   147, 0,   28,  159, 162, 161, 7,  239, 0, 0};

u8 g_AreaScript14_18[AREA022_SCRIPT_14_18_BYTES] = {232, 2,  13, 69, 0, 11, 5,   18, 162, 18, 76, 64, 56, 161, 3,  227,
                                                    7,   14, 41, 0,  0, 84, 227, 8,  162, 14, 5,  0,  0,  161, 20, 239};

u8 g_AreaScript14_19[AREA022_SCRIPT_14_19_BYTES] = {161, 1,  13, 69, 0,  11, 5, 74,  162, 74, 76,  16, 24,  161,
                                                    4,   32, 40, 14, 93, 0,  1, 253, 227, 9,  161, 20, 239, 0};

u8 g_AreaScript14_20[AREA022_SCRIPT_14_20_BYTES] = {161, 2, 13, 69, 0, 11, 5, 76, 16, 24, 162, 161, 20, 239, 0, 0};

u8 g_AreaScript14_21[AREA022_SCRIPT_14_21_BYTES] = {161, 31, 228, 14, 33, 0, 0,  88,  14, 5,   0,   0,  84,  14, 33, 0,
                                                    0,   88, 14,  5,  0,  0, 84, 227, 10, 162, 161, 40, 239, 0,  0,  0};

u8 g_AreaScript14_22[AREA022_SCRIPT_14_22_BYTES] = {161, 30, 95, 228, 40, 162, 14, 31, 0, 0,  88,  14, 3,   0, 0, 84,
                                                    14,  31, 0,  0,   88, 14,  3,  0,  0, 84, 161, 40, 239, 0, 0, 0};

u8 g_AreaScript14_23[AREA022_SCRIPT_14_23_BYTES] = {161, 32, 147, 0, 28, 159, 162, 161, 40, 239, 0, 0};

u8 g_AreaScript14_26[AREA022_SCRIPT_14_26_BYTES] = {161, 33, 80, 162, 161, 34, 239, 0};

u8 g_AreaScript14_25[AREA022_SCRIPT_14_25_BYTES] = {161, 34, 239, 0};

u8 g_AreaScript14_24[AREA022_SCRIPT_14_24_BYTES] = {161, 34, 239, 0};

u8 g_AreaScript14_27[AREA022_SCRIPT_14_27_BYTES] = {161, 50,  233, 0,  0,   0,   32, 248, 0, 255,
                                                    0,   162, 227, 11, 162, 161, 53, 239, 0, 0};

u8 g_AreaScript14_28[AREA022_SCRIPT_14_28_BYTES] = {161, 51, 14, 1, 0, 0, 161, 53, 239, 0, 0, 0};

u8 g_AreaScript14_29[AREA022_SCRIPT_14_29_BYTES] = {161, 52, 14, 29, 0, 0, 147, 0, 28, 159, 162, 161, 53, 239, 0, 0};

u8 g_AreaScript14_30[AREA022_SCRIPT_14_30_BYTES] = {232, 4,  161, 60, 14,  54, 0,  0,   84,  14,  59,  0,   0,  233,
                                                    246, 0,  0,   40, 248, 0,  59, 0,   162, 178, 1,   235, 13, 56,
                                                    0,   10, 0,   15, 0,   0,  0,  253, 235, 15,  1,   0,   1,  162,
                                                    232, 2,  161, 63, 63,  63, 61, 61,  161, 69,  239, 0,   0,  0};

u8 g_AreaScript14_31[AREA022_SCRIPT_14_31_BYTES] = {
    232, 4,   161, 60, 247, 62, 0,   11, 0,   18, 7,   219, 72,  161, 63, 14, 54,  0,  0,   84, 14, 59, 0,
    0,   233, 246, 0,  0,   40, 248, 0,  59,  0,  178, 1,   235, 13,  57, 0,  11,  0,  162, 15, 0,  0,  0,
    253, 235, 15,  1,  0,   1,  232, 2,  161, 65, 61,  58,  160, 69,  61, 61, 161, 69, 239, 0,  0,  0};

u8 g_AreaScript14_32[AREA022_SCRIPT_14_32_BYTES] = {
    232, 4,   161, 60,  247, 62, 0,  10,  0, 18,  7,  219, 72, 161, 63, 14,  54, 0,   0, 84, 14, 59,
    0,   0,   233, 246, 0,   0,  40, 248, 0, 59,  0,  178, 1,  235, 13, 57,  0,  10,  0, 15, 0,  0,
    0,   253, 235, 15,  1,   0,  1,  232, 2, 161, 65, 61,  58, 61,  61, 161, 69, 239, 0, 0};

u8 g_AreaScript14_33[AREA022_SCRIPT_14_33_BYTES] = {232, 2,  160, 0,   13, 84, 0,  1,   0,   15, 1,   0, 1, 162,
                                                    61,  61, 162, 147, 0,  28, 61, 130, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_34[AREA022_SCRIPT_14_34_BYTES] = {232, 2,  161, 2,   13, 84, 0,  1,   0,   15, 1,   0,
                                                    1,   61, 61,  147, 0,  28, 61, 130, 161, 99, 239, 0};

u8 g_AreaScript14_35[AREA022_SCRIPT_14_35_BYTES] = {232, 2,  161, 2, 13, 84, 0,  0,   0,  15,  1,   0,  1,   162,
                                                    61,  61, 147, 0, 28, 61, 58, 130, 95, 162, 161, 99, 239, 0};

u8 g_AreaScript14_36[AREA022_SCRIPT_14_36_BYTES] = {
    13,  61, 0,   71, 0,  14,  129, 0,   1, 232, 2,   160, 0, 95,  227, 13, 162, 161, 2,   147, 0,   28, 159, 162,
    161, 6,  147, 0,  28, 159, 162, 161, 8, 14,  135, 0,   0, 253, 14,  3,  0,   0,   160, 9,   161, 9,  239, 0};

u8 g_AreaScript14_37[AREA022_SCRIPT_14_37_BYTES] = {13,  63, 0,  72,  0,   14,  128, 0,   1,   161, 1,   227, 14,  162,
                                                    161, 4,  14, 130, 0,   0,   253, 14,  7,   0,   0,   162, 161, 7,
                                                    14,  80, 0,  0,   253, 227, 15,  162, 161, 9,   239, 0};

u8 g_AreaScript14_38[AREA022_SCRIPT_14_38_BYTES] = {
    13, 62, 0,  70, 0,  56, 14, 79, 0,  1, 161, 3, 14,  83,  0, 0,   253, 14, 33,  0,  0,   90,  14, 5,
    0,  0,  90, 14, 49, 0,  0,  90, 14, 5, 0,   0, 162, 161, 5, 147, 0,   28, 159, 88, 162, 161, 9,  239};

u8 g_AreaScript14_39[AREA022_SCRIPT_14_39_BYTES] = {
    232, 2,  161, 11,  64, 84,  72, 84, 16, 84,  24,  84, 32,  84,  40,  84, 48,  84,  56,  84,  162, 14,  41, 0,
    0,   84, 14,  5,   0,  0,   82, 14, 49, 0,   0,   84, 14,  5,   0,   0,  82,  162, 161, 13,  14,  59,  0,  0,
    233, 0,  4,   0,   24, 254, 0,  59, 0,  235, 178, 1,  162, 161, 15,  15, 0,   0,   0,   235, 253, 201, 3,  15,
    1,   0,  1,   160, 18, 161, 18, 61, 58, 15,  2,   0,  1,   58,  160, 20, 201, 0,   161, 99,  239, 0,   0,  0};

u8 g_AreaScript14_40[AREA022_SCRIPT_14_40_BYTES] = {
    232, 2, 161, 12,  13,  83, 0,  10, 0,   56,  84, 14,  41,  0,  0,   161, 13,  14,  59,  0,   0, 233,
    0,   4, 0,   24,  254, 0,  59, 0,  235, 178, 1,  161, 15,  15, 0,   0,   0,   235, 253, 201, 3, 15,
    1,   0, 1,   161, 18,  61, 58, 15, 2,   0,   1,  58,  201, 0,  161, 99,  239, 0,   0,   0};

u8 g_AreaScript14_41[AREA022_SCRIPT_14_41_BYTES] = {
    232, 2, 161, 12,  13,  85, 0,  10, 0,   56,  84, 14,  49,  0,  0,   161, 13,  14,  59,  0,   0, 233,
    0,   4, 0,   24,  254, 0,  59, 0,  235, 178, 1,  161, 15,  15, 0,   0,   0,   235, 253, 201, 3, 15,
    1,   0, 1,   161, 18,  61, 58, 15, 2,   0,   1,  58,  201, 0,  161, 99,  239, 0,   0,   0};

u8 g_AreaScript14_42[AREA022_SCRIPT_14_42_BYTES] = {161, 101, 95, 145, 0,   28,  159, 227, 16,  162, 161, 102, 130, 161,
                                                    104, 131, 24, 161, 107, 147, 0,   28,  159, 161, 110, 239, 0,   0};

u8 g_AreaScript14_43[AREA022_SCRIPT_14_43_BYTES] = {161, 101, 95,  145, 0,   48, 159, 161, 102, 130, 161, 104,
                                                    131, 24,  161, 107, 147, 0,  48,  159, 161, 110, 239, 0};

u8 g_AreaScript14_44[AREA022_SCRIPT_14_44_BYTES] = {161, 101, 95,  145, 0,   28,  159, 161, 102, 130, 161, 104,
                                                    131, 24,  162, 161, 107, 147, 0,   28,  159, 161, 110, 239};

u8 g_AreaScript14_45[AREA022_SCRIPT_14_45_BYTES] = {161, 110, 145, 0,  28,  159, 162, 14,  66,  0,   1, 253,
                                                    14,  66,  0,   1,  253, 95,  95,  95,  95,  146, 0, 28,
                                                    159, 161, 120, 14, 1,   0,   0,   161, 120, 239, 0, 0};

u8 g_AreaScript14_46[AREA022_SCRIPT_14_46_BYTES] = {161, 110, 145, 0,   48, 159, 14,  98, 0,   0,   253, 14,
                                                    100, 0,   0,   253, 95, 95,  95,  95, 146, 0,   48,  159,
                                                    95,  95,  14,  1,   0,  0,   227, 19, 160, 120, 239, 0};

u8 g_AreaScript14_47[AREA022_SCRIPT_14_47_BYTES] = {24,  161, 110, 145, 0,   28, 159, 14,  74,  0,   0,   253,
                                                    14,  74,  0,   0,   253, 95, 95,  95,  95,  146, 248, 28,
                                                    159, 161, 120, 14,  1,   0,  0,   161, 120, 239, 0,   0};

u8 g_AreaScript14_48[AREA022_SCRIPT_14_48_BYTES] = {88, 24, 161, 2, 239, 0, 0, 0};

u8 g_AreaScript14_49[AREA022_SCRIPT_14_49_BYTES] = {
    88, 24, 161, 1,  14, 45, 0,  0,  84, 14, 1,  0,  0,  82,  14, 37,  0,   0, 84,  14, 1,  0,  0,
    82, 14, 45,  0,  0,  84, 14, 1,  0,  0,  82, 14, 37, 0,   0,  84,  14,  1, 0,   0,  82, 14, 45,
    0,  0,  84,  14, 1,  0,  0,  82, 14, 37, 0,  0,  84, 227, 23, 162, 161, 2, 239, 0,  0,  0};

u8 g_AreaScript14_50[AREA022_SCRIPT_14_50_BYTES] = {88, 24, 147, 0,  28,  159, 95, 95,  227, 22,
                                                    95, 95, 95,  95, 162, 161, 2,  239, 0,   0};

u8 g_AreaScript14_51[AREA022_SCRIPT_14_51_BYTES] = {13, 84, 0, 10, 0, 56, 161, 20, 239, 0, 0, 0};

u8 g_AreaScript14_52[AREA022_SCRIPT_14_52_BYTES] = {13, 0, 0, 0, 0, 56, 161, 20, 239, 0, 0, 0};

u8 g_AreaScript14_53[AREA022_SCRIPT_14_53_BYTES] = {13, 0, 0, 0, 0, 56, 161, 20, 239, 0, 0, 0};

u8 g_AreaScript14_54[AREA022_SCRIPT_14_54_BYTES] = {13, 42, 0, 73, 0, 24, 239, 0};

u8 g_AreaScript14_55[AREA022_SCRIPT_14_55_BYTES] = {13, 42, 0, 73, 0, 24, 239, 0};

u8 g_AreaScript14_56[AREA022_SCRIPT_14_56_BYTES] = {13, 43, 0, 73, 0, 24, 239, 0};

u8 g_AreaScript14_57[AREA022_SCRIPT_14_57_BYTES] = {13, 61,  0,  71, 0, 40, 14,  129, 0,   0, 253, 14, 135, 0,
                                                    0,  253, 14, 3,  0, 0,  160, 9,   161, 9, 239, 0,  0,   0};

u8 g_AreaScript14_58[AREA022_SCRIPT_14_58_BYTES] = {13,  63, 0, 72,  0,  72, 14, 128, 0,   0, 253, 14,
                                                    130, 0,  0, 253, 14, 7,  0,  0,   161, 9, 239, 0};

u8 g_AreaScript14_59[AREA022_SCRIPT_14_59_BYTES] = {13,  62, 0,  70, 0, 56,  14,  79, 0,   0,
                                                    253, 14, 83, 0,  0, 253, 161, 9,  239, 0};

u8* g_AreaScripts14[AREA022_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41,
    g_AreaScript14_42, g_AreaScript14_43, g_AreaScript14_44, g_AreaScript14_45, g_AreaScript14_46, g_AreaScript14_47,
    g_AreaScript14_48, g_AreaScript14_49, g_AreaScript14_50, g_AreaScript14_51, g_AreaScript14_52, g_AreaScript14_53,
    g_AreaScript14_54, g_AreaScript14_55, g_AreaScript14_56, g_AreaScript14_57, g_AreaScript14_58, g_AreaScript14_59};

u8 g_AreaCameraScript0[AREA022_CAMERA_SCRIPT_0_BYTES] = {161, 103, 232, 2, 13, 62, 0, 47, 0, 131, 162, 239};

u8 g_AreaCameraScript1[AREA022_CAMERA_SCRIPT_1_BYTES] = {13, 67, 0, 11, 0, 131, 239, 0};

u8* g_AreaCameraScripts[AREA022_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1};

Callback g_AreaSteps[AREA022_STEPS_COUNT] = {Area_AnswerSelectValue, Area_AnswerValueAlt, Area_AnswerPickValue};

u8 g_AreaSetupChain0[AREA022_SETUP_CHAIN_0_BYTES] = {208, 0, 0, 21, 208, 8, 128, 1, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA022_SETUP_CHAIN_1_BYTES] = {208, 0, 0, 20, 208, 8, 128, 14, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA022_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1};

Callback g_AreaAreaScripts[AREA022_AREA_SCRIPTS_COUNT] = {Area_ClearCellCodes};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaSteps,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[15],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       10,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
