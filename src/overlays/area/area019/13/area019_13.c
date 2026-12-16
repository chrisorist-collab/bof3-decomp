/* area019: one source file; the bytes show no boundary inside this image. */
#include "area019_13.h"

#define AREA019_EXITS_BYTES           36
#define AREA019_UNK_2_C_BYTES         8
#define AREA019_SETUP_STREAM_BYTES    116
#define AREA019_SCRIPT_0_BYTES        76
#define AREA019_SCRIPT_1_BYTES        4
#define AREA019_SCRIPTS_COUNT         2
#define AREA019_SETUP_CHAIN_0_BYTES   4
#define AREA019_SETUP_LISTS_COUNT     1
#define AREA019_SCRIPT_14_0_BYTES     8
#define AREA019_SCRIPT_14_1_BYTES     8
#define AREA019_SCRIPT_14_2_BYTES     60
#define AREA019_SCRIPT_14_3_BYTES     56
#define AREA019_SCRIPT_14_4_BYTES     56
#define AREA019_SCRIPT_14_5_BYTES     280
#define AREA019_SCRIPT_14_6_BYTES     144
#define AREA019_SCRIPT_14_7_BYTES     144
#define AREA019_SCRIPTS_14_COUNT      8
#define AREA019_CAMERA_SCRIPT_0_BYTES 56
#define AREA019_CAMERA_SCRIPT_1_BYTES 8
#define AREA019_CAMERA_SCRIPT_2_BYTES 8
#define AREA019_CAMERA_SCRIPT_3_BYTES 4
#define AREA019_CAMERA_SCRIPT_4_BYTES 4
#define AREA019_CAMERA_SCRIPT_5_BYTES 16
#define AREA019_CAMERA_SCRIPTS_COUNT  6
#define AREA019_AREA_SCRIPTS_COUNT    8

/* func_801F2C04 */
MATCH static void Area_PushCameraOut(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetZ += 0xA00;
}

/* func_801F2C2C */
MATCH static void Area_PullCameraIn(void) {
    g_AreaCameraRefreshCount = 2;
    g_AreaCameraOffsetZ -= 0xA00;
}

/* func_801F2C54 */
MATCH static void Area_PanRoadForward(void) {
    Area_ScrollStartRoute(1);
}

/* func_801F2C74 */
MATCH static void Area_PanRoadBack(void) {
    Area_ScrollStartRoute(2);
}

/* func_801F2C94 */
MATCH static void Area_PanRoadLeft(void) {
    Area_ScrollStartRoute(3);
}

/* func_801F2CB4 */
MATCH static void Area_PanRoadRight(void) {
    Area_ScrollStartRoute(4);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_UnblockYraalRoad.inc.c"

/* func_801F2D6C */
/* Stops the music sequence. */
/* func_801F2D6C */
MATCH static void Area_StopSequence(void) {
    SND_SeqStop(0, 0);
}

u8 g_AreaExits[AREA019_EXITS_BYTES] = {1, 27, 33, 0, 0, 56, 0,  30, 1,  2, 4, 0,  31, 2,  45, 0, 0, 40,
                                       0, 61, 0,  2, 4, 0,  31, 77, 33, 0, 0, 59, 0,  32, 0,  2, 4, 0};

u8 g_AreaUnk2C[AREA019_UNK_2_C_BYTES] = {26, 32, 135, 1, 0, 128, 1, 0};

u8 g_AreaSetupStream[AREA019_SETUP_STREAM_BYTES] = {
    0, 0, 33, 0, 3,   3,  0,  28,  0, 72, 4, 2,  0,  8,  0,  20, 1, 16, 0, 79, 0,  1, 1,  0,   31,  0,   77, 6,   0,
    0, 9, 0,  1, 16,  0,  79, 0,   1, 1,  0, 32, 0,  77, 6,  0,  0, 9,  0, 1,  16, 0, 79, 0,   1,   1,   0,  31,  0,
    2, 6, 0,  0, 9,   0,  42, 16,  0, 79, 0, 1,  1,  0,  32, 0,  2, 6,  0, 0,  9,  0, 42, 144, 0,   79,  0,  0,   21,
    0, 5, 13, 1, 255, 16, 1,  241, 2, 3,  1, 0,  51, 0,  1,  1,  0, 25, 0, 29, 4,  2, 0,  193, 255, 255, 0,  254, 255};

u8 g_AreaScript0[AREA019_SCRIPT_0_BYTES] = {
    161, 10,  235, 161, 11,  222, 2,   47,  47,  26,  222, 3,  31, 29,  31,  31,  161, 15, 26,
    146, 0,   42,  159, 56,  227, 34,  222, 4,   162, 14,  10, 1,  0,   253, 162, 161, 18, 95,
    14,  1,   1,   0,   253, 227, 35,  162, 161, 20,  14,  9,  1,  0,   253, 14,  7,   1,  0,
    253, 162, 227, 36,  160, 22,  161, 23,  228, 24,  31,  31, 31, 222, 5,   162, 230, 0,  0};

u8 g_AreaScript1[AREA019_SCRIPT_1_BYTES] = {222, 6, 255, 0};

u8* g_AreaScripts[AREA019_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1};

u8 g_AreaSetupChain0[AREA019_SETUP_CHAIN_0_BYTES] = {240, 2, 2, 255};

u8* g_AreaSetupLists[AREA019_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

u8 g_AreaScript14_0[AREA019_SCRIPT_14_0_BYTES] = {3, 0, 4, 3, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA019_SCRIPT_14_1_BYTES] = {3, 0, 4, 3, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA019_SCRIPT_14_2_BYTES] = {195, 1,   0,  0,   0,   0,  161, 31, 13, 31, 0,   28, 0,   24,  161,
                                                  32,  195, 0,  0,   0,   0,  0,   14, 29, 0,  0,   84, 14,  1,   0,
                                                  0,   82,  14, 29,  0,   0,  84,  14, 1,  0,  0,   82, 162, 161, 34,
                                                  228, 16,  72, 162, 161, 38, 14,  43, 0,  0,  161, 42, 239, 0,   0};

u8 g_AreaScript14_3[AREA019_SCRIPT_14_3_BYTES] = {195, 1,  0,   0,   0,   0,   161, 31,  201, 1,   13,  30,  0,  27,
                                                  0,   40, 161, 32,  195, 0,   0,   0,   0,   0,   161, 35,  14, 90,
                                                  0,   0,  253, 227, 24,  162, 161, 37,  228, 16,  72,  32,  24, 14,
                                                  21,  0,  0,   162, 227, 25,  162, 161, 42,  201, 0,   239, 0,  0};

u8 g_AreaScript14_4[AREA019_SCRIPT_14_4_BYTES] = {195, 1,  0,   0,   0,   0,   161, 31, 13,  31, 0,   26, 0,   40,
                                                  161, 32, 195, 0,   0,   0,   0,   0,  161, 33, 32,  40, 48,  56,
                                                  227, 23, 64,  72,  162, 161, 36,  14, 35,  0,  0,   88, 14,  7,
                                                  0,   0,  84,  162, 161, 38,  14,  51, 0,   0,  161, 42, 239, 0};

u8 g_AreaScript14_5[AREA019_SCRIPT_14_5_BYTES] = {
    160, 0,   227, 26,  162, 161, 2,   227, 27,  13,  22,  0,   15,  0,   24,  162, 161, 4,   227, 28,  14,  45,
    0,   0,   84,  14,  1,   0,   0,   82,  14,  37,  0,   0,   84,  14,  1,   0,   0,   82,  14,  45,  0,   0,
    84,  14,  1,   0,   0,   82,  14,  37,  0,   0,   84,  14,  1,   0,   0,   82,  95,  14,  45,  0,   0,   84,
    14,  1,   0,   0,   82,  14,  37,  0,   0,   84,  14,  1,   0,   0,   82,  14,  45,  0,   0,   84,  14,  1,
    0,   0,   82,  14,  37,  0,   0,   84,  14,  1,   0,   0,   82,  162, 161, 6,   148, 0,   24,  159, 162, 161,
    8,   147, 0,   32,  159, 162, 161, 10,  149, 0,   28,  159, 228, 32,  40,  48,  56,  162, 14,  33,  0,   0,
    161, 12,  217, 227, 32,  162, 148, 4,   20,  159, 14,  49,  0,   0,   84,  14,  5,   0,   0,   84,  14,  41,
    0,   0,   84,  14,  5,   0,   0,   84,  14,  49,  0,   0,   84,  14,  5,   0,   0,   84,  14,  41,  0,   0,
    84,  14,  5,   0,   0,   84,  14,  49,  0,   0,   84,  14,  5,   0,   0,   84,  14,  41,  0,   0,   84,  14,
    5,   0,   0,   84,  228, 232, 5,   161, 14,  40,  14,  31,  0,   0,   145, 0,   27,  178, 0,   228, 47,  47,
    44,  162, 178, 1,   14,  77,  0,   2,   6,   253, 253, 161, 17,  95,  14,  3,   0,   0,   253, 162, 161, 19,
    147, 0,   30,  159, 162, 161, 22,  162, 14,  31,  0,   0,   161, 28,  228, 232, 4,   13,  22,  0,   22,  0,
    30,  30,  26,  162, 161, 33,  147, 0,   28,  159, 162, 161, 34,  239, 0,   0};

u8 g_AreaScript14_6[AREA019_SCRIPT_14_6_BYTES] = {
    161, 2,   13,  21,  5,   14,  0,  40,  161, 4,   178, 2,   14, 114, 0,   0,  253, 161, 5,   228, 48,  56,  14,  33,
    0,   0,   161, 7,   14,  33,  0,  0,   88,  227, 30,  222, 7,  14,  5,   0,  0,   162, 161, 10,  149, 0,   38,  159,
    161, 12,  228, 48,  161, 13,  40, 161, 15,  13,  21,  5,   14, 0,   201, 1,  14,  53,  0,   0,   253, 161, 21,  148,
    0,   28,  159, 161, 25,  201, 0,  14,  3,   0,   0,   253, 14, 93,  0,   0,  253, 161, 26,  14,  3,   0,   0,   253,
    162, 161, 30,  14,  47,  0,   0,  88,  14,  39,  0,   0,   88, 14,  64,  0,  0,   253, 227, 39,  162, 161, 32,  162,
    14,  31,  0,   0,   86,  14,  3,  0,   0,   82,  14,  31,  0,  0,   86,  14, 3,   0,   0,   82,  161, 34,  239, 0};

u8 g_AreaScript14_7[AREA019_SCRIPT_14_7_BYTES] = {
    161, 2,   13,  21,  5,   13, 0,   40,  161, 4,   14,  82, 0,   0,  253, 161, 5,   14,  3,   0,   0,   228, 48,  56,
    227, 29,  162, 161, 8,   14, 64,  0,   0,   253, 161, 9,  228, 41, 56,  145, 0,   28,  159, 162, 227, 31,  161, 13,
    14,  33,  0,   0,   84,  14, 5,   0,   0,   82,  232, 4,  228, 75, 60,  42,  232, 2,   227, 33,  177, 1,   162, 14,
    67,  0,   0,   253, 161, 15, 13,  21,  0,   12,  0,   14, 53,  0,  0,   253, 161, 21,  148, 0,   18,  159, 161, 25,
    227, 37,  162, 161, 27,  14, 3,   0,   0,   253, 177, 1,  14,  67, 0,   0,   253, 14,  3,   0,   0,   253, 227, 38,
    162, 161, 29,  228, 48,  56, 162, 161, 31,  145, 0,   28, 159, 14, 25,  0,   0,   227, 40,  162, 161, 34,  239, 0};

u8* g_AreaScripts14[AREA019_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                 g_AreaScript14_3, g_AreaScript14_4, g_AreaScript14_5,
                                                 g_AreaScript14_6, g_AreaScript14_7};

u8 g_AreaCameraScript0[AREA019_CAMERA_SCRIPT_0_BYTES] = {
    13,  31, 0,   28,  0,   131, 227, 21, 13, 31, 0,  15, 0,   131, 227, 22, 162, 13, 31,
    0,   28, 0,   131, 162, 161, 39,  13, 22, 0,  19, 0,  131, 88,  13,  22, 0,   15, 0,
    131, 88, 162, 161, 41,  232, 4,   13, 31, 0,  28, 0,  131, 162, 239, 0,  0,   0};

u8 g_AreaCameraScript1[AREA019_CAMERA_SCRIPT_1_BYTES] = {53, 53, 53, 54, 239, 0, 0, 0};

u8 g_AreaCameraScript2[AREA019_CAMERA_SCRIPT_2_BYTES] = {21, 21, 21, 22, 162, 239, 0, 0};

u8 g_AreaCameraScript3[AREA019_CAMERA_SCRIPT_3_BYTES] = {76, 76, 239, 0};

u8 g_AreaCameraScript4[AREA019_CAMERA_SCRIPT_4_BYTES] = {77, 77, 239, 0};

u8 g_AreaCameraScript5[AREA019_CAMERA_SCRIPT_5_BYTES] = {161, 1, 244, 0, 16, 40, 161, 2, 244, 3, 192, 40, 239, 0, 0, 0};

u8* g_AreaCameraScripts[AREA019_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2,
                                                         g_AreaCameraScript3, g_AreaCameraScript4, g_AreaCameraScript5};

PORT(const)
Callback g_AreaAreaScripts[AREA019_AREA_SCRIPTS_COUNT] = {Area_PushCameraOut,    Area_PullCameraIn, Area_PanRoadForward,
                                                          Area_PanRoadBack,      Area_PanRoadLeft,  Area_PanRoadRight,
                                                          Area_UnblockYraalRoad, Area_StopSequence};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[2],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       2,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
