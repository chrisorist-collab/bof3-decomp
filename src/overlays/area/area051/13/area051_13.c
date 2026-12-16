/* area051: one source file; the bytes show no boundary inside this image. */
#include "area051_13.h"

#define AREA051_EXITS_BYTES           24
#define AREA051_SETUP_STREAM_BYTES    280
#define AREA051_SCRIPT_0_BYTES        112
#define AREA051_SCRIPT_1_BYTES        76
#define AREA051_SCRIPT_2_BYTES        132
#define AREA051_SCRIPT_3_BYTES        192
#define AREA051_SCRIPT_4_BYTES        48
#define AREA051_SCRIPT_5_BYTES        68
#define AREA051_SCRIPT_6_BYTES        28
#define AREA051_SCRIPT_7_BYTES        44
#define AREA051_SCRIPT_8_BYTES        44
#define AREA051_SCRIPT_9_BYTES        44
#define AREA051_SCRIPT_10_BYTES       44
#define AREA051_SCRIPT_11_BYTES       28
#define AREA051_SCRIPT_12_BYTES       28
#define AREA051_SCRIPT_13_BYTES       28
#define AREA051_SCRIPT_14_BYTES       28
#define AREA051_SCRIPT_15_BYTES       60
#define AREA051_SCRIPT_16_BYTES       44
#define AREA051_SCRIPT_17_BYTES       4
#define AREA051_SCRIPT_18_BYTES       4
#define AREA051_SCRIPTS_COUNT         19
#define AREA051_CAMERA_SCRIPT_0_BYTES 16
#define AREA051_CAMERA_SCRIPT_1_BYTES 16
#define AREA051_CAMERA_SCRIPTS_COUNT  2
#define AREA051_SCRIPT_14_0_BYTES     4
#define AREA051_SCRIPT_14_1_BYTES     4
#define AREA051_SCRIPT_14_2_BYTES     4
#define AREA051_SCRIPT_14_3_BYTES     80
#define AREA051_SCRIPT_14_4_BYTES     72
#define AREA051_SCRIPT_14_5_BYTES     36
#define AREA051_SCRIPT_14_6_BYTES     8
#define AREA051_SCRIPTS_14_COUNT      7
#define AREA051_STEPS_COUNT           3

/* func_801F2C04 */
MATCH void Area_MyrnegCheckFloorDamage(void) {
    u8 code;

    code = Game_FindPartyMemberAt(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->voice_flags.raw);
    if (code != 0xFF && !(g_Game.walk_flags & AREA_WALK_TRANSITION) && g_GameRequest == GAME_REQUEST_IDLE) {
        Actor_StartMemberFloorDamage(code, 1);
    }
}

/* func_801F2C7C */
MATCH void Area_MyrnegFollowSourceActor(void) {
    Actor* source;
    s32    y;

    source = g_CurrentActor;
    source -= 10;
    SELF(Actor)->pos.x.fixed      = source->pos.x.fixed;
    y                             = source->pos.y.fixed;
    SELF(Actor)->pos.y.fixed      = y;
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(SELF(Actor)->pos.x.fixed, y) - 0x40;
}

/* func_801F2CD8 */
MATCH static void UI_MessageAnswerSelect(void) {
    WORLD_SELECT_ANSWER_MESSAGE(1, 0x14);
}

/* func_801F2D00 */
MATCH static void Area_MyrnegPatchMapRecord81(void) {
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
            p[1] = AREA051_RECORD_81_WORD;
            p[0] = AREA051_RECORD_81_WORD;
            return;
        }
        p = (u32*)((u8*)p + ((v >> 14) & 0x3FC));
    }
}

u8 g_AreaExits[AREA051_EXITS_BYTES] = {2, 1, 45, 0, 0, 43, 0, 53, 0, 2, 4, 0, 15, 77, 45, 0, 0, 39, 0, 58, 0, 2, 4, 0};

u8 g_AreaSetupStream[AREA051_SETUP_STREAM_BYTES] = {
    240, 0,   3,  240, 2,   0,   241, 2,   1,   1,   0,   67,  0,   3,   3,   0,   3,   0,   19,  4,   2,   0,
    129, 0,   0,  0,   3,   0,   68,  0,   3,   3,   0,   1,   0,   3,   4,   2,   0,   129, 0,   0,   1,   1,
    0,   237, 0,  3,   3,   0,   3,   0,   7,   4,   3,   0,   137, 255, 255, 16,  2,   1,   36,  0,   3,   3,
    0,   3,   0,  7,   4,   3,   0,   137, 255, 255, 17,  254, 253, 7,   0,   67,  0,   3,   3,   0,   3,   0,
    22,  4,   2,  0,   129, 0,   0,   2,   7,   0,   68,  0,   3,   3,   0,   1,   0,   6,   4,   3,   0,   0,
    0,   21,  3,  1,   0,   237, 0,   3,   3,   0,   3,   0,   7,   4,   3,   0,   137, 255, 255, 16,  2,   1,
    36,  0,   3,  3,   0,   3,   0,   7,   4,   3,   0,   137, 255, 255, 17,  254, 254, 240, 0,   14,  240, 2,
    19,  241, 2,  20,  24,  0,   67,  0,   3,   3,   0,   3,   0,   9,   6,   0,   0,   8,   255, 255, 21,  0,
    68,  0,   3,  3,   0,   3,   0,   6,   6,   0,   0,   0,   255, 255, 17,  1,   36,  0,   3,   3,   0,   3,
    0,   7,   6,  0,   0,   168, 255, 255, 254, 254, 254, 16,  0,   158, 0,   3,   3,   5,   38,  5,   70,  6,
    2,   0,   24, 0,   19,  144, 0,   79,  0,   0,   29,  0,   49,  18,  5,   255, 16,  1,   144, 0,   79,  0,
    0,   45,  0,  5,   19,  28,  0,   16,  1,   144, 0,   75,  0,   0,   15,  0,   4,   20,  9,   3,   16,  0,
    144, 0,   75, 0,   0,   40,  0,   70,  167, 22,  0,   0,   0,   255, 0,   0};

u8 g_AreaScript0[AREA051_SCRIPT_0_BYTES] = {
    161, 2,   235, 30,  161, 3,   94,  94,  94,  94,  227, 2,   162, 242, 1,   14,  162, 161, 6,   14,  9,   0,   0,
    95,  227, 4,   162, 228, 161, 8,   95,  227, 5,   162, 161, 10,  95,  227, 6,   162, 95,  161, 12,  14,  7,   0,
    1,   94,  94,  95,  95,  162, 161, 14,  95,  14,  8,   0,   0,   95,  227, 7,   181, 54,  228, 162, 161, 18,  14,
    8,   0,   0,   95,  227, 9,   228, 162, 161, 20,  14,  11,  0,   0,   87,  228, 87,  2,   249, 2,   87,  227, 11,
    162, 161, 22,  178, 5,   14,  10,  0,   1,   161, 23,  145, 0,   55,  159, 228, 84,  162, 134, 4};

u8 g_AreaScript1[AREA051_SCRIPT_1_BYTES] = {161, 13, 130, 44,  62,  56,  161, 15,  201, 1,   14,  14,  1,   0,   178, 0,
                                            253, 95, 228, 201, 0,   162, 161, 17,  227, 8,   162, 161, 19,  14,  10,  1,
                                            0,   95, 227, 10,  162, 161, 21,  228, 95,  162, 178, 6,   14,  7,   1,   1,
                                            227, 12, 94,  94,  94,  94,  162, 161, 24,  146, 0,   55,  159, 228, 14,  9,
                                            1,   0,  87,  228, 87,  2,   249, 2,   87,  134, 5,   0};

u8 g_AreaScript2[AREA051_SCRIPT_2_BYTES] = {
    161, 16, 235, 28,  28,  16,  217, 227, 27,  162, 161, 18,  24,  154, 0,   55,  159, 161, 19,  31,  31,  26,
    157, 0,  55,  159, 162, 161, 22,  147, 0,   55,  159, 227, 31,  14,  8,   0,   0,   162, 161, 24,  228, 147,
    0,   55, 159, 26,  14,  8,   0,   0,   162, 161, 26,  227, 33,  162, 161, 28,  14,  11,  0,   0,   83,  14,
    3,   0,  0,   83,  2,   246, 1,   223, 227, 34,  181, 54,  162, 161, 31,  14,  8,   0,   0,   87,  227, 35,
    94,  94, 162, 161, 33,  228, 14,  11,  0,   0,   83,  14,  3,   0,   0,   83,  2,   246, 1,   227, 37,  162,
    161, 35, 178, 5,   14,  10,  0,   0,   95,  95,  178, 3,   145, 0,   55,  159, 228, 84,  162, 134, 4,   0};

u8 g_AreaScript3[AREA051_SCRIPT_3_BYTES] = {
    14,  16,  1,   1,   161, 10,  147, 0,   55,  159, 227, 22,  162, 161, 12,  72,  228, 227, 23,  94,  94,  228,
    72,  81,  56,  81,  40,  227, 24,  149, 0,   55,  159, 14,  8,   0,   0,   162, 161, 14,  227, 25,  162, 228,
    236, 227, 26,  60,  162, 242, 5,   16,  48,  161, 17,  147, 0,   55,  159, 227, 28,  162, 31,  31,  162, 30,
    44,  56,  236, 217, 227, 29,  161, 21,  14,  8,   1,   0,   227, 30,  232, 2,   14,  5,   1,   1,   28,  28,
    14,  5,   0,   1,   74,  56,  228, 162, 161, 23,  14,  12,  0,   1,   41,  14,  13,  0,   0,   227, 32,  162,
    161, 26,  14,  12,  0,   1,   41,  14,  13,  0,   0,   161, 27,  14,  12,  1,   1,   62,  14,  13,  1,   0,
    162, 161, 29,  14,  14,  1,   0,   178, 0,   253, 94,  94,  56,  228, 87,  162, 161, 32,  14,  10,  1,   0,
    227, 36,  162, 161, 34,  178, 6,   14,  7,   1,   0,   87,  227, 38,  162, 161, 36,  146, 0,   55,  159, 84,
    228, 14,  9,   1,   0,   90,  228, 90,  2,   249, 2,   87,  134, 5,   0,   0};

u8 g_AreaScript4[AREA051_SCRIPT_4_BYTES] = {161, 41,  95, 95,  14,  8,  0,   0,  162, 95,  95, 147, 0,   55, 159, 227,
                                            14,  180, 55, 162, 161, 46, 228, 95, 95,  227, 16, 162, 161, 48, 14,  8,
                                            0,   0,   95, 95,  95,  95, 228, 95, 95,  95,  95, 227, 18,  95, 162, 255};

u8 g_AreaScript5[AREA051_SCRIPT_5_BYTES] = {
    227, 13,  160, 40,  95, 95,  14,  11,  1,   0,  87,  147, 0,  55,  159, 162, 161, 45,  228, 88, 14, 8,   1,
    0,   227, 15,  95,  95, 162, 161, 47,  228, 14, 5,   1,   1,  26,  56,  228, 14,  9,   1,   0,  86, 228, 86,
    2,   249, 2,   227, 17, 95,  162, 147, 0,   55, 159, 161, 49, 147, 0,   55,  159, 162, 255, 0,  0,  0};

u8 g_AreaScript6[AREA051_SCRIPT_6_BYTES] = {14, 0, 1,   1, 233, 6,  0,  0, 64, 250, 0,   255, 0, 3,
                                            0,  2, 245, 8, 136, 13, 11, 0, 20, 0,   135, 11,  0, 0};

u8 g_AreaScript7[AREA051_SCRIPT_7_BYTES] = {14, 0,   1,  1,   233, 6,  0, 0, 64, 253, 128, 255, 0, 3, 0,
                                            14, 0,   0,  1,   233, 0,  6, 0, 64, 253, 128, 255, 0, 3, 0,
                                            2,  245, 13, 136, 13,  38, 0, 8, 0,  135, 11,  0,   0, 0};

u8 g_AreaScript8[AREA051_SCRIPT_8_BYTES] = {14, 0,   1,  1,   233, 6,  0, 0,  64, 250, 0,  255, 0, 3, 0,
                                            14, 0,   0,  1,   233, 0,  6, 0,  64, 250, 0,  255, 0, 3, 0,
                                            2,  245, 10, 136, 13,  32, 0, 26, 0,  135, 11, 0,   0, 0};

u8 g_AreaScript9[AREA051_SCRIPT_9_BYTES] = {14, 0,   0, 1,   233, 0,  6, 0,  64, 253, 192, 255, 0, 3, 0,
                                            14, 0,   1, 1,   233, 6,  0, 0,  64, 253, 192, 255, 0, 3, 0,
                                            2,  245, 4, 136, 13,  30, 0, 37, 0,  135, 11,  0,   0, 0};

u8 g_AreaScript10[AREA051_SCRIPT_10_BYTES] = {14, 0,   1, 1,  233, 10, 0,   0,   64, 252, 128, 255, 0,   3,   0,
                                              2,  245, 4, 14, 0,   0,  1,   233, 0,  10,  0,   64,  252, 128, 255,
                                              0,  3,   0, 2,  245, 6,  136, 13,  15, 0,   34,  0,   135, 11};

u8 g_AreaScript11[AREA051_SCRIPT_11_BYTES] = {14, 0, 0,   1, 233, 0,  6,  0, 64, 250, 0,   255, 0, 3,
                                              0,  2, 245, 7, 136, 13, 14, 0, 38, 0,   135, 11,  0, 0};

u8 g_AreaScript12[AREA051_SCRIPT_12_BYTES] = {14, 0, 0,   1, 233, 0,  6,  0, 64, 253, 128, 255, 0, 3,
                                              0,  2, 245, 5, 136, 13, 15, 0, 37, 0,   135, 11,  0, 0};

u8 g_AreaScript13[AREA051_SCRIPT_13_BYTES] = {14, 0, 1,   1, 233, 6,  0,  0, 64, 250, 0,   255, 0, 3,
                                              0,  2, 245, 6, 136, 13, 15, 0, 59, 0,   135, 11,  0, 0};

u8 g_AreaScript14[AREA051_SCRIPT_14_BYTES] = {14, 0, 1,   1, 233, 6,  0,  0, 64, 253, 128, 255, 0, 3,
                                              0,  2, 245, 5, 136, 13, 16, 0, 60, 0,   135, 11,  0, 0};

u8 g_AreaScript15[AREA051_SCRIPT_15_BYTES] = {14, 0,   1, 1,  233, 6, 0,   0,   64, 253, 128, 255, 0,   3,   0,
                                              2,  245, 3, 14, 0,   0, 1,   233, 0,  6,   0,   64,  253, 128, 255,
                                              0,  3,   0, 14, 0,   1, 1,   233, 6,  0,   0,   64,  253, 128, 255,
                                              0,  3,   0, 2,  245, 2, 136, 13,  15, 0,   65,  0,   135, 11,  0};

u8 g_AreaScript16[AREA051_SCRIPT_16_BYTES] = {196, 2,  0,   128, 0, 128, 192, 0,   0,   0,  1, 193, 28,  28, 28,
                                              161, 44, 235, 178, 7, 195, 2,   0,   4,   0,  4, 2,   250, 31, 195,
                                              0,   0,  0,   0,   0, 193, 254, 254, 254, 83, 2, 251, 13,  255};

u8 g_AreaScript17[AREA051_SCRIPT_17_BYTES] = {161, 44, 235, 255};

u8 g_AreaScript18[AREA051_SCRIPT_18_BYTES] = {222, 1, 11, 0};

u8* g_AreaScripts[AREA051_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13,
    g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17, g_AreaScript18};

u8 g_AreaCameraScript0[AREA051_CAMERA_SCRIPT_0_BYTES] = {232, 4,   161, 2, 242, 5, 24, 232,
                                                         2,   162, 161, 4, 242, 1, 14, 239};

u8 g_AreaCameraScript1[AREA051_CAMERA_SCRIPT_1_BYTES] = {161, 15, 13,  1, 0,  16, 0,   131,
                                                         161, 18, 242, 1, 20, 44, 239, 0};

u8* g_AreaCameraScripts[AREA051_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1};

u8 g_AreaScript14_0[AREA051_SCRIPT_14_0_BYTES] = {49, 0, 0, 0};

u8 g_AreaScript14_1[AREA051_SCRIPT_14_1_BYTES] = {49, 0, 1, 1};

u8 g_AreaScript14_2[AREA051_SCRIPT_14_2_BYTES] = {1, 10, 3, 0};

u8 g_AreaScript14_3[AREA051_SCRIPT_14_3_BYTES] = {
    227, 1,   145, 0,   28,  159, 56,  162, 161, 4,   13,  3,   1,   5,   0,   82, 227, 3,   161, 5,
    147, 0,   28,  159, 162, 161, 7,   145, 0,   28,  159, 162, 161, 9,   146, 0,  28,  159, 162, 161,
    11,  147, 0,   28,  159, 95,  95,  162, 161, 13,  232, 2,   60,  162, 161, 15, 95,  14,  97,  0,
    0,   238, 178, 1,   201, 1,   161, 16,  238, 253, 178, 2,   95,  162, 161, 23, 178, 3,   134, 2};

u8 g_AreaScript14_4[AREA051_SCRIPT_14_4_BYTES] = {
    161, 11,  72, 147, 0,   28,  159, 162, 161, 13,  147, 0,   28,  159, 162, 161, 16,  56,
    155, 0,   28, 159, 161, 18,  13,  3,   0,   7,   0,   161, 19,  155, 0,   28,  159, 161,
    20,  155, 0,  28,  159, 162, 161, 25,  155, 0,   28,  159, 162, 161, 29,  14,  97,  0,
    0,   178, 1,  201, 1,   95,  238, 161, 30,  238, 253, 178, 2,   162, 134, 2,   0,   0};

u8 g_AreaScript14_5[AREA051_SCRIPT_14_5_BYTES] = {161, 43, 14,  98, 0, 0, 253, 178, 4,  192, 0,   0,
                                                  0,   1,  193, 1,  1, 1, 2,   252, 30, 162, 178, 3,
                                                  196, 2,  0,   2,  0, 2, 2,   250, 95, 235, 162, 255};

u8 g_AreaScript14_6[AREA051_SCRIPT_14_6_BYTES] = {13, 0, 0, 0, 0, 235, 255, 0};

u8* g_AreaScripts14[AREA051_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2, g_AreaScript14_3,
                                                 g_AreaScript14_4, g_AreaScript14_5, g_AreaScript14_6};

PORT(const)
Callback g_AreaSteps[AREA051_STEPS_COUNT] = {UI_MessageAnswerSelect, Area_MyrnegCheckFloorDamage,
                                             Area_MyrnegFollowSourceActor};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaScript14_0,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[3],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       1,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[1],
                       Area_MyrnegPatchMapRecord81};
