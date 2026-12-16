/* area011: one source file; the bytes show no boundary inside this image. */
#include "area011_13.h"

#define AREA011_EXITS_BYTES           24
#define AREA011_UNK_2_C_BYTES         40
#define AREA011_SETUP_STREAM_BYTES    100
#define AREA011_SCRIPT_0_BYTES        28
#define AREA011_SCRIPT_1_BYTES        48
#define AREA011_SCRIPT_2_BYTES        20
#define AREA011_SCRIPTS_COUNT         3
#define AREA011_SCRIPT_14_0_BYTES     4
#define AREA011_SCRIPT_14_1_BYTES     8
#define AREA011_SCRIPT_14_2_BYTES     8
#define AREA011_SCRIPT_14_3_BYTES     4
#define AREA011_SCRIPT_14_4_BYTES     8
#define AREA011_SCRIPT_14_5_BYTES     4
#define AREA011_SCRIPT_14_6_BYTES     12
#define AREA011_SCRIPT_14_7_BYTES     12
#define AREA011_SCRIPT_14_8_BYTES     12
#define AREA011_SCRIPT_14_9_BYTES     76
#define AREA011_SCRIPT_14_10_BYTES    12
#define AREA011_SCRIPT_14_11_BYTES    12
#define AREA011_SCRIPT_14_12_BYTES    20
#define AREA011_SCRIPT_14_13_BYTES    32
#define AREA011_SCRIPT_14_14_BYTES    28
#define AREA011_SCRIPT_14_15_BYTES    8
#define AREA011_SCRIPT_14_16_BYTES    8
#define AREA011_SCRIPT_14_17_BYTES    8
#define AREA011_SCRIPT_14_18_BYTES    8
#define AREA011_SCRIPT_14_19_BYTES    84
#define AREA011_SCRIPTS_14_COUNT      20
#define AREA011_CAMERA_SCRIPT_0_BYTES 20
#define AREA011_CAMERA_SCRIPT_1_BYTES 4
#define AREA011_CAMERA_SCRIPT_2_BYTES 20
#define AREA011_CAMERA_SCRIPT_3_BYTES 28
#define AREA011_CAMERA_SCRIPTS_COUNT  4
#define AREA011_AREA_SCRIPTS_COUNT    2

/* func_801F2C04 */
MATCH static void Area_StepCameraDistance(void) {
    if (g_AreaCameraOffsetZ >= -0x13FF) {
        g_AreaCameraOffsetZ = g_AreaCameraOffsetZ - 0xA0;
    }
    g_AreaCameraRefreshCount = 2;
}

/* func_801F2C44 */
MATCH static void Area_SpawnEmotionIcon(void) {
    u8  index;
    s16 y;
    s16 x;
    u8  selection;
    s32 result;

    SELF_SET(g_Game.members);
    index     = g_SaveData.party.order[PARTY_ORDER_FIELD][2];
    y         = g_Game.members[0].screen_y.signed_value;
    x         = g_Game.members[0].screen_x.signed_value;
    selection = g_AreaEmotionHeights[index];
    result    = Actor_ClaimSlot(1, 0, selection, x, y);
    if ((u8)result != GAME_NONE) {
        SELF(Actor)->param.value = result;
    }
}

/* func_801F2CC4 */
MATCH static void Area_DimHouseLights(void) {
    u32* p;

    if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 19) == 0) {
        return;
    }
    if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 20) != 0) {
        return;
    }
    p = AREA_MAP_SECTION(AREA_MAP_BUNDLE->record_list_offset);
    if (*p == 0) {
        return;
    }
    while (*p != 0) {
        u32 v = *p;
        if ((v & AREA_RECORD_TYPE_MASK) == AREA_RECORD_TYPE_81) {
            p += 2;
            p[1] = 0x21080000;
            p[0] = 0x21080000;
            return;
        }
        p = (u32*)((u8*)p + ((v >> 14) & 0x3FC));
    }
}

/* D_801F2D78 */
u8 g_AreaEmotionHeights[AREA011_EMOTION_HEIGHTS_BYTES] = {28, 28, 48, 28, 48, 0, 0, 0};

u8 g_AreaExits[AREA011_EXITS_BYTES] = {9, 48, 6, 0, 128, 20, 0, 4, 0, 3, 5, 0, 59, 32, 3, 0, 0, 2, 128, 48, 1, 3, 3, 0};

u8 g_AreaUnk2C[AREA011_UNK_2_C_BYTES] = {79, 32, 1, 2, 5,   4, 0, 0, 86, 32,  1, 2, 6,  28, 3, 0, 113, 27,  1, 2,
                                         7,  3,  0, 0, 110, 4, 1, 2, 4,  128, 0, 0, 82, 32, 1, 3, 4,   128, 0, 0};

u8 g_AreaSetupStream[AREA011_SETUP_STREAM_BYTES] = {
    240, 0,  2,  241, 2,  30,  115, 0, 68, 1,   1,   0,   37,  0, 15, 4,   2,   0, 209, 255, 255, 0,   1,   115, 0,
    67,  1,  1,  0,   37, 0,   20,  4, 2,  0,   209, 255, 255, 1, 0,  254, 240, 8, 0,   254, 254, 144, 0,   75,  0,
    0,   50, 0,  8,   2,  88,  0,   0, 0,  144, 0,   79,  0,   0, 38, 0,   6,   3, 14,  0,   0,   1,   240, 0,   8,
    241, 2,  12, 1,   1,  178, 0,   3, 3,  5,   19,  5,   35,  4, 2,  0,   8,   0, 64,  2,   254, 254, 255, 0,   0};

u8 g_AreaScript0[AREA011_SCRIPT_0_BYTES] = {161, 30, 235, 14, 3,   1,   0,  253, 161, 36, 145, 0,   56, 159,
                                            228, 56, 227, 20, 162, 161, 38, 72,  227, 21, 162, 161, 50, 255};

u8 g_AreaScript1[AREA011_SCRIPT_1_BYTES] = {161, 30,  235, 14,  3,  1,   0, 253, 161, 32,  14, 9,   1,  0,   253, 227,
                                            17,  162, 161, 34,  14, 7,   1, 0,   253, 14,  3,  1,   0,  253, 227, 19,
                                            95,  95,  162, 161, 36, 145, 0, 56,  159, 161, 50, 160, 60, 255, 0,   0};

u8 g_AreaScript2[AREA011_SCRIPT_2_BYTES] = {161, 1,   218, 14,  0,   0,  0,   253, 162, 227,
                                            40,  161, 3,   162, 227, 41, 255, 0,   0,   0};

u8* g_AreaScripts[AREA011_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2};

u8 g_AreaScript14_0[AREA011_SCRIPT_14_0_BYTES] = {131, 0, 1, 2};

u8 g_AreaScript14_1[AREA011_SCRIPT_14_1_BYTES] = {3, 4, 3, 0, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA011_SCRIPT_14_2_BYTES] = {3, 4, 3, 0, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA011_SCRIPT_14_3_BYTES] = {131, 9, 10, 11};

u8 g_AreaScript14_4[AREA011_SCRIPT_14_4_BYTES] = {50, 7, 2, 12, 12, 2, 0, 0};

u8 g_AreaScript14_5[AREA011_SCRIPT_14_5_BYTES] = {49, 10, 13, 3};

u8 g_AreaScript14_6[AREA011_SCRIPT_14_6_BYTES] = {13, 0, 0, 0, 0, 40, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_7[AREA011_SCRIPT_14_7_BYTES] = {13, 0, 0, 0, 0, 40, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_8[AREA011_SCRIPT_14_8_BYTES] = {13, 0, 0, 0, 0, 40, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_9[AREA011_SCRIPT_14_9_BYTES] = {
    13, 13, 0,  18, 0,  72, 160, 0,  232, 4,  77,  77, 30,  26, 32, 40,  95,  95, 227, 0,  14,  47, 0, 0,  84, 14,
    3,  0,  0,  82, 14, 39, 0,   0,  84,  14, 3,   0,  0,   82, 14, 47,  0,   0,  84,  14, 3,   0,  0, 82, 14, 39,
    0,  0,  84, 14, 3,  0,  0,   82, 95,  95, 227, 1,  145, 0,  48, 159, 160, 1,  161, 99, 239, 0,  0, 0};

u8 g_AreaScript14_10[AREA011_SCRIPT_14_10_BYTES] = {13, 14, 0, 18, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_11[AREA011_SCRIPT_14_11_BYTES] = {13, 15, 0, 18, 0, 72, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_12[AREA011_SCRIPT_14_12_BYTES] = {13, 27, 0,   17,  0,   40, 44,  227, 16, 145,
                                                    0,  48, 159, 162, 161, 99, 239, 0,   0,  0};

u8 g_AreaScript14_13[AREA011_SCRIPT_14_13_BYTES] = {13,  31,  0,   18,  0,  40, 161, 31,  147, 0,  34,
                                                    159, 161, 33,  145, 0,  28, 159, 14,  90,  0,  1,
                                                    227, 18,  162, 161, 37, 95, 162, 161, 99,  239};

u8 g_AreaScript14_14[AREA011_SCRIPT_14_14_BYTES] = {13,  31,  0,  15, 0,  40, 161, 31,  147, 0,   34, 159, 95, 95,
                                                    162, 161, 35, 14, 71, 0,  0,   253, 162, 161, 99, 239, 0,  0};

u8 g_AreaScript14_15[AREA011_SCRIPT_14_15_BYTES] = {14, 117, 0, 0, 253, 161, 99, 239};

u8 g_AreaScript14_16[AREA011_SCRIPT_14_16_BYTES] = {14, 95, 0, 0, 253, 161, 99, 239};

u8 g_AreaScript14_17[AREA011_SCRIPT_14_17_BYTES] = {14, 86, 0, 0, 253, 161, 99, 239};

u8 g_AreaScript14_18[AREA011_SCRIPT_14_18_BYTES] = {13, 0, 0, 0, 0, 255, 0, 0};

u8 g_AreaScript14_19[AREA011_SCRIPT_14_19_BYTES] = {
    13,  30, 0,   11,  0,   72, 232, 2,   161, 4,  200, 3,   130, 14,  23,  0,  0,   86,  228, 86,  43,
    148, 5,  25,  159, 232, 3,  14,  3,   0,   0,  44,  178, 1,   14,  19,  0,  0,   95,  95,  145, 0,
    30,  14, 17,  0,   0,   95, 95,  95,  95,  93, 14,  5,   0,   0,   227, 46, 56,  228, 200, 1,   130,
    200, 5,  130, 148, 5,   25, 159, 178, 5,   14, 22,  0,   0,   253, 227, 47, 160, 0,   255, 0,   0};

u8* g_AreaScripts14[AREA011_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,
    g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,
    g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14,
    g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17, g_AreaScript14_18, g_AreaScript14_19};

u8 g_AreaCameraScript0[AREA011_CAMERA_SCRIPT_0_BYTES] = {243, 7, 38, 12, 128, 227, 15,  162, 232, 1,
                                                         250, 0, 6,  12, 128, 88,  162, 239, 0,   0};

u8 g_AreaCameraScript1[AREA011_CAMERA_SCRIPT_1_BYTES] = {239, 0, 0, 0};

u8 g_AreaCameraScript2[AREA011_CAMERA_SCRIPT_2_BYTES] = {161, 2,   243, 1, 16,  13, 64,  162, 161, 4,
                                                         162, 222, 0,   2, 254, 31, 216, 0,   0,   0};

u8 g_AreaCameraScript3[AREA011_CAMERA_SCRIPT_3_BYTES] = {244, 9,   160, 0,   227, 42,  162, 161, 2,  95,
                                                         95,  227, 43,  244, 7,   128, 22,  227, 44, 162,
                                                         244, 0,   224, 128, 227, 45,  162, 216};

u8* g_AreaCameraScripts[AREA011_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2,
                                                         g_AreaCameraScript3};

Callback g_AreaAreaScripts[AREA011_AREA_SCRIPTS_COUNT] = {Area_StepCameraDistance, Area_SpawnEmotionIcon};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[6],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       1,
                       4,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       Area_DimHouseLights};
