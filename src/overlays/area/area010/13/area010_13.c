/* area010: one source file; the bytes show no boundary inside this image. */
#include "area010_13.h"

#define AREA010_EXITS_BYTES           192
#define AREA010_UNK_2_C_BYTES         40
#define AREA010_SETUP_STREAM_BYTES    332
#define AREA010_SCRIPT_0_BYTES        40
#define AREA010_SCRIPT_1_BYTES        68
#define AREA010_SCRIPT_2_BYTES        28
#define AREA010_SCRIPT_3_BYTES        56
#define AREA010_SCRIPT_4_BYTES        88
#define AREA010_SCRIPT_5_BYTES        8
#define AREA010_SCRIPT_7_BYTES        8
#define AREA010_SCRIPT_6_BYTES        60
#define AREA010_SCRIPT_8_BYTES        88
#define AREA010_SCRIPT_9_BYTES        12
#define AREA010_SCRIPT_10_BYTES       4
#define AREA010_SCRIPT_11_BYTES       36
#define AREA010_SCRIPT_12_BYTES       132
#define AREA010_SCRIPT_13_BYTES       4
#define AREA010_SCRIPT_14_BYTES       4
#define AREA010_SCRIPT_15_BYTES       64
#define AREA010_SCRIPT_16_BYTES       8
#define AREA010_SCRIPTS_COUNT         17
#define AREA010_CAMERA_SCRIPT_0_BYTES 20
#define AREA010_CAMERA_SCRIPTS_COUNT  1
#define AREA010_SETUP_CHAIN_0_BYTES   16
#define AREA010_SETUP_CHAIN_1_BYTES   20
#define AREA010_SETUP_CHAIN_2_BYTES   20
#define AREA010_SETUP_CHAIN_3_BYTES   12
#define AREA010_SETUP_CHAIN_4_BYTES   16
#define AREA010_SETUP_CHAIN_5_BYTES   16
#define AREA010_SETUP_LISTS_COUNT     6
#define AREA010_SCRIPT_14_0_BYTES     4
#define AREA010_SCRIPT_14_1_BYTES     8
#define AREA010_SCRIPT_14_2_BYTES     8
#define AREA010_SCRIPT_14_3_BYTES     8
#define AREA010_SCRIPT_14_4_BYTES     4
#define AREA010_SCRIPT_14_5_BYTES     4
#define AREA010_SCRIPT_14_6_BYTES     8
#define AREA010_SCRIPT_14_7_BYTES     4
#define AREA010_SCRIPT_14_8_BYTES     4
#define AREA010_SCRIPT_14_9_BYTES     8
#define AREA010_SCRIPT_14_10_BYTES    4
#define AREA010_SCRIPT_14_11_BYTES    8
#define AREA010_SCRIPT_14_12_BYTES    44
#define AREA010_SCRIPT_14_13_BYTES    88
#define AREA010_SCRIPT_14_19_BYTES    52
#define AREA010_SCRIPT_14_20_BYTES    56
#define AREA010_SCRIPT_14_14_BYTES    12
#define AREA010_SCRIPT_14_15_BYTES    12
#define AREA010_SCRIPT_14_16_BYTES    12
#define AREA010_SCRIPT_14_17_BYTES    12
#define AREA010_SCRIPT_14_21_BYTES    20
#define AREA010_SCRIPT_14_22_BYTES    16
#define AREA010_SCRIPT_14_18_BYTES    36
#define AREA010_SCRIPT_14_23_BYTES    16
#define AREA010_SCRIPT_14_29_BYTES    16
#define AREA010_SCRIPT_14_24_BYTES    12
#define AREA010_SCRIPT_14_25_BYTES    16
#define AREA010_SCRIPT_14_26_BYTES    12
#define AREA010_SCRIPT_14_27_BYTES    12
#define AREA010_SCRIPT_14_28_BYTES    16
#define AREA010_SCRIPT_14_30_BYTES    16
#define AREA010_SCRIPT_14_31_BYTES    4
#define AREA010_SCRIPTS_14_COUNT      32
#define AREA010_STEPS_COUNT           5

/* func_801F2C04 */
/* func_801F2C44 */
/* func_801F2C84 */
#include "overlays/area/shared/Area_AnswerValue.inc.c"

/* func_801F2C44 */

/* func_801F2C84 */

/* func_801F2CB0 */
MATCH static void Area_AnswerPickReply(void) {
    g_UIMessageState.request = g_AreaAnswerReplies[g_UIMessageChoice];
}

/* func_801F2CDC */
MATCH static void Area_SpawnSparkColumn(void) {
    SpawnedActor* slot;
    s32           index;

    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        slot               = &g_SpawnedActors[index];
        slot->header.flags = ACTOR_FLAG_IN_USE;
        slot->type         = 0x1C;
        slot->pos.x.fixed  = SELF(Actor)->pos.x.fixed;
        slot->pos.y.fixed  = SELF(Actor)->pos.y.fixed;
    }
}

u8 g_AreaExits[AREA010_EXITS_BYTES] = {
    11,  14, 10, 0, 0,   77,  128, 7,  1, 1, 3, 0, 13,  14, 10, 0, 0,   87,  128, 7,  1, 1, 7, 0,
    16,  14, 10, 0, 0,   88,  128, 36, 0, 1, 7, 0, 11,  31, 10, 0, 128, 112, 0,   43, 0, 3, 1, 0,
    9,   48, 9,  0, 128, 20,  0,   4,  0, 3, 5, 0, 59,  32, 8,  0, 0,   2,   128, 48, 1, 3, 3, 0,
    76,  7,  10, 0, 0,   10,  0,   14, 1, 2, 7, 0, 80,  9,  10, 0, 0,   80,  128, 37, 1, 2, 3, 0,
    88,  7,  10, 0, 0,   14,  0,   14, 1, 2, 3, 0, 79,  37, 10, 0, 0,   79,  128, 9,  1, 2, 7, 0,
    84,  42, 10, 0, 128, 112, 0,   4,  0, 2, 5, 0, 89,  36, 10, 0, 0,   16,  0,   13, 1, 2, 1, 0,
    106, 6,  10, 0, 0,   111, 128, 27, 1, 2, 3, 0, 112, 3,  10, 0, 128, 84,  0,   41, 0, 2, 1, 0,
    110, 27, 10, 0, 0,   105, 128, 6,  1, 2, 7, 0, 112, 44, 10, 0, 0,   12,  0,   32, 0, 2, 5, 0};

u8 g_AreaUnk2C[AREA010_UNK_2_C_BYTES] = {79, 32, 1, 2, 5,  4,  0, 0, 86, 32,  1, 2, 6,   28, 3, 0, 113, 27,  1, 2,
                                         7,  3,  0, 0, 82, 32, 1, 3, 4,  128, 0, 0, 110, 4,  1, 2, 4,   128, 0, 0};

u8 g_AreaSetupStream[AREA010_SETUP_STREAM_BYTES] = {
    16, 2,   0,   0,  1,   1,   0,   56,  0,   32,  6,   0,   0,   88,  128, 0,   241, 2,   1,   253, 16, 0,   104, 0,
    1,  1,   5,   39, 5,   29,  6,   0,   0,   88,  128, 4,   16,  0,   50,  0,   1,   1,   5,   48,  5,  21,  6,   0,
    0,  88,  128, 5,  254, 244, 8,   246, 2,   54,  0,   2,   0,   3,   3,   1,   78,  1,   4,   6,   0,  0,   1,   128,
    1,  0,   1,   54, 0,   2,   0,   3,   3,   1,   84,  1,   4,   6,   0,   0,   1,   128, 2,   0,   1,  0,   0,   75,
    0,  3,   3,   0,  86,  0,   4,   4,   2,   0,   73,  128, 3,   16,  248, 245, 241, 2,   1,   244, 4,  246, 0,   0,
    0,  37,  0,   1,  1,   0,   43,  0,   42,  4,   2,   0,   88,  0,   1,   0,   192, 0,   248, 246, 1,  101, 3,   1,
    1,  0,   82,  0,  35,  4,   2,   0,   192, 0,   1,   1,   2,   5,   0,   37,  0,   1,   1,   0,   89, 0,   36,  4,
    2,  0,   201, 0,  1,   2,   248, 246, 2,   97,  4,   1,   1,   0,   78,  0,   6,   4,   2,   0,   64, 0,   1,   3,
    1,  103, 3,   1,  1,   0,   80,  0,   4,   4,   2,   0,   64,  0,   1,   4,   2,   96,  9,   1,   1,  0,   79,  0,
    5,  4,   2,   0,  64,  0,   1,   5,   0,   248, 246, 3,   0,   0,   226, 0,   1,   1,   0,   96,  0,  9,   4,   2,
    0,  200, 0,   1,  6,   96,  9,   1,   1,   0,   96,  0,   20,  4,   2,   0,   64,  0,   1,   7,   0,  0,   2,   97,
    0,  1,   1,   5,  95,  5,   16,  4,   2,   0,   73,  0,   1,   8,   248, 246, 4,   0,   0,   2,   0,  1,   1,   0,
    96, 0,   17,  4,  2,   0,   1,   0,   1,   9,   248, 245, 254, 240, 8,   0,   144, 0,   75,  0,   0,  50,  0,   8,
    2,  88,  0,   0,  0,   144, 0,   79,  0,   0,   38,  0,   6,   3,   14,  0,   0,   1,   254, 255};

u8 g_AreaScript0[AREA010_SCRIPT_0_BYTES] = {12, 0,  14, 0,   1,   1,  160, 0,   30,  238, 227, 1,  238, 26,
                                            90, 26, 90, 238, 227, 2,  238, 162, 26,  90,  26,  90, 26,  90,
                                            26, 90, 26, 95,  95,  95, 95,  95,  230, 0,   0,   0};

u8 g_AreaScript1[AREA010_SCRIPT_1_BYTES] = {
    12, 0,   14,  75, 1,   1, 160, 0, 95,  227, 3,   95,  95, 95,  95,  178, 0,  95,  227, 4,   95,  95,  145,
    0,  30,  14,  76, 1,   1, 227, 5, 228, 46,  14,  23,  0,  0,   162, 227, 6,  161, 2,   227, 7,   147, 0,
    32, 159, 227, 8,  227, 9, 147, 0, 32,  159, 162, 232, 4,  228, 62,  78,  74, 162, 79,  79,  230, 0};

u8 g_AreaScript2[AREA010_SCRIPT_2_BYTES] = {14, 0, 0,   1,   10, 0,   80,  4,   6, 10,  64, 0,  64,  1,
                                            10, 1, 238, 161, 1,  235, 162, 161, 3, 238, 76, 76, 255, 0};

u8 g_AreaScript3[AREA010_SCRIPT_3_BYTES] = {161, 1, 14,  45,  0,   0,   90,  14,  37, 0,  0,   90,  14,  1,
                                            0,   0, 227, 11,  162, 161, 3,   14,  86, 0,  1,   227, 13,  14,
                                            1,   0, 0,   162, 161, 5,   228, 32,  40, 48, 62,  82,  14,  49,
                                            0,   0, 162, 161, 7,   227, 14,  228, 48, 42, 162, 46,  230, 0};

u8 g_AreaScript4[AREA010_SCRIPT_4_BYTES] = {
    12,  0,  160, 0,  95, 95,  95, 95,  14,  51,  0,   0,   227, 10, 162, 161, 2,  14, 7,   0,   0, 95,
    227, 12, 228, 64, 56, 14,  25, 0,   0,   95,  95,  162, 161, 4,  228, 56,  64, 72, 14,  35,  0, 0,
    90,  14, 7,   0,  0,  95,  95, 162, 161, 6,   14,  51,  0,   0,  162, 161, 8,  14, 7,   0,   0, 95,
    95,  14, 35,  0,  0,  227, 15, 95,  95,  228, 162, 64,  60,  66, 60,  232, 3,  44, 162, 230, 0, 0};

u8 g_AreaScript5[AREA010_SCRIPT_5_BYTES] = {14, 130, 0, 1, 255, 0, 0, 0};

u8 g_AreaScript7[AREA010_SCRIPT_7_BYTES] = {14, 130, 0, 1, 255, 0, 0, 0};

u8 g_AreaScript6[AREA010_SCRIPT_6_BYTES] = {232, 1,   14,  1,   1,   1,   12,  0,  160, 0,  63,  63,  238, 14, 0,
                                            1,   0,   253, 95,  95,  227, 16,  14, 2,   1,  0,   253, 227, 17, 14,
                                            3,   1,   0,   253, 227, 18,  14,  4,  1,   0,  253, 192, 0,   0,  0,
                                            1,   194, 1,   1,   1,   2,   252, 30, 235, 95, 95,  162, 230, 0,  0};

u8 g_AreaScript8[AREA010_SCRIPT_8_BYTES] = {
    161, 2, 222, 0,   95, 95, 130, 95,  95,  95,  95, 95, 95,  95, 95,  95, 95, 95, 95,  95,  95, 95,
    14,  1, 0,   0,   88, 14, 0,   0,   0,   84,  14, 2,  0,   0,  88,  14, 0,  0,  0,   84,  14, 3,
    0,   0, 88,  227, 19, 14, 4,   0,   0,   253, 14, 5,  0,   0,  253, 14, 6,  0,  0,   253, 14, 7,
    0,   0, 253, 14,  0,  0,  0,   253, 244, 254, 0,  60, 227, 20, 253, 95, 95, 95, 162, 255, 0,  0};

u8 g_AreaScript9[AREA010_SCRIPT_9_BYTES] = {12, 0, 160, 0, 95, 95, 227, 21, 162, 230, 0, 0};

u8 g_AreaScript10[AREA010_SCRIPT_10_BYTES] = {230, 0, 0, 0};

u8 g_AreaScript11[AREA010_SCRIPT_11_BYTES] = {161, 5,  30,  227, 30, 162, 161, 7,  21,  19,  24, 162,
                                              161, 11, 14,  29,  0,  0,   88,  14, 1,   0,   0,  82,
                                              232, 4,  228, 44,  44, 27,  27,  74, 162, 255, 0,  0};

u8 g_AreaScript12[AREA010_SCRIPT_12_BYTES] = {
    160, 0,  95,  95,  95,  95,  227, 28,  162, 161, 2,   14,  64, 0,   0,   253, 227, 29,  177, 3,   81, 162,
    161, 4,  14,  31,  0,   0,   253, 162, 161, 6,   147, 0,   48, 159, 14,  47,  0,   0,   88,  14,  3,  0,
    0,   84, 14,  39,  0,   0,   14,  3,   0,   0,   84,  227, 31, 162, 227, 32,  161, 8,   147, 0,   48, 159,
    228, 48, 56,  227, 33,  14,  33,  0,   0,   88,  14,  5,   0,  0,   84,  14,  33,  0,   0,   88,  14, 5,
    0,   0,  84,  227, 34,  178, 0,   162, 161, 10,  228, 48,  40, 14,  39,  0,   0,   253, 227, 35,  14, 64,
    0,   0,  253, 95,  227, 36,  14,  3,   0,   0,   90,  14,  39, 0,   0,   90,  227, 37,  162, 255, 0,  0};

u8 g_AreaScript13[AREA010_SCRIPT_13_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript14[AREA010_SCRIPT_14_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript15[AREA010_SCRIPT_15_BYTES] = {232, 2,  160, 0,  95, 95, 227, 45, 95, 162, 226, 0,  49,  4,  1,   3,
                                              0,   20, 0,   59, 34, 88, 26,  88, 76, 88,  66,  88, 58,  88, 44,  88,
                                              34,  88, 26,  88, 76, 88, 66,  88, 58, 88,  44,  88, 34,  88, 26,  88,
                                              76,  88, 66,  88, 58, 88, 44,  88, 1,  255, 213, 40, 227, 50, 162, 255};

u8 g_AreaScript16[AREA010_SCRIPT_16_BYTES] = {244, 0, 0, 0, 255, 0, 0, 0};

u8* g_AreaScripts[AREA010_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,
    g_AreaScript6,  g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11,
    g_AreaScript12, g_AreaScript13, g_AreaScript14, g_AreaScript15, g_AreaScript16};

u8 g_AreaCameraScript0[AREA010_CAMERA_SCRIPT_0_BYTES] = {232, 2,  161, 1,  242, 0,   34, 242, 7, 23,
                                                         95,  95, 95,  95, 162, 246, 2,  239, 0, 0};

u8* g_AreaCameraScripts[AREA010_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA010_SETUP_CHAIN_0_BYTES] = {240, 2, 28, 208, 0, 0, 26, 253, 208, 0, 0, 25, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA010_SETUP_CHAIN_1_BYTES] = {241, 11,  9,   208, 0, 0,  27,  208, 8, 128,
                                                     2,   253, 208, 0,   0, 56, 254, 255, 0, 0};

u8 g_AreaSetupChain2[AREA010_SETUP_CHAIN_2_BYTES] = {241, 11,  9,   208, 0, 0,  27,  208, 8, 128,
                                                     3,   253, 208, 0,   0, 56, 254, 255, 0, 0};

u8 g_AreaSetupChain3[AREA010_SETUP_CHAIN_3_BYTES] = {208, 0, 0, 65, 208, 8, 128, 4, 255, 0, 0, 0};

u8 g_AreaSetupChain4[AREA010_SETUP_CHAIN_4_BYTES] = {241, 11, 9, 208, 0, 0, 58, 253, 208, 0, 0, 57, 254, 255, 0, 0};

u8 g_AreaSetupChain5[AREA010_SETUP_CHAIN_5_BYTES] = {241, 11, 9, 208, 0, 0, 67, 253, 208, 0, 0, 66, 254, 255, 0, 0};

u8* g_AreaSetupLists[AREA010_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3, g_AreaSetupChain4, g_AreaSetupChain5};

u8 g_AreaScript14_0[AREA010_SCRIPT_14_0_BYTES] = {129, 0, 0, 0};

u8 g_AreaScript14_1[AREA010_SCRIPT_14_1_BYTES] = {3, 0, 3, 4, 1, 7, 8, 0};

u8 g_AreaScript14_2[AREA010_SCRIPT_14_2_BYTES] = {2, 0, 3, 2, 3, 0, 0, 0};

u8 g_AreaScript14_3[AREA010_SCRIPT_14_3_BYTES] = {2, 0, 3, 4, 5, 0, 0, 0};

u8 g_AreaScript14_4[AREA010_SCRIPT_14_4_BYTES] = {129, 5, 0, 0};

u8 g_AreaScript14_5[AREA010_SCRIPT_14_5_BYTES] = {129, 6, 0, 0};

u8 g_AreaScript14_6[AREA010_SCRIPT_14_6_BYTES] = {2, 0, 3, 9, 10, 0, 0, 0};

u8 g_AreaScript14_7[AREA010_SCRIPT_14_7_BYTES] = {129, 11, 0, 0};

u8 g_AreaScript14_8[AREA010_SCRIPT_14_8_BYTES] = {130, 12, 13, 0};

u8 g_AreaScript14_9[AREA010_SCRIPT_14_9_BYTES] = {3, 4, 0, 3, 14, 15, 16, 0};

u8 g_AreaScript14_10[AREA010_SCRIPT_14_10_BYTES] = {129, 17, 0, 0};

u8 g_AreaScript14_11[AREA010_SCRIPT_14_11_BYTES] = {2, 0, 3, 18, 19, 0, 0, 0};

u8 g_AreaScript14_12[AREA010_SCRIPT_14_12_BYTES] = {
    13,  82,  1,   35, 0,   56, 161, 1,   14,  23,  0,  0,   253, 95,  95, 162, 161, 3,   14,  5, 0, 0,
    253, 162, 161, 9,  147, 0,  32,  159, 162, 161, 12, 228, 40,  227, 38, 95,  95,  162, 239, 0, 0, 0};

u8 g_AreaScript14_13[AREA010_SCRIPT_14_13_BYTES] = {
    13,  83,  0,  35, 0,   56,  161, 1,  14, 49, 0,  0,  162, 161, 3,   14, 5,   0,   0,  227, 39,  162,
    161, 6,   14, 49, 0,   0,   84,  14, 5,  0,  0,  84, 14,  41,  0,   0,  84,  14,  5,  0,   0,   227,
    40,  14,  49, 0,  0,   84,  14,  5,  0,  0,  84, 14, 41,  0,   0,   84, 14,  5,   0,  0,   162, 161,
    8,   147, 0,  30, 159, 162, 161, 12, 14, 49, 0,  0,  253, 88,  161, 13, 162, 161, 14, 239, 0,   0};

u8 g_AreaScript14_19[AREA010_SCRIPT_14_19_BYTES] = {
    13, 84, 0, 38, 0, 24,  161, 2,   14, 29, 0,  0,  90, 14,  1,  0,  0,  162, 161, 5,   14,  45, 0,   0,   162, 161,
    7,  14, 1, 0,  0, 161, 10,  228, 42, 30, 74, 64, 56, 161, 11, 14, 80, 0,   0,   162, 227, 43, 162, 161, 14,  239};

u8 g_AreaScript14_20[AREA010_SCRIPT_14_20_BYTES] = {13,  82,  0,  38, 0, 24, 160, 0,   95,  95,  95,  95, 14,  29,
                                                    0,   0,   90, 14, 1, 0,  0,   162, 161, 4,   14,  37, 0,   0,
                                                    162, 161, 7,  14, 1, 0,  0,   227, 41,  162, 161, 9,  228, 74,
                                                    30,  42,  14, 31, 0, 0,  162, 227, 42,  162, 161, 14, 239, 0};

u8 g_AreaScript14_14[AREA010_SCRIPT_14_14_BYTES] = {13, 83, 0, 38, 0, 24, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_15[AREA010_SCRIPT_14_15_BYTES] = {13, 99, 0, 99, 0, 56, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_16[AREA010_SCRIPT_14_16_BYTES] = {160, 0, 232, 2, 75, 160, 1, 74, 161, 99, 239, 0};

u8 g_AreaScript14_17[AREA010_SCRIPT_14_17_BYTES] = {13, 99, 0, 99, 0, 56, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_21[AREA010_SCRIPT_14_21_BYTES] = {13, 77, 0,   8, 0,  72,  251, 160, 0,   161,
                                                    1,  48, 147, 0, 28, 159, 227, 53,  162, 239};

u8 g_AreaScript14_22[AREA010_SCRIPT_14_22_BYTES] = {13, 82, 0, 9, 0, 72, 79, 88, 227, 52, 162, 161, 99, 239, 0, 0};

u8 g_AreaScript14_18[AREA010_SCRIPT_14_18_BYTES] = {12, 1,  13,  79,  0,  5,  0,   14,  130, 0,   1,  160,
                                                    0,  95, 95,  227, 22, 14, 131, 0,   1,   253, 95, 95,
                                                    95, 95, 228, 232, 1,  44, 162, 161, 1,   239, 0,  0};

u8 g_AreaScript14_23[AREA010_SCRIPT_14_23_BYTES] = {13, 80, 0, 5, 0, 48, 95, 95, 95, 227, 64, 160, 1, 239, 0, 0};

u8 g_AreaScript14_29[AREA010_SCRIPT_14_29_BYTES] = {13, 83, 0, 5, 0, 48, 95, 95, 95, 227, 64, 160, 1, 239, 0, 0};

u8 g_AreaScript14_24[AREA010_SCRIPT_14_24_BYTES] = {13, 80, 0, 5, 0, 56, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_25[AREA010_SCRIPT_14_25_BYTES] = {13, 83, 0, 5, 0, 56, 95, 95, 95, 227, 64, 162, 161, 1, 239, 0};

u8 g_AreaScript14_26[AREA010_SCRIPT_14_26_BYTES] = {13, 81, 0, 8, 0, 24, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_27[AREA010_SCRIPT_14_27_BYTES] = {13, 80, 0, 5, 0, 56, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_28[AREA010_SCRIPT_14_28_BYTES] = {13, 83, 0, 5, 0, 72, 95, 95, 95, 227, 64, 162, 161, 1, 239, 0};

u8 g_AreaScript14_30[AREA010_SCRIPT_14_30_BYTES] = {160, 5,   161, 6,   16, 147, 0,  28,
                                                    159, 227, 51,  160, 10, 161, 99, 239};

u8 g_AreaScript14_31[AREA010_SCRIPT_14_31_BYTES] = {161, 99, 239, 0};

u8* g_AreaScripts14[AREA010_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31};

PORT(const)
Callback g_AreaSteps[AREA010_STEPS_COUNT] = {Area_AnswerSelectValue, Area_AnswerValueAlt, Area_AnswerPickMessage,
                                             Area_AnswerPickReply, Area_SpawnSparkColumn};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaScript14_0,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[12],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       15,
                       4,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[4],
                       NULL};

/* D_801F362C */
u16 g_AreaAnswerMessages[AREA010_ANSWER_MESSAGE_COUNT] = {59, 60, 61, 62};
/* D_801F3634 */
u16 g_AreaAnswerReplies[AREA010_ANSWER_REPLIES_COUNT]  = {68, 69, 70, 71};
