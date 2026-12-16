/* area007: one source file; the bytes show no boundary inside this image. */
#include "area007_13.h"

#define AREA007_EXITS_BYTES           216
#define AREA007_UNK_2_C_BYTES         144
#define AREA007_SETUP_STREAM_BYTES    308
#define AREA007_SCRIPT_0_BYTES        236
#define AREA007_SCRIPT_1_BYTES        148
#define AREA007_SCRIPT_2_BYTES        32
#define AREA007_SCRIPT_3_BYTES        8
#define AREA007_SCRIPT_4_BYTES        16
#define AREA007_SCRIPTS_COUNT         5
#define AREA007_SETUP_CHAIN_0_BYTES   24
#define AREA007_SETUP_CHAIN_1_BYTES   24
#define AREA007_SETUP_CHAIN_2_BYTES   24
#define AREA007_SETUP_CHAIN_3_BYTES   24
#define AREA007_SETUP_CHAIN_4_BYTES   24
#define AREA007_SETUP_CHAIN_5_BYTES   24
#define AREA007_SETUP_CHAIN_6_BYTES   12
#define AREA007_SETUP_LISTS_COUNT     7
#define AREA007_SCRIPT_14_0_BYTES     4
#define AREA007_SCRIPT_14_1_BYTES     4
#define AREA007_SCRIPT_14_2_BYTES     100
#define AREA007_SCRIPT_14_3_BYTES     32
#define AREA007_SCRIPTS_14_COUNT      4
#define AREA007_CAMERA_SCRIPT_0_BYTES 16
#define AREA007_CAMERA_SCRIPT_1_BYTES 12
#define AREA007_CAMERA_SCRIPT_2_BYTES 12
#define AREA007_CAMERA_SCRIPT_3_BYTES 12
#define AREA007_CAMERA_SCRIPTS_COUNT  4
#define AREA007_AREA_SCRIPTS_COUNT    9

/* func_801F2C04 */
MATCH static void Area_PanSouthSlow(void) {
    Area_ScrollStartRoute(0);
}

/* func_801F2C24 */
MATCH static void Area_PanNorthSlow(void) {
    Area_ScrollStartRoute(1);
}

/* func_801F2C44 */
MATCH static void Area_PanSouthFast(void) {
    Area_ScrollStartRoute(2);
}

/* func_801F2C64 */
MATCH static void Area_PanNorthFast(void) {
    Area_ScrollStartRoute(3);
}

/* func_801F2C84 */
MATCH static void Area_LockVillageExits(void) {
    Area_CellSetCode(18, 5, 0);
    Area_CellSetCode(18, 6, 0);
    Area_CellSetCode(18, 12, 0);
    Area_CellSetCode(18, 13, 0);
    Area_CellSetCode(14, 33, 0);
    Area_CellSetCode(14, 34, 0);
    Area_CellSetCode(27, 22, 0);
    Area_CellSetCode(28, 22, 0);
    Area_CellSetCode(32, 22, 0);
    Area_CellSetCode(33, 22, 0);
    Area_CellSetCode(32, 30, 0);
    Area_CellSetCode(32, 31, 0);
    Area_CellSetCode(17, 5, 80);
    Area_CellSetCode(17, 6, 80);
    Area_CellSetCode(17, 12, 80);
    Area_CellSetCode(17, 13, 80);
    Area_CellSetCode(13, 33, 80);
    Area_CellSetCode(13, 34, 80);
    Area_CellSetCode(27, 21, 80);
    Area_CellSetCode(28, 21, 80);
    Area_CellSetCode(32, 21, 80);
    Area_CellSetCode(33, 21, 80);
    Area_CellSetCode(31, 30, 80);
    Area_CellSetCode(31, 31, 80);
    Area_CellSetCode(1, 21, 0);
    Area_CellSetCode(1, 20, 0);
    Area_CellSetCode(1, 19, 0);
    Area_CellSetCode(2, 21, 0);
    Area_CellSetCode(2, 20, 0);
    Area_CellSetCode(2, 19, 0);
    Area_CellSetCode(21, 2, 0);
    Area_CellSetCode(22, 2, 0);
    Area_CellSetCode(21, 1, 0);
    Area_CellSetCode(22, 1, 0);
    Area_CellSetCode(38, 24, 0);
    Area_CellSetCode(38, 25, 0);
    Area_CellSetCode(39, 24, 0);
    Area_CellSetCode(39, 25, 0);
}

/* func_801F2EFC */
/* Stops the music sequence. */
/* func_801F2EFC */
MATCH static void Area_StopSequence(void) {
    SND_SeqStop(0, 0);
}

#include "overlays/area/shared/Area_CameraOffsetY10.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

u8 g_AreaExits[AREA007_EXITS_BYTES] = {
    27, 21, 7,  0, 128, 31, 0,   76, 0, 2, 1, 0, 31, 77, 7,   0,   128, 27, 0,   22, 0, 2, 5, 0,
    32, 21, 7,  0, 128, 94, 0,   51, 0, 2, 1, 0, 94, 52, 7,   0,   128, 32, 0,   22, 0, 2, 5, 0,
    31, 30, 7,  0, 0,   96, 128, 73, 1, 2, 7, 0, 97, 73, 7,   0,   0,   32, 128, 30, 1, 2, 3, 0,
    93, 69, 7,  0, 0,   55, 128, 67, 1, 2, 7, 0, 56, 67, 7,   0,   0,   94, 128, 69, 1, 2, 3, 0,
    13, 33, 7,  0, 0,   11, 128, 74, 1, 2, 7, 0, 12, 74, 7,   0,   0,   14, 128, 33, 1, 2, 3, 0,
    17, 5,  7,  0, 0,   62, 128, 7,  1, 2, 7, 0, 63, 7,  7,   0,   0,   18, 128, 5,  1, 2, 3, 0,
    17, 12, 7,  0, 0,   96, 128, 19, 1, 2, 7, 0, 97, 19, 7,   0,   0,   18, 128, 12, 1, 2, 3, 0,
    1,  19, 33, 0, 0,   39, 0,   30, 1, 3, 4, 0, 21, 1,  33,  0,   0,   41, 0,   28, 0, 2, 4, 0,
    39, 24, 14, 0, 0,   2,  128, 31, 1, 2, 3, 0, 21, 1,  255, 255, 1,   0,  0,   0,  0, 2, 1, 0};

u8 g_AreaUnk2C[AREA007_UNK_2_C_BYTES] = {
    2,  70, 135, 2, 1,  128, 0, 0, 10, 69, 1,   2, 1,  128, 0, 0, 33, 72, 1,   2, 1,  128, 0, 0,
    51, 67, 135, 2, 1,  128, 0, 0, 96, 47, 1,   2, 1,  24,  0, 0, 87, 15, 135, 2, 2,  3,   0, 0,
    95, 14, 1,   2, 1,  128, 0, 0, 53, 3,  135, 2, 1,  128, 0, 0, 61, 2,  1,   2, 3,  10,  0, 0,
    5,  69, 1,   3, 4,  128, 0, 0, 90, 14, 1,   3, 4,  128, 0, 0, 56, 2,  1,   3, 4,  128, 0, 0,
    17, 5,  135, 2, 31, 128, 1, 0, 17, 12, 135, 2, 31, 128, 1, 0, 13, 33, 135, 2, 31, 128, 1, 0,
    27, 21, 1,   2, 31, 128, 1, 0, 32, 21, 1,   2, 31, 128, 1, 0, 31, 30, 135, 2, 31, 128, 1, 0};

u8 g_AreaSetupStream[AREA007_SETUP_STREAM_BYTES] = {
    241, 2,   25, 22,  0,   5,   0,   3,   3,  0,   16,  0,   33, 0,   1,   1,   64,  128, 0,   16,  0,   152, 0,   3,
    3,   5,   29, 5,   15,  6,   0,   0,   72, 128, 1,   18,  0,  156, 0,   5,   5,   0,   19,  0,   11,  3,   2,   1,
    64,  128, 2,  80,  1,   255, 3,   3,   0,  31,  0,   71,  4,  2,   0,   72,  128, 3,   4,   0,   0,   80,  0,   32,
    3,   3,   0,  94,  0,   46,  6,   0,   0,  88,  128, 4,   0,  0,   1,   80,  1,   254, 3,   3,   0,   92,  0,   73,
    4,   2,   0,  72,  128, 5,   4,   1,   3,  144, 0,   79,  0,  0,   26,  0,   36,  1,   4,   0,   0,   1,   253, 241,
    2,   27,  99, 4,   1,   1,   0,   14,  5,  33,  4,   2,   0,  193, 255, 255, 0,   1,   99,  3,   1,   1,   0,   14,
    0,   34,  4,  2,   0,   193, 255, 255, 1,  2,   1,   2,   8,  0,   1,   1,   0,   14,  5,   33,  4,   2,   0,   201,
    255, 255, 2,  3,   0,   156, 0,   1,   1,  0,   14,  5,   33, 4,   2,   0,   193, 255, 255, 3,   253, 22,  0,   5,
    0,   3,   3,  0,   16,  0,   33,  0,   1,  1,   64,  128, 0,  16,  0,   152, 0,   3,   3,   5,   29,  5,   15,  6,
    0,   0,   72, 128, 1,   18,  0,   156, 0,  5,   5,   0,   19, 0,   11,  3,   2,   1,   64,  128, 2,   80,  1,   255,
    3,   3,   0,  31,  0,   71,  4,   2,   0,  72,  128, 3,   4,  0,   0,   80,  0,   32,  3,   3,   0,   94,  0,   46,
    6,   0,   0,  88,  128, 4,   0,   0,   1,  80,  1,   254, 3,  3,   0,   92,  0,   73,  4,   2,   0,   72,  128, 5,
    4,   1,   3,  144, 0,   79,  0,   0,   26, 0,   36,  1,   4,  0,   0,   1,   254, 254, 255, 0};

u8 g_AreaScript0[AREA007_SCRIPT_0_BYTES] = {
    232, 4,  161, 2,   251, 235, 222, 1,  30, 162, 30,  14,  58,  0,   1,   178, 0,   233, 0,   240, 0,   96,
    248, 0,  58,  0,   238, 178, 1,   14, 55, 0,   0,   253, 160, 4,   227, 21,  178, 2,   222, 2,   14,  7,
    0,   0,  253, 228, 64,  56,  14,  25, 0,  0,   161, 6,   228, 64,  72,  161, 7,   14,  51,  0,   0,   84,
    14,  7,  0,   0,   82,  14,  43,  0,  0,  84,  14,  7,   0,   0,   82,  14,  51,  0,   0,   84,  14,  7,
    0,   0,  82,  14,  43,  0,   0,   84, 14, 7,   0,   0,   82,  227, 24,  14,  19,  0,   0,   253, 14,  7,
    0,   0,  238, 162, 161, 10,  14,  80, 0,  0,   161, 11,  14,  7,   0,   0,   161, 13,  14,  35,  0,   0,
    84,  14, 7,   0,   0,   82,  14,  35, 0,  0,   84,  14,  7,   0,   0,   82,  217, 227, 28,  162, 161, 16,
    95,  95, 228, 64,  56,  48,  40,  47, 47, 44,  226, 0,   30,  211, 13,  27,  0,   22,  0,   237, 14,  107,
    0,   0,  253, 161, 19,  228, 32,  14, 30, 0,   0,   84,  14,  2,   0,   0,   82,  14,  30,  0,   0,   84,
    14,  2,  0,   0,   82,  251, 14,  10, 0,  0,   253, 235, 95,  95,  162, 222, 5,   161, 23,  235, 238, 178,
    3,   14, 118, 0,   1,   232, 4,   47, 47, 47,  47,  44,  255, 0,   0,   0};

u8 g_AreaScript1[AREA007_SCRIPT_1_BYTES] = {
    232, 4,   161, 5,   235, 29,  29,  18,  74,  74,  23,  23,  18,  222, 3,   47, 47,  161, 6,  217, 227, 23,
    162, 161, 8,   14,  31,  0,   0,   145, 0,   28,  159, 228, 50,  42,  24,  14, 52,  0,   0,  227, 25,  95,
    95,  162, 14,  1,   0,   0,   161, 11,  228, 32,  40,  95,  162, 14,  23,  0,  0,   227, 27, 14,  3,   0,
    0,   161, 15,  14,  31,  0,   0,   84,  14,  3,   0,   0,   82,  14,  31,  0,  0,   84,  14, 3,   0,   0,
    82,  14,  47,  0,   0,   88,  227, 29,  162, 228, 47,  162, 47,  47,  13,  27, 0,   24,  0,  72,  211, 95,
    95,  162, 226, 128, 6,   161, 20,  146, 0,   28,  159, 227, 35,  162, 161, 22, 146, 0,   30, 159, 227, 36,
    162, 145, 0,   30,  159, 162, 232, 4,   211, 47,  47,  47,  44,  211, 255, 0};

u8 g_AreaScript2[AREA007_SCRIPT_2_BYTES] = {161, 5,   235, 95,  227, 22,  161, 10, 227, 26, 162, 161, 17,  222, 4, 221,
                                            235, 161, 23,  222, 6,   222, 7,   2,  252, 6,  222, 8,   255, 0,   0, 0};

u8 g_AreaScript3[AREA007_SCRIPT_3_BYTES] = {161, 24, 227, 34, 160, 25, 230, 0};

u8 g_AreaScript4[AREA007_SCRIPT_4_BYTES] = {80, 204, 14, 1, 0, 0, 253, 14, 0, 0, 0, 238, 217, 11, 0, 0};

u8* g_AreaScripts[AREA007_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4};

u8 g_AreaSetupChain0[AREA007_SETUP_CHAIN_0_BYTES] = {240, 2, 28, 240, 2,   4,   208, 0, 0, 13,  253, 208,
                                                     0,   0, 7,  254, 253, 208, 0,   0, 1, 254, 255, 0};

u8 g_AreaSetupChain1[AREA007_SETUP_CHAIN_1_BYTES] = {240, 2, 28, 240, 2,   4,   208, 0, 0, 14,  253, 208,
                                                     0,   0, 8,  254, 253, 208, 0,   0, 2, 254, 255, 0};

u8 g_AreaSetupChain2[AREA007_SETUP_CHAIN_2_BYTES] = {240, 2, 28, 240, 2,   4,   208, 0, 0, 15,  253, 208,
                                                     0,   0, 9,  254, 253, 208, 0,   0, 3, 254, 255, 0};

u8 g_AreaSetupChain3[AREA007_SETUP_CHAIN_3_BYTES] = {240, 2, 28, 240, 2,   4,   208, 0, 0, 16,  253, 208,
                                                     0,   0, 10, 254, 253, 208, 0,   0, 4, 254, 255, 0};

u8 g_AreaSetupChain4[AREA007_SETUP_CHAIN_4_BYTES] = {240, 2, 28, 240, 2,   4,   208, 0, 0, 17,  253, 208,
                                                     0,   0, 11, 254, 253, 208, 0,   0, 5, 254, 255, 0};

u8 g_AreaSetupChain5[AREA007_SETUP_CHAIN_5_BYTES] = {240, 2, 28, 240, 2,   4,   208, 0, 0, 18,  253, 208,
                                                     0,   0, 12, 254, 253, 208, 0,   0, 6, 254, 255, 0};

u8 g_AreaSetupChain6[AREA007_SETUP_CHAIN_6_BYTES] = {208, 0, 0, 33, 208, 8, 128, 17, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA007_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3, g_AreaSetupChain4, g_AreaSetupChain5,
                                                   g_AreaSetupChain6};

u8 g_AreaScript14_0[AREA007_SCRIPT_14_0_BYTES] = {129, 0, 0, 0};

u8 g_AreaScript14_1[AREA007_SCRIPT_14_1_BYTES] = {129, 1, 0, 0};

u8 g_AreaScript14_2[AREA007_SCRIPT_14_2_BYTES] = {
    13,  2,   0,   20,  0,   40,  45,  45,  45,  45,  178, 2,   95,  154, 0,   26,  159, 162, 222, 0,
    161, 2,   95,  40,  161, 4,   201, 1,   14,  24,  0,   0,   253, 161, 6,   148, 246, 18,  159, 161,
    8,   148, 246, 18,  159, 161, 9,   201, 0,   14,  3,   0,   0,   228, 48,  56,  95,  95,  48,  40,
    178, 4,   147, 0,   30,  159, 162, 161, 12,  148, 0,   20,  159, 48,  56,  95,  48,  40,  162, 161,
    14,  48,  56,  162, 161, 16,  48,  40,  161, 17,  95,  148, 0,   20,  159, 161, 18,  239, 0,   0};

u8 g_AreaScript14_3[AREA007_SCRIPT_14_3_BYTES] = {148, 0,   22, 159, 162, 161, 21,  147, 0,  30,  159,
                                                  162, 161, 24, 148, 0,   22,  159, 40,  95, 148, 0,
                                                  22,  159, 14, 17,  0,   0,   253, 161, 99, 239};

u8* g_AreaScripts14[AREA007_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                 g_AreaScript14_3};

u8 g_AreaCameraScript0[AREA007_CAMERA_SCRIPT_0_BYTES] = {232, 4, 13, 12, 0, 29, 0, 131, 160, 2, 232, 2, 239, 0, 0, 0};

u8 g_AreaCameraScript1[AREA007_CAMERA_SCRIPT_1_BYTES] = {232, 4, 13, 12, 0, 20, 0, 131, 239, 0, 0, 0};

u8 g_AreaCameraScript2[AREA007_CAMERA_SCRIPT_2_BYTES] = {13, 12, 0, 29, 0, 131, 160, 5, 239, 0, 0, 0};

u8 g_AreaCameraScript3[AREA007_CAMERA_SCRIPT_3_BYTES] = {13, 12, 0, 20, 0, 131, 160, 6, 239, 0, 0, 0};

u8* g_AreaCameraScripts[AREA007_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2,
                                                         g_AreaCameraScript3};

PORT(const)
Callback g_AreaAreaScripts[AREA007_AREA_SCRIPTS_COUNT] = {
    Area_PanSouthSlow, Area_PanNorthSlow,       Area_PanSouthFast,       Area_PanNorthFast,      Area_LockVillageExits,
    Area_StopSequence, Area_SubCameraOffsetY10, Area_AddCameraOffsetY10, Area_ResetCameraOffsetY};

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
                       16,
                       17,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
