#include "area092_13.h"

#define AREA092_EXITS_BYTES           72
#define AREA092_SETUP_STREAM_BYTES    232
#define AREA092_SCRIPT_0_BYTES        20
#define AREA092_SCRIPT_1_BYTES        4
#define AREA092_SCRIPT_2_BYTES        12
#define AREA092_SCRIPT_3_BYTES        4
#define AREA092_SCRIPT_4_BYTES        20
#define AREA092_SCRIPT_5_BYTES        16
#define AREA092_SCRIPT_6_BYTES        24
#define AREA092_SCRIPT_7_BYTES        60
#define AREA092_SCRIPT_8_BYTES        48
#define AREA092_SCRIPT_9_BYTES        8
#define AREA092_SCRIPT_10_BYTES       32
#define AREA092_SCRIPTS_COUNT         11
#define AREA092_SCRIPT_14_0_BYTES     4
#define AREA092_SCRIPT_14_1_BYTES     4
#define AREA092_SCRIPT_14_2_BYTES     4
#define AREA092_SCRIPT_14_3_BYTES     4
#define AREA092_SCRIPT_14_4_BYTES     8
#define AREA092_SCRIPT_14_5_BYTES     4
#define AREA092_SCRIPT_14_6_BYTES     4
#define AREA092_SCRIPT_14_7_BYTES     4
#define AREA092_SCRIPT_14_8_BYTES     4
#define AREA092_SCRIPT_14_9_BYTES     4
#define AREA092_SCRIPT_14_10_BYTES    4
#define AREA092_SCRIPT_14_11_BYTES    4
#define AREA092_SCRIPT_14_12_BYTES    4
#define AREA092_SCRIPT_14_13_BYTES    4
#define AREA092_SCRIPT_14_14_BYTES    4
#define AREA092_SCRIPT_14_15_BYTES    40
#define AREA092_SCRIPT_14_16_BYTES    12
#define AREA092_SCRIPT_14_17_BYTES    12
#define AREA092_SCRIPT_14_18_BYTES    16
#define AREA092_SCRIPT_14_19_BYTES    12
#define AREA092_SCRIPT_14_20_BYTES    12
#define AREA092_SCRIPT_14_21_BYTES    16
#define AREA092_SCRIPT_14_22_BYTES    12
#define AREA092_SCRIPT_14_23_BYTES    12
#define AREA092_SCRIPT_14_24_BYTES    8
#define AREA092_SCRIPT_14_25_BYTES    4
#define AREA092_SCRIPT_14_26_BYTES    4
#define AREA092_SCRIPT_14_27_BYTES    16
#define AREA092_SCRIPT_14_28_BYTES    4
#define AREA092_SCRIPT_14_29_BYTES    4
#define AREA092_SCRIPT_14_30_BYTES    16
#define AREA092_SCRIPT_14_31_BYTES    12
#define AREA092_SCRIPT_14_32_BYTES    12
#define AREA092_SCRIPT_14_33_BYTES    8
#define AREA092_SCRIPT_14_34_BYTES    8
#define AREA092_SCRIPT_14_35_BYTES    12
#define AREA092_SCRIPT_14_36_BYTES    16
#define AREA092_SCRIPT_14_37_BYTES    12
#define AREA092_SCRIPT_14_38_BYTES    12
#define AREA092_SCRIPT_14_39_BYTES    16
#define AREA092_SCRIPT_14_40_BYTES    12
#define AREA092_SCRIPT_14_41_BYTES    12
#define AREA092_SCRIPT_14_42_BYTES    48
#define AREA092_SCRIPT_14_43_BYTES    48
#define AREA092_SCRIPT_14_44_BYTES    52
#define AREA092_SCRIPT_14_45_BYTES    84
#define AREA092_SCRIPT_14_46_BYTES    32
#define AREA092_SCRIPT_14_47_BYTES    36
#define AREA092_SCRIPT_14_48_BYTES    16
#define AREA092_SCRIPT_14_49_BYTES    12
#define AREA092_SCRIPT_14_50_BYTES    12
#define AREA092_SCRIPT_14_51_BYTES    12
#define AREA092_SCRIPT_14_52_BYTES    12
#define AREA092_SCRIPT_14_53_BYTES    12
#define AREA092_SCRIPT_14_54_BYTES    16
#define AREA092_SCRIPT_14_55_BYTES    8
#define AREA092_SCRIPT_14_56_BYTES    16
#define AREA092_SCRIPT_14_57_BYTES    4
#define AREA092_SCRIPT_14_58_BYTES    4
#define AREA092_SCRIPT_14_59_BYTES    4
#define AREA092_SCRIPTS_14_COUNT      60
#define AREA092_CAMERA_SCRIPT_0_BYTES 8
#define AREA092_CAMERA_SCRIPT_1_BYTES 8
#define AREA092_CAMERA_SCRIPT_2_BYTES 12
#define AREA092_CAMERA_SCRIPTS_COUNT  3
#define AREA092_STEPS_COUNT           12

/* D_801F3A88 */
u8 g_AreaBeydTrainingType3Selections[AREA092_BEYD_TRAINING_TYPE_3_SELECTIONS_BYTES] = {28, 28, 48, 28, 48, 48, 28, 0};

/* D_801F3A90 */
u8 g_AreaBeydTrainingType1Selections[AREA092_BEYD_TRAINING_TYPE_1_SELECTIONS_BYTES] = {28, 28, 48, 28, 48, 48, 28, 0};

u8 g_AreaExits[AREA092_EXITS_BYTES] = {18,  21, 92, 0,  0, 76, 128, 6,  1,  2,  7, 0,  77, 6,  92, 0,  0, 19,
                                       128, 21, 1,  2,  3, 0,  1,   1,  65, 0,  0, 43, 0,  55, 0,  41, 4, 0,
                                       1,   2,  65, 0,  0, 43, 0,   55, 1,  39, 4, 0,  1,  41, 65, 0,  0, 43,
                                       0,   55, 0,  41, 4, 0,  41,  2,  65, 0,  0, 43, 0,  55, 1,  39, 4, 0};

u8 g_AreaSetupStream[AREA092_SETUP_STREAM_BYTES] = {
    241, 2,   31,  241, 2,   29,  241, 2,   26,  241, 2,   23, 21,  1,  152, 0,   1,  1,  0,   25,  0,   58,
    6,   0,   0,   64,  255, 255, 253, 241, 2,   27,  5,   1,  152, 0,  1,   1,   0,  25, 0,   58,  4,   2,
    0,   64,  0,   21,  0,   253, 5,   1,   152, 0,   1,   1,  0,   25, 0,   58,  4,  2,  0,   64,  0,   21,
    2,   254, 254, 253, 123, 1,   152, 1,   1,   0,   25,  0,  58,  4,  2,   0,   72, 0,  12,  1,   0,   254,
    253, 123, 1,   152, 1,   1,   0,   24,  0,   58,  4,   2,  0,   72, 255, 255, 3,  1,  113, 1,   150, 1,
    1,   0,   24,  0,   64,  4,   2,   0,   64,  255, 255, 4,  2,   3,  1,   143, 0,  1,  1,   0,   20,  0,
    60,  4,   2,   0,   64,  255, 255, 5,   3,   1,   153, 0,  1,   1,  0,   21,  0,  63, 4,   2,   0,   64,
    255, 255, 6,   254, 253, 11,  1,   152, 0,   1,   1,   0,  24,  0,  59,  4,   2,  0,  200, 255, 255, 7,
    3,   1,   143, 0,   1,   1,   0,   21,  0,   58,  4,   2,  0,   64, 255, 255, 8,  1,  1,   150, 0,   1,
    1,   5,   23,  0,   63,  4,   2,   0,   64,  255, 255, 9,  3,   1,  153, 0,   1,  1,  0,   22,  0,   63,
    4,   2,   0,   64,  255, 255, 10,  254, 255, 0,   0,   0};

u8 g_AreaScript0[AREA092_SCRIPT_0_BYTES] = {161, 1,   147, 0,   44, 159, 227, 22,  177, 6,
                                            162, 161, 3,   227, 23, 160, 4,   255, 0,   0};

u8 g_AreaScript1[AREA092_SCRIPT_1_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript2[AREA092_SCRIPT_2_BYTES] = {161, 1, 147, 0, 44, 159, 95, 227, 24, 162, 255, 0};

u8 g_AreaScript3[AREA092_SCRIPT_3_BYTES] = {201, 1, 255, 0};

u8 g_AreaScript4[AREA092_SCRIPT_4_BYTES] = {161, 12,  14,  12, 0,  1,  95,  95, 95,  227,
                                            39,  162, 178, 0,  95, 95, 228, 24, 255, 0};

u8 g_AreaScript5[AREA092_SCRIPT_5_BYTES] = {14, 7, 0, 1, 161, 13, 238, 14, 11, 0, 1, 95, 95, 160, 15, 255};

u8 g_AreaScript6[AREA092_SCRIPT_6_BYTES] = {95,  95, 95,  95,  227, 36, 14, 8, 0, 1,   227, 37,
                                            228, 40, 162, 161, 15,  14, 8,  0, 1, 255, 0,   0};

u8 g_AreaScript7[AREA092_SCRIPT_7_BYTES] = {201, 1,   161, 1,   14,  15, 0,   0,   253, 162, 161, 3,  227, 46,  222,
                                            7,   238, 14,  16,  0,   1,  227, 47,  238, 162, 161, 5,  227, 48,  14,
                                            17,  0,   0,   253, 227, 49, 162, 161, 12,  14,  18,  0,  0,   253, 162,
                                            227, 52,  162, 161, 15,  14, 17,  0,   0,   253, 95,  95, 160, 20,  255};

u8 g_AreaScript8[AREA092_SCRIPT_8_BYTES] = {14,  11,  0,  1,   95, 95, 95,  160, 0,  227, 44,  162, 161, 2,   228, 232,
                                            3,   44,  14, 12,  0,  0,  253, 227, 45, 162, 161, 6,   146, 0,   28,  159,
                                            162, 161, 8,  149, 0,  28, 159, 161, 9,  14,  13,  0,   0,   253, 162, 255};

u8 g_AreaScript9[AREA092_SCRIPT_9_BYTES] = {201, 1, 14, 14, 1, 0, 253, 255};

u8 g_AreaScript10[AREA092_SCRIPT_10_BYTES] = {14, 9,   0,   1,   161, 7,   228, 24, 95, 227, 50, 162, 161, 8,   145, 0,
                                              38, 159, 162, 161, 10,  149, 0,   38, 40, 14,  9,  0,   1,   162, 255, 0};

u8* g_AreaScripts[AREA092_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,
                                            g_AreaScript4, g_AreaScript5, g_AreaScript6, g_AreaScript7,
                                            g_AreaScript8, g_AreaScript9, g_AreaScript10};

u8 g_AreaScript14_0[AREA092_SCRIPT_14_0_BYTES] = {131, 0, 1, 2};

u8 g_AreaScript14_1[AREA092_SCRIPT_14_1_BYTES] = {131, 3, 4, 5};

u8 g_AreaScript14_2[AREA092_SCRIPT_14_2_BYTES] = {131, 6, 7, 8};

u8 g_AreaScript14_3[AREA092_SCRIPT_14_3_BYTES] = {131, 9, 10, 11};

u8 g_AreaScript14_4[AREA092_SCRIPT_14_4_BYTES] = {3, 0, 128, 128, 12, 13, 14, 0};

u8 g_AreaScript14_5[AREA092_SCRIPT_14_5_BYTES] = {131, 15, 16, 17};

u8 g_AreaScript14_6[AREA092_SCRIPT_14_6_BYTES] = {131, 18, 19, 20};

u8 g_AreaScript14_7[AREA092_SCRIPT_14_7_BYTES] = {131, 21, 22, 23};

u8 g_AreaScript14_8[AREA092_SCRIPT_14_8_BYTES] = {131, 24, 25, 26};

u8 g_AreaScript14_9[AREA092_SCRIPT_14_9_BYTES] = {131, 27, 28, 29};

u8 g_AreaScript14_10[AREA092_SCRIPT_14_10_BYTES] = {131, 30, 31, 32};

u8 g_AreaScript14_11[AREA092_SCRIPT_14_11_BYTES] = {131, 33, 34, 35};

u8 g_AreaScript14_12[AREA092_SCRIPT_14_12_BYTES] = {131, 36, 37, 38};

u8 g_AreaScript14_13[AREA092_SCRIPT_14_13_BYTES] = {131, 39, 40, 41};

u8 g_AreaScript14_14[AREA092_SCRIPT_14_14_BYTES] = {131, 42, 43, 44};

u8 g_AreaScript14_15[AREA092_SCRIPT_14_15_BYTES] = {13, 25, 0,   60, 0,   24, 161, 1,  227, 9, 14, 29, 0, 0,
                                                    84, 14, 1,   0,  0,   82, 14,  29, 0,   0, 84, 14, 1, 0,
                                                    0,  82, 227, 10, 160, 2,  161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_16[AREA092_SCRIPT_14_16_BYTES] = {13, 24, 0, 61, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_17[AREA092_SCRIPT_14_17_BYTES] = {13, 26, 0, 61, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_18[AREA092_SCRIPT_14_18_BYTES] = {13, 25, 0, 60, 0, 24, 95, 95, 95, 227, 11, 160, 3, 161, 3, 239};

u8 g_AreaScript14_19[AREA092_SCRIPT_14_19_BYTES] = {13, 24, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_20[AREA092_SCRIPT_14_20_BYTES] = {13, 26, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_21[AREA092_SCRIPT_14_21_BYTES] = {13, 25, 0, 60, 0, 24, 95, 95, 95, 227, 20, 160, 3, 161, 3, 239};

u8 g_AreaScript14_22[AREA092_SCRIPT_14_22_BYTES] = {13, 24, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_23[AREA092_SCRIPT_14_23_BYTES] = {13, 26, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_24[AREA092_SCRIPT_14_24_BYTES] = {161, 2, 222, 0, 159, 160, 3, 239};

u8 g_AreaScript14_25[AREA092_SCRIPT_14_25_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_26[AREA092_SCRIPT_14_26_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_27[AREA092_SCRIPT_14_27_BYTES] = {130, 162, 161, 2, 13, 25, 0, 64, 0, 131, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_28[AREA092_SCRIPT_14_28_BYTES] = {130, 161, 99, 239};

u8 g_AreaScript14_29[AREA092_SCRIPT_14_29_BYTES] = {130, 161, 99, 239};

u8 g_AreaScript14_30[AREA092_SCRIPT_14_30_BYTES] = {13, 25, 0, 60, 0, 24, 95, 95, 95, 227, 33, 160, 4, 161, 4, 239};

u8 g_AreaScript14_31[AREA092_SCRIPT_14_31_BYTES] = {13, 24, 0, 61, 0, 24, 161, 4, 239, 0, 0, 0};

u8 g_AreaScript14_32[AREA092_SCRIPT_14_32_BYTES] = {13, 26, 0, 61, 0, 24, 161, 4, 239, 0, 0, 0};

u8 g_AreaScript14_33[AREA092_SCRIPT_14_33_BYTES] = {130, 162, 161, 2, 131, 161, 99, 239};

u8 g_AreaScript14_34[AREA092_SCRIPT_14_34_BYTES] = {130, 161, 2, 131, 161, 99, 239, 0};

u8 g_AreaScript14_35[AREA092_SCRIPT_14_35_BYTES] = {130, 161, 2, 131, 95, 95, 95, 160, 3, 161, 99, 239};

u8 g_AreaScript14_36[AREA092_SCRIPT_14_36_BYTES] = {13, 25, 0, 60, 0, 24, 95, 95, 95, 227, 34, 160, 10, 161, 99, 239};

u8 g_AreaScript14_37[AREA092_SCRIPT_14_37_BYTES] = {13, 24, 0, 61, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_38[AREA092_SCRIPT_14_38_BYTES] = {13, 26, 0, 61, 0, 24, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_39[AREA092_SCRIPT_14_39_BYTES] = {13, 25, 0, 60, 0, 24, 95, 95, 95, 160, 3, 161, 3, 239, 0, 0};

u8 g_AreaScript14_40[AREA092_SCRIPT_14_40_BYTES] = {13, 24, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_41[AREA092_SCRIPT_14_41_BYTES] = {13, 26, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_42[AREA092_SCRIPT_14_42_BYTES] = {161, 11, 222, 1,  14, 51, 0,  0,  84, 14, 7, 0,  0,   82, 14,  43,
                                                    0,   0,  84,  14, 7,  0,  0,  82, 14, 51, 0, 0,  84,  14, 7,   0,
                                                    0,   82, 14,  43, 0,  0,  84, 14, 7,  0,  0, 82, 161, 99, 239, 0};

u8 g_AreaScript14_43[AREA092_SCRIPT_14_43_BYTES] = {161, 11, 222, 2,  14, 51, 0,  0,  84, 14, 7, 0,  0,   82, 14,  43,
                                                    0,   0,  84,  14, 7,  0,  0,  82, 14, 51, 0, 0,  84,  14, 7,   0,
                                                    0,   82, 14,  43, 0,  0,  84, 14, 7,  0,  0, 82, 161, 99, 239, 0};

u8 g_AreaScript14_44[AREA092_SCRIPT_14_44_BYTES] = {
    161, 11, 222, 3,  14, 51, 0, 0,  84, 14, 7, 0, 0,  82, 14, 43, 0, 0,  84,  14, 7,   0,   0,  82,  14, 51,
    0,   0,  84,  14, 7,  0,  0, 82, 14, 43, 0, 0, 84, 14, 7,  0,  0, 82, 227, 38, 162, 161, 99, 239, 0,  0};

u8 g_AreaScript14_45[AREA092_SCRIPT_14_45_BYTES] = {
    13,  24,  0,  60, 0,   24, 161, 4,  222, 0,   159, 14, 45,  0, 0,   84,  14, 1,   0,  0,   82,
    14,  37,  0,  0,  84,  14, 1,   0,  0,   82,  14,  45, 0,   0, 84,  14,  1,  0,   0,  82,  14,
    37,  0,   0,  84, 14,  1,  0,   0,  82,  162, 161, 8,  222, 4, 159, 161, 11, 228, 56, 227, 51,
    162, 161, 13, 24, 161, 14, 14,  29, 0,   0,   84,  14, 1,   0, 0,   161, 99, 239, 0,  0,   0};

u8 g_AreaScript14_46[AREA092_SCRIPT_14_46_BYTES] = {13,  25, 0,  61,  0,  24, 161, 8,  222, 5,  159,
                                                    161, 11, 56, 161, 13, 24, 161, 14, 14,  29, 0,
                                                    0,   84, 14, 1,   0,  0,  161, 99, 239, 0};

u8 g_AreaScript14_47[AREA092_SCRIPT_14_47_BYTES] = {13, 23, 0,   61, 0,   24,  161, 8,   222, 6,  159, 161,
                                                    11, 56, 222, 3,  159, 161, 13,  24,  161, 14, 14,  29,
                                                    0,  0,  84,  14, 1,   0,   0,   162, 161, 99, 239, 0};

u8 g_AreaScript14_48[AREA092_SCRIPT_14_48_BYTES] = {13, 28, 0, 62, 0, 72, 227, 42, 160, 20, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_49[AREA092_SCRIPT_14_49_BYTES] = {13, 29, 0, 64, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_50[AREA092_SCRIPT_14_50_BYTES] = {13, 29, 0, 60, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_51[AREA092_SCRIPT_14_51_BYTES] = {95, 95, 95, 227, 20, 160, 3, 161, 3, 239, 0, 0};

u8 g_AreaScript14_52[AREA092_SCRIPT_14_52_BYTES] = {13, 24, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_53[AREA092_SCRIPT_14_53_BYTES] = {13, 26, 0, 61, 0, 24, 161, 3, 239, 0, 0, 0};

u8 g_AreaScript14_54[AREA092_SCRIPT_14_54_BYTES] = {160, 0, 95, 95, 95, 95, 95, 95, 227, 40, 162, 222, 1, 161, 99, 239};

u8 g_AreaScript14_55[AREA092_SCRIPT_14_55_BYTES] = {161, 1, 222, 2, 161, 99, 239, 0};

u8 g_AreaScript14_56[AREA092_SCRIPT_14_56_BYTES] = {161, 1, 222, 3, 95, 95, 95, 95, 95, 162, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_57[AREA092_SCRIPT_14_57_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_58[AREA092_SCRIPT_14_58_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_59[AREA092_SCRIPT_14_59_BYTES] = {161, 99, 239, 0};

u8* g_AreaScripts14[AREA092_SCRIPTS_14_COUNT] = {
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

u8 g_AreaCameraScript0[AREA092_CAMERA_SCRIPT_0_BYTES] = {13, 25, 0, 60, 0, 131, 162, 239};

u8 g_AreaCameraScript1[AREA092_CAMERA_SCRIPT_1_BYTES] = {13, 25, 0, 61, 0, 131, 162, 239};

u8 g_AreaCameraScript2[AREA092_CAMERA_SCRIPT_2_BYTES] = {161, 1, 13, 25, 0, 61, 0, 131, 162, 239, 0, 0};

u8* g_AreaCameraScripts[AREA092_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2};

PORT(const)
Callback g_AreaSteps[AREA092_STEPS_COUNT] = {
    Area_AnswerSetScenarioStep,   Area_AnswerRunStep0,          Area_AnswerBeydTrainingStart,
    Area_AnswerRunByFlag27,       Area_BeydSpawnType4AtMember0, Area_BeydSpawnType3AtMember0,
    Area_BeydSpawnType3AtMember1, Area_BeydSpawnType3AtMember2, Area_BeydSpawnType1AtMember0,
    Area_BeydSpawnType1AtMember1, Area_BeydSpawnType1AtMember2, Area_BeydPlayBGM3D};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[15],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       5,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[4],
                       NULL};

/* D_801F41B0 */
u16 g_AreaBeydTrainingScenarioMessages[AREA092_BEYD_TRAINING_SCENARIO_MESSAGES_COUNT] = {13, 14, 15, 16, 17, 18};

/* D_801F41BC */
u16 g_AreaBeydTrainingStep0Messages[AREA092_BEYD_TRAINING_STEP_0_MESSAGES_COUNT] = {65535, 65535};

/* D_801F41C0 */
u16 g_AreaBeydTrainingStartMessages[AREA092_BEYD_TRAINING_START_MESSAGES_COUNT] = {19, 65535};

/* D_801F41C4 */
u16 g_AreaBeydTrainingFlag27Messages[AREA092_BEYD_TRAINING_FLAG_27_MESSAGES_COUNT] = {65535, 65535};

/* D_801F41C8 */
u8 g_AreaBeydTrainingType4Selections[AREA092_BEYD_TRAINING_TYPE_4_SELECTIONS_BYTES] = {20, 20, 40, 20, 40, 38, 18};
