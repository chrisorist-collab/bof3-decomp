#include "area136_13.h"

#define AREA136_EXITS_BYTES           192
#define AREA136_UNK_2_C_BYTES         32
#define AREA136_SETUP_STREAM_BYTES    288
#define AREA136_SCRIPT_0_BYTES        4
#define AREA136_SCRIPT_1_BYTES        20
#define AREA136_SCRIPT_2_BYTES        16
#define AREA136_SCRIPT_3_BYTES        20
#define AREA136_SCRIPT_4_BYTES        16
#define AREA136_SCRIPT_5_BYTES        4
#define AREA136_SCRIPT_6_BYTES        92
#define AREA136_SCRIPT_7_BYTES        72
#define AREA136_SCRIPT_8_BYTES        72
#define AREA136_SCRIPT_9_BYTES        124
#define AREA136_SCRIPT_10_BYTES       12
#define AREA136_SCRIPTS_COUNT         11
#define AREA136_SCRIPT_14_0_BYTES     4
#define AREA136_SCRIPT_14_1_BYTES     4
#define AREA136_SCRIPT_14_2_BYTES     4
#define AREA136_SCRIPT_14_3_BYTES     8
#define AREA136_SCRIPT_14_4_BYTES     8
#define AREA136_SCRIPT_14_5_BYTES     8
#define AREA136_SCRIPT_14_6_BYTES     8
#define AREA136_SCRIPT_14_7_BYTES     8
#define AREA136_SCRIPT_14_8_BYTES     4
#define AREA136_SCRIPT_14_9_BYTES     4
#define AREA136_SCRIPT_14_10_BYTES    20
#define AREA136_SCRIPT_14_11_BYTES    12
#define AREA136_SCRIPT_14_12_BYTES    12
#define AREA136_SCRIPT_14_13_BYTES    28
#define AREA136_SCRIPT_14_14_BYTES    24
#define AREA136_SCRIPT_14_15_BYTES    24
#define AREA136_SCRIPT_14_16_BYTES    28
#define AREA136_SCRIPT_14_17_BYTES    24
#define AREA136_SCRIPT_14_18_BYTES    24
#define AREA136_SCRIPT_14_19_BYTES    56
#define AREA136_SCRIPT_14_20_BYTES    16
#define AREA136_SCRIPT_14_21_BYTES    16
#define AREA136_SCRIPT_14_22_BYTES    4
#define AREA136_SCRIPT_14_23_BYTES    4
#define AREA136_SCRIPT_14_24_BYTES    4
#define AREA136_SCRIPT_14_25_BYTES    68
#define AREA136_SCRIPT_14_26_BYTES    60
#define AREA136_SCRIPT_14_27_BYTES    40
#define AREA136_SCRIPT_14_28_BYTES    20
#define AREA136_SCRIPT_14_29_BYTES    44
#define AREA136_SCRIPT_14_30_BYTES    44
#define AREA136_SCRIPT_14_31_BYTES    20
#define AREA136_SCRIPT_14_32_BYTES    4
#define AREA136_SCRIPT_14_33_BYTES    44
#define AREA136_SCRIPT_14_34_BYTES    16
#define AREA136_SCRIPTS_14_COUNT      35
#define AREA136_DEF_TARGET_0_COUNT    49
#define AREA136_DEF_ROWS_COUNT        1
#define AREA136_ROUTE_POINTS_BYTES    20
#define AREA136_STEPS_COUNT           15
#define AREA136_CAMERA_SCRIPT_0_BYTES 12
#define AREA136_CAMERA_SCRIPTS_COUNT  1
#define AREA136_SETUP_CHAIN_0_BYTES   12
#define AREA136_SETUP_CHAIN_1_BYTES   12
#define AREA136_SETUP_LISTS_COUNT     2

/* D_801F3424 */
u8 g_AreaBoostCounterActorSelections[AREA136_BOOST_COUNTER_ACTOR_SELECTIONS_BYTES] = {
    0, 0, 44, 0, 40, 38, 18, 32, 38, 0, 0, 0, 0, 0, 44, 0, 48, 44, 18, 38, 38, 0, 0, 0};

u8 g_AreaExits[AREA136_EXITS_BYTES] = {
    12, 6,  136, 0, 128, 44, 0,   43,  0, 2, 17, 0, 44, 44,  136, 0, 128, 12, 0,   7,  0, 2, 5,  0,
    20, 6,  136, 0, 128, 52, 0,   43,  0, 2, 17, 0, 52, 44,  136, 0, 128, 20, 0,   7,  0, 2, 5,  0,
    12, 12, 136, 0, 128, 7,  0,   60,  0, 2, 5,  0, 7,  59,  136, 0, 128, 12, 0,   11, 0, 2, 17, 0,
    21, 12, 136, 0, 128, 15, 0,   60,  0, 2, 5,  0, 15, 59,  136, 0, 128, 21, 0,   11, 0, 2, 17, 0,
    3,  2,  136, 0, 0,   7,  128, 28,  1, 2, 7,  0, 8,  28,  136, 0, 0,   4,  128, 2,  1, 2, 3,  0,
    31, 21, 136, 0, 0,   56, 128, 122, 1, 2, 23, 0, 57, 122, 136, 0, 0,   32, 128, 21, 1, 2, 3,  0,
    54, 63, 136, 0, 0,   10, 128, 84,  1, 2, 7,  0, 11, 84,  136, 0, 0,   55, 128, 63, 1, 2, 3,  0,
    57, 71, 133, 0, 0,   36, 128, 30,  1, 2, 3,  0, 28, 4,   135, 0, 128, 39, 0,   44, 0, 2, 5,  0};

u8 g_AreaUnk2C[AREA136_UNK_2_C_BYTES] = {6,  31, 7, 1, 128, 128, 1, 0, 49, 68, 7,   1, 129, 128, 1, 0,
                                         20, 60, 1, 2, 1,   128, 0, 0, 48, 38, 135, 2, 88,  14,  0, 0};

u8 g_AreaSetupStream[AREA136_SETUP_STREAM_BYTES] = {
    244, 8,   246, 1,   241, 12,  41,  179, 0,  5,   0,   34,  4,   2,   0,   128, 0,   1,   0,  255, 255, 254, 248,
    246, 3,   241, 2,   37,  16,  0,   2,   0,  1,   1,   0,   44,  0,   41,  6,   0,   0,   9,  0,   1,   253, 16,
    0,   2,   0,   1,   1,   0,   44,  0,   41, 6,   0,   0,   9,   128, 1,   254, 248, 246, 4,  240, 12,  41,  179,
    0,   48,  0,   71,  4,   2,   0,   128, 0,  3,   0,   255, 255, 254, 248, 246, 5,   241, 2,  36,  0,   0,   2,
    0,   1,   1,   0,   9,   0,   88,  4,   2,  0,   9,   255, 255, 5,   253, 241, 2,   37,  1,  2,   60,  0,   1,
    1,   0,   10,  0,   90,  4,   2,   0,   88, 255, 255, 6,   7,   2,   60,  0,   1,   1,   0,  10,  0,   90,  4,
    2,   0,   89,  255, 255, 7,   7,   2,   60, 0,   1,   1,   0,   10,  0,   90,  4,   2,   0,  9,   255, 255, 10,
    253, 244, 4,   246, 0,   1,   2,   60,  0,  1,   1,   0,   10,  0,   90,  4,   2,   0,   64, 128, 0,   8,   7,
    2,   60,  0,   1,   1,   0,   10,  0,   90, 4,   2,   0,   9,   255, 255, 10,  248, 246, 1,  1,   2,   60,  0,
    1,   1,   0,   10,  0,   90,  4,   2,   0,  88,  128, 0,   9,   7,   2,   60,  0,   1,   1,  0,   10,  0,   90,
    4,   2,   0,   89,  255, 255, 7,   7,   2,  60,  0,   1,   1,   0,   10,  0,   90,  4,   2,  0,   9,   255, 255,
    10,  248, 245, 254, 254, 248, 245, 144, 1,  2,   0,   0,   26,  0,   124, 103, 88,  0,   0,  0,   144, 0,   79,
    0,   0,   11,  0,   60,  104, 60,  255, 0,  1,   255, 0};

u8 g_AreaScript0[AREA136_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA136_SCRIPT_1_BYTES] = {244, 0,  192, 1,  173, 32, 178, 11, 244, 1,
                                            192, 16, 172, 40, 244, 2,  192, 16, 255, 0};

u8 g_AreaScript2[AREA136_SCRIPT_2_BYTES] = {244, 254, 192, 1, 244, 0, 192, 32, 178, 12, 172, 48, 134, 3, 0, 0};

u8 g_AreaScript3[AREA136_SCRIPT_3_BYTES] = {244, 0,  192, 1,  173, 32,  178, 11, 244, 255,
                                            192, 16, 172, 40, 244, 254, 192, 16, 255, 0};

u8 g_AreaScript4[AREA136_SCRIPT_4_BYTES] = {244, 2, 192, 1, 244, 0, 192, 32, 178, 12, 172, 48, 134, 1, 0, 0};

u8 g_AreaScript5[AREA136_SCRIPT_5_BYTES] = {222, 1, 255, 0};

u8 g_AreaScript6[AREA136_SCRIPT_6_BYTES] = {
    161, 2,  14,  6,   1,  0,  84, 14, 1, 1,   0,   82,  14, 6,  1,   0,   84, 14,  1,   1, 0,   82, 227,
    8,   88, 162, 161, 4,  14, 9,  1,  0, 253, 14,  1,   1,  0,  253, 227, 9,  162, 161, 6, 14,  6,  1,
    0,   84, 14,  1,   1,  0,  82, 14, 2, 1,   0,   82,  14, 3,  1,   0,   82, 14,  4,   1, 0,   82, 14,
    3,   0,  0,   82,  88, 14, 11, 0,  0, 253, 217, 227, 12, 14, 3,   0,   0,  253, 222, 5, 160, 10, 230};

u8 g_AreaScript7[AREA136_SCRIPT_7_BYTES] = {
    161, 10, 235, 226, 128, 0,  161, 1,   145, 0, 40,  159, 217, 227, 14,  14,  11,  1,  0,   253, 95,  95,  14,  1,
    1,   0,  253, 222, 6,   4,  10,  3,   64,  1, 64,  2,   10,  1,   161, 11,  146, 0,  40,  159, 162, 161, 13,  14,
    12,  0,  0,   253, 227, 18, 162, 255, 10,  2, 161, 31,  147, 0,   40,  159, 161, 32, 147, 0,   40,  159, 255, 0};

u8 g_AreaScript8[AREA136_SCRIPT_8_BYTES] = {
    161, 10,  226, 128, 0,  161, 1,   145, 0,  40,  159, 217, 227, 14,  14,  11,  1,  0,   253, 95,  95,  14,  1,  1,
    0,   253, 222, 6,   4,  10,  3,   64,  11, 64,  12,  10,  11,  161, 11,  146, 0,  40,  159, 162, 161, 13,  14, 12,
    0,   0,   253, 227, 18, 162, 255, 10,  12, 161, 31,  147, 0,   40,  159, 161, 32, 147, 0,   40,  159, 255, 0,  0};

u8 g_AreaScript9[AREA136_SCRIPT_9_BYTES] = {
    95,  95,  95, 14, 10, 1, 0,   253, 227, 16, 14,  1,   1,   0,   253, 162, 161, 2,  14, 7, 1,   0,   84, 14,  1,
    1,   0,   82, 14, 8,  1, 0,   84,  14,  1,  1,   0,   82,  14,  7,   1,   0,   84, 14, 1, 1,   0,   82, 14,  8,
    1,   0,   84, 14, 1,  1, 0,   82,  227, 17, 162, 161, 4,   14,  6,   1,   0,   84, 14, 1, 1,   0,   82, 227, 10,
    161, 6,   14, 6,  1,  0, 84,  14,  1,   1,  0,   82,  14,  2,   1,   0,   253, 14, 3,  1, 0,   253, 14, 4,   1,
    0,   253, 14, 3,  0,  0, 253, 88,  14,  11, 0,   0,   253, 217, 227, 12,  14,  3,  0,  0, 253, 160, 10, 230};

u8 g_AreaScript10[AREA136_SCRIPT_10_BYTES] = {161, 12, 10, 15, 222, 9, 80, 222, 10, 1, 64, 15};

u8* g_AreaScripts[AREA136_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,
                                            g_AreaScript4, g_AreaScript5, g_AreaScript6, g_AreaScript7,
                                            g_AreaScript8, g_AreaScript9, g_AreaScript10};

u8 g_AreaScript14_0[AREA136_SCRIPT_14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA136_SCRIPT_14_1_BYTES] = {195, 3, 4, 5};

u8 g_AreaScript14_2[AREA136_SCRIPT_14_2_BYTES] = {195, 6, 7, 8};

u8 g_AreaScript14_3[AREA136_SCRIPT_14_3_BYTES] = {3, 5, 128, 128, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA136_SCRIPT_14_4_BYTES] = {3, 7, 5, 128, 12, 13, 14, 0};

u8 g_AreaScript14_5[AREA136_SCRIPT_14_5_BYTES] = {2, 7, 128, 15, 16, 0, 0, 0};

u8 g_AreaScript14_6[AREA136_SCRIPT_14_6_BYTES] = {2, 7, 128, 17, 18, 0, 0, 0};

u8 g_AreaScript14_7[AREA136_SCRIPT_14_7_BYTES] = {2, 7, 128, 19, 20, 0, 0, 0};

u8 g_AreaScript14_8[AREA136_SCRIPT_14_8_BYTES] = {130, 21, 22, 0};

u8 g_AreaScript14_9[AREA136_SCRIPT_14_9_BYTES] = {130, 23, 24, 0};

u8 g_AreaScript14_10[AREA136_SCRIPT_14_10_BYTES] = {56, 222, 0,  72,  248, 7,  0,  2,   16, 64,
                                                    56, 48,  40, 172, 8,   95, 85, 172, 32, 255};

u8 g_AreaScript14_11[AREA136_SCRIPT_14_11_BYTES] = {130, 248, 7, 0, 0, 1, 40, 173, 8, 131, 255, 0};

u8 g_AreaScript14_12[AREA136_SCRIPT_14_12_BYTES] = {130, 248, 7, 0, 1, 1, 40, 173, 8, 131, 255, 0};

u8 g_AreaScript14_13[AREA136_SCRIPT_14_13_BYTES] = {248, 7,   0,  2, 0,  40, 95, 173, 48,  248, 4, 14,  11, 0,
                                                    1,   247, 51, 0, 71, 0,  32, 3,   219, 172, 0, 239, 0,  0};

u8 g_AreaScript14_14[AREA136_SCRIPT_14_14_BYTES] = {248, 7, 0,   0,  0, 40, 173, 48, 248, 4,   14,  11,
                                                    0,   1, 247, 51, 0, 71, 0,   32, 3,   219, 239, 0};

u8 g_AreaScript14_15[AREA136_SCRIPT_14_15_BYTES] = {248, 7, 0,   1,  0, 40, 173, 48, 248, 4,   14,  11,
                                                    0,   1, 247, 51, 0, 71, 0,   32, 3,   219, 239, 0};

u8 g_AreaScript14_16[AREA136_SCRIPT_14_16_BYTES] = {248, 7, 0, 2,  0, 40, 173, 48,  248, 4, 14,  11, 0, 1,
                                                    247, 8, 0, 34, 0, 32, 3,   219, 172, 0, 239, 0,  0, 0};

u8 g_AreaScript14_17[AREA136_SCRIPT_14_17_BYTES] = {248, 7, 0,   0, 0, 40, 173, 48, 248, 4,   14,  11,
                                                    0,   1, 247, 8, 0, 34, 0,   32, 3,   219, 239, 0};

u8 g_AreaScript14_18[AREA136_SCRIPT_14_18_BYTES] = {248, 7, 0,   1, 0, 40, 173, 48, 248, 4,   14,  11,
                                                    0,   1, 247, 8, 0, 34, 0,   32, 3,   219, 239, 0};

u8 g_AreaScript14_19[AREA136_SCRIPT_14_19_BYTES] = {145, 0,  44, 159, 14,  55,  0,  0,   253, 95,  95,  98,  84,  96,
                                                    82,  98, 84, 96,  82,  98,  84, 96,  82,  227, 3,   228, 40,  14,
                                                    31,  0,  0,  84,  14,  3,   0,  0,   82,  227, 4,   162, 161, 2,
                                                    14,  80, 0,  0,   253, 227, 5,  162, 161, 99,  239, 0,   0,   0};

u8 g_AreaScript14_20[AREA136_SCRIPT_14_20_BYTES] = {161, 1, 98, 84, 96, 82, 161, 3, 222, 2, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_21[AREA136_SCRIPT_14_21_BYTES] = {161, 1, 98, 84, 96, 82, 162, 161, 3, 222, 3, 162, 161, 99, 239, 0};

u8 g_AreaScript14_22[AREA136_SCRIPT_14_22_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_23[AREA136_SCRIPT_14_23_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_24[AREA136_SCRIPT_14_24_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_25[AREA136_SCRIPT_14_25_BYTES] = {
    13,  12, 0,  89,  0,  72, 95, 95, 95, 227, 7,  162, 14, 35, 0,   0,  84,  14, 7,   0, 0,  82,  161,
    3,   14, 35, 0,   0,  84, 14, 7,  0,  0,   82, 14,  35, 0,  0,   84, 14,  7,  0,   0, 82, 161, 5,
    145, 0,  38, 159, 14, 35, 0,  0,  84, 14,  7,  0,   0,  82, 227, 10, 161, 10, 239, 0, 0,  0};

u8 g_AreaScript14_26[AREA136_SCRIPT_14_26_BYTES] = {13,  12, 0,  91, 0,   72,  161, 1,  14, 35, 0, 0,  84,  14,  7,
                                                    0,   0,  82, 88, 162, 161, 3,   14, 35, 0,  0, 84, 14,  7,   0,
                                                    0,   82, 14, 35, 0,   0,   84,  14, 7,  0,  0, 82, 162, 161, 5,
                                                    222, 4,  14, 35, 0,   0,   84,  14, 7,  0,  0, 82, 161, 10,  239};

u8 g_AreaScript14_27[AREA136_SCRIPT_14_27_BYTES] = {161, 30, 147, 0,  38,  159, 95,  95, 178, 10,  82, 178, 10, 160,
                                                    31,  98, 84,  96, 82,  98,  84,  96, 82,  227, 15, 160, 32, 147,
                                                    0,   38, 159, 84, 160, 35,  161, 99, 239, 0,   0,  0};

u8 g_AreaScript14_28[AREA136_SCRIPT_14_28_BYTES] = {161, 31, 98,  84, 96,  82, 98,  84, 96, 82,
                                                    161, 32, 222, 7,  161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_29[AREA136_SCRIPT_14_29_BYTES] = {13, 12, 0,  89, 0,  72, 161, 1,  14,  35, 0,   0, 161, 3,  14,
                                                    7,  0,  0,  14, 35, 0,  0,   84, 14,  7,  0,   0, 82,  14, 35,
                                                    0,  0,  84, 14, 7,  0,  0,   82, 161, 10, 239, 0, 0,   0};

u8 g_AreaScript14_30[AREA136_SCRIPT_14_30_BYTES] = {13, 12, 0, 91, 0,  72, 161, 1, 14, 35,  0,   0,  162, 161, 3,
                                                    14, 7,  0, 0,  14, 35, 0,   0, 84, 14,  7,   0,  0,   82,  14,
                                                    35, 0,  0, 84, 14, 7,  0,   0, 82, 162, 161, 10, 239, 0};

u8 g_AreaScript14_31[AREA136_SCRIPT_14_31_BYTES] = {178, 10,  80,  178, 10, 80,  178, 10,  80, 222,
                                                    8,   227, 127, 160, 40, 161, 99,  239, 0,  0};

u8 g_AreaScript14_32[AREA136_SCRIPT_14_32_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_33[AREA136_SCRIPT_14_33_BYTES] = {
    161, 10,  147, 0,  38,  159, 95, 95, 162, 161, 12, 145, 0,  38, 159, 178, 10, 82,  178, 10,  178, 10,
    82,  178, 10,  82, 162, 161, 14, 98, 84,  96,  82, 98,  84, 96, 82,  160, 20, 161, 99,  239, 0,   0};

u8 g_AreaScript14_34[AREA136_SCRIPT_14_34_BYTES] = {161, 14, 98, 84, 96, 82, 98, 84, 96, 82, 161, 99, 239, 0, 0, 0};

u8* g_AreaScripts14[AREA136_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34};

PanelPiece g_AreaDefTarget0[AREA136_DEF_TARGET_0_COUNT] = {
    {8,
     {{80, -160, -368}, {160, -160, -368}, {80, 160, -368}, {160, 160, -368}},
     {0, 0, -ONE},
     {0x0900, 0x0000, 0x0927, 0x0027}                                                                                               },
    {8,
     {{-80, -160, -368}, {-80, 160, -368}, {-160, -160, -368}, {-160, 160, -368}},
     {0, 0, -ONE},
     {0x1D00, 0x1D27, 0x2700, 0x2727}                                                                                               },
    {8,
     {{-80, 160, -368}, {-80, -160, -368}, {80, 160, -368}, {80, -160, -368}},
     {0, 0, -ONE},
     {0x1D27, 0x1D00, 0x0927, 0x0900}                                                                                               },
    {8,
     {{176, -160, -176}, {176, 0, -176}, {176, -160, -32}, {176, 0, -32}},
     {-ONE, 0, 0},
     {0xF08C, 0xF09D, 0xFF8C, 0xFF9D}                                                                                               },
    {8,
     {{-176, -160, -176}, {-176, 0, -176}, {-176, -160, -32}, {-176, 0, -32}},
     {-ONE, 0, 0},
     {0xE08C, 0xE09E, 0xEF8C, 0xEF9E}                                                                                               },
    {8,
     {{48, 176, -384}, {48, 160, -384}, {160, 176, -384}, {160, 160, -384}},
     {0, 0, -ONE},
     {0x1157, 0x1154, 0x0357, 0x0354}                                                                                               },
    {8,
     {{-48, 176, -384}, {-160, 176, -384}, {-48, 160, -384}, {-160, 160, -384}},
     {0, 0, -ONE},
     {0x1F57, 0x2C57, 0x1F54, 0x2C54}                                                                                               },
    {8,
     {{-48, 176, -384}, {-48, 160, -384}, {48, 176, -384}, {48, 160, -384}},
     {0, 0, -ONE},
     {0x1F57, 0x1F54, 0x1157, 0x1154}                                                                                               },
    {8,
     {{160, 176, -368}, {48, 176, -368}, {160, 176, -384}, {48, 176, -384}},
     {0, ONE, 0},
     {0xD7BB, 0xD7AB, 0xD0BB, 0xD0AB}                                                                                               },
    {8,
     {{-160, 176, -368}, {-160, 176, -384}, {-48, 176, -368}, {-48, 176, -384}},
     {0, ONE, 0},
     {0xD78C, 0xD08C, 0xD79C, 0xD09C}                                                                                               },
    {8,
     {{-48, 176, -368}, {-48, 176, -384}, {48, 176, -368}, {48, 176, -384}},
     {0, ONE, 0},
     {0xD79C, 0xD09C, 0xD7AB, 0xD0AB}                                                                                               },
    {8,
     {{-160, 160, -384}, {-176, 160, -384}, {-160, 0, -384}, {-176, 0, -384}},
     {0, 0, -ONE},
     {0x2C54, 0x2F54, 0x2C40, 0x2F40}                                                                                               },
    {8,
     {{-160, -160, -384}, {-160, 0, -384}, {-176, -160, -384}, {-176, 0, -384}},
     {0, 0, -ONE},
     {0x2C2B, 0x2C40, 0x2F2B, 0x2F40}                                                                                               },
    {8,
     {{160, 160, -384}, {160, 0, -384}, {176, 160, -384}, {176, 0, -384}},
     {0, 0, -ONE},
     {0x0354, 0x033F, 0x0054, 0x003F}                                                                                               },
    {8,
     {{160, -160, -384}, {176, -160, -384}, {160, 0, -384}, {176, 0, -384}},
     {0, 0, -ONE},
     {0x032B, 0x002B, 0x033F, 0x003F}                                                                                               },
    {8,
     {{160, 160, -368}, {160, 0, -368}, {160, 160, -384}, {160, 0, -384}},
     {-ONE, 0, 0},
     {0xDFBB, 0xDFA4, 0xD8BB, 0xD8A4}                                                                                               },
    {8,
     {{-176, 0, -368}, {-176, 0, -384}, {-176, 160, -368}, {-176, 160, -384}},
     {-ONE, 0, 0},
     {0xDFA4, 0xD8A4, 0xDFBB, 0xD8BB}                                                                                               },
    {8,
     {{160, -160, -368}, {160, -160, -384}, {160, 0, -368}, {160, 0, -384}},
     {-ONE, 0, 0},
     {0xDF8C, 0xD88C, 0xDFA4, 0xD8A4}                                                                                               },
    {8,
     {{-176, 0, -368}, {-176, -160, -368}, {-176, 0, -384}, {-176, -160, -384}},
     {-ONE, 0, 0},
     {0xDFA4, 0xDF8C, 0xD8A4, 0xD88C}                                                                                               },
    {8,
     {{80, -160, -384}, {80, -176, -384}, {160, -160, -384}, {160, -176, -384}},
     {0, 0, -ONE},
     {0x0D2B, 0x0D28, 0x032B, 0x0328}                                                                                               },
    {8,
     {{-80, -160, -384}, {-160, -160, -384}, {-80, -176, -384}, {-160, -176, -384}},
     {0, 0, -ONE},
     {0x222B, 0x2C2B, 0x2228, 0x2C28}                                                                                               },
    {8,
     {{80, -160, -368}, {80, -160, -384}, {160, -160, -368}, {160, -160, -384}},
     {0, ONE, 0},
     {0xD7AF, 0xD0AF, 0xD7BA, 0xD0BA}                                                                                               },
    {8,
     {{-80, -160, -368}, {-160, -160, -368}, {-80, -160, -384}, {-160, -160, -384}},
     {0, ONE, 0},
     {0xD798, 0xD78C, 0xD098, 0xD08C}                                                                                               },
    {8,
     {{-80, -176, -384}, {80, -176, -384}, {-80, -160, -384}, {80, -160, -384}},
     {0, 0, -ONE},
     {0x2228, 0x0D28, 0x222B, 0x0D2B}                                                                                               },
    {8,
     {{-80, -160, -368}, {-80, -160, -384}, {80, -160, -368}, {80, -160, -384}},
     {0, ONE, 0},
     {0xD798, 0xD098, 0xD7AF, 0xD0AF}                                                                                               },
    {8,
     {{-160, -176, -176}, {-48, -176, -176}, {-160, -176, -32}, {-48, -176, -32}},
     {0, ONE, 0},
     {0xD0D0, 0xD0DB, 0xDFD0, 0xDFDB}                                                                                               },
    {8,
     {{160, -176, -176}, {160, -176, -32}, {48, -176, -176}, {48, -176, -32}},
     {0, ONE, 0},
     {0xD0F3, 0xDFF3, 0xD0E8, 0xDFE8}                                                                                               },
    {8,
     {{176, 160, -32}, {176, 0, -32}, {176, 160, -176}, {176, 0, -176}},
     {-ONE, 0, 0},
     {0xFFAF, 0xFF9D, 0xF0AF, 0xF09D}                                                                                               },
    {8,
     {{-176, 160, -32}, {-176, 0, -32}, {-176, 160, -176}, {-176, 0, -176}},
     {-ONE, 0, 0},
     {0xEFAF, 0xEF9E, 0xE0AF, 0xE09E}                                                                                               },
    {8,
     {{-48, -176, -176}, {48, -176, -176}, {-48, -176, -32}, {48, -176, -32}},
     {0, ONE, 0},
     {0xD0DB, 0xD0E8, 0xDFDB, 0xDFE8}                                                                                               },
    {8,
     {{176, -160, -32}, {160, -160, -32}, {176, -160, -384}, {160, -160, -384}},
     {0, ONE, 0},
     {0xFFCF, 0xFFC8, 0xD0CF, 0xD0C8}                                                                                               },
    {8,
     {{-176, -160, -32}, {-176, -160, -384}, {-160, -160, -32}, {-160, -160, -384}},
     {0, ONE, 0},
     {0xFFC8, 0xD0C8, 0xFFCF, 0xD0CF}                                                                                               },
    {8,
     {{176, -160, -384}, {160, -160, -384}, {176, -176, -384}, {160, -176, -384}},
     {0, 0, -ONE},
     {0x002B, 0x032B, 0x0028, 0x0328}                                                                                               },
    {8,
     {{160, -160, -32}, {160, -176, -32}, {160, -160, -384}, {160, -176, -384}},
     {-ONE, 0, 0},
     {0xFFC7, 0xFFC0, 0xD0C7, 0xD0C0}                                                                                               },
    {8,
     {{-176, -160, -384}, {-176, -176, -384}, {-160, -160, -384}, {-160, -176, -384}},
     {0, 0, -ONE},
     {0x2F2B, 0x2F28, 0x2C2B, 0x2C28}                                                                                               },
    {8,
     {{-176, -176, -32}, {-176, -176, -384}, {-176, -160, -32}, {-176, -160, -384}},
     {-ONE, 0, 0},
     {0xFFC0, 0xD0C0, 0xFFC7, 0xD0C7}                                                                                               },
    {8,
     {{160, 160, -32}, {160, 160, -384}, {160, 176, -32}, {160, 176, -384}},
     {-ONE, 0, 0},
     {0xFFC0, 0xD0C0, 0xFFC7, 0xD0C7}                                                                                               },
    {8,
     {{-176, 160, -384}, {-176, 176, -384}, {-176, 160, -32}, {-176, 176, -32}},
     {-ONE, 0, 0},
     {0xD0C0, 0xD0C7, 0xFFC0, 0xFFC7}                                                                                               },
    {8,
     {{-176, 176, -32}, {-176, 176, -384}, {-160, 176, -32}, {-160, 176, -384}},
     {0, ONE, 0},
     {0xFFC8, 0xD0C8, 0xFFCF, 0xD0CF}                                                                                               },
    {8,
     {{176, 176, -32}, {160, 176, -32}, {176, 176, -384}, {160, 176, -384}},
     {0, ONE, 0},
     {0xFFCF, 0xFFC8, 0xD0CF, 0xD0C8}                                                                                               },
    {8,
     {{-160, 160, -384}, {-160, 176, -384}, {-176, 160, -384}, {-176, 176, -384}},
     {0, 0, -ONE},
     {0x2C54, 0x2C57, 0x2F54, 0x2F57}                                                                                               },
    {8,
     {{160, 160, -384}, {176, 160, -384}, {160, 176, -384}, {176, 176, -384}},
     {0, 0, -ONE},
     {0x0354, 0x0054, 0x0357, 0x0057}                                                                                               },
    {8,
     {{-176, 176, 0}, {-176, -176, 0}, {-176, 176, -32}, {-176, -176, -32}},
     {-ONE, 0, 0},
     {0xDFBB, 0xDF8C, 0xD8BB, 0xD88C}                                                                                               },
    {8,
     {{80, 176, -32}, {80, -176, -32}, {176, 176, -32}, {176, -176, -32}},
     {0, 0, -ONE},
     {0xFE79, 0xD079, 0xFE86, 0xD086}                                                                                               },
    {8,
     {{-80, 176, -32}, {-176, 176, -32}, {-80, -176, -32}, {-176, -176, -32}},
     {0, 0, -ONE},
     {0xFE65, 0xFE58, 0xD065, 0xD058}                                                                                               },
    {8, {{80, 176, 0}, {80, 176, -32}, {176, 176, 0}, {176, 176, -32}},                {0, ONE, 0}, {0xD7AD, 0xD0AD, 0xD7BB, 0xD0BB}},
    {8,
     {{-80, 176, 0}, {-176, 176, 0}, {-80, 176, -32}, {-176, 176, -32}},
     {0, ONE, 0},
     {0xD79A, 0xD78C, 0xD09A, 0xD08C}                                                                                               },
    {8,
     {{-80, -176, -32}, {80, -176, -32}, {-80, 176, -32}, {80, 176, -32}},
     {0, 0, -ONE},
     {0xD065, 0xD079, 0xFE65, 0xFE79}                                                                                               },
    {8, {{-80, 176, 0}, {-80, 176, -32}, {80, 176, 0}, {80, 176, -32}},                {0, ONE, 0}, {0xD79A, 0xD09A, 0xD7AD, 0xD0AD}},
};

AreaDefRow g_AreaDefRows[AREA136_DEF_ROWS_COUNT] = {
    {{49, 0, 2, 160}, g_AreaDefTarget0}
};

u8 g_AreaRoutePoints[AREA136_ROUTE_POINTS_BYTES] = {192, 255, 96, 0, 223, 255, 96,  0,   96, 0,
                                                    223, 255, 0,  0, 160, 255, 223, 255, 0,  0};

PORT(const)
Callback g_AreaSteps[AREA136_STEPS_COUNT] = {
    Area_BoostAnswerEvent0,         Area_AnswerStartEvent,          Area_AnswerPickMessageScript,
    Area_BoostAnswerMessage,        Area_ActorWalkWhileWithinLimit, Area_BoostCounterSetCellCode51,
    Area_SpawnMember1Effect2,       Area_SpawnMember2Effect2,       Area_SpawnMember1Effect1,
    Area_BoostCounterSetCellCode10, Area_BoostCounterCheckRange,    Area_SpawnMember1Effect3,
    Area_SpawnLeaderEffect1,        Area_SubCameraOffsetY2,         Area_AddCameraOffsetY2};

u8 g_AreaCameraScript0[AREA136_CAMERA_SCRIPT_0_BYTES] = {250, 4, 14, 2, 0, 227, 6, 160, 10, 239, 0, 0};

u8* g_AreaCameraScripts[AREA136_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA136_SETUP_CHAIN_0_BYTES] = {208, 0, 255, 255, 208, 8, 128, 10, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA136_SETUP_CHAIN_1_BYTES] = {208, 0, 255, 255, 208, 8, 128, 11, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA136_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[10],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       15,
                       3,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[4],
                       Area_BoostCounterUpdateCellScript};

/* D_801F43F8 */
u16 g_AreaAnswerScriptMessages[AREA136_ANSWER_SCRIPT_MESSAGES_COUNT] = {0xFFFF, 11};

/* D_801F43FC */
u16 g_AreaBoostCounterChoiceMessages[AREA136_BOOST_COUNTER_CHOICE_MESSAGES_COUNT] = {65535, 11};

/* D_801F4400 */
u8 g_AreaBoostCounterWalkLimits[AREA136_BOOST_COUNTER_WALK_LIMITS_BYTES] = {34, 71};
