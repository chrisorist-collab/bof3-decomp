/* area012: one source file; the bytes show no boundary inside this image. */
#include "area012_13.h"

#define AREA012_EXITS_BYTES           48
#define AREA012_UNK_2_C_BYTES         24
#define AREA012_SETUP_STREAM_BYTES    172
#define AREA012_SCRIPT_0_BYTES        4
#define AREA012_SCRIPT_1_BYTES        204
#define AREA012_SCRIPT_2_BYTES        8
#define AREA012_SCRIPT_3_BYTES        8
#define AREA012_SCRIPTS_COUNT         4
#define AREA012_SCRIPT_14_0_BYTES     8
#define AREA012_SCRIPT_14_1_BYTES     4
#define AREA012_SCRIPT_14_2_BYTES     4
#define AREA012_SCRIPT_14_3_BYTES     64
#define AREA012_SCRIPT_14_4_BYTES     36
#define AREA012_SCRIPT_14_5_BYTES     100
#define AREA012_SCRIPT_14_6_BYTES     40
#define AREA012_SCRIPTS_14_COUNT      7
#define AREA012_CAMERA_SCRIPT_0_BYTES 24
#define AREA012_CAMERA_SCRIPTS_COUNT  1
#define AREA012_SETUP_CHAIN_0_BYTES   4
#define AREA012_SETUP_LISTS_COUNT     1
#define AREA012_AREA_SCRIPTS_COUNT    1

/* func_801F2C04 */
MATCH static void Area_WaitForSceneFlag(void) {
    if (!SYS_TestFlag(g_SceneFlags, 14)) {
        g_ScriptState->cursor -= 2;
    }
}

u8 g_AreaExits[AREA012_EXITS_BYTES] = {16,  14, 12, 0, 0,  88, 128, 36, 0,  1,  7, 0,  9, 48, 6,   0,
                                       128, 20, 0,  4, 0,  3,  5,   0,  59, 32, 3, 0,  0, 2,  128, 48,
                                       1,   3,  3,  0, 89, 36, 12,  0,  0,  16, 0, 13, 1, 2,  1,   0};

u8 g_AreaUnk2C[AREA012_UNK_2_C_BYTES] = {79, 32,  1, 2, 1,  128, 0, 0, 86, 32,  1, 2,
                                         1,  128, 0, 0, 82, 32,  1, 3, 1,  128, 0, 0};

u8 g_AreaSetupStream[AREA012_SETUP_STREAM_BYTES] = {
    244, 0,  246, 6,   246, 7, 246, 9, 246, 10,  246, 11,  246, 12,  246, 13, 246, 14,  246, 15, 20,  0,   70,  0, 1,
    1,   0,  7,   0,   10,  6, 0,   0, 8,   0,   16,  248, 246, 8,   240, 2,  13,  241, 2,   14, 97,  2,   3,   3, 0,
    47,  5,  32,  4,   2,   0, 64,  0, 3,   2,   1,   4,   0,   70,  0,   1,  1,   0,   7,   0,  10,  4,   2,   0, 137,
    0,   16, 3,   253, 20,  0, 70,  0, 1,   1,   0,   7,   0,   10,  6,   0,  0,   8,   0,   16, 254, 253, 240, 2, 12,
    4,   0,  70,  0,   1,   1, 0,   7, 0,   10,  4,   2,   0,   137, 0,   16, 3,   253, 20,  0,  70,  0,   1,   1, 0,
    7,   0,  10,  6,   0,   0, 8,   0, 16,  254, 254, 248, 245, 240, 8,   0,  144, 0,   75,  0,  0,   50,  0,   8, 2,
    88,  0,  0,   0,   144, 0, 79,  0, 0,   38,  0,   6,   3,   14,  0,   0,  1,   254, 255, 0,  0,   0};

u8 g_AreaScript0[AREA012_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA012_SCRIPT_1_BYTES] = {
    160, 0,   14,  54, 0,   0,   161, 11,  228, 95,  95,  14,  49,  0,   0,   84,  14,  5,   0,   0,   84,  14,  41,
    0,   0,   84,  14, 5,   0,   0,   84,  2,   236, 3,   227, 5,   162, 161, 13,  95,  95,  95,  95,  95,  95,  14,
    33,  0,   0,   82, 14,  5,   0,   0,   82,  2,   246, 2,   228, 14,  74,  0,   1,   227, 6,   162, 161, 15,  14,
    49,  0,   0,   84, 14,  5,   0,   0,   84,  14,  41,  0,   0,   84,  14,  5,   0,   0,   84,  2,   236, 3,   227,
    7,   162, 161, 17, 14,  49,  0,   0,   84,  14,  5,   0,   0,   84,  14,  41,  0,   0,   84,  14,  5,   0,   0,
    84,  2,   236, 3,  227, 8,   95,  95,  228, 200, 1,   2,   232, 2,   162, 26,  32,  46,  48,  161, 19,  227, 9,
    56,  84,  14,  25, 0,   0,   82,  88,  227, 10,  228, 82,  200, 7,   130, 14,  78,  0,   0,   253, 227, 11,  162,
    161, 21,  228, 80, 200, 3,   130, 162, 242, 3,   14,  161, 24,  200, 7,   130, 227, 13,  200, 3,   130, 232, 4,
    162, 14,  58,  0,  1,   178, 5,   233, 6,   0,   0,   64,  252, 0,   255, 0,   178, 4,   162, 230};

u8 g_AreaScript2[AREA012_SCRIPT_2_BYTES] = {161, 26, 226, 0, 14, 255, 0, 0};

u8 g_AreaScript3[AREA012_SCRIPT_3_BYTES] = {222, 0, 211, 235, 255, 0, 0, 0};

u8* g_AreaScripts[AREA012_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3};

u8 g_AreaScript14_0[AREA012_SCRIPT_14_0_BYTES] = {2, 7, 2, 0, 1, 0, 0, 0};

u8 g_AreaScript14_1[AREA012_SCRIPT_14_1_BYTES] = {1, 7, 2, 0};

u8 g_AreaScript14_2[AREA012_SCRIPT_14_2_BYTES] = {1, 7, 3, 0};

u8 g_AreaScript14_3[AREA012_SCRIPT_14_3_BYTES] = {
    161, 1,   26, 162, 200, 5, 130, 161, 4,   14, 49,  0, 0,  84,  14,  5, 0,   0,  84, 14, 41, 0,
    0,   84,  14, 5,   0,   0, 84,  2,   236, 1,  227, 1, 14, 33,  0,   0, 84,  14, 5,  0,  0,  84,
    162, 161, 6,  14,  33,  0, 0,   84,  14,  5,  0,   0, 84, 162, 161, 7, 133, 95, 95, 239};

u8 g_AreaScript14_4[AREA012_SCRIPT_14_4_BYTES] = {247, 47,  0, 32,  128, 32,  1,   219, 228, 24, 162, 161,
                                                  3,   146, 0, 45,  159, 162, 161, 5,   200, 3,  130, 14,
                                                  106, 0,   0, 253, 14,  76,  0,   253, 227, 2,  162, 255};

u8 g_AreaScript14_5[AREA012_SCRIPT_14_5_BYTES] = {
    149, 0,   40,  159, 200, 1,  143, 232, 2,   160, 10,  242, 1,   10, 95,  95,  227, 4,   14,  29,
    0,   0,   84,  14,  1,   0,  0,   84,  180, 115, 162, 161, 12,  14, 29,  0,   0,   84,  14,  1,
    0,   0,   84,  162, 161, 14, 14,  29,  0,   0,   84,  162, 161, 16, 145, 0,   40,  159, 228, 162,
    232, 3,   161, 18,  28,  28, 200, 4,   130, 162, 161, 20,  147, 0,  40,  159, 162, 161, 23,  232,
    2,   242, 3,   14,  227, 12, 162, 161, 25,  156, 0,   40,  14,  17, 0,   0,   161, 26,  133, 239};

u8 g_AreaScript14_6[AREA012_SCRIPT_14_6_BYTES] = {56, 217, 14, 49, 0,  0, 84, 14, 5,  0,   0, 84,  14, 41,
                                                  0,  0,   84, 14, 5,  0, 0,  84, 2,  236, 1, 227, 15, 14,
                                                  33, 0,   0,  84, 14, 5, 0,  0,  84, 160, 0, 239};

u8* g_AreaScripts14[AREA012_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2, g_AreaScript14_3,
                                                 g_AreaScript14_4, g_AreaScript14_5, g_AreaScript14_6};

u8 g_AreaCameraScript0[AREA012_CAMERA_SCRIPT_0_BYTES] = {232, 2,  250, 2, 2,  8, 128, 250, 3,   2,  8,   128,
                                                         161, 22, 250, 3, 10, 8, 128, 162, 161, 26, 216, 0};

u8* g_AreaCameraScripts[AREA012_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA012_SETUP_CHAIN_0_BYTES] = {255, 0, 0, 0};

u8* g_AreaSetupLists[AREA012_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

PORT(const) Callback g_AreaAreaScripts[AREA012_AREA_SCRIPTS_COUNT] = {Area_WaitForSceneFlag};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[3],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       3,
                       2,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
