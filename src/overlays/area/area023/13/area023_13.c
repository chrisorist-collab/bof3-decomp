/* area023: one source file; the bytes show no boundary inside this image. */
#include "area023_13.h"

#define AREA023_EXITS_BYTES           68
#define AREA023_EXIT_COUNTS_BYTES     4
#define AREA023_EXIT_LISTS_COUNT      1
#define AREA023_UNK_2_C_BYTES         8
#define AREA023_SETUP_STREAM_BYTES    304
#define AREA023_SCRIPT_0_BYTES        24
#define AREA023_SCRIPT_3_BYTES        20
#define AREA023_SCRIPT_4_BYTES        8
#define AREA023_SCRIPT_1_BYTES        44
#define AREA023_SCRIPT_2_BYTES        72
#define AREA023_SCRIPT_7_BYTES        4
#define AREA023_SCRIPT_8_BYTES        4
#define AREA023_SCRIPT_9_BYTES        12
#define AREA023_SCRIPTS_COUNT         10
#define AREA023_SCRIPT_14_0_BYTES     8
#define AREA023_SCRIPT_14_1_BYTES     8
#define AREA023_SCRIPT_14_2_BYTES     8
#define AREA023_SCRIPT_14_3_BYTES     4
#define AREA023_SCRIPT_14_4_BYTES     8
#define AREA023_SCRIPT_14_5_BYTES     8
#define AREA023_SCRIPT_14_6_BYTES     8
#define AREA023_SCRIPT_14_7_BYTES     8
#define AREA023_SCRIPT_14_8_BYTES     8
#define AREA023_SCRIPT_14_9_BYTES     40
#define AREA023_SCRIPT_14_10_BYTES    48
#define AREA023_SCRIPT_14_11_BYTES    52
#define AREA023_SCRIPT_14_12_BYTES    64
#define AREA023_SCRIPT_14_13_BYTES    76
#define AREA023_SCRIPT_14_14_BYTES    28
#define AREA023_SCRIPT_14_15_BYTES    36
#define AREA023_SCRIPT_14_16_BYTES    40
#define AREA023_SCRIPT_14_17_BYTES    40
#define AREA023_SCRIPT_14_18_BYTES    12
#define AREA023_SCRIPT_14_19_BYTES    12
#define AREA023_SCRIPT_14_20_BYTES    12
#define AREA023_SCRIPT_14_21_BYTES    32
#define AREA023_SCRIPT_14_22_BYTES    32
#define AREA023_SCRIPT_14_23_BYTES    36
#define AREA023_SCRIPT_14_24_BYTES    56
#define AREA023_SCRIPT_14_25_BYTES    80
#define AREA023_SCRIPT_14_26_BYTES    44
#define AREA023_SCRIPT_14_27_BYTES    48
#define AREA023_SCRIPT_14_28_BYTES    60
#define AREA023_SCRIPT_14_29_BYTES    148
#define AREA023_SCRIPT_14_30_BYTES    72
#define AREA023_SCRIPT_14_31_BYTES    168
#define AREA023_SCRIPT_14_32_BYTES    40
#define AREA023_SCRIPT_14_33_BYTES    16
#define AREA023_SCRIPT_14_34_BYTES    32
#define AREA023_SCRIPTS_14_COUNT      35
#define AREA023_CAMERA_SCRIPT_0_BYTES 20
#define AREA023_CAMERA_SCRIPT_1_BYTES 16
#define AREA023_CAMERA_SCRIPT_2_BYTES 24
#define AREA023_CAMERA_SCRIPT_3_BYTES 20
#define AREA023_CAMERA_SCRIPT_4_BYTES 12
#define AREA023_CAMERA_SCRIPT_5_BYTES 8
#define AREA023_CAMERA_SCRIPT_6_BYTES 24
#define AREA023_CAMERA_SCRIPTS_COUNT  7
#define AREA023_STEPS_COUNT           7
#define AREA023_SETUP_CHAIN_0_BYTES   8
#define AREA023_SETUP_CHAIN_1_BYTES   8
#define AREA023_SETUP_LISTS_COUNT     2

#include "overlays/area/shared/UI_MessageClear.inc.c"

#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

/* func_801F2C88 */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(72, 11, 0);
    Area_CellSetCode(73, 11, 0);
    Area_CellSetCode(72, 12, 0);
    Area_CellSetCode(73, 12, 0);
}

/* func_801F2CE0 */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(72, 11, 0xC0);
    Area_CellSetCode(73, 11, 0xC0);
    Area_CellSetCode(72, 12, 0xA1);
    Area_CellSetCode(73, 12, 0xA1);
}

/* func_801F2D38 */
MATCH static void Area_TiltCameraUp(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY - 0x12;
}

/* func_801F2D60 */
MATCH static void Area_TiltCameraDown(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetY      = g_AreaCameraOffsetY + 0x12;
}

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

u8 g_AreaExits[AREA023_EXITS_BYTES] = {8,  7, 22, 0,  128, 22,  0, 76, 0,  2,  1,  0,   23, 21, 23, 0, 128,
                                       72, 0, 11, 0,  2,   1,   0, 72, 12, 23, 0,  128, 23, 0,  22, 0, 2,
                                       5,  0, 75, 65, 255, 255, 0, 0,  0,  0,  1,  2,   4,  0,  16, 0, 0,
                                       18, 0, 21, 1,  21,  4,   0, 33, 0,  0,  18, 0,   21, 0,  0,  4, 0};

u8 g_AreaExitCounts[AREA023_EXIT_COUNTS_BYTES] = {1, 0, 0, 0};

u8* g_AreaExitLists[AREA023_EXIT_LISTS_COUNT] = {g_AreaExits + 0x30};

u8 g_AreaUnk2C[AREA023_UNK_2_C_BYTES] = {69, 3, 135, 3, 4, 128, 0, 0};

u8 g_AreaSetupStream[AREA023_SETUP_STREAM_BYTES] = {
    16,  0,   75, 0,   1,   1,   0,   25,  5,   16,  6,   0,   0,   9,   0,   18,  240, 0,   1,  241, 2,  9,   0,   0,
    227, 0,   1,  1,   0,   18,  0,   40,  4,   2,   0,   129, 255, 255, 0,   0,   0,   227, 0,  1,   1,  0,   18,  0,
    40,  4,   2,  0,   129, 255, 255, 3,   224, 24,  0,   0,   0,   0,   1,   253, 241, 2,   10, 240, 8,  0,   112, 0,
    47,  1,   1,  0,   18,  0,   18,  4,   2,   0,   72,  255, 255, 1,   0,   0,   0,   227, 0,  1,   1,  0,   0,   0,
    0,   4,   2,  0,   129, 255, 255, 9,   254, 253, 240, 2,   20,  241, 2,   22,  0,   0,   51, 0,   1,  1,   0,   52,
    0,   58,  4,  2,   0,   1,   255, 255, 2,   253, 254, 253, 254, 254, 254, 244, 8,   246, 1,  241, 2,  10,  0,   0,
    51,  0,   1,  1,   0,   77,  0,   3,   4,   2,   0,   137, 255, 255, 7,   253, 0,   0,   51, 0,   1,  1,   0,   77,
    0,   3,   4,  2,   0,   137, 255, 255, 8,   48,  0,   51,  0,   1,   1,   5,   75,  5,   3,  4,   2,  0,   9,   128,
    1,   6,   1,  254, 248, 245, 254, 244, 0,   246, 2,   246, 3,   246, 4,   246, 5,   246, 6,  246, 7,  246, 8,   246,
    9,   246, 10, 246, 11,  246, 12,  246, 13,  246, 14,  246, 15,  48,  0,   51,  0,   1,   1,  5,   75, 5,   3,   4,
    2,   0,   9,  128, 1,   6,   1,   248, 245, 144, 0,   79,  0,   0,   59,  0,   71,  9,   10, 0,   0,  1,   144, 0,
    79,  0,   0,  27,  0,   65,  10,  31,  3,   0,   1,   144, 0,   79,  0,   0,   4,   0,   12, 11,  6,  0,   0,   1,
    144, 0,   79, 0,   0,   22,  0,   62,  12,  51,  2,   0,   1,   255, 0,   0};

u8 g_AreaScript0[AREA023_SCRIPT_0_BYTES] = {160, 0, 232, 2,   14, 0,  0,  1, 244, 13, 0, 0,
                                            161, 5, 235, 250, 1,  68, 15, 0, 230, 0,  0, 0};

u8 g_AreaScript3[AREA023_SCRIPT_3_BYTES] = {232, 2, 14,  0,  0,   1, 244, 13, 0, 0,
                                            161, 5, 235, 95, 250, 1, 68,  18, 0, 230};

u8 g_AreaScript4[AREA023_SCRIPT_4_BYTES] = {244, 1, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript1[AREA023_SCRIPT_1_BYTES] = {232, 4,   14, 0,   0,  1,  161, 32,  238, 14, 5,   0,  0, 253, 178,
                                            5,   233, 24, 0,   1,  0,  247, 0,   6,   1,  162, 14, 7, 1,   0,
                                            253, 227, 22, 161, 34, 92, 92,  162, 161, 36, 230, 0,  0, 0};

u8 g_AreaScript2[AREA023_SCRIPT_2_BYTES] = {
    161, 4,  235, 95,  28, 28, 45, 162, 161, 6,  227, 29,  14, 9,  0,  0,  253, 95, 95, 95, 227, 30,  95,  95,
    95,  95, 162, 228, 58, 95, 58, 95,  58,  95, 58,  161, 9,  40, 95, 95, 95,  95, 95, 95, 227, 32,  162, 161,
    11,  58, 95,  84,  58, 95, 84, 58,  95,  84, 58,  95,  84, 58, 95, 84, 58,  95, 84, 58, 162, 230, 0,   0};

u8 g_AreaScript7[AREA023_SCRIPT_7_BYTES] = {222, 0, 255, 0};

u8 g_AreaScript8[AREA023_SCRIPT_8_BYTES] = {222, 1, 255, 0};

u8 g_AreaScript9[AREA023_SCRIPT_9_BYTES] = {161, 33, 222, 2, 222, 3, 2, 252, 1, 222, 4, 230};

u8* g_AreaScripts[AREA023_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4,
                                            g_AreaScript4, g_AreaScript4, g_AreaScript7, g_AreaScript8, g_AreaScript9};

u8 g_AreaScript14_0[AREA023_SCRIPT_14_0_BYTES] = {3, 0, 3, 4, 0, 2, 1, 0};

u8 g_AreaScript14_1[AREA023_SCRIPT_14_1_BYTES] = {3, 0, 3, 4, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA023_SCRIPT_14_2_BYTES] = {3, 0, 3, 4, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA023_SCRIPT_14_3_BYTES] = {131, 9, 10, 11};

u8 g_AreaScript14_4[AREA023_SCRIPT_14_4_BYTES] = {3, 3, 4, 0, 12, 13, 14, 0};

u8 g_AreaScript14_5[AREA023_SCRIPT_14_5_BYTES] = {3, 0, 4, 3, 15, 16, 17, 0};

u8 g_AreaScript14_6[AREA023_SCRIPT_14_6_BYTES] = {2, 0, 3, 18, 19, 0, 0, 0};

u8 g_AreaScript14_7[AREA023_SCRIPT_14_7_BYTES] = {3, 3, 0, 4, 20, 21, 22, 0};

u8 g_AreaScript14_8[AREA023_SCRIPT_14_8_BYTES] = {3, 0, 4, 3, 23, 24, 25, 0};

u8 g_AreaScript14_9[AREA023_SCRIPT_14_9_BYTES] = {161, 1,   14, 21,  0,  0,   95, 162, 161, 5,  13,  27, 0,   35,
                                                  0,   14,  21, 0,   0,  161, 15, 82,  14,  1,  0,   0,  161, 17,
                                                  95,  228, 26, 162, 29, 31,  31, 31,  161, 99, 239, 0};

u8 g_AreaScript14_10[AREA023_SCRIPT_14_10_BYTES] = {
    161, 5,  13, 27, 0,   33, 0,   24,  14, 21, 0,   0,  161, 15, 82, 14, 1,  0,  0,   228, 16,  72, 64, 56,
    14,  33, 0,  0,  227, 1,  162, 161, 17, 95, 228, 48, 40,  32, 31, 31, 31, 31, 161, 99,  239, 0,  0,  0};

u8 g_AreaScript14_11[AREA023_SCRIPT_14_11_BYTES] = {
    161, 5, 13, 28, 0,  35, 0,  24, 14, 21, 0,  0, 161, 15, 82,  14,  1,  0,  0,  161, 16,  14, 29,  0, 0, 84,
    14,  1, 0,  0,  84, 14, 29, 0,  0,  84, 14, 1, 0,   0,  162, 228, 31, 31, 31, 31,  161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_12[AREA023_SCRIPT_14_12_BYTES] = {
    13,  73,  0,  8,   0,  56, 14,  25, 0,   0,   160, 0,   95,  227, 16, 162, 161, 3,   13, 75, 0, 5,
    0,   56,  14, 75,  0,  0,  161, 4,  147, 0,   24,  159, 14,  76,  0,  0,   95,  88,  14, 5,  0, 0,
    162, 161, 7,  228, 64, 14, 26,  0,  0,   227, 21,  162, 147, 0,   28, 159, 162, 161, 9,  239};

u8 g_AreaScript14_13[AREA023_SCRIPT_14_13_BYTES] = {
    13, 72,  0,  8,   0,   56, 14,  25, 0,   0,   161, 1,  14, 33, 0,   0, 84,  14, 5,  0,   0,   84,  14,  33, 0, 0,
    84, 14,  5,  0,   0,   84, 227, 17, 162, 161, 3,   13, 74, 0,  5,   0, 14,  17, 0,  0,   253, 161, 5,   14, 3, 0,
    0,  227, 20, 162, 161, 7,  228, 48, 56,  64,  14,  26, 0,  0,  161, 8, 147, 0,  28, 159, 161, 9,   239, 0};

u8 g_AreaScript14_14[AREA023_SCRIPT_14_14_BYTES] = {13,  73, 0,  10, 0,  24, 161, 3, 13, 72, 0,   7,   0, 56,
                                                    161, 6,  48, 40, 32, 14, 30,  0, 0,  82, 162, 161, 9, 239};

u8 g_AreaScript14_15[AREA023_SCRIPT_14_15_BYTES] = {13,  24,  0,   23,  0,  40,  95, 88,  44, 81,  160, 30,
                                                    155, 0,   28,  159, 56, 82,  64, 81,  72, 14,  27,  0,
                                                    0,   253, 162, 161, 32, 228, 24, 161, 99, 239, 0,   0};

u8 g_AreaScript14_16[AREA023_SCRIPT_14_16_BYTES] = {13, 22, 0,  23,  0,   40,  95, 88,  48,  81,  56, 81, 64, 81,
                                                    57, 80, 48, 161, 30,  155, 0,  26,  159, 56,  82, 64, 81, 72,
                                                    14, 27, 0,  0,   253, 161, 32, 228, 24,  161, 99, 239};

u8 g_AreaScript14_17[AREA023_SCRIPT_14_17_BYTES] = {13, 23,  0,   22,  0,   40,  95, 88,  14, 93,  0,  0,  253, 161,
                                                    30, 155, 0,   46,  159, 32,  82, 24,  81, 32,  80, 72, 14,  27,
                                                    0,  0,   253, 161, 32,  228, 24, 161, 99, 239, 0,  0};

u8 g_AreaScript14_18[AREA023_SCRIPT_14_18_BYTES] = {13, 90, 0, 40, 0, 56, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_19[AREA023_SCRIPT_14_19_BYTES] = {13, 90, 0, 40, 0, 56, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_20[AREA023_SCRIPT_14_20_BYTES] = {13, 90, 0, 40, 0, 56, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_21[AREA023_SCRIPT_14_21_BYTES] = {13,  57, 0,  53, 0, 40,  14, 81, 0, 1, 161, 1,  14,  81, 0, 0,
                                                    253, 14, 84, 0,  0, 253, 14, 3,  0, 0, 161, 10, 239, 0,  0, 0};

u8 g_AreaScript14_22[AREA023_SCRIPT_14_22_BYTES] = {13,  59, 0,   54, 0, 40,  14, 129, 0, 1, 161, 1,  14,  129, 0, 0,
                                                    253, 14, 131, 0,  0, 253, 14, 3,   0, 0, 161, 10, 239, 0,   0, 0};

u8 g_AreaScript14_23[AREA023_SCRIPT_14_23_BYTES] = {13, 59,  0,  52, 0,   56, 14,  128, 0,  1,   161, 1,
                                                    14, 128, 0,  0,  253, 14, 132, 0,   0,  253, 14,  5,
                                                    0,  0,   95, 95, 95,  95, 95,  160, 10, 161, 10,  239};

u8 g_AreaScript14_24[AREA023_SCRIPT_14_24_BYTES] = {13,  59, 0,   52, 0,   56, 14, 128, 0,  1, 161, 1,   14,  128,
                                                    0,   0,  253, 14, 132, 0,  0,  253, 14, 5, 0,   0,   160, 4,
                                                    161, 5,  228, 48, 56,  64, 14, 26,  0,  0, 145, 0,   28,  159,
                                                    161, 7,  14,  49, 0,   0,  95, 14,  5,  0, 0,   161, 99,  239};

u8 g_AreaScript14_25[AREA023_SCRIPT_14_25_BYTES] = {
    13,  59,  0,   54,  0,   40,  14,  129, 0,   1,  161, 1,  14,  129, 0,   0,   253, 14,  131, 0,
    0,   253, 14,  1,   0,   0,   161, 5,   228, 48, 56,  64, 72,  145, 0,   48,  159, 162, 161, 7,
    145, 0,   48,  159, 162, 232, 4,   26,  20,  72, 66,  56, 227, 31,  95,  95,  162, 161, 10,  145,
    0,   48,  159, 95,  95,  162, 161, 12,  14,  49, 0,   0,  95,  95,  162, 161, 99,  239, 0,   0};

u8 g_AreaScript14_26[AREA023_SCRIPT_14_26_BYTES] = {13, 57,  0,  53, 0, 40, 14,  81, 0,  1,   161, 1,   14,  81,  0,
                                                    0,  253, 14, 84, 0, 0,  253, 14, 3,  0,   0,   161, 5,   228, 48,
                                                    56, 64,  14, 26, 0, 0,  145, 0,  28, 159, 161, 99,  239, 0};

u8 g_AreaScript14_27[AREA023_SCRIPT_14_27_BYTES] = {
    161, 1, 82, 145, 0, 26,  159, 14,  21, 0,  0,  95, 162, 161, 5,  13, 27, 0,  35, 0,   161, 16,  14, 37,
    0,   0, 90, 227, 2, 162, 228, 232, 4,  82, 34, 28, 28,  30,  27, 20, 76, 16, 24, 161, 99,  239, 0,  0};

u8 g_AreaScript14_28[AREA023_SCRIPT_14_28_BYTES] = {161, 5,  13, 28, 0,  35, 0,  24,  14,  1,   0,  0,   161, 15, 14,
                                                    45,  0,  0,  90, 14, 1,  0,  0,   162, 161, 17, 228, 232, 4,  28,
                                                    28,  28, 28, 27, 22, 74, 64, 56,  80,  227, 3,  80,  227, 4,  48,
                                                    40,  32, 24, 14, 16, 0,  0,  251, 162, 161, 99, 239, 0,   0,  0};

u8 g_AreaScript14_29[AREA023_SCRIPT_14_29_BYTES] = {
    13,  72,  0,   12,  0,  24,  160, 0,   232, 4,   28,  28, 227, 33,  162, 161, 2,   18, 28, 227, 35,  162,
    161, 4,   146, 0,   24, 159, 162, 227, 36,  162, 161, 7,  148, 0,   20,  159, 14,  21, 0,  0,   227, 37,
    162, 161, 10,  145, 0,  28,  159, 227, 38,  14,  45,  0,  0,   84,  14,  1,   0,   0,  82, 14,  37,  0,
    0,   84,  14,  1,   0,  0,   82,  14,  45,  0,   0,   84, 14,  1,   0,   0,   82,  14, 37, 0,   0,   84,
    14,  1,   0,   0,   82, 14,  45,  0,   0,   84,  14,  1,  0,   0,   82,  14,  37,  0,  0,  84,  14,  1,
    0,   0,   82,  227, 39, 95,  95,  162, 161, 12,  146, 0,  26,  159, 161, 15,  228, 32, 40, 148, 0,   18,
    159, 32,  24,  14,  29, 0,   0,   84,  14,  1,   0,   0,  82,  161, 99,  239};

u8 g_AreaScript14_30[AREA023_SCRIPT_14_30_BYTES] = {
    13, 73,  0,   12, 0,   24,  235, 161, 1, 235, 28,  28,  161, 8,  18,  28,  162, 161, 10,  145, 0,   28, 159, 161,
    11, 147, 0,   30, 159, 161, 12,  146, 0, 26,  159, 162, 227, 41, 162, 161, 15,  228, 16,  72,  148, 0,  18,  159,
    16, 24,  227, 42, 162, 14,  29,  0,   0, 84,  14,  1,   0,   0,  82,  95,  160, 20,  161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_31[AREA023_SCRIPT_14_31_BYTES] = {
    13,  70,  0,   3,   0,   56,  14, 101, 0,   0,   232, 2,   161, 1,  145, 248, 40, 159, 228, 42,  14, 5,   0,   0,
    227, 34,  162, 161, 3,   14,  49, 0,   0,   84,  14,  5,   0,   0,  82,  14,  41, 0,   0,   84,  14, 5,   0,   0,
    82,  162, 161, 5,   14,  95,  0,  0,   253, 161, 6,   14,  5,   0,  0,   88,  14, 33,  0,   0,   88, 162, 161, 9,
    14,  49,  0,   0,   90,  14,  5,  0,   0,   88,  14,  41,  0,   0,  90,  14,  5,  0,   0,   88,  14, 65,  0,   0,
    253, 162, 178, 4,   145, 0,   44, 159, 161, 11,  14,  49,  0,   0,  84,  14,  5,  0,   0,   82,  14, 41,  0,   0,
    84,  14,  5,   0,   0,   82,  14, 49,  0,   0,   84,  14,  5,   0,  0,   82,  14, 41,  0,   0,   84, 14,  5,   0,
    0,   82,  227, 40,  162, 161, 13, 14,  91,  0,   0,   253, 161, 14, 14,  5,   0,  0,   162, 161, 99, 239, 0,   0};

u8 g_AreaScript14_32[AREA023_SCRIPT_14_32_BYTES] = {13, 75,  0,  5,   0,  56,  14,  75, 0,  0,   161, 6,  147, 0,
                                                    28, 159, 14, 76,  0,  0,   95,  88, 14, 5,   0,   0,  162, 161,
                                                    9,  228, 64, 227, 21, 162, 147, 0,  28, 159, 162, 239};

u8 g_AreaScript14_33[AREA023_SCRIPT_14_33_BYTES] = {13, 72, 0, 7, 0, 56, 161, 8, 32, 162, 161, 11, 239, 0, 0, 0};

u8 g_AreaScript14_34[AREA023_SCRIPT_14_34_BYTES] = {13, 74,  0,  5,   0, 40,  14,  17,  0,   0,  161,
                                                    7,  14,  3,  0,   0, 227, 20,  162, 161, 9,  228,
                                                    64, 161, 10, 147, 0, 28,  159, 161, 11,  239};

u8* g_AreaScripts14[AREA023_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34};

u8 g_AreaCameraScript0[AREA023_CAMERA_SCRIPT_0_BYTES] = {232, 2, 161, 2, 208, 162, 244, 15, 0,   120,
                                                         161, 8, 244, 9, 0,   60,  161, 18, 162, 239};

u8 g_AreaCameraScript1[AREA023_CAMERA_SCRIPT_1_BYTES] = {232, 4,   13, 18, 0,  18,  0,   131,
                                                         88,  178, 8,  95, 95, 162, 239, 0};

u8 g_AreaCameraScript2[AREA023_CAMERA_SCRIPT_2_BYTES] = {232, 4,   233, 24,  0, 0,  192, 238, 0,  255, 1,   161,
                                                         33,  178, 6,   232, 2, 95, 95,  61,  58, 162, 239, 0};

u8 g_AreaCameraScript3[AREA023_CAMERA_SCRIPT_3_BYTES] = {232, 5,   160, 0,  243, 3, 58,  2,   0, 232,
                                                         2,   243, 4,   26, 1,   0, 162, 239, 0, 0};

u8 g_AreaCameraScript4[AREA023_CAMERA_SCRIPT_4_BYTES] = {232, 2, 161, 8, 13, 56, 0, 53, 0, 131, 239, 0};

u8 g_AreaCameraScript5[AREA023_CAMERA_SCRIPT_5_BYTES] = {13, 75, 0, 5, 0, 80, 239, 0};

u8 g_AreaCameraScript6[AREA023_CAMERA_SCRIPT_6_BYTES] = {232, 5,  160, 0,   243, 3,  58, 4,  0, 232, 2,   243,
                                                         4,   26, 1,   224, 13,  59, 0,  54, 0, 131, 162, 239};

u8* g_AreaCameraScripts[AREA023_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2,
                                                         g_AreaCameraScript3, g_AreaCameraScript4, g_AreaCameraScript5,
                                                         g_AreaCameraScript6};

Callback g_AreaSteps[AREA023_STEPS_COUNT] = {UI_MessageClear,        UI_MessageClearRequest, Area_ClearCellCodes,
                                             Area_SetCellCodes,      Area_TiltCameraUp,      Area_TiltCameraDown,
                                             Area_ResetCameraOffsetY};

u8 g_AreaSetupChain0[AREA023_SETUP_CHAIN_0_BYTES] = {208, 0, 0, 18, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA023_SETUP_CHAIN_1_BYTES] = {208, 0, 0, 43, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA023_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaScript14_0,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[9],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       (u8*)g_AreaExitLists,
                       g_AreaExitCounts,
                       g_AreaUnk2C,
                       3,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[2],
                       NULL};
