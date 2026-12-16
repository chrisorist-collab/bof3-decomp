#include "area067_14.h"

#define AREA067_EXITS_BYTES                  48
#define AREA067_UNK_2_C_BYTES                8
#define AREA067_SETUP_STREAM_BYTES           1292
#define AREA067_SCRIPT_0_BYTES               4
#define AREA067_SCRIPT_1_BYTES               8
#define AREA067_SCRIPT_2_BYTES               8
#define AREA067_SCRIPT_3_BYTES               4
#define AREA067_SCRIPT_4_BYTES               16
#define AREA067_SCRIPT_5_BYTES               76
#define AREA067_SCRIPT_6_BYTES               100
#define AREA067_SCRIPT_7_BYTES               16
#define AREA067_SCRIPT_8_BYTES               16
#define AREA067_SCRIPT_9_BYTES               16
#define AREA067_SCRIPT_10_BYTES              8
#define AREA067_SCRIPT_11_BYTES              8
#define AREA067_SCRIPT_12_BYTES              8
#define AREA067_SCRIPT_13_BYTES              8
#define AREA067_SCRIPT_14_BYTES              8
#define AREA067_SCRIPT_15_BYTES              8
#define AREA067_SCRIPT_16_BYTES              8
#define AREA067_SCRIPT_17_BYTES              8
#define AREA067_SCRIPT_18_BYTES              8
#define AREA067_SCRIPT_19_BYTES              8
#define AREA067_SCRIPT_20_BYTES              8
#define AREA067_SCRIPT_21_BYTES              8
#define AREA067_SCRIPT_22_BYTES              20
#define AREA067_SCRIPT_23_BYTES              20
#define AREA067_SCRIPT_24_BYTES              20
#define AREA067_SCRIPT_25_BYTES              20
#define AREA067_SCRIPT_26_BYTES              16
#define AREA067_SCRIPT_27_BYTES              20
#define AREA067_SCRIPT_28_BYTES              144
#define AREA067_SCRIPT_29_BYTES              4
#define AREA067_SCRIPT_30_BYTES              4
#define AREA067_SCRIPT_31_BYTES              24
#define AREA067_SCRIPT_32_BYTES              16
#define AREA067_SCRIPT_33_BYTES              8
#define AREA067_SCRIPT_34_BYTES              4
#define AREA067_SCRIPTS_COUNT                35
#define AREA067_SCRIPT_14_0_BYTES            4
#define AREA067_SCRIPT_14_1_BYTES            8
#define AREA067_SCRIPT_14_2_BYTES            8
#define AREA067_SCRIPT_14_3_BYTES            4
#define AREA067_SCRIPT_14_4_BYTES            4
#define AREA067_SCRIPT_14_5_BYTES            4
#define AREA067_SCRIPT_14_6_BYTES            4
#define AREA067_SCRIPT_14_7_BYTES            28
#define AREA067_SCRIPT_14_8_BYTES            20
#define AREA067_SCRIPT_14_9_BYTES            20
#define AREA067_SCRIPT_14_10_BYTES           80
#define AREA067_SCRIPT_14_11_BYTES           80
#define AREA067_SCRIPT_14_12_BYTES           32
#define AREA067_SCRIPT_14_13_BYTES           88
#define AREA067_SCRIPT_14_14_BYTES           116
#define AREA067_SCRIPT_14_15_BYTES           88
#define AREA067_SCRIPT_14_16_BYTES           4
#define AREA067_SCRIPT_14_17_BYTES           4
#define AREA067_SCRIPT_14_18_BYTES           4
#define AREA067_SCRIPT_14_19_BYTES           40
#define AREA067_SCRIPT_14_20_BYTES           4
#define AREA067_SCRIPT_14_21_BYTES           4
#define AREA067_SCRIPT_14_22_BYTES           16
#define AREA067_SCRIPT_14_23_BYTES           4
#define AREA067_SCRIPT_14_24_BYTES           8
#define AREA067_SCRIPTS_14_COUNT             25
#define AREA067_CAMERA_SCRIPT_0_BYTES        92
#define AREA067_CAMERA_SCRIPTS_COUNT         1
#define AREA067_MAEKYSS_GORGE_DEF_ROWS_COUNT 4
#define AREA067_AREA_SCRIPTS_COUNT           19
#define AREA067_SETUP_CHAIN_0_BYTES          16
#define AREA067_SETUP_CHAIN_1_BYTES          20
#define AREA067_SETUP_CHAIN_2_BYTES          16
#define AREA067_SETUP_CHAIN_3_BYTES          16
#define AREA067_SETUP_CHAIN_4_BYTES          12
#define AREA067_SETUP_CHAIN_5_BYTES          32
#define AREA067_SETUP_LISTS_COUNT            6
#define AREA067_STEPS_COUNT                  3

/* D_801F4644 */
u8 g_AreaMaekyssGorgeType3MemberSpawns[AREA067_MAEKYSS_GORGE_TYPE_3_MEMBER_SPAWNS_BYTES] = {32, 32, 50, 30,
                                                                                            48, 44, 20, 0};

/* D_801F464C */
u8 g_AreaMaekyssGorgeType1MemberClaims[AREA067_MAEKYSS_GORGE_TYPE_1_MEMBER_CLAIMS_BYTES] = {28, 28, 48, 28,
                                                                                            48, 44, 20, 0};

/* D_801F4654 */
u8 g_AreaMaekyssGorgeType4MemberClaims[AREA067_MAEKYSS_GORGE_TYPE_4_MEMBER_CLAIMS_BYTES] = {0,  0,  40, 0, 40, 38,
                                                                                            18, 30, 30, 0, 0,  0};

u8 g_AreaExits[AREA067_EXITS_BYTES] = {47,  32, 67, 0,  128, 56, 0,  96, 0,  2,  1,  0,  56, 97, 67, 0,
                                       128, 47, 0,  33, 0,   2,  5,  0,  25, 64, 45, 0,  0,  52, 0,  44,
                                       0,   8,  4,  0,  53,  16, 45, 0,  0,  52, 0,  38, 1,  9,  4,  0};

u8 g_AreaUnk2C[AREA067_UNK_2_C_BYTES] = {53, 95, 135, 2, 67, 10, 255, 0};

u8 g_AreaSetupStream[AREA067_SETUP_STREAM_BYTES] = {
    240, 0,   3,   0,   0,   123, 0,   3,   3,   0,   31,  0,   33,  4,   2,   0,   24,  0,   42,  3,   0,   0,   122,
    0,   3,   3,   0,   28,  0,   37,  4,   2,   0,   8,   0,   43,  3,   16,  1,   55,  0,   3,   3,   0,   34,  0,
    30,  6,   0,   0,   8,   255, 255, 181, 0,   30,  0,   30,  4,   2,   0,   0,   3,   4,   0,   0,   44,  254, 240,
    0,   5,   17,  1,   80,  0,   1,   1,   0,   28,  0,   52,  6,   0,   0,   8,   0,   0,   16,  1,   80,  0,   1,
    1,   0,   29,  0,   52,  6,   0,   0,   9,   255, 255, 16,  1,   80,  0,   1,   1,   0,   30,  0,   52,  6,   0,
    0,   9,   255, 255, 1,   1,   82,  0,   1,   1,   0,   31,  0,   52,  4,   2,   0,   8,   0,   0,   30,  254, 240,
    0,   6,   241, 2,   0,   244, 8,   246, 0,   5,   0,   67,  0,   1,   1,   0,   29,  0,   16,  4,   2,   0,   192,
    255, 255, 5,   5,   0,   68,  0,   1,   1,   0,   27,  0,   16,  4,   2,   0,   192, 255, 255, 6,   113, 1,   78,
    1,   1,   0,   25,  0,   18,  4,   2,   0,   200, 0,   0,   7,   0,   113, 1,   80,  1,   1,   0,   26,  0,   18,
    4,   2,   0,   200, 0,   0,   8,   1,   113, 1,   81,  1,   1,   0,   27,  0,   19,  4,   2,   0,   200, 0,   0,
    9,   2,   1,   1,   82,  0,   1,   1,   0,   27,  0,   18,  4,   2,   0,   200, 0,   0,   10,  1,   1,   79,  0,
    1,   1,   0,   28,  0,   19,  4,   2,   0,   200, 0,   0,   11,  1,   1,   78,  0,   1,   1,   0,   29,  0,   19,
    4,   2,   0,   200, 0,   0,   12,  1,   1,   80,  0,   1,   1,   0,   29,  0,   18,  4,   2,   0,   200, 0,   0,
    13,  1,   1,   81,  0,   1,   1,   0,   30,  0,   18,  4,   2,   0,   200, 0,   0,   14,  1,   1,   80,  0,   1,
    1,   0,   31,  0,   17,  4,   2,   0,   200, 0,   0,   15,  1,   1,   81,  0,   1,   1,   0,   32,  0,   17,  4,
    2,   0,   200, 0,   0,   16,  1,   1,   78,  0,   1,   1,   0,   33,  0,   18,  4,   2,   0,   200, 0,   0,   17,
    1,   1,   79,  0,   1,   1,   0,   33,  0,   17,  4,   2,   0,   200, 0,   0,   18,  1,   1,   81,  0,   1,   1,
    0,   33,  0,   16,  4,   2,   0,   200, 0,   0,   19,  1,   1,   82,  0,   1,   1,   0,   34,  0,   17,  4,   2,
    0,   200, 0,   0,   20,  1,   1,   78,  0,   1,   1,   0,   35,  0,   18,  4,   2,   0,   200, 0,   0,   21,  0,
    1,   82,  0,   1,   1,   0,   29,  0,   54,  4,   2,   0,   201, 255, 255, 22,  0,   1,   82,  0,   1,   1,   0,
    30,  0,   55,  4,   2,   0,   201, 255, 255, 23,  0,   1,   81,  0,   1,   1,   0,   31,  0,   55,  4,   2,   0,
    201, 255, 255, 24,  0,   1,   80,  0,   1,   1,   0,   30,  0,   56,  4,   2,   0,   201, 255, 255, 25,  0,   1,
    79,  0,   1,   1,   0,   31,  0,   57,  4,   2,   0,   201, 255, 255, 26,  0,   3,   10,  0,   1,   1,   0,   29,
    0,   58,  4,   2,   0,   201, 255, 255, 27,  0,   0,   167, 0,   1,   1,   0,   29,  0,   37,  4,   2,   0,   201,
    255, 255, 28,  112, 0,   241, 1,   1,   0,   28,  5,   23,  4,   2,   0,   201, 255, 255, 29,  3,   248, 245, 254,
    244, 8,   246, 1,   181, 1,   53,  0,   87,  6,   0,   0,   0,   0,   0,   0,   255, 255, 181, 1,   56,  1,   86,
    4,   2,   0,   0,   1,   1,   1,   255, 255, 179, 1,   52,  1,   89,  4,   2,   0,   128, 2,   2,   2,   255, 255,
    19,  2,   14,  0,   1,   1,   0,   58,  0,   93,  6,   0,   0,   64,  0,   32,  17,  2,   20,  0,   1,   1,   0,
    53,  0,   89,  6,   0,   0,   64,  0,   33,  248, 245, 254, 244, 0,   246, 7,   244, 8,   246, 1,   181, 1,   53,
    0,   87,  6,   0,   0,   0,   0,   0,   0,   255, 255, 181, 1,   56,  1,   86,  4,   2,   0,   0,   1,   1,   1,
    255, 255, 179, 1,   52,  1,   89,  4,   2,   0,   128, 2,   2,   2,   255, 255, 19,  2,   14,  0,   1,   1,   0,
    58,  0,   93,  6,   0,   0,   64,  0,   32,  21,  2,   20,  0,   1,   1,   0,   53,  0,   89,  6,   0,   0,   64,
    0,   33,  248, 245, 248, 246, 8,   246, 9,   246, 10,  246, 12,  246, 13,  244, 8,   246, 1,   181, 1,   53,  0,
    87,  6,   0,   0,   0,   0,   0,   0,   255, 255, 181, 1,   56,  1,   86,  4,   2,   0,   0,   1,   1,   1,   255,
    255, 179, 1,   52,  1,   89,  4,   2,   0,   128, 2,   2,   2,   255, 255, 17,  2,   14,  0,   1,   1,   5,   57,
    0,   88,  6,   0,   0,   64,  0,   34,  21,  2,   20,  0,   1,   1,   5,   59,  0,   89,  6,   0,   0,   64,  0,
    35,  16,  2,   21,  0,   1,   1,   0,   59,  0,   93,  6,   0,   0,   72,  0,   36,  23,  2,   19,  0,   2,   2,
    5,   60,  0,   93,  3,   2,   1,   64,  0,   37,  248, 245, 248, 246, 11,  244, 8,   246, 0,   241, 2,   6,   253,
    0,   1,   81,  0,   1,   1,   0,   37,  0,   11,  4,   2,   0,   9,   255, 255, 33,  254, 248, 246, 1,   181, 1,
    53,  0,   87,  6,   0,   0,   0,   0,   0,   0,   255, 255, 181, 1,   56,  1,   86,  4,   2,   0,   0,   1,   1,
    1,   255, 255, 179, 1,   52,  1,   89,  4,   2,   0,   128, 2,   2,   2,   255, 255, 17,  2,   14,  0,   1,   1,
    5,   57,  0,   88,  6,   0,   0,   64,  128, 0,   241, 2,   6,   5,   2,   20,  0,   1,   1,   5,   59,  0,   89,
    4,   2,   0,   64,  128, 1,   31,  253, 241, 2,   9,   5,   2,   20,  0,   1,   1,   5,   59,  0,   89,  4,   2,
    0,   64,  128, 4,   32,  253, 21,  2,   20,  0,   1,   1,   5,   59,  0,   89,  6,   0,   0,   64,  0,   64,  254,
    254, 16,  2,   21,  0,   1,   1,   0,   59,  0,   93,  6,   0,   0,   72,  128, 2,   23,  2,   19,  0,   2,   2,
    5,   60,  0,   93,  3,   2,   1,   64,  128, 3,   248, 245, 248, 246, 14,  246, 15,  244, 8,   246, 1,   181, 1,
    53,  0,   87,  6,   0,   0,   0,   0,   0,   0,   255, 255, 181, 1,   56,  1,   86,  4,   2,   0,   0,   1,   1,
    1,   255, 255, 179, 1,   52,  1,   89,  4,   2,   0,   128, 2,   2,   2,   255, 255, 17,  2,   14,  0,   1,   1,
    5,   57,  0,   88,  6,   0,   0,   64,  0,   34,  21,  2,   20,  0,   1,   1,   5,   59,  0,   89,  6,   0,   0,
    64,  0,   35,  16,  2,   21,  0,   1,   1,   0,   59,  0,   93,  6,   0,   0,   72,  0,   36,  23,  2,   19,  0,
    2,   2,   5,   60,  0,   93,  3,   2,   1,   64,  0,   37,  248, 245, 240, 2,   19,  241, 2,   20,  20,  1,   82,
    0,   1,   1,   5,   28,  5,   52,  6,   0,   0,   72,  255, 255, 20,  1,   82,  0,   1,   1,   5,   29,  5,   54,
    6,   0,   0,   72,  255, 255, 20,  1,   81,  0,   1,   1,   5,   32,  5,   54,  6,   0,   0,   72,  255, 255, 20,
    1,   80,  0,   1,   1,   5,   27,  5,   56,  6,   0,   0,   72,  255, 255, 21,  1,   79,  0,   1,   1,   5,   30,
    5,   57,  6,   0,   0,   72,  255, 255, 20,  1,   81,  0,   1,   1,   5,   28,  5,   58,  6,   0,   0,   72,  255,
    255, 254, 254, 248, 245, 241, 16,  1,   0,   2,   121, 0,   3,   3,   0,   50,  0,   31,  4,   2,   0,   72,  192,
    5,   0,   254, 255};

u8 g_AreaScript0[AREA067_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA067_SCRIPT_1_BYTES] = {244, 254, 0, 1, 255, 0, 0, 0};

u8 g_AreaScript2[AREA067_SCRIPT_2_BYTES] = {244, 255, 96, 1, 255, 0, 0, 0};

u8 g_AreaScript3[AREA067_SCRIPT_3_BYTES] = {222, 0, 255, 0};

u8 g_AreaScript4[AREA067_SCRIPT_4_BYTES] = {222, 0, 244, 6, 80, 1, 212, 4, 0, 0, 0, 4, 0, 0, 214, 255};

u8 g_AreaScript5[AREA067_SCRIPT_5_BYTES] = {
    161, 3,   235, 161, 10, 235, 63,  63,  58,  95,  227, 5,  95,  160, 11,  161, 23, 147, 0,
    58,  159, 95,  227, 10, 160, 24,  161, 26,  149, 0,   48, 159, 161, 42,  149, 0,  48,  159,
    88,  222, 1,   222, 12, 2,   252, 6,   227, 16,  160, 43, 222, 15,  228, 64,  72, 161, 44,
    222, 1,   222, 12,  2,  252, 6,   160, 45,  161, 47,  73, 161, 49,  235, 230, 0,  0,   0};

u8 g_AreaScript6[AREA067_SCRIPT_6_BYTES] = {
    161, 3,   235, 161, 10,  235, 63,  63, 161, 11,  14,  10,  1,   0,   253, 95, 14,  1,   1,  0,
    253, 227, 6,   160, 12,  161, 22,  14, 8,   1,   1,   227, 9,   14,  1,   1,  0,   160, 23, 161,
    26,  149, 0,   48,  159, 95,  160, 27, 161, 42,  149, 0,   48,  159, 161, 43, 228, 48,  40, 227,
    17,  145, 0,   54,  159, 95,  227, 18, 95,  160, 44,  161, 46,  48,  56,  58, 227, 19,  48, 40,
    222, 13,  222, 14,  2,   252, 6,   95, 95,  160, 47,  41,  222, 2,   161, 49, 235, 230, 0,  0};

u8 g_AreaScript7[AREA067_SCRIPT_7_BYTES] = {161, 3, 95, 95, 95, 95, 13, 29, 0, 24, 0, 56, 161, 10, 255, 0};

u8 g_AreaScript8[AREA067_SCRIPT_8_BYTES] = {161, 3, 95, 95, 95, 95, 13, 27, 0, 22, 0, 56, 161, 10, 255, 0};

u8 g_AreaScript9[AREA067_SCRIPT_9_BYTES] = {161, 3, 95, 95, 95, 95, 13, 30, 0, 21, 0, 56, 161, 10, 255, 0};

u8 g_AreaScript10[AREA067_SCRIPT_10_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript11[AREA067_SCRIPT_11_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript12[AREA067_SCRIPT_12_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript13[AREA067_SCRIPT_13_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript14[AREA067_SCRIPT_14_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript15[AREA067_SCRIPT_15_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript16[AREA067_SCRIPT_16_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript17[AREA067_SCRIPT_17_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript18[AREA067_SCRIPT_18_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript19[AREA067_SCRIPT_19_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript20[AREA067_SCRIPT_20_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript21[AREA067_SCRIPT_21_BYTES] = {161, 3, 235, 161, 31, 230, 0, 0};

u8 g_AreaScript22[AREA067_SCRIPT_22_BYTES] = {161, 2, 235, 161, 18,  13,  28, 5,   52, 5,
                                              14,  4, 1,   0,   253, 161, 31, 230, 0,  0};

u8 g_AreaScript23[AREA067_SCRIPT_23_BYTES] = {161, 2, 235, 161, 18,  13,  29, 5,   54, 5,
                                              14,  4, 1,   0,   253, 161, 31, 230, 0,  0};

u8 g_AreaScript24[AREA067_SCRIPT_24_BYTES] = {161, 2, 235, 161, 18,  13,  32, 5,   54, 5,
                                              14,  4, 1,   0,   253, 161, 31, 230, 0,  0};

u8 g_AreaScript25[AREA067_SCRIPT_25_BYTES] = {161, 2, 235, 161, 18,  13,  27, 5,   56, 5,
                                              14,  4, 1,   0,   253, 161, 31, 230, 0,  0};

u8 g_AreaScript26[AREA067_SCRIPT_26_BYTES] = {161, 2, 235, 161, 18, 13, 30, 5, 57, 5, 14, 5, 1, 0, 253, 255};

u8 g_AreaScript27[AREA067_SCRIPT_27_BYTES] = {161, 2, 235, 161, 18,  13,  28, 5,   58, 5,
                                              14,  4, 1,   0,   253, 161, 31, 230, 0,  0};

u8 g_AreaScript28[AREA067_SCRIPT_28_BYTES] = {
    222, 0,  161, 13,  235, 161, 15,  95, 178, 4,  14, 9,   0,  0,   253, 14,  0,   0,   0,   253, 227, 7,   160, 16,
    161, 17, 14,  1,   0,   0,   253, 14, 2,   0,  0,  253, 14, 8,   1,   0,   253, 227, 8,   160, 18,  161, 20,  14,
    1,   0,  0,   253, 14,  0,   0,   0,  253, 14, 3,  1,   1,  238, 250, 1,   12,  5,   192, 238, 14,  0,   0,   0,
    160, 21, 161, 24,  14,  4,   0,   0,  84,  14, 0,  0,   0,  82,  14,  5,   0,   0,   84,  14,  0,   0,   0,   82,
    14,  4,  0,   0,   84,  14,  0,   0,  0,   82, 14, 5,   0,  0,   84,  14,  0,   0,   0,   88,  14,  7,   0,   0,
    88,  14, 0,   0,   0,   88,  160, 25, 161, 28, 14, 7,   0,  0,   95,  227, 12,  160, 29,  161, 31,  230, 0,   0};

u8 g_AreaScript29[AREA067_SCRIPT_29_BYTES] = {161, 49, 235, 255};

u8 g_AreaScript30[AREA067_SCRIPT_30_BYTES] = {222, 0, 255, 0};

u8 g_AreaScript31[AREA067_SCRIPT_31_BYTES] = {161, 1,   146, 0,   38,  159, 162, 161, 3,   145, 0,  38,
                                              159, 227, 45,  162, 161, 5,   227, 46,  226, 0,   53, 255};

u8 g_AreaScript32[AREA067_SCRIPT_32_BYTES] = {161, 1, 145, 0, 40, 159, 227, 54, 162, 226, 0, 64, 255, 0, 0, 0};

u8 g_AreaScript33[AREA067_SCRIPT_33_BYTES] = {222, 18, 202, 17, 255, 0, 0, 0};

u8 g_AreaScript34[AREA067_SCRIPT_34_BYTES] = {255, 0, 0, 0};

u8* g_AreaScripts[AREA067_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13,
    g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17, g_AreaScript18, g_AreaScript19, g_AreaScript20,
    g_AreaScript21, g_AreaScript22, g_AreaScript23, g_AreaScript24, g_AreaScript25, g_AreaScript26, g_AreaScript27,
    g_AreaScript28, g_AreaScript29, g_AreaScript30, g_AreaScript31, g_AreaScript32, g_AreaScript33, g_AreaScript34};

u8 g_AreaScript14_0[AREA067_SCRIPT_14_0_BYTES] = {131, 0, 1, 2};

u8 g_AreaScript14_1[AREA067_SCRIPT_14_1_BYTES] = {3, 0, 128, 128, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA067_SCRIPT_14_2_BYTES] = {3, 0, 2, 1, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA067_SCRIPT_14_3_BYTES] = {131, 9, 10, 11};

u8 g_AreaScript14_4[AREA067_SCRIPT_14_4_BYTES] = {131, 12, 13, 14};

u8 g_AreaScript14_5[AREA067_SCRIPT_14_5_BYTES] = {131, 15, 16, 16};

u8 g_AreaScript14_6[AREA067_SCRIPT_14_6_BYTES] = {1, 10, 17, 0};

u8 g_AreaScript14_7[AREA067_SCRIPT_14_7_BYTES] = {160, 0,  161, 1, 24,  32, 40,  48, 56,  161, 2,   222, 3, 161,
                                                  3,   24, 161, 4, 227, 4,  160, 5,  161, 99,  239, 0,   0, 0};

u8 g_AreaScript14_8[AREA067_SCRIPT_14_8_BYTES] = {161, 1,   24, 32, 40,  48, 56,  161, 2, 222,
                                                  4,   161, 3,  24, 161, 99, 239, 0,   0, 0};

u8 g_AreaScript14_9[AREA067_SCRIPT_14_9_BYTES] = {161, 1,   24, 32, 40,  48, 56,  161, 2, 222,
                                                  5,   161, 3,  24, 161, 99, 239, 0,   0, 0};

u8 g_AreaScript14_10[AREA067_SCRIPT_14_10_BYTES] = {
    161, 12, 147, 0,   28,  159, 161, 14,  32,  40,  48,  56,  222, 9,   159, 160, 15,  161, 16,  14,
    72,  0,  0,   253, 160, 17,  161, 21,  14,  5,   0,   0,   84,  160, 22,  161, 25,  222, 6,   159,
    227, 11, 160, 26,  161, 27,  222, 6,   159, 160, 28,  161, 40,  228, 24,  95,  95,  95,  227, 14,
    222, 6,  159, 160, 41,  161, 45,  222, 6,   159, 160, 46,  161, 50,  222, 9,   159, 161, 99,  239};

u8 g_AreaScript14_11[AREA067_SCRIPT_14_11_BYTES] = {
    161, 12, 222, 7,  159, 161, 14,  32, 40,  48, 56,  161, 25, 222, 7,  159, 161, 40,  24, 161,
    41,  24, 14,  45, 0,   0,   88,  14, 1,   0,  0,   84,  14, 37,  0,  0,   88,  14,  1,  0,
    0,   84, 14,  45, 0,   0,   88,  14, 1,   0,  0,   84,  14, 37,  0,  0,   88,  14,  1,  0,
    0,   84, 227, 15, 160, 42,  161, 50, 222, 10, 159, 227, 21, 160, 60, 161, 99,  239, 0,  0};

u8 g_AreaScript14_12[AREA067_SCRIPT_14_12_BYTES] = {161, 12,  222, 8,   159, 160, 13,  161, 14, 32, 40,
                                                    48,  56,  161, 25,  222, 8,   159, 161, 40, 24, 161,
                                                    50,  222, 11,  159, 161, 99,  239, 0,   0,  0};

u8 g_AreaScript14_13[AREA067_SCRIPT_14_13_BYTES] = {
    13, 29, 0,   28, 0,   72, 161, 7,  147, 0,  28,  159, 88,  227, 26, 14,  51,  0,  0,   88, 14,  7,
    0,  0,  88,  14, 35,  0,  0,   88, 160, 8,  161, 10,  149, 0,   28, 159, 95,  95, 160, 11, 222, 1,
    95, 95, 228, 64, 48,  56, 160, 12, 14,  79, 0,   1,   161, 15,  14, 80,  0,   0,  253, 95, 228, 48,
    64, 72, 160, 16, 161, 18, 14,  35, 0,   0,  88,  14,  7,   0,   0,  84,  160, 20, 161, 20, 239, 0};

u8 g_AreaScript14_14[AREA067_SCRIPT_14_14_BYTES] = {
    13, 27,  0,  27, 0,   40,  161, 6,   14,  65,  0,   0,  253, 227, 25, 14,  39, 0,   0,  88, 160, 7,  161, 9,
    14, 106, 0,  0,  253, 227, 28,  160, 10,  161, 13,  14, 3,   0,   0,  95,  14, 47,  0,  0,  88,  14, 3,   0,
    0,  84,  14, 39, 0,   0,   88,  14,  3,   0,   0,   84, 14,  47,  0,  0,   88, 14,  3,  0,  0,   84, 14,  39,
    0,  0,   88, 14, 3,   0,   0,   84,  227, 30,  160, 14, 161, 16,  95, 95,  14, 31,  0,  0,  88,  14, 3,   0,
    0,  84,  14, 31, 0,   0,   88,  14,  3,   0,   0,   84, 95,  227, 31, 160, 17, 161, 20, 239};

u8 g_AreaScript14_15[AREA067_SCRIPT_14_15_BYTES] = {
    13,  29,  0,  26, 0,   72,  161, 5,   95, 95,  14,  35,  0,   0,  227, 24,  160, 6,   161, 8,   228, 64,
    56,  14,  49, 0,  0,   88,  14,  5,   0,  0,   227, 27,  228, 64, 72,  160, 9,   161, 10,  149, 0,   28,
    159, 161, 11, 64, 56,  161, 12,  145, 0,  28,  159, 64,  72,  14, 27,  0,   0,   227, 29,  160, 13,  161,
    14,  147, 0,  32, 159, 14,  35,  0,   0,  160, 15,  161, 17,  14, 7,   0,   0,   160, 18,  161, 20,  239};

u8 g_AreaScript14_16[AREA067_SCRIPT_14_16_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_17[AREA067_SCRIPT_14_17_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_18[AREA067_SCRIPT_14_18_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_19[AREA067_SCRIPT_14_19_BYTES] = {161, 2,   98,  84, 96, 82, 98,  84,  96,  82,  95,  98, 84, 96,
                                                    82,  162, 161, 3,  98, 84, 96,  82,  161, 4,   222, 16, 98, 84,
                                                    96,  82,  98,  84, 96, 82, 162, 161, 6,   217, 239, 0};

u8 g_AreaScript14_20[AREA067_SCRIPT_14_20_BYTES] = {161, 6, 217, 239};

u8 g_AreaScript14_21[AREA067_SCRIPT_14_21_BYTES] = {161, 6, 217, 239};

u8 g_AreaScript14_22[AREA067_SCRIPT_14_22_BYTES] = {161, 2, 98, 84, 96, 82, 98, 84, 96, 82, 227, 55, 161, 5, 239, 0};

u8 g_AreaScript14_23[AREA067_SCRIPT_14_23_BYTES] = {161, 5, 239, 0};

u8 g_AreaScript14_24[AREA067_SCRIPT_14_24_BYTES] = {13, 0, 0, 0, 0, 235, 255, 0};

u8* g_AreaScripts14[AREA067_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,
    g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,
    g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14,
    g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17, g_AreaScript14_18, g_AreaScript14_19,
    g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23, g_AreaScript14_24};

u8 g_AreaCameraScript0[AREA067_CAMERA_SCRIPT_0_BYTES] = {
    95, 95,  95,  31,  31,  31,  30, 160, 1,  95,  95,  95,  227, 1,  232, 4,   250, 5,   10, 5,  192, 250, 5,
    18, 5,   192, 160, 2,   250, 5,  44,  5,  192, 227, 2,   95,  95, 227, 3,   95,  95,  95, 95, 160, 3,   13,
    28, 0,   25,  0,   131, 160, 4,  161, 13, 13,  29,  0,   36,  0,  131, 160, 14,  161, 18, 13, 29,  0,   53,
    0,  131, 160, 19,  95,  95,  13, 28,  0,  25,  0,   131, 160, 20, 161, 40,  13,  28,  5,  25, 5,   131, 239};

u8* g_AreaCameraScripts[AREA067_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

/* D_801F5240 */
AreaDefRow g_AreaMaekyssGorgeDefRows[AREA067_MAEKYSS_GORGE_DEF_ROWS_COUNT] = {
    {{32, 0, 0, 0},   (PanelPiece*)AREA_PANEL_BASE          },
    {{30, 0, 0, 0},   (PanelPiece*)(AREA_PANEL_BASE + 0x500)},
    {{15, 0, 0, 0},   (PanelPiece*)(AREA_PANEL_BASE + 0x9B0)},
    {{72, 0, 3, 128}, (PanelPiece*)(AREA_PANEL_BASE + 0xC08)},
};

PORT(const)
Callback g_AreaAreaScripts[AREA067_AREA_SCRIPTS_COUNT] = {
    Area_PinActorDrawLayer,    Area_Actor0StepRight,      Area_SpawnType2DAtFocus,   Area_SpawnPartySlot0Actor,
    Area_SpawnPartySlot1Actor, Area_SpawnPartySlot2Actor, Area_ClaimPartySlot0Type3, Area_ClaimPartySlot1Type3,
    Area_ClaimPartySlot2Type3, Area_ClaimPartySlot0Type1, Area_ClaimPartySlot1Type1, Area_ClaimPartySlot2Type1,
    Area_Actor0StepLeft,       Area_Actor1StepRight,      Area_Actor1StepLeft,       Area_StopSequence,
    Area_ClaimPartySlot0Type4, Area_GorgeInteractPeco,    Area_GorgeClearCellCode};

u8 g_AreaSetupChain0[AREA067_SETUP_CHAIN_0_BYTES] = {241, 2, 5, 208, 0, 0, 34, 253, 208, 0, 0, 38, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA067_SETUP_CHAIN_1_BYTES] = {241, 2,  5,   208, 0,   0, 35,  253, 208, 0,
                                                     0,   39, 208, 8,   128, 2, 254, 255, 0,   0};

u8 g_AreaSetupChain2[AREA067_SETUP_CHAIN_2_BYTES] = {241, 2, 5, 208, 0, 0, 36, 253, 208, 0, 0, 40, 254, 255, 0, 0};

u8 g_AreaSetupChain3[AREA067_SETUP_CHAIN_3_BYTES] = {241, 2, 5, 208, 0, 0, 37, 253, 208, 0, 0, 41, 254, 255, 0, 0};

u8 g_AreaSetupChain4[AREA067_SETUP_CHAIN_4_BYTES] = {208, 0, 255, 255, 208, 8, 128, 4, 255, 0, 0, 0};

u8 g_AreaSetupChain5[AREA067_SETUP_CHAIN_5_BYTES] = {241, 11, 7,   241, 11,  0,   208, 0,   32,  248, 253,
                                                     208, 0,  32,  249, 208, 8,   128, 31,  254, 253, 208,
                                                     0,   32, 249, 208, 8,   128, 31,  254, 255, 0};

u8* g_AreaSetupLists[AREA067_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3, g_AreaSetupChain4, g_AreaSetupChain5};

PORT(const)
Callback g_AreaSteps[AREA067_STEPS_COUNT] = {Area_AnswerPickMessageScript, UI_MessageAnswerSet,
                                             Area_AnswerGorgeScript5};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaMaekyssGorgeDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[7],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       3,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F5384 */
u16 g_AreaMaekyssGorgePickMessages[AREA067_MAEKYSS_GORGE_PICK_MESSAGES_COUNT] = {47, 48, 49, 50, 51, 52};

/* D_801F5390 */
u16 g_AreaMaekyssGorgeAnswerMessages[AREA067_MAEKYSS_GORGE_ANSWER_MESSAGES_COUNT] = {56, 57, 58, 59, 60, 61};

/* D_801F539C */
u16 g_AreaMaekyssGorgePromptMessages[AREA067_MAEKYSS_GORGE_PROMPT_MESSAGES_COUNT] = {62, 63};

/* D_801F53A0 */
s32 g_AreaMaekyssGorgeRippleCellX = 0;

/* D_801F53A4 */
s32 g_AreaMaekyssGorgeRippleCellY = 0;
