#include "area026_13.h"

#define AREA026_EXITS_BYTES                            48
#define AREA026_UNK_2_C_BYTES                          16
#define AREA026_SETUP_STREAM_BYTES                     420
#define AREA026_MC_NEIL_COURTYARD_SETUP_STREAM_1_BYTES 516
#define AREA026_MC_NEIL_COURTYARD_SETUP_STREAM_2_BYTES 272
#define AREA026_SCRIPT_0_BYTES                         88
#define AREA026_SCRIPT_14_BYTES                        76
#define AREA026_SCRIPT_1_BYTES                         4
#define AREA026_SCRIPT_2_BYTES                         16
#define AREA026_SCRIPT_3_BYTES                         8
#define AREA026_SCRIPT_4_BYTES                         12
#define AREA026_SCRIPT_5_BYTES                         16
#define AREA026_SCRIPT_6_BYTES                         16
#define AREA026_SCRIPT_7_BYTES                         16
#define AREA026_SCRIPT_8_BYTES                         4
#define AREA026_SCRIPT_9_BYTES                         28
#define AREA026_SCRIPT_10_BYTES                        4
#define AREA026_SCRIPT_11_BYTES                        4
#define AREA026_SCRIPT_12_BYTES                        4
#define AREA026_SCRIPT_13_BYTES                        4
#define AREA026_SCRIPT_15_BYTES                        60
#define AREA026_SCRIPT_16_BYTES                        48
#define AREA026_SCRIPT_17_BYTES                        8
#define AREA026_SCRIPT_18_BYTES                        4
#define AREA026_SCRIPT_19_BYTES                        32
#define AREA026_SCRIPT_20_BYTES                        4
#define AREA026_SCRIPT_21_BYTES                        8
#define AREA026_SCRIPT_22_BYTES                        8
#define AREA026_SCRIPT_23_BYTES                        8
#define AREA026_SCRIPT_24_BYTES                        8
#define AREA026_SCRIPT_25_BYTES                        8
#define AREA026_SCRIPT_26_BYTES                        52
#define AREA026_SCRIPT_27_BYTES                        8
#define AREA026_SCRIPT_28_BYTES                        32
#define AREA026_SCRIPT_29_BYTES                        52
#define AREA026_SCRIPT_30_BYTES                        56
#define AREA026_SCRIPT_31_BYTES                        8
#define AREA026_SCRIPT_32_BYTES                        4
#define AREA026_SCRIPT_33_BYTES                        52
#define AREA026_SCRIPT_34_BYTES                        52
#define AREA026_SCRIPT_35_BYTES                        40
#define AREA026_SCRIPT_36_BYTES                        48
#define AREA026_SCRIPT_37_BYTES                        40
#define AREA026_SCRIPT_38_BYTES                        40
#define AREA026_SCRIPT_39_BYTES                        40
#define AREA026_SCRIPTS_COUNT                          40
#define AREA026_SCRIPT_14_0_BYTES                      8
#define AREA026_SCRIPT_14_1_BYTES                      4
#define AREA026_SCRIPT_14_2_BYTES                      8
#define AREA026_SCRIPT_14_3_BYTES                      8
#define AREA026_SCRIPT_14_4_BYTES                      8
#define AREA026_SCRIPT_14_5_BYTES                      4
#define AREA026_SCRIPT_14_6_BYTES                      8
#define AREA026_SCRIPT_14_7_BYTES                      8
#define AREA026_SCRIPT_14_8_BYTES                      4
#define AREA026_SCRIPT_14_9_BYTES                      4
#define AREA026_SCRIPT_14_10_BYTES                     8
#define AREA026_SCRIPT_14_11_BYTES                     4
#define AREA026_SCRIPT_14_12_BYTES                     8
#define AREA026_SCRIPT_14_13_BYTES                     4
#define AREA026_SCRIPT_14_14_BYTES                     4
#define AREA026_SCRIPT_14_15_BYTES                     4
#define AREA026_SCRIPT_14_16_BYTES                     8
#define AREA026_SCRIPT_14_17_BYTES                     8
#define AREA026_SCRIPT_14_18_BYTES                     8
#define AREA026_SCRIPT_14_19_BYTES                     4
#define AREA026_SCRIPT_14_20_BYTES                     4
#define AREA026_SCRIPT_14_21_BYTES                     4
#define AREA026_SCRIPT_14_22_BYTES                     4
#define AREA026_SCRIPT_14_23_BYTES                     4
#define AREA026_SCRIPT_14_24_BYTES                     4
#define AREA026_SCRIPT_14_25_BYTES                     8
#define AREA026_SCRIPT_14_26_BYTES                     8
#define AREA026_SCRIPT_14_27_BYTES                     8
#define AREA026_SCRIPT_14_28_BYTES                     8
#define AREA026_SCRIPT_14_29_BYTES                     44
#define AREA026_SCRIPT_14_30_BYTES                     140
#define AREA026_SCRIPT_14_31_BYTES                     80
#define AREA026_SCRIPT_14_32_BYTES                     40
#define AREA026_SCRIPT_14_33_BYTES                     12
#define AREA026_SCRIPT_14_34_BYTES                     12
#define AREA026_SCRIPT_14_35_BYTES                     4
#define AREA026_SCRIPT_14_36_BYTES                     4
#define AREA026_SCRIPT_14_37_BYTES                     4
#define AREA026_SCRIPT_14_38_BYTES                     20
#define AREA026_SCRIPT_14_39_BYTES                     4
#define AREA026_SCRIPT_14_40_BYTES                     4
#define AREA026_SCRIPT_14_41_BYTES                     96
#define AREA026_SCRIPT_14_42_BYTES                     92
#define AREA026_SCRIPT_14_43_BYTES                     52
#define AREA026_SCRIPT_14_44_BYTES                     8
#define AREA026_SCRIPT_14_45_BYTES                     8
#define AREA026_SCRIPT_14_46_BYTES                     8
#define AREA026_SCRIPT_14_47_BYTES                     20
#define AREA026_SCRIPT_14_48_BYTES                     16
#define AREA026_SCRIPT_14_49_BYTES                     20
#define AREA026_SCRIPT_14_50_BYTES                     12
#define AREA026_SCRIPT_14_51_BYTES                     12
#define AREA026_SCRIPT_14_52_BYTES                     12
#define AREA026_SCRIPT_14_53_BYTES                     20
#define AREA026_SCRIPT_14_54_BYTES                     20
#define AREA026_SCRIPT_14_55_BYTES                     12
#define AREA026_SCRIPT_14_56_BYTES                     12
#define AREA026_SCRIPT_14_57_BYTES                     188
#define AREA026_SCRIPT_14_58_BYTES                     116
#define AREA026_SCRIPT_14_59_BYTES                     120
#define AREA026_SCRIPT_14_60_BYTES                     8
#define AREA026_SCRIPT_14_61_BYTES                     8
#define AREA026_SCRIPT_14_62_BYTES                     52
#define AREA026_SCRIPT_14_63_BYTES                     76
#define AREA026_SCRIPT_14_64_BYTES                     44
#define AREA026_SCRIPT_14_65_BYTES                     32
#define AREA026_SCRIPT_14_66_BYTES                     32
#define AREA026_SCRIPT_14_67_BYTES                     32
#define AREA026_SCRIPT_14_68_BYTES                     4
#define AREA026_SCRIPT_14_69_BYTES                     4
#define AREA026_SCRIPT_14_70_BYTES                     4
#define AREA026_SCRIPT_14_71_BYTES                     20
#define AREA026_SCRIPT_14_72_BYTES                     8
#define AREA026_SCRIPT_14_73_BYTES                     8
#define AREA026_SCRIPT_14_74_BYTES                     24
#define AREA026_SCRIPT_14_75_BYTES                     20
#define AREA026_SCRIPT_14_76_BYTES                     4
#define AREA026_SCRIPT_14_77_BYTES                     28
#define AREA026_SCRIPT_14_78_BYTES                     48
#define AREA026_SCRIPT_14_79_BYTES                     40
#define AREA026_SCRIPT_14_80_BYTES                     4
#define AREA026_SCRIPT_14_81_BYTES                     4
#define AREA026_SCRIPT_14_82_BYTES                     4
#define AREA026_SCRIPT_14_83_BYTES                     48
#define AREA026_SCRIPT_14_84_BYTES                     48
#define AREA026_SCRIPT_14_85_BYTES                     48
#define AREA026_SCRIPT_14_86_BYTES                     48
#define AREA026_SCRIPT_14_89_BYTES                     48
#define AREA026_SCRIPT_14_87_BYTES                     4
#define AREA026_SCRIPT_14_88_BYTES                     4
#define AREA026_SCRIPT_14_90_BYTES                     12
#define AREA026_SCRIPT_14_91_BYTES                     4
#define AREA026_SCRIPT_14_92_BYTES                     4
#define AREA026_SCRIPT_14_93_BYTES                     20
#define AREA026_SCRIPT_14_94_BYTES                     24
#define AREA026_SCRIPT_14_95_BYTES                     4
#define AREA026_SCRIPT_14_96_BYTES                     4
#define AREA026_SCRIPT_14_97_BYTES                     24
#define AREA026_SCRIPT_14_98_BYTES                     20
#define AREA026_SCRIPT_14_99_BYTES                     76
#define AREA026_SCRIPT_14_100_BYTES                    52
#define AREA026_SCRIPT_14_101_BYTES                    44
#define AREA026_SCRIPT_14_102_BYTES                    44
#define AREA026_SCRIPT_14_103_BYTES                    52
#define AREA026_SCRIPT_14_104_BYTES                    76
#define AREA026_SCRIPTS_14_COUNT                       105
#define AREA026_CAMERA_SCRIPT_0_BYTES                  12
#define AREA026_CAMERA_SCRIPT_1_BYTES                  16
#define AREA026_CAMERA_SCRIPT_2_BYTES                  20
#define AREA026_CAMERA_SCRIPT_3_BYTES                  36
#define AREA026_CAMERA_SCRIPT_4_BYTES                  12
#define AREA026_CAMERA_SCRIPT_5_BYTES                  24
#define AREA026_CAMERA_SCRIPTS_COUNT                   6
#define AREA026_SETUP_CHAIN_0_BYTES                    8
#define AREA026_SETUP_CHAIN_1_BYTES                    20
#define AREA026_SETUP_CHAIN_2_BYTES                    8
#define AREA026_SETUP_CHAIN_3_BYTES                    12
#define AREA026_SETUP_CHAIN_4_BYTES                    8
#define AREA026_SETUP_CHAIN_5_BYTES                    8
#define AREA026_SETUP_CHAIN_6_BYTES                    20
#define AREA026_SETUP_CHAIN_7_BYTES                    20
#define AREA026_SETUP_CHAIN_8_BYTES                    12
#define AREA026_SETUP_CHAIN_9_BYTES                    16
#define AREA026_SETUP_CHAIN_10_BYTES                   16
#define AREA026_SETUP_CHAIN_11_BYTES                   16
#define AREA026_SETUP_CHAIN_12_BYTES                   16
#define AREA026_SETUP_CHAIN_13_BYTES                   16
#define AREA026_SETUP_CHAIN_14_BYTES                   16
#define AREA026_SETUP_CHAIN_15_BYTES                   16
#define AREA026_SETUP_LISTS_COUNT                      16
#define AREA026_DEF_TARGET_0_COUNT                     7
#define AREA026_DEF_ROWS_COUNT                         1
#define AREA026_STEPS_COUNT                            17

u8 g_AreaExits[AREA026_EXITS_BYTES] = {54,  76, 15, 0, 128, 6,  0,  6, 1,  2,  5,  0,  6,   16, 26, 0,
                                       128, 52, 0,  8, 0,   4,  5,  0, 52, 7,  26, 0,  128, 7,  0,  15,
                                       0,   2,  1,  0, 31,  39, 27, 0, 0,  39, 0,  38, 1,   2,  7,  0};

u8 g_AreaUnk2C[AREA026_UNK_2_C_BYTES] = {2, 11, 1, 3, 97, 128, 1, 0, 5, 11, 1, 2, 98, 128, 1, 0};

u8 g_AreaSetupStream[AREA026_SETUP_STREAM_BYTES] = {
    240, 0,  2,   179, 5,   50,  5,   76,  4,   2,   0,   128, 0,   5,   0,   255, 255, 241, 2,   7,   244, 8,   246,
    0,   3,  0,   58,  0,   1,   1,   0,   42,  5,   66,  4,   2,   0,   0,   255, 255, 15,  3,   0,   58,  0,   1,
    1,   0,  51,  5,   60,  4,   2,   0,   0,   255, 255, 17,  1,   0,   58,  0,   1,   1,   0,   60,  0,   48,  4,
    2,   0,  0,   255, 255, 18,  3,   0,   58,  0,   1,   1,   0,   37,  5,   39,  4,   2,   0,   0,   255, 255, 22,
    3,   0,  58,  0,   1,   1,   0,   29,  0,   23,  4,   2,   0,   0,   255, 255, 23,  5,   0,   58,  0,   1,   1,
    5,   32, 5,   60,  4,   2,   0,   0,   255, 255, 16,  7,   0,   58,  0,   1,   1,   0,   42,  5,   60,  4,   2,
    0,   0,  255, 255, 20,  3,   0,   58,  0,   1,   1,   0,   46,  0,   57,  4,   2,   0,   0,   255, 255, 21,  5,
    0,   58, 0,   1,   1,   0,   56,  0,   31,  4,   2,   0,   0,   255, 255, 24,  241, 2,   46,  5,   0,   58,  0,
    1,   1,  0,   64,  0,   57,  4,   2,   0,   0,   255, 255, 19,  254, 241, 2,   37,  3,   0,   201, 0,   1,   1,
    0,   41, 0,   82,  4,   2,   0,   64,  0,   111, 0,   253, 3,   0,   201, 0,   1,   1,   0,   41,  0,   82,  4,
    2,   0,  64,  0,   111, 14,  254, 0,   0,   143, 0,   1,   1,   0,   40,  0,   89,  4,   2,   0,   8,   128, 6,
    1,   5,  0,   201, 0,   1,   1,   0,   38,  0,   75,  4,   2,   0,   8,   0,   117, 2,   241, 2,   38,  0,   0,
    221, 0,  1,   1,   0,   29,  0,   86,  4,   2,   0,   8,   128, 8,   3,   254, 241, 2,   39,  3,   0,   201, 0,
    1,   1,  5,   29,  0,   71,  4,   2,   0,   0,   128, 7,   4,   253, 19,  0,   201, 0,   1,   1,   0,   29,  0,
    71,  6,  0,   0,   0,   0,   120, 254, 241, 2,   48,  112, 0,   216, 1,   1,   5,   70,  0,   39,  4,   2,   0,
    73,  0,  0,   7,   1,   254, 241, 2,   50,  5,   0,   201, 0,   1,   1,   5,   52,  0,   8,   4,   2,   0,   0,
    128, 1,  9,   253, 21,  0,   201, 0,   1,   1,   0,   58,  0,   24,  6,   0,   0,   0,   0,   139, 254, 19,  0,
    201, 0,  1,   1,   0,   69,  0,   62,  6,   0,   0,   9,   0,   121, 0,   0,   201, 0,   1,   1,   0,   48,  5,
    37,  4,  2,   0,   8,   128};

/* D_801F3600 */
u8 g_AreaMcNeilCourtyardSetupStream1[AREA026_MC_NEIL_COURTYARD_SETUP_STREAM_1_BYTES] = {
    9,   6,   3,   0,   201, 0,   1,   1,   0,   47,  0,   21,  4,   2,   0,   0,   128, 0,   8,   0,  0,   218, 0,
    1,   1,   0,   55,  0,   26,  4,   2,   0,   24,  128, 2,   10,  0,   0,   164, 0,   1,   1,   0,  58,  0,   27,
    4,   2,   0,   24,  128, 3,   11,  0,   0,   218, 0,   1,   1,   0,   58,  0,   25,  4,   2,   0,  8,   128, 4,
    12,  248, 246, 1,   16,  0,   114, 0,   2,   2,   0,   5,   0,   4,   3,   2,   0,   64,  0,   21, 16,  0,   114,
    0,   2,   2,   0,   2,   0,   12,  3,   2,   0,   64,  0,   21,  19,  0,   114, 0,   1,   1,   0,  7,   0,   4,
    3,   2,   0,   64,  0,   21,  19,  0,   114, 0,   2,   2,   0,   12,  0,   13,  3,   2,   0,   64, 0,   19,  0,
    0,   114, 0,   1,   1,   5,   4,   5,   6,   4,   2,   0,   72,  0,   20,  25,  21,  0,   114, 0,  1,   1,   0,
    13,  0,   12,  3,   3,   1,   64,  0,   20,  241, 2,   51,  112, 0,   181, 1,   1,   5,   7,   5,  6,   4,   2,
    0,   72,  0,   20,  26,  0,   254, 241, 2,   51,  0,   0,   53,  0,   1,   1,   5,   10,  0,   7,  4,   2,   0,
    72,  255, 255, 27,  254, 248, 245, 253, 244, 8,   246, 0,   3,   0,   58,  0,   1,   1,   0,   42, 5,   66,  4,
    2,   0,   0,   255, 255, 15,  3,   0,   58,  0,   1,   1,   0,   51,  5,   60,  4,   2,   0,   0,  255, 255, 17,
    1,   0,   58,  0,   1,   1,   0,   60,  0,   48,  4,   2,   0,   0,   255, 255, 18,  3,   0,   58, 0,   1,   1,
    0,   37,  5,   39,  4,   2,   0,   0,   255, 255, 22,  3,   0,   58,  0,   1,   1,   0,   29,  0,  23,  4,   2,
    0,   0,   255, 255, 23,  241, 2,   52,  3,   0,   58,  0,   1,   1,   0,   32,  0,   41,  4,   2,  0,   0,   128,
    13,  33,  3,   0,   58,  0,   1,   1,   0,   33,  0,   41,  4,   2,   0,   0,   128, 14,  34,  3,  0,   58,  0,
    1,   1,   0,   32,  0,   38,  4,   2,   0,   0,   128, 15,  35,  3,   0,   58,  0,   1,   1,   0,  33,  0,   38,
    4,   2,   0,   0,   128, 16,  36,  253, 5,   0,   58,  0,   1,   1,   5,   32,  5,   60,  4,   2,  0,   0,   255,
    255, 16,  7,   0,   58,  0,   1,   1,   0,   42,  5,   60,  4,   2,   0,   0,   255, 255, 20,  3,  0,   58,  0,
    1,   1,   0,   46,  0,   57,  4,   2,   0,   0,   255, 255, 21,  5,   0,   58,  0,   1,   1,   0,  56,  0,   31,
    4,   2,   0,   0,   255, 255, 24,  254, 241, 2,   37,  3,   0,   201, 0,   1,   1,   0,   41,  0,  82,  4,   2,
    0,   64,  0,   111, 0,   253, 3,   0,   201, 0,   1,   1,   0,   41,  0,   82,  4,   2,   0,   64, 0,   111, 14,
    254, 0,   0,   143, 0,   1,   1,   0,   40,  0,   89,  4,   2,   0,   8,   128, 6,   1,   21,  0,  201, 0,   1,
    1,   0,   58,  0,   24,  6,   0,   0,   0,   128};

/* D_801F3804 */
u8 g_AreaMcNeilCourtyardSetupStream2[AREA026_MC_NEIL_COURTYARD_SETUP_STREAM_2_BYTES] = {
    12,  19,  0,   201, 0,   1,   1,   0,   69,  0,   62,  6,   2,   0,   9,   0,   121, 5,   0,   201, 0,   1,  1,
    0,   38,  0,   75,  4,   2,   0,   8,   0,   117, 2,   21,  0,   114, 0,   1,   1,   0,   58,  0,   26,  6,  0,
    0,   0,   0,   146, 0,   0,   201, 0,   1,   1,   0,   48,  5,   37,  4,   2,   0,   8,   128, 10,  31,  3,  0,
    201, 0,   1,   1,   0,   47,  0,   21,  4,   2,   0,   0,   128, 11,  32,  0,   0,   218, 0,   1,   1,   0,  55,
    0,   26,  4,   2,   0,   24,  128, 13,  32,  0,   0,   164, 0,   1,   1,   0,   58,  0,   27,  4,   2,   0,  24,
    128, 14,  32,  0,   0,   218, 0,   1,   1,   0,   58,  0,   25,  4,   2,   0,   8,   128, 15,  32,  241, 2,  12,
    5,   0,   114, 0,   1,   1,   1,   52,  0,   8,   4,   2,   0,   137, 255, 255, 28,  5,   0,   114, 0,   1,  1,
    1,   52,  0,   8,   4,   2,   0,   137, 255, 255, 29,  5,   0,   114, 0,   1,   1,   1,   52,  0,   8,   4,  2,
    0,   137, 255, 255, 30,  253, 254, 248, 246, 1,   241, 2,   52,  253, 241, 2,   53,  0,   0,   114, 0,   1,  1,
    1,   4,   1,   2,   4,   2,   0,   72,  255, 255, 37,  0,   0,   114, 0,   1,   1,   1,   8,   1,   6,   4,  2,
    0,   72,  255, 255, 38,  0,   0,   114, 0,   1,   1,   1,   12,  1,   2,   4,   2,   0,   72,  255, 255, 39, 254,
    254, 248, 245, 254, 254, 144, 0,   75,  0,   5,   49,  5,   4,   165, 21,  0,   0,   0,   255};

u8 g_AreaScript0[AREA026_SCRIPT_0_BYTES] = {
    161, 3,  147, 0,  48, 159, 95, 227, 102, 160, 4,   161, 7,   14,  7,   0,   1,   227, 105, 4,   9,  3,
    64,  0,  64,  1,  10, 0,   14, 1,   0,   0,   253, 227, 106, 228, 72,  227, 107, 160, 10,  226, 0,  111,
    255, 10, 1,   14, 1,  0,   0,  253, 161, 1,   14,  7,   0,   1,   227, 110, 4,   9,   3,   64,  30, 64,
    1,   10, 30,  14, 1,  0,   0,  253, 227, 106, 228, 72,  227, 107, 160, 10,  226, 0,   111, 255, 0,  0};

u8 g_AreaScript14[AREA026_SCRIPT_14_BYTES] = {
    161, 1,  14,  7,   0,   1,   227, 112, 4,   9,   3,   64,  90,  64,  91,  10, 90,  14,  1,
    0,   0,  253, 227, 106, 228, 72,  227, 107, 160, 10,  226, 0,   111, 255, 10, 91,  14,  1,
    0,   0,  253, 161, 1,   14,  7,   0,   1,   227, 110, 4,   9,   3,   64,  92, 64,  91,  10,
    92,  14, 1,   0,   0,   253, 227, 106, 228, 72,  227, 107, 160, 10,  226, 0,  111, 255, 0};

u8 g_AreaScript1[AREA026_SCRIPT_1_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript2[AREA026_SCRIPT_2_BYTES] = {14, 1, 1, 0, 161, 25, 24, 228, 227, 116, 226, 0, 117, 160, 26, 11};

u8 g_AreaScript3[AREA026_SCRIPT_3_BYTES] = {161, 20, 160, 0, 230, 0, 0, 0};

u8 g_AreaScript4[AREA026_SCRIPT_4_BYTES] = {161, 21, 73, 40, 227, 120, 160, 22, 226, 0, 120, 255};

u8 g_AreaScript5[AREA026_SCRIPT_5_BYTES] = {212, 0, 0, 4, 0, 0, 0, 1, 244, 1, 128, 0, 255, 0, 0, 0};

u8 g_AreaScript6[AREA026_SCRIPT_6_BYTES] = {14, 8, 0, 1, 161, 55, 95, 95, 227, 123, 160, 56, 226, 128, 9, 255};

u8 g_AreaScript7[AREA026_SCRIPT_7_BYTES] = {161, 65, 235, 161, 66, 14, 3, 0, 0, 253, 14, 1, 0, 0, 253, 255};

u8 g_AreaScript8[AREA026_SCRIPT_8_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript9[AREA026_SCRIPT_9_BYTES] = {161, 80,  227, 138, 232, 4,  211, 148, 0,   38, 63,  63,  63, 160,
                                            81,  211, 13,  58,  0,   24, 0,   56,  226, 0,  139, 255, 0,  0};

u8 g_AreaScript10[AREA026_SCRIPT_10_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript11[AREA026_SCRIPT_11_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript12[AREA026_SCRIPT_12_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript13[AREA026_SCRIPT_13_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript15[AREA026_SCRIPT_15_BYTES] = {14,  9,   0,  1,  222, 0,  10, 200, 95,  95, 95, 95, 95,  95, 222,
                                              1,   228, 80, 48, 80,  56, 80, 64,  80,  72, 80, 14, 10,  1,  1,
                                              222, 2,   95, 95, 95,  95, 95, 95,  222, 3,  80, 16, 80,  24, 80,
                                              32,  80,  40, 80, 14,  9,  0,  1,   222, 0,  1,  64, 200, 0,  0};

u8 g_AreaScript16[AREA026_SCRIPT_16_BYTES] = {14, 9,   1,  1,  222, 4,  10, 201, 95, 95, 95, 95, 95, 222, 6,  222,
                                              5,  228, 48, 40, 32,  24, 14, 10,  0,  1,  95, 95, 95, 95,  95, 222,
                                              4,  222, 7,  16, 72,  64, 56, 14,  9,  1,  1,  1,  64, 201, 0,  0};

u8 g_AreaScript17[AREA026_SCRIPT_17_BYTES] = {14, 9, 0, 1, 255, 0, 0, 0};

u8 g_AreaScript18[AREA026_SCRIPT_18_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript19[AREA026_SCRIPT_19_BYTES] = {14,  9,  1,   1,  161, 36, 222, 13, 228, 56, 145, 0,  38, 159, 227, 122,
                                              160, 37, 161, 38, 232, 3,  76,  26, 79,  79, 79,  79, 79, 230, 0,   0};

u8 g_AreaScript20[AREA026_SCRIPT_20_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript21[AREA026_SCRIPT_21_BYTES] = {14, 9, 0, 1, 255, 0, 0, 0};

u8 g_AreaScript22[AREA026_SCRIPT_22_BYTES] = {14, 9, 0, 1, 255, 0, 0, 0};

u8 g_AreaScript23[AREA026_SCRIPT_23_BYTES] = {14, 9, 0, 1, 255, 0, 0, 0};

u8 g_AreaScript24[AREA026_SCRIPT_24_BYTES] = {14, 9, 1, 1, 255, 0, 0, 0};

u8 g_AreaScript25[AREA026_SCRIPT_25_BYTES] = {14, 1, 1, 0, 255, 0, 0, 0};

u8 g_AreaScript26[AREA026_SCRIPT_26_BYTES] = {
    14,  0,  1,   0, 244, 15, 0,   0, 161, 8,  178, 12, 222, 14, 244, 7, 192, 10, 178, 13, 222, 9, 222, 10, 222, 9,
    222, 10, 222, 9, 222, 10, 222, 9, 222, 10, 222, 9,  222, 10, 222, 9, 222, 10, 222, 11, 160, 9, 255, 0,  0,   0};

u8 g_AreaScript27[AREA026_SCRIPT_27_BYTES] = {161, 5, 222, 8, 160, 6, 230, 0};

u8 g_AreaScript28[AREA026_SCRIPT_28_BYTES] = {14, 5,  1, 1, 232, 5,   160, 20,  161, 20, 235, 178, 1,  63, 63,  235,
                                              13, 52, 1, 8, 0,   235, 48,  228, 14,  0,  0,   1,   55, 55, 162, 230};

u8 g_AreaScript29[AREA026_SCRIPT_29_BYTES] = {
    14, 5, 0, 1, 232, 5, 161, 21, 235, 47, 47,  235, 13, 52,  1,  8,  0, 14, 0, 0,   1,  235, 55,  55,  235, 13,
    52, 1, 8, 0, 14,  5, 0,   1,  235, 40, 228, 47,  47, 235, 13, 52, 1, 8,  0, 235, 47, 47,  235, 162, 230, 0};

u8 g_AreaScript30[AREA026_SCRIPT_30_BYTES] = {14, 0,  0,  1,  232, 5,   161, 22,  235, 55,  55,  235, 13, 52,
                                              1,  8,  0,  14, 5,   1,   1,   235, 63,  63,  235, 13,  52, 1,
                                              8,  0,  14, 0,  0,   1,   235, 55,  55,  235, 13,  52,  1,  8,
                                              0,  14, 5,  0,  1,   235, 47,  47,  235, 178, 10,  160, 40, 230};

u8 g_AreaScript31[AREA026_SCRIPT_31_BYTES] = {14, 8, 0, 1, 255, 0, 0, 0};

u8 g_AreaScript32[AREA026_SCRIPT_32_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript33[AREA026_SCRIPT_33_BYTES] = {161, 105, 80,  145, 0,   40,  80,  32,  161, 107, 145, 0,   40,
                                              81,  161, 109, 80,  147, 0,   40,  159, 161, 112, 232, 4,   44,
                                              28,  28,  42,  30,  24,  162, 161, 122, 145, 0,   40,  159, 161,
                                              123, 16,  72,  161, 124, 232, 2,   16,  161, 125, 255, 0,   0};

u8 g_AreaScript34[AREA026_SCRIPT_34_BYTES] = {161, 105, 80,  145, 0,   40, 80,  32,  88,  162, 161, 107, 145,
                                              0,   40,  81,  161, 109, 80, 147, 0,   40,  159, 161, 111, 232,
                                              4,   42,  162, 28,  28,  42, 28,  28,  16,  161, 122, 145, 0,
                                              40,  159, 161, 123, 16,  72, 161, 124, 232, 2,   16,  162, 255};

u8 g_AreaScript35[AREA026_SCRIPT_35_BYTES] = {161, 105, 80,  145, 0,   40,  80,  161, 107, 145, 0,   40, 81,  161,
                                              109, 80,  147, 0,   40,  159, 161, 110, 232, 4,   44,  30, 162, 161,
                                              122, 145, 0,   40,  159, 161, 123, 16,  72,  161, 125, 255};

u8 g_AreaScript36[AREA026_SCRIPT_36_BYTES] = {
    161, 105, 80, 145, 0,   40,  80, 161, 107, 145, 0,  40,  84,  162, 161, 109, 80,  147, 0,  40, 159, 232, 4, 42,
    162, 28,  28, 161, 122, 145, 0,  40,  159, 227, 42, 162, 161, 123, 16,  72,  161, 125, 95, 95, 162, 255, 0, 0};

u8 g_AreaScript37[AREA026_SCRIPT_37_BYTES] = {14, 1,   1, 0,   173, 1,  178, 3,   233, 0,   0,   0, 64, 248,
                                              0,  255, 0, 14,  5,   1,  1,   211, 232, 4,   233, 0, 4,  0,
                                              40, 252, 0, 255, 0,   63, 63,  172, 2,   230, 0,   0};

u8 g_AreaScript38[AREA026_SCRIPT_38_BYTES] = {14, 1,   1, 0,   173, 5,  178, 3,   233, 0,   0,   0, 64, 248,
                                              0,  255, 0, 14,  5,   1,  1,   211, 232, 4,   233, 0, 4,  0,
                                              40, 252, 0, 255, 0,   63, 63,  172, 6,   230, 0,   0};

u8 g_AreaScript39[AREA026_SCRIPT_39_BYTES] = {14, 1,   1, 0,   173, 10, 178, 3,   233, 0,   0,   0, 64, 248,
                                              0,  255, 0, 14,  5,   1,  1,   211, 232, 4,   233, 0, 4,  0,
                                              40, 252, 0, 255, 0,   63, 63,  172, 11,  230, 0,   0};

u8* g_AreaScripts[AREA026_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13,
    g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17, g_AreaScript18, g_AreaScript19, g_AreaScript20,
    g_AreaScript21, g_AreaScript22, g_AreaScript23, g_AreaScript24, g_AreaScript25, g_AreaScript26, g_AreaScript27,
    g_AreaScript28, g_AreaScript29, g_AreaScript30, g_AreaScript31, g_AreaScript32, g_AreaScript33, g_AreaScript34,
    g_AreaScript35, g_AreaScript36, g_AreaScript37, g_AreaScript38, g_AreaScript39};

u8 g_AreaScript14_0[AREA026_SCRIPT_14_0_BYTES] = {3, 0, 4, 3, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA026_SCRIPT_14_1_BYTES] = {131, 3, 4, 5};

u8 g_AreaScript14_2[AREA026_SCRIPT_14_2_BYTES] = {3, 0, 4, 3, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA026_SCRIPT_14_3_BYTES] = {3, 0, 4, 3, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA026_SCRIPT_14_4_BYTES] = {3, 0, 4, 3, 12, 13, 14, 0};

u8 g_AreaScript14_5[AREA026_SCRIPT_14_5_BYTES] = {131, 15, 16, 17};

u8 g_AreaScript14_6[AREA026_SCRIPT_14_6_BYTES] = {3, 0, 4, 3, 18, 19, 20, 0};

u8 g_AreaScript14_7[AREA026_SCRIPT_14_7_BYTES] = {3, 0, 4, 3, 21, 22, 23, 0};

u8 g_AreaScript14_8[AREA026_SCRIPT_14_8_BYTES] = {130, 24, 25, 0};

u8 g_AreaScript14_9[AREA026_SCRIPT_14_9_BYTES] = {130, 26, 27, 0};

u8 g_AreaScript14_10[AREA026_SCRIPT_14_10_BYTES] = {3, 4, 3, 0, 28, 29, 30, 0};

u8 g_AreaScript14_11[AREA026_SCRIPT_14_11_BYTES] = {130, 31, 32, 0};

u8 g_AreaScript14_12[AREA026_SCRIPT_14_12_BYTES] = {3, 0, 4, 3, 33, 34, 35, 0};

u8 g_AreaScript14_13[AREA026_SCRIPT_14_13_BYTES] = {131, 36, 37, 38};

u8 g_AreaScript14_14[AREA026_SCRIPT_14_14_BYTES] = {131, 39, 40, 41};

u8 g_AreaScript14_15[AREA026_SCRIPT_14_15_BYTES] = {131, 42, 43, 44};

u8 g_AreaScript14_16[AREA026_SCRIPT_14_16_BYTES] = {3, 0, 4, 3, 45, 46, 47, 0};

u8 g_AreaScript14_17[AREA026_SCRIPT_14_17_BYTES] = {3, 0, 4, 3, 48, 49, 50, 0};

u8 g_AreaScript14_18[AREA026_SCRIPT_14_18_BYTES] = {3, 0, 4, 3, 51, 52, 53, 0};

u8 g_AreaScript14_19[AREA026_SCRIPT_14_19_BYTES] = {131, 54, 58, 59};

u8 g_AreaScript14_20[AREA026_SCRIPT_14_20_BYTES] = {131, 55, 58, 59};

u8 g_AreaScript14_21[AREA026_SCRIPT_14_21_BYTES] = {131, 56, 58, 59};

u8 g_AreaScript14_22[AREA026_SCRIPT_14_22_BYTES] = {131, 57, 58, 59};

u8 g_AreaScript14_23[AREA026_SCRIPT_14_23_BYTES] = {131, 60, 58, 59};

u8 g_AreaScript14_24[AREA026_SCRIPT_14_24_BYTES] = {131, 61, 58, 59};

u8 g_AreaScript14_25[AREA026_SCRIPT_14_25_BYTES] = {3, 4, 0, 3, 64, 65, 66, 0};

u8 g_AreaScript14_26[AREA026_SCRIPT_14_26_BYTES] = {3, 3, 0, 4, 67, 68, 69, 0};

u8 g_AreaScript14_27[AREA026_SCRIPT_14_27_BYTES] = {3, 4, 0, 3, 70, 71, 72, 0};

u8 g_AreaScript14_28[AREA026_SCRIPT_14_28_BYTES] = {3, 3, 0, 4, 73, 74, 75, 0};

u8 g_AreaScript14_29[AREA026_SCRIPT_14_29_BYTES] = {
    13, 6, 0,   15, 0,  24,  161, 1, 32, 40, 95,  95, 227, 141, 32, 24,  160, 2,  161, 7, 14, 21,
    0,  0, 145, 0,  28, 159, 14,  1, 0,  0,  161, 8,  130, 161, 9,  131, 161, 99, 239, 0, 0,  0};

u8 g_AreaScript14_30[AREA026_SCRIPT_14_30_BYTES] = {
    13, 7,   0,   13,  0,  24,  95,  95, 95, 14, 45, 0,   0,   88,  14,  1,   0,   0,   84,  14,  37, 0,   0, 88,
    14, 1,   0,   0,   84, 14,  45,  0,  0,  88, 14, 1,   0,   0,   84,  14,  37,  0,   0,   88,  14, 1,   0, 0,
    84, 227, 140, 160, 1,  161, 2,   14, 96, 0,  0,  253, 95,  14,  1,   0,   0,   227, 142, 160, 3,  161, 7, 14,
    21, 0,   0,   145, 0,  48,  159, 14, 1,  0,  0,  161, 8,   130, 161, 9,   131, 161, 10,  14,  45, 0,   0, 84,
    14, 1,   0,   0,   82, 14,  37,  0,  0,  84, 14, 1,   0,   0,   82,  14,  45,  0,   0,   84,  14, 1,   0, 0,
    82, 14,  37,  0,   0,  84,  14,  1,  0,  0,  82, 227, 145, 160, 11,  161, 99,  239, 0,   0};

u8 g_AreaScript14_31[AREA026_SCRIPT_14_31_BYTES] = {
    13,  8,   0,   15, 0,   24,  161, 1,   38,  28, 28,  161, 4,   14,  16,  0,  0,   253, 88,  160,
    5,   161, 6,   14, 1,   0,   0,   146, 0,   28, 159, 14,  21,  0,   0,   95, 147, 0,   32,  159,
    227, 143, 160, 7,  232, 1,   238, 14,  9,   0,  1,   60,  60,  238, 228, 24, 14,  1,   0,   0,
    160, 8,   161, 8,  130, 161, 9,   131, 147, 0,  28,  159, 227, 144, 160, 10, 161, 99,  239, 0};

u8 g_AreaScript14_32[AREA026_SCRIPT_14_32_BYTES] = {13, 7, 0, 13, 0,  24,  160, 0,   95, 95,  95, 227, 153, 14,
                                                    29, 0, 0, 88, 14, 1,   0,   0,   84, 14,  29, 0,   0,   88,
                                                    14, 1, 0, 0,  84, 160, 1,   161, 1,  239, 0,  0};

u8 g_AreaScript14_33[AREA026_SCRIPT_14_33_BYTES] = {13, 6, 0, 15, 0, 24, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_34[AREA026_SCRIPT_14_34_BYTES] = {13, 8, 0, 15, 0, 24, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_35[AREA026_SCRIPT_14_35_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_36[AREA026_SCRIPT_14_36_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_37[AREA026_SCRIPT_14_37_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_38[AREA026_SCRIPT_14_38_BYTES] = {227, 10, 56, 14,  33, 0,   0,  90,  14, 5,
                                                    0,   0,  90, 160, 10, 161, 99, 239, 0,  0};

u8 g_AreaScript14_39[AREA026_SCRIPT_14_39_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_40[AREA026_SCRIPT_14_40_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_41[AREA026_SCRIPT_14_41_BYTES] = {
    13,  52,  0,   8,   0,   56,  235, 161, 42,  235, 66,  162, 56, 95, 95,  95, 227, 11, 178, 2,   95,  95,  178, 1,
    227, 12,  178, 2,   95,  95,  178, 0,   227, 13,  178, 2,   95, 95, 227, 14, 178, 10, 178, 9,   162, 161, 44,  145,
    0,   28,  159, 162, 161, 46,  48,  40,  14,  31,  0,   0,   90, 14, 3,   0,  0,   90, 228, 48,  56,  227, 15,  95,
    162, 145, 0,   28,  159, 161, 48,  14,  33,  0,   0,   90,  14, 5,  0,   0,  90,  95, 95,  162, 161, 49,  239, 0};

u8 g_AreaScript14_42[AREA026_SCRIPT_14_42_BYTES] = {
    13, 52, 0,   8,  0,   56, 235, 161, 40,  235, 14, 49, 0,  0,  90, 14, 41, 0,   0,  90, 14,  5,   0,
    0,  90, 228, 64, 72,  16, 24,  14,  29,  0,   0,  90, 14, 1,  0,  0,  90, 228, 32, 24, 50,  162, 161,
    43, 56, 161, 44, 145, 0,  48,  159, 161, 45,  64, 72, 14, 35, 0,  0,  90, 14,  7,  0,  0,   90,  228,
    64, 56, 161, 47, 145, 0,  48,  159, 161, 48,  14, 33, 0,  0,  90, 14, 5,  0,   0,  90, 161, 49,  239};

u8 g_AreaScript14_43[AREA026_SCRIPT_14_43_BYTES] = {
    13, 52, 0,  8, 0, 56, 235, 161, 41, 235, 58,  162, 161, 44, 145, 0,   28, 159, 161, 45, 64,  72,  162, 14,  35, 0,
    0,  90, 14, 7, 0, 0,  90,  228, 64, 56,  161, 47,  145, 0,  28,  159, 64, 72,  227, 16, 162, 161, 49,  239, 0,  0};

u8 g_AreaScript14_44[AREA026_SCRIPT_14_44_BYTES] = {13, 49, 0, 75, 0, 56, 239, 0};

u8 g_AreaScript14_45[AREA026_SCRIPT_14_45_BYTES] = {13, 49, 0, 74, 0, 56, 239, 0};

u8 g_AreaScript14_46[AREA026_SCRIPT_14_46_BYTES] = {13, 47, 0, 74, 0, 56, 239, 0};

u8 g_AreaScript14_47[AREA026_SCRIPT_14_47_BYTES] = {161, 31, 95, 147, 0,   28, 159, 227, 17, 162,
                                                    147, 0,  28, 159, 161, 99, 239, 0,   0,  0};

u8 g_AreaScript14_48[AREA026_SCRIPT_14_48_BYTES] = {161, 31,  95, 147, 0,   48,  159, 161,
                                                    32,  147, 0,  48,  159, 161, 99,  239};

u8 g_AreaScript14_49[AREA026_SCRIPT_14_49_BYTES] = {161, 31, 95,  147, 0,   28,  159, 161, 32, 147,
                                                    0,   28, 159, 84,  162, 161, 99,  239, 0,  0};

u8 g_AreaScript14_50[AREA026_SCRIPT_14_50_BYTES] = {13, 49, 0, 75, 0, 56, 84, 162, 161, 1, 239, 0};

u8 g_AreaScript14_51[AREA026_SCRIPT_14_51_BYTES] = {13, 49, 0, 74, 0, 56, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_52[AREA026_SCRIPT_14_52_BYTES] = {13, 47, 0, 74, 0, 56, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_53[AREA026_SCRIPT_14_53_BYTES] = {161, 31, 95, 147, 0,   28, 159, 227, 17, 162,
                                                    147, 0,  28, 159, 161, 99, 239, 0,   0,  0};

u8 g_AreaScript14_54[AREA026_SCRIPT_14_54_BYTES] = {161, 31, 95,  147, 0,   28,  159, 161, 32, 147,
                                                    0,   28, 159, 84,  162, 161, 99,  239, 0,  0};

u8 g_AreaScript14_55[AREA026_SCRIPT_14_55_BYTES] = {13, 49, 0, 75, 0, 56, 84, 162, 161, 1, 239, 0};

u8 g_AreaScript14_56[AREA026_SCRIPT_14_56_BYTES] = {13, 47, 0, 74, 0, 56, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_57[AREA026_SCRIPT_14_57_BYTES] = {
    13,  33,  0,   48,  0,   56,  160, 80,  95,  95,  95,  95,  95,  95,  95,  95,  95,  95,  95,  95,  95,
    95,  95,  162, 161, 82,  64,  72,  81,  14,  35,  0,   0,   227, 34,  228, 64,  56,  48,  162, 42,  32,
    30,  161, 84,  232, 1,   27,  14,  104, 0,   0,   253, 228, 32,  40,  48,  57,  14,  106, 0,   0,   253,
    14,  5,   0,   0,   162, 161, 95,  14,  49,  0,   0,   88,  14,  41,  0,   0,   88,  14,  5,   0,   0,
    90,  14,  33,  0,   0,   227, 37,  162, 161, 97,  14,  95,  0,   0,   253, 95,  14,  5,   0,   0,   90,
    14,  33,  0,   0,   227, 39,  162, 161, 99,  232, 4,   228, 31,  31,  160, 105, 161, 106, 16,  72,  64,
    178, 14,  14,  97,  0,   0,   253, 14,  99,  0,   0,   253, 162, 161, 108, 228, 29,  29,  162, 161, 120,
    56,  178, 8,   162, 161, 123, 14,  78,  0,   0,   253, 14,  79,  0,   0,   253, 14,  59,  0,   1,   178,
    6,   233, 252, 0,   0,   136, 248, 0,   59,  0,   178, 7,   162, 235, 161, 150, 239, 0,   0,   0};

u8 g_AreaScript14_58[AREA026_SCRIPT_14_58_BYTES] = {
    13,  32,  0,   48,  0,   56,  161, 81,  14,  49,  0,   0,  161, 83,  228, 48,  43,  161, 85,  14, 88,  0,  0,   253,
    14,  3,   0,   0,   161, 90,  228, 162, 41,  161, 92,  32, 30,  161, 93,  14,  29,  0,   0,   90, 14,  1,  0,   0,
    227, 36,  162, 161, 96,  146, 0,   28,  159, 227, 38,  14, 16,  0,   0,   253, 162, 161, 98,  14, 29,  0,  0,   90,
    14,  1,   0,   0,   90,  161, 114, 228, 32,  40,  48,  14, 32,  0,   0,   253, 227, 40,  228, 56, 227, 41, 162, 161,
    116, 232, 4,   26,  162, 26,  76,  30,  16,  161, 118, 16, 251, 235, 162, 161, 150, 239, 0,   0};

u8 g_AreaScript14_59[AREA026_SCRIPT_14_59_BYTES] = {
    13, 31,  0,   48,  0,   56,  161, 81,  227, 33, 14, 49, 0,   0,   162, 161, 83,  228, 48,  43,  162, 161, 85, 14,
    77, 0,   0,   10,  0,   254, 4,   16,  4,   16, 10, 64, 1,   64,  0,   10,  1,   253, 155, 238, 28,  159, 14, 3,
    0,  0,   160, 90,  161, 91,  228, 41,  162, 42, 32, 28, 227, 35,  162, 14,  29,  0,   0,   161, 94,  14,  1,  0,
    0,  162, 161, 98,  14,  29,  0,   0,   90,  14, 1,  0,  0,   90,  162, 161, 115, 14,  29,  0,   0,   90,  14, 1,
    0,  0,   90,  162, 161, 117, 228, 232, 4,   30, 76, 28, 162, 161, 119, 26,  16,  235, 162, 161, 150, 239, 0,  0};

u8 g_AreaScript14_60[AREA026_SCRIPT_14_60_BYTES] = {13, 49, 0, 75, 0, 56, 239, 0};

u8 g_AreaScript14_61[AREA026_SCRIPT_14_61_BYTES] = {13, 47, 0, 74, 0, 56, 239, 0};

u8 g_AreaScript14_62[AREA026_SCRIPT_14_62_BYTES] = {
    161, 1, 14, 73, 0,  0, 253, 160, 2, 161, 5, 14, 7, 0,  0, 227, 103, 95,  160, 6, 10,  2,  80,  6, 11, 3,
    64,  2, 64, 3,  10, 3, 4,   11,  3, 64,  4, 64, 5, 10, 4, 161, 11,  239, 10,  5, 161, 16, 239, 0, 0,  0};

u8 g_AreaScript14_63[AREA026_SCRIPT_14_63_BYTES] = {
    161, 2,   178, 14, 14, 97, 0,  0, 253, 161, 4,  146, 0,   48, 159, 160, 5,   14, 7, 0,   0,  161, 6, 14, 80, 0,
    0,   253, 95,  95, 14, 7,  0,  0, 227, 104, 95, 160, 7,   10, 6,   80,  6,   10, 3, 64,  6,  64,  7, 10, 7,  4,
    10,  3,   64,  8,  64, 9,  10, 8, 147, 0,   48, 159, 160, 11, 161, 11,  239, 10, 9, 161, 16, 239, 0, 0};

u8 g_AreaScript14_64[AREA026_SCRIPT_14_64_BYTES] = {161, 2,  14, 94, 0,  0,  253, 160, 3,   161, 5,  14,  7,  0,  0,
                                                    10,  10, 80, 6,  11, 3,  64,  10,  64,  11,  10, 11,  4,  11, 3,
                                                    64,  12, 64, 13, 10, 12, 161, 11,  239, 10,  13, 161, 16, 239};

u8 g_AreaScript14_65[AREA026_SCRIPT_14_65_BYTES] = {10, 14, 80, 6,  11, 3,   64, 14,  64, 15, 10,  15, 4,   11, 3, 64,
                                                    16, 64, 17, 10, 16, 161, 11, 239, 10, 17, 161, 16, 239, 0,  0, 0};

u8 g_AreaScript14_66[AREA026_SCRIPT_14_66_BYTES] = {10, 18, 80, 6,  10, 3,   64, 18,  64, 19,  10, 19, 4,   10, 3,   64,
                                                    20, 64, 21, 10, 20, 160, 11, 161, 11, 239, 10, 21, 161, 16, 239, 0};

u8 g_AreaScript14_67[AREA026_SCRIPT_14_67_BYTES] = {10, 22, 80, 6,  11, 3,   64, 22,  64, 23, 10,  23, 4,   11, 3, 64,
                                                    24, 64, 25, 10, 24, 161, 11, 239, 10, 25, 161, 16, 239, 0,  0, 0};

u8 g_AreaScript14_68[AREA026_SCRIPT_14_68_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_69[AREA026_SCRIPT_14_69_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_70[AREA026_SCRIPT_14_70_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_71[AREA026_SCRIPT_14_71_BYTES] = {161, 37, 95,  95, 72,  160, 38,  95, 95, 95,
                                                    95,  95, 160, 39, 161, 39,  239, 0,  0,  0};

u8 g_AreaScript14_72[AREA026_SCRIPT_14_72_BYTES] = {161, 37, 95, 95, 72, 161, 39, 239};

u8 g_AreaScript14_73[AREA026_SCRIPT_14_73_BYTES] = {161, 37, 95, 95, 72, 161, 39, 239};

u8 g_AreaScript14_74[AREA026_SCRIPT_14_74_BYTES] = {161, 56, 147, 0,  28,  159, 95,  227, 124, 160, 57,  161,
                                                    58,  95, 95,  95, 227, 125, 160, 59,  161, 60,  239, 0};

u8 g_AreaScript14_75[AREA026_SCRIPT_14_75_BYTES] = {161, 59, 40,  14,  93,  0,  0,   253, 14,  3,
                                                    0,   0,  227, 126, 160, 60, 161, 60,  239, 0};

u8 g_AreaScript14_76[AREA026_SCRIPT_14_76_BYTES] = {161, 60, 239, 0};

u8 g_AreaScript14_77[AREA026_SCRIPT_14_77_BYTES] = {161, 66, 13, 62, 0,  38,  0, 40, 161, 67,  147, 0,   28, 159,
                                                    161, 69, 40, 48, 56, 147, 0, 28, 159, 160, 70,  161, 75, 239};

u8 g_AreaScript14_78[AREA026_SCRIPT_14_78_BYTES] = {161, 66, 13, 63, 0,  39, 0, 40, 161, 68,  14,  31, 0,   0,  84,  14,
                                                    3,   0,  0,  82, 14, 31, 0, 0,  84,  14,  3,   0,  0,   82, 14,  31,
                                                    0,   0,  84, 14, 3,  0,  0, 82, 227, 130, 160, 69, 161, 75, 239, 0};

u8 g_AreaScript14_79[AREA026_SCRIPT_14_79_BYTES] = {161, 66,  13, 62, 0,   40, 0,   40,  161, 67,  147, 0,   28, 159,
                                                    228, 32,  14, 22, 0,   0,  227, 129, 95,  160, 68,  161, 69, 228,
                                                    24,  147, 0,  28, 159, 40, 161, 75,  239, 0,   0,   0};

u8 g_AreaScript14_80[AREA026_SCRIPT_14_80_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_81[AREA026_SCRIPT_14_81_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_82[AREA026_SCRIPT_14_82_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_83[AREA026_SCRIPT_14_83_BYTES] = {14, 31, 0,  0,  84, 14, 3, 0,  0,   82, 14,  31, 0,   0,  84, 14,
                                                    3,  0,  0,  82, 14, 31, 0, 0,  84,  14, 3,   0,  0,   82, 14, 31,
                                                    0,  0,  84, 14, 3,  0,  0, 82, 160, 80, 161, 81, 239, 0,  0,  0};

u8 g_AreaScript14_84[AREA026_SCRIPT_14_84_BYTES] = {14, 29, 0,  0,  84, 14, 1, 0,  0,   82, 14,  29, 0,   0,  84, 14,
                                                    1,  0,  0,  82, 14, 29, 0, 0,  84,  14, 1,   0,  0,   82, 14, 29,
                                                    0,  0,  84, 14, 1,  0,  0, 82, 160, 80, 161, 81, 239, 0,  0,  0};

u8 g_AreaScript14_85[AREA026_SCRIPT_14_85_BYTES] = {14, 35, 0,  0,  84, 14, 7, 0,  0,   82, 14,  35, 0,   0,  84, 14,
                                                    7,  0,  0,  82, 14, 35, 0, 0,  84,  14, 7,   0,  0,   82, 14, 35,
                                                    0,  0,  84, 14, 7,  0,  0, 82, 160, 80, 161, 81, 239, 0,  0,  0};

u8 g_AreaScript14_86[AREA026_SCRIPT_14_86_BYTES] = {14, 28, 0,  0,  84, 14, 0, 0,  0,   82, 14,  28, 0,   0,  84, 14,
                                                    0,  0,  0,  82, 14, 28, 0, 0,  84,  14, 0,   0,  0,   82, 14, 28,
                                                    0,  0,  84, 14, 0,  0,  0, 82, 160, 80, 161, 81, 239, 0,  0,  0};

u8 g_AreaScript14_89[AREA026_SCRIPT_14_89_BYTES] = {14, 30, 0,  0,  84, 14, 2, 0,  0,   82, 14,  30, 0,   0,  84, 14,
                                                    2,  0,  0,  82, 14, 30, 0, 0,  84,  14, 2,   0,  0,   82, 14, 30,
                                                    0,  0,  84, 14, 2,  0,  0, 82, 160, 80, 161, 81, 239, 0,  0,  0};

u8 g_AreaScript14_87[AREA026_SCRIPT_14_87_BYTES] = {161, 81, 239, 0};

u8 g_AreaScript14_88[AREA026_SCRIPT_14_88_BYTES] = {161, 81, 239, 0};

u8 g_AreaScript14_90[AREA026_SCRIPT_14_90_BYTES] = {222, 12, 95, 95, 95, 160, 161, 161, 163, 239, 0, 0};

u8 g_AreaScript14_91[AREA026_SCRIPT_14_91_BYTES] = {161, 163, 239, 0};

u8 g_AreaScript14_92[AREA026_SCRIPT_14_92_BYTES] = {161, 163, 239, 0};

u8 g_AreaScript14_93[AREA026_SCRIPT_14_93_BYTES] = {161, 59, 40,  14,  93,  0,  0,   253, 14,  3,
                                                    0,   0,  227, 126, 160, 60, 161, 60,  239, 0};

u8 g_AreaScript14_94[AREA026_SCRIPT_14_94_BYTES] = {161, 56, 147, 0,  28,  159, 95,  227, 124, 160, 57,  161,
                                                    58,  95, 95,  95, 227, 125, 160, 59,  161, 60,  239, 0};

u8 g_AreaScript14_95[AREA026_SCRIPT_14_95_BYTES] = {161, 60, 239, 0};

u8 g_AreaScript14_96[AREA026_SCRIPT_14_96_BYTES] = {161, 60, 239, 0};

u8 g_AreaScript14_97[AREA026_SCRIPT_14_97_BYTES] = {161, 56, 147, 0,  28,  159, 95,  227, 124, 160, 57,  161,
                                                    58,  95, 95,  95, 227, 125, 160, 59,  161, 60,  239, 0};

u8 g_AreaScript14_98[AREA026_SCRIPT_14_98_BYTES] = {161, 59, 40,  14,  93,  0,  0,   253, 14,  3,
                                                    0,   0,  227, 126, 160, 60, 161, 60,  239, 0};

u8 g_AreaScript14_99[AREA026_SCRIPT_14_99_BYTES] = {
    161, 2,   178, 14, 14, 97, 0,  0, 253, 161, 4,  146, 0,   48, 159, 160, 5,   14, 7, 0,   0,  161, 6, 14, 80, 0,
    0,   253, 95,  95, 14, 7,  0,  0, 227, 104, 95, 160, 7,   10, 6,   80,  6,   10, 3, 64,  6,  64,  7, 10, 7,  4,
    10,  3,   64,  8,  64, 9,  10, 8, 147, 0,   48, 159, 160, 11, 161, 11,  239, 10, 9, 161, 16, 239, 0, 0};

u8 g_AreaScript14_100[AREA026_SCRIPT_14_100_BYTES] = {
    161, 1, 14, 73, 0,  0, 253, 160, 2, 161, 5, 14, 7, 0,  0, 227, 103, 95,  160, 6, 10,  2,  80,  6, 11, 3,
    64,  2, 64, 3,  10, 3, 4,   11,  3, 64,  4, 64, 5, 10, 4, 161, 11,  239, 10,  5, 161, 16, 239, 0, 0,  0};

u8 g_AreaScript14_101[AREA026_SCRIPT_14_101_BYTES] = {161, 2,  14, 94, 0,  0,  253, 160, 3,   161, 5,  14,  7,  0,  0,
                                                      10,  10, 80, 6,  11, 3,  64,  10,  64,  11,  10, 11,  4,  11, 3,
                                                      64,  12, 64, 13, 10, 12, 161, 11,  239, 10,  13, 161, 16, 239};

u8 g_AreaScript14_102[AREA026_SCRIPT_14_102_BYTES] = {161, 2,  14, 94, 0,  0,  253, 160, 3,   161, 5,  14,  7,  0,  0,
                                                      10,  10, 80, 6,  11, 3,  64,  10,  64,  11,  10, 11,  4,  11, 3,
                                                      64,  12, 64, 13, 10, 12, 161, 11,  239, 10,  13, 161, 16, 239};

u8 g_AreaScript14_103[AREA026_SCRIPT_14_103_BYTES] = {
    161, 1, 14, 73, 0,  0, 253, 160, 2, 161, 5, 14, 7, 0,  0, 227, 103, 95,  160, 6, 10,  2,  80,  6, 11, 3,
    64,  2, 64, 3,  10, 3, 4,   11,  3, 64,  4, 64, 5, 10, 4, 161, 11,  239, 10,  5, 161, 16, 239, 0, 0,  0};

u8 g_AreaScript14_104[AREA026_SCRIPT_14_104_BYTES] = {
    161, 2,   178, 14, 14, 97, 0,  0, 253, 161, 4,  146, 0,   48, 159, 160, 5,   14, 7, 0,   0,  161, 6, 14, 80, 0,
    0,   253, 95,  95, 14, 7,  0,  0, 227, 104, 95, 160, 7,   10, 6,   80,  6,   10, 3, 64,  6,  64,  7, 10, 7,  4,
    10,  3,   64,  8,  64, 9,  10, 8, 147, 0,   48, 159, 160, 11, 161, 11,  239, 10, 9, 161, 16, 239, 0, 0};

u8* g_AreaScripts14[AREA026_SCRIPTS_14_COUNT] = {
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
    g_AreaScript14_100, g_AreaScript14_101, g_AreaScript14_102, g_AreaScript14_103, g_AreaScript14_104};

u8 g_AreaCameraScript0[AREA026_CAMERA_SCRIPT_0_BYTES] = {232, 2, 30, 30, 178, 0, 20, 20, 239, 0, 0, 0};

u8 g_AreaCameraScript1[AREA026_CAMERA_SCRIPT_1_BYTES] = {232, 2,   59,  162, 161, 116, 28,  76,
                                                         30,  161, 121, 36,  30,  30,  162, 239};

u8 g_AreaCameraScript2[AREA026_CAMERA_SCRIPT_2_BYTES] = {232, 2,   250, 7,  12, 4, 0,   160, 36, 161,
                                                         38,  250, 3,   12, 4,  0, 239, 0,   0,  0};

u8 g_AreaCameraScript3[AREA026_CAMERA_SCRIPT_3_BYTES] = {232, 2,   95,  95,  95,  95,  13,  71,  0,  39,  0,  131,
                                                         178, 15,  232, 4,   160, 66,  95,  13,  66, 0,   39, 0,
                                                         131, 160, 67,  161, 70,  227, 131, 160, 71, 239, 0,  0};

u8 g_AreaCameraScript4[AREA026_CAMERA_SCRIPT_4_BYTES] = {13, 7, 0, 10, 0, 131, 160, 4, 239, 0, 0, 0};

u8 g_AreaCameraScript5[AREA026_CAMERA_SCRIPT_5_BYTES] = {161, 161, 232, 2,   250, 1,  24, 4, 0,   95, 95, 227,
                                                         155, 160, 162, 250, 5,   24, 4,  0, 239, 0,  0,  0};

u8* g_AreaCameraScripts[AREA026_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2,
                                                         g_AreaCameraScript3, g_AreaCameraScript4, g_AreaCameraScript5};

u8 g_AreaSetupChain0[AREA026_SETUP_CHAIN_0_BYTES] = {208, 0, 0, 132, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA026_SETUP_CHAIN_1_BYTES] = {241, 2,   49,  208, 0,   0,  133, 253, 208, 0,
                                                     0,   137, 208, 8,   128, 25, 254, 255, 0,   0};

u8 g_AreaSetupChain2[AREA026_SETUP_CHAIN_2_BYTES] = {208, 0, 0, 134, 255, 0, 0, 0};

u8 g_AreaSetupChain3[AREA026_SETUP_CHAIN_3_BYTES] = {208, 0, 0, 135, 208, 8, 128, 24, 255, 0, 0, 0};

u8 g_AreaSetupChain4[AREA026_SETUP_CHAIN_4_BYTES] = {208, 0, 0, 136, 255, 0, 0, 0};

u8 g_AreaSetupChain5[AREA026_SETUP_CHAIN_5_BYTES] = {208, 0, 0, 146, 255, 0, 0, 0};

u8 g_AreaSetupChain6[AREA026_SETUP_CHAIN_6_BYTES] = {241, 2,   35,  208, 0, 0,   113, 208, 8, 128,
                                                     21,  253, 208, 0,   0, 114, 254, 255, 0, 0};

u8 g_AreaSetupChain7[AREA026_SETUP_CHAIN_7_BYTES] = {241, 2,   38,  208, 0,   0,  118, 253, 208, 0,
                                                     0,   119, 208, 8,   128, 22, 254, 255, 0,   0};

u8 g_AreaSetupChain8[AREA026_SETUP_CHAIN_8_BYTES] = {208, 0, 0, 23, 208, 8, 128, 23, 255, 0, 0, 0};

u8 g_AreaSetupChain9[AREA026_SETUP_CHAIN_9_BYTES] = {241, 2, 48, 208, 0, 0, 127, 253, 208, 0, 0, 128, 254, 255, 0, 0};

u8 g_AreaSetupChain10[AREA026_SETUP_CHAIN_10_BYTES] = {241, 2, 52, 208, 0, 0, 147, 253, 208, 0, 0, 123, 254, 255, 0, 0};

u8 g_AreaSetupChain11[AREA026_SETUP_CHAIN_11_BYTES] = {241, 2, 52, 208, 0, 0, 148, 253, 208, 0, 0, 132, 254, 255, 0, 0};

u8 g_AreaSetupChain12[AREA026_SETUP_CHAIN_12_BYTES] = {241, 2, 52, 208, 0, 0, 149, 253, 208, 0, 0, 139, 254, 255, 0, 0};

u8 g_AreaSetupChain13[AREA026_SETUP_CHAIN_13_BYTES] = {241, 2, 52, 208, 0, 0, 150, 253, 208, 0, 0, 134, 254, 255, 0, 0};

u8 g_AreaSetupChain14[AREA026_SETUP_CHAIN_14_BYTES] = {241, 2, 52, 208, 0, 0, 151, 253, 208, 0, 0, 135, 254, 255, 0, 0};

u8 g_AreaSetupChain15[AREA026_SETUP_CHAIN_15_BYTES] = {241, 2, 52, 208, 0, 0, 152, 253, 208, 0, 0, 136, 254, 255, 0, 0};

u8* g_AreaSetupLists[AREA026_SETUP_LISTS_COUNT] = {
    g_AreaSetupChain0,  g_AreaSetupChain1,  g_AreaSetupChain2,  g_AreaSetupChain3,
    g_AreaSetupChain4,  g_AreaSetupChain5,  g_AreaSetupChain6,  g_AreaSetupChain7,
    g_AreaSetupChain8,  g_AreaSetupChain9,  g_AreaSetupChain10, g_AreaSetupChain11,
    g_AreaSetupChain12, g_AreaSetupChain13, g_AreaSetupChain14, g_AreaSetupChain15};

PanelPiece g_AreaDefTarget0[AREA026_DEF_TARGET_0_COUNT] = {
    {1,
     {{-128, -64, -528}, {128, -64, -528}, {-128, -64, -384}, {128, -64, -384}},
     {0, ONE, 0},
     {0xC320, 0xC33F, 0xCF20, 0xCF3F}                                                                                          },
    {15,
     {{-128, -64, -384}, {128, -64, -384}, {-128, -64, 0}, {128, -64, 0}},
     {0, ONE, 0},
     {0xD000, 0xD01F, 0xFE00, 0xFE1F}                                                                                          },
    {15, {{-128, 64, 0}, {-128, -64, 0}, {128, 64, 0}, {128, -64, 0}},           {0, 0, -ONE}, {0xCF4E, 0xDF4E, 0xCF2F, 0xDF2F}},
    {15,
     {{128, 64, -384}, {128, 64, 0}, {128, -64, -384}, {128, -64, 0}},
     {-ONE, 0, 0},
     {0xD02F, 0xFE2F, 0xD01F, 0xFE1F}                                                                                          },
    {15,
     {{-128, 64, -384}, {-128, -64, -384}, {-128, 64, 0}, {-128, -64, 0}},
     {ONE, 0, 0},
     {0xD01F, 0xD02F, 0xFE1F, 0xFE2F}                                                                                          },
    {15,
     {{-128, 64, -384}, {128, 64, -384}, {-128, -64, -384}, {128, -64, -384}},
     {0, 0, ONE},
     {0xD01F, 0xD000, 0xC01F, 0xC000}                                                                                          },
    {15,
     {{128, 64, -384}, {-128, 64, -384}, {128, 64, 0}, {-128, 64, 0}},
     {0, -ONE, 0},
     {0xD000, 0xD01F, 0xFE00, 0xFE1F}                                                                                          },
};

AreaDefRow g_AreaDefRows[AREA026_DEF_ROWS_COUNT] = {
    {{7, 255, 0, 0}, g_AreaDefTarget0}
};

PORT(const)
Callback g_AreaSteps[AREA026_STEPS_COUNT] = {Area_AnswerPickMessageScript,
                                             UI_MessageAnswerSelectValue,
                                             Area_SwitchGuardWatchY,
                                             Area_DisableGuardWatchY,
                                             Area_EnableGuardWatchX,
                                             Area_DisableGuardWatchX,
                                             Area_EnablePatrolWatchX,
                                             Area_DisablePatrolWatchX,
                                             Area_EnablePatrolWatchY,
                                             Area_DisablePatrolWatchY,
                                             Area_GiveEgg,
                                             Area_SubCameraOffsetY20,
                                             Area_AddCameraOffsetY20,
                                             Area_ResetCameraBGM,
                                             Area_SpawnEmotionIcon,
                                             Area_DisableGateWatch,
                                             Area_SpawnSpinEffect};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[29],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       3,
                       1,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[2],
                       NULL};
