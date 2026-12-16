/* area015: one source file; the bytes show no boundary inside this image. */
#include "area015_13.h"

#define AREA015_EXITS_BYTES                             48
#define AREA015_UNK_2_C_BYTES                           16
#define AREA015_SETUP_STREAM_BYTES                      628
#define AREA015_MC_NEIL_MANOR_AREA_SETUP_STREAM_1_BYTES 48
#define AREA015_MC_NEIL_MANOR_AREA_SETUP_STREAM_2_BYTES 340
#define AREA015_SCRIPT_0_BYTES                          84
#define AREA015_SCRIPT_1_BYTES                          4
#define AREA015_SCRIPT_2_BYTES                          4
#define AREA015_SCRIPT_3_BYTES                          12
#define AREA015_SCRIPT_4_BYTES                          12
#define AREA015_SCRIPT_5_BYTES                          4
#define AREA015_SCRIPT_6_BYTES                          4
#define AREA015_SCRIPT_7_BYTES                          40
#define AREA015_SCRIPT_8_BYTES                          108
#define AREA015_SCRIPT_9_BYTES                          40
#define AREA015_SCRIPT_10_BYTES                         72
#define AREA015_SCRIPT_11_BYTES                         52
#define AREA015_SCRIPTS_COUNT                           12
#define AREA015_SCRIPT_14_0_BYTES                       8
#define AREA015_SCRIPT_14_1_BYTES                       8
#define AREA015_SCRIPT_14_2_BYTES                       8
#define AREA015_SCRIPT_14_3_BYTES                       8
#define AREA015_SCRIPT_14_4_BYTES                       4
#define AREA015_SCRIPT_14_5_BYTES                       4
#define AREA015_SCRIPT_14_6_BYTES                       8
#define AREA015_SCRIPT_14_7_BYTES                       4
#define AREA015_SCRIPT_14_8_BYTES                       8
#define AREA015_SCRIPT_14_9_BYTES                       4
#define AREA015_SCRIPT_14_10_BYTES                      8
#define AREA015_SCRIPT_14_11_BYTES                      88
#define AREA015_SCRIPT_14_12_BYTES                      48
#define AREA015_SCRIPT_14_13_BYTES                      48
#define AREA015_SCRIPT_14_14_BYTES                      152
#define AREA015_SCRIPT_14_15_BYTES                      144
#define AREA015_SCRIPT_14_16_BYTES                      104
#define AREA015_SCRIPT_14_17_BYTES                      152
#define AREA015_SCRIPT_14_18_BYTES                      144
#define AREA015_SCRIPT_14_19_BYTES                      104
#define AREA015_SCRIPT_14_20_BYTES                      52
#define AREA015_SCRIPT_14_21_BYTES                      64
#define AREA015_SCRIPT_14_22_BYTES                      128
#define AREA015_SCRIPT_14_23_BYTES                      4
#define AREA015_SCRIPT_14_24_BYTES                      4
#define AREA015_SCRIPT_14_25_BYTES                      4
#define AREA015_SCRIPT_14_26_BYTES                      4
#define AREA015_SCRIPT_14_27_BYTES                      4
#define AREA015_SCRIPT_14_28_BYTES                      12
#define AREA015_SCRIPT_14_29_BYTES                      16
#define AREA015_SCRIPT_14_30_BYTES                      12
#define AREA015_SCRIPT_14_31_BYTES                      8
#define AREA015_SCRIPT_14_32_BYTES                      8
#define AREA015_SCRIPT_14_33_BYTES                      12
#define AREA015_SCRIPT_14_34_BYTES                      8
#define AREA015_SCRIPT_14_35_BYTES                      8
#define AREA015_SCRIPT_14_36_BYTES                      12
#define AREA015_SCRIPT_14_37_BYTES                      12
#define AREA015_SCRIPT_14_38_BYTES                      108
#define AREA015_SCRIPT_14_39_BYTES                      116
#define AREA015_SCRIPT_14_40_BYTES                      236
#define AREA015_SCRIPTS_14_COUNT                        41
#define AREA015_CAMERA_SCRIPT_0_BYTES                   12
#define AREA015_CAMERA_SCRIPTS_COUNT                    1
#define AREA015_DEF_TARGET_0_COUNT                      7
#define AREA015_DEF_ROWS_COUNT                          1
#define AREA015_SETUP_CHAIN_0_BYTES                     8
#define AREA015_SETUP_CHAIN_1_BYTES                     8
#define AREA015_SETUP_CHAIN_2_BYTES                     24
#define AREA015_SETUP_CHAIN_3_BYTES                     24
#define AREA015_SETUP_CHAIN_4_BYTES                     8
#define AREA015_SETUP_CHAIN_5_BYTES                     8
#define AREA015_SETUP_CHAIN_6_BYTES                     16
#define AREA015_SETUP_CHAIN_7_BYTES                     16
#define AREA015_SETUP_CHAIN_8_BYTES                     16
#define AREA015_SETUP_CHAIN_9_BYTES                     16
#define AREA015_SETUP_CHAIN_10_BYTES                    16
#define AREA015_SETUP_CHAIN_11_BYTES                    16
#define AREA015_SETUP_CHAIN_12_BYTES                    16
#define AREA015_SETUP_CHAIN_13_BYTES                    16
#define AREA015_SETUP_CHAIN_14_BYTES                    16
#define AREA015_SETUP_CHAIN_15_BYTES                    16
#define AREA015_SETUP_CHAIN_16_BYTES                    16
#define AREA015_SETUP_CHAIN_17_BYTES                    16
#define AREA015_SETUP_CHAIN_18_BYTES                    20
#define AREA015_SETUP_LISTS_COUNT                       19
#define AREA015_AREA_SCRIPTS_COUNT                      6
#define AREA015_STEPS_COUNT                             1
#define AREA015_PATROL_LOOK_ANIMS_BYTES                 4

/* func_801F2C04 */
MATCH static void Area_SetEncounterRatesByFlag(void) {
    if (g_ScenarioFlags & 0x1) {
        g_EncounterZones[g_GameAreaId][1].rate = 2;
        g_EncounterZones[g_GameAreaId][2].rate = 2;
    } else {
        g_EncounterZones[g_GameAreaId][1].rate = 0;
        g_EncounterZones[g_GameAreaId][2].rate = 0;
    }
}

/* func_801F2CB8 */
MATCH static void UI_MessageAnswerSelectValue(void) {
    Area_WorldMapSelectAnswerValue(0xFFFFu, 100, 101);
}

/* func_801F2CF8 */
MATCH static void Area_EnableAllDrawFlags(void) {
    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SubCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* func_801F2D78 */
#include "overlays/area/shared/Area_RunSubStep.inc.c"

/* func_801F2DBC */
MATCH static void Area_GuardLookStart(void) {
    s32 index;

    index                = (g_FrameCount & 0x2) >> 1;
    SELF(Actor)->counter = RANDOM_MASK(7);
    index                = index * 2;
    Script_Request(g_AreaGuardLookAnims[index]);
    SELF(Actor)->mirror  = g_AreaGuardLookMirrors[index];
    SELF(Actor)->vars[1] = 1;
    g_ScriptState->cursor -= 2;
}

/* func_801F2E60 */
MATCH static void Area_GuardLookWait(void) {
    if (SELF(Actor)->counter-- == 0) {
        SELF(Actor)->vars[1] = 0;
    }
    if (g_ScenarioState.timer == 0) {
        SELF(Actor)->vars[1] = 0;
        SELF(Actor)->counter = 0;
    } else {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F2EE8 */
MATCH static void Area_RunPatrolStep(void) {
    SYS_DISPATCH_BYTE(g_AreaPatrolStepHandlers, SELF(Actor)->vars[1]);
}

/* func_801F2F2C */
MATCH static void Area_PatrolLookStart(void) {
    s32 index;

    index                = (g_FrameCount & 0x2) >> 1;
    SELF(Actor)->counter = RANDOM_MASK(7);
    index                = index * 2;
    Script_Request(g_AreaPatrolLookAnims[index]);
    SELF(Actor)->mirror  = g_AreaPatrolLookAnims[index + 1];
    SELF(Actor)->vars[1] = 1;
    g_ScriptState->cursor -= 2;
}

u8 g_AreaExits[AREA015_EXITS_BYTES] = {25,  82, 13, 0, 128, 28, 0,  3, 0,  2,  5,   0,  54, 82, 13,  0,
                                       128, 57, 0,  3, 0,   2,  5,  0, 50, 68, 15,  0,  0,  8,  128, 5,
                                       1,   2,  7,  0, 9,   5,  15, 0, 0,  51, 128, 68, 1,  2,  3,   0};

u8 g_AreaUnk2C[AREA015_UNK_2_C_BYTES] = {2, 2, 135, 2, 8, 4, 0, 0, 23, 79, 135, 1, 23, 128, 1, 0};

u8 g_AreaSetupStream[AREA015_SETUP_STREAM_BYTES] = {
    244, 0,   246, 1,   244, 8,   246, 0,   163, 0,   14,  1,   62,  6,   0,   0,   0,   0,   0,   0,   255, 255, 19,
    0,   58,  0,   1,   1,   0,   38,  5,   28,  6,   0,   0,   0,   0,   1,   19,  0,   58,  0,   3,   3,   0,   38,
    5,   22,  6,   0,   0,   0,   0,   2,   16,  0,   218, 0,   1,   1,   0,   40,  0,   25,  6,   0,   0,   24,  0,
    3,   16,  0,   162, 0,   1,   1,   0,   41,  0,   25,  6,   0,   0,   24,  0,   4,   16,  0,   163, 0,   1,   1,
    5,   15,  5,   62,  6,   0,   0,   24,  0,   7,   248, 246, 1,   16,  0,   159, 0,   1,   1,   0,   5,   0,   3,
    6,   0,   0,   88,  0,   5,   19,  0,   225, 0,   1,   1,   0,   4,   0,   5,   6,   0,   0,   64,  0,   6,   248,
    245, 248, 246, 2,   241, 9,   1,   244, 8,   246, 0,   163, 0,   14,  1,   62,  6,   0,   0,   0,   0,   0,   0,
    255, 255, 19,  0,   58,  0,   1,   1,   0,   38,  5,   28,  6,   0,   0,   0,   128, 6,   19,  0,   58,  0,   3,
    3,   0,   38,  5,   22,  6,   0,   0,   0,   128, 7,   16,  0,   218, 0,   1,   1,   0,   40,  0,   25,  6,   0,
    0,   24,  128, 8,   16,  0,   162, 0,   1,   1,   0,   41,  0,   25,  6,   0,   0,   24,  128, 9,   16,  0,   163,
    0,   1,   1,   5,   15,  5,   62,  6,   0,   0,   24,  128, 12,  248, 246, 1,   16,  0,   159, 0,   1,   1,   0,
    5,   0,   3,   6,   0,   0,   88,  128, 10,  19,  0,   225, 0,   1,   1,   0,   4,   0,   5,   6,   0,   0,   64,
    128, 11,  248, 245, 253, 244, 8,   246, 1,   19,  0,   127, 0,   1,   1,   0,   2,   5,   4,   6,   0,   0,   64,
    128, 18,  248, 245, 25,  0,   58,  0,   1,   1,   0,   11,  0,   47,  6,   0,   0,   8,   255, 255, 241, 2,   5,
    179, 0,   14,  1,   62,  4,   2,   0,   0,   0,   0,   0,   255, 255, 3,   0,   58,  0,   1,   1,   0,   14,  0,
    63,  4,   2,   0,   1,   128, 0,   1,   3,   0,   58,  0,   1,   1,   0,   14,  0,   62,  4,   2,   0,   1,   128,
    1,   2,   241, 2,   6,   103, 4,   1,   1,   0,   37,  0,   52,  4,   2,   0,   72,  128, 2,   3,   1,   103, 3,
    1,   1,   0,   37,  0,   25,  4,   2,   0,   72,  128, 3,   4,   2,   254, 253, 179, 0,   14,  1,   62,  4,   2,
    0,   0,   0,   7,   0,   255, 255, 3,   0,   58,  0,   1,   1,   0,   14,  0,   63,  4,   2,   0,   1,   128, 4,
    5,   3,   0,   58,  0,   1,   1,   0,   14,  0,   62,  4,   2,   0,   1,   128, 5,   6,   254, 254, 248, 246, 3,
    246, 4,   246, 5,   244, 8,   246, 0,   163, 0,   14,  1,   62,  6,   0,   0,   0,   0,   0,   0,   255, 255, 19,
    0,   58,  0,   1,   1,   0,   38,  5,   22,  6,   0,   0,   0,   0,   26,  19,  0,   58,  0,   3,   3,   0,   38,
    5,   28,  6,   0,   0,   0,   0,   27,  248, 246, 1,   16,  0,   123, 0,   1,   1,   0,   5,   0,   3,   6,   0,
    0,   72,  0,   28,  248, 245, 248, 246, 6,   246, 7,   244, 8,   246, 0,   163, 0,   14,  1,   62,  6,   0,   0,
    0,   0,   0,   0,   255, 255, 19,  0,   58,  0,   1,   1,   0,   38,  5,   22,  6,   0,   0,   0,   0,   26,  19,
    0,   58,  0,   3,   3,   0,   38,  5,   28,  6,   0,   0,   0,   0,   85,  248, 245, 248, 246, 8,   244, 8,   246,
    0,   163, 0,   14,  1,   62,  6,   0,   0,   0,   0,   0,   0,   255, 255, 19,  0,   58,  0,   1,   1,   0,   38,
    0,   28,  6,   0,   0,   0,   128};

/* D_801F3284 */
u8 g_AreaMcNeilManorAreaSetupStream1[AREA015_MC_NEIL_MANOR_AREA_SETUP_STREAM_1_BYTES] = {
    13, 19, 0,  58, 0, 3, 3, 0,   38, 0,  23, 6,  0, 0, 0, 128, 14, 24, 0,  58, 0, 1, 1, 0,
    15, 5,  62, 6,  0, 0, 8, 128, 15, 19, 0,  58, 0, 3, 3, 0,   37, 0,  39, 3,  2, 0, 0, 128};

/* D_801F32B4 */
u8 g_AreaMcNeilManorAreaSetupStream2[AREA015_MC_NEIL_MANOR_AREA_SETUP_STREAM_2_BYTES] = {
    16,  241, 2,   14,  17,  1,   194, 0,   1,   1,   0,   51,  0,   63,  6,   0,   0,   8,   0,   29, 16,  1,   210,
    0,   3,   3,   0,   39,  0,   28,  6,   0,   0,   24,  0,   30,  17,  1,   194, 0,   1,   1,   0,  41,  0,   22,
    6,   0,   0,   24,  0,   33,  16,  1,   194, 0,   3,   3,   0,   17,  5,   62,  6,   0,   0,   24, 0,   34,  16,
    1,   202, 0,   3,   3,   0,   29,  0,   27,  6,   0,   0,   24,  255, 255, 16,  0,   164, 0,   1,  1,   0,   29,
    0,   25,  6,   0,   0,   24,  255, 255, 253, 19,  0,   156, 0,   3,   3,   0,   42,  0,   26,  3,  2,   0,   0,
    0,   88,  254, 240, 2,   14,  241, 2,   15,  1,   1,   206, 0,   1,   1,   0,   54,  0,   43,  4,  2,   0,   24,
    128, 1,   8,   1,   1,   194, 0,   1,   1,   0,   53,  0,   41,  4,   2,   0,   24,  128, 1,   9,  1,   1,   194,
    0,   1,   1,   0,   55,  0,   41,  4,   2,   0,   24,  128, 1,   9,   1,   1,   194, 0,   1,   1,  0,   52,  0,
    39,  4,   2,   0,   24,  128, 1,   9,   1,   1,   194, 0,   1,   1,   0,   56,  0,   39,  4,   2,  0,   24,  128,
    1,   11,  1,   1,   194, 0,   1,   1,   0,   54,  0,   37,  4,   2,   0,   24,  128, 1,   9,   0,  1,   184, 0,
    1,   1,   0,   54,  0,   39,  4,   1,   0,   136, 128, 1,   10,  254, 254, 248, 246, 1,   16,  0,  159, 0,   1,
    1,   1,   5,   1,   8,   6,   0,   0,   72,  128, 17,  248, 245, 248, 246, 9,   246, 10,  246, 11, 246, 12,  246,
    13,  246, 14,  246, 15,  244, 8,   246, 0,   163, 0,   14,  1,   62,  6,   0,   0,   0,   0,   0,  0,   255, 255,
    19,  0,   58,  0,   1,   1,   0,   38,  0,   28,  6,   0,   0,   0,   0,   93,  248, 246, 1,   16, 0,   159, 0,
    1,   1,   1,   5,   1,   3,   6,   0,   0,   72,  0,   92,  248, 245, 248, 245, 255, 0};

u8 g_AreaScript0[AREA015_SCRIPT_0_BYTES] = {
    161, 8,  212, 0,   0,   0,   32,  0,   0,   6,   212, 0,   0,   255, 224, 0,   0,   6,  212, 0,  0,
    0,   32, 0,   0,   6,   212, 0,   0,   255, 224, 0,   0,   6,   212, 0,   0,   0,   32, 0,   0,  6,
    161, 20, 212, 0,   0,   0,   64,  0,   0,   8,   178, 0,   162, 161, 23,  82,  212, 0,  0,   3,  192,
    0,   0,  10,  213, 178, 1,   214, 222, 0,   222, 1,   222, 0,   222, 1,   222, 2,   78, 160, 30, 255};

u8 g_AreaScript1[AREA015_SCRIPT_1_BYTES] = {161, 20, 230, 0};

u8 g_AreaScript2[AREA015_SCRIPT_2_BYTES] = {161, 20, 230, 0};

u8 g_AreaScript3[AREA015_SCRIPT_3_BYTES] = {231, 6, 4, 20, 3, 0, 9, 0, 0, 230, 0, 0};

u8 g_AreaScript4[AREA015_SCRIPT_4_BYTES] = {231, 6, 4, 20, 3, 0, 9, 0, 0, 230, 0, 0};

u8 g_AreaScript5[AREA015_SCRIPT_5_BYTES] = {161, 20, 230, 0};

u8 g_AreaScript6[AREA015_SCRIPT_6_BYTES] = {161, 20, 230, 0};

u8 g_AreaScript7[AREA015_SCRIPT_7_BYTES] = {161, 20,  212, 0,   0, 0,   64, 0,   0,   8,  178, 0,   95, 212,
                                            0,   0,   3,   192, 0, 0,   10, 213, 178, 1,  214, 222, 0,  222,
                                            1,   222, 0,   222, 1, 222, 2,  78,  160, 30, 255, 0};

u8 g_AreaScript8[AREA015_SCRIPT_8_BYTES] = {
    161, 9,   14, 3,   1,   1,   242, 5,   14, 14,  1,  1,  0,   161, 11,  14,  0,   1,   0,   253, 161, 15,
    149, 0,   40, 159, 162, 14,  1,   1,   0,  161, 17, 14, 4,   1,   0,   253, 161, 21,  222, 5,   162, 161,
    23,  14,  0,  1,   0,   253, 162, 161, 25, 14,  1,  1,  0,   82,  162, 161, 35,  14,  0,   1,   0,   253,
    162, 149, 0,  40,  227, 82,  162, 161, 38, 148, 0,  40, 159, 95,  95,  95,  95,  162, 161, 40,  148, 0,
    40,  159, 14, 1,   1,   0,   82,  162, 14, 3,   1,  1,  238, 81,  242, 5,   20,  230, 0,   0};

u8 g_AreaScript9[AREA015_SCRIPT_9_BYTES] = {161, 9,   14, 2,   1,  1,  242, 5,   14, 14,  1,   1,  0, 161,
                                            21,  222, 4,  161, 23, 14, 0,   1,   0,  161, 25,  14, 1, 1,
                                            0,   161, 41, 14,  2,  1,  1,   242, 5,  30,  230, 0};

u8 g_AreaScript10[AREA015_SCRIPT_10_BYTES] = {
    161, 9,   14, 2,   0,   1,   58,  232, 3,   60, 232, 1,   58,  2,  250, 1,   14, 1,   0, 1,   162, 161, 11,  227,
    73,  148, 0,  30,  159, 162, 161, 13,  148, 0,  30,  159, 227, 75, 162, 161, 28, 147, 0, 30,  159, 162, 161, 33,
    147, 0,   30, 159, 162, 161, 41,  14,  2,   0,  1,   58,  232, 3,  60,  232, 1,  58,  2, 250, 4,   162, 230, 0};

u8 g_AreaScript11[AREA015_SCRIPT_11_BYTES] = {
    161, 9,   14, 2,   1,  1,  242, 5, 14, 14,  1,  1,  0, 161, 13, 14,  0,  1,  0, 161, 16, 14,  1, 1,  0,   161,
    21,  222, 4,  161, 23, 14, 0,   1, 0,  161, 25, 14, 1, 1,   0,  161, 41, 14, 2, 1,   1,  242, 5, 30, 230, 0};

u8* g_AreaScripts[AREA015_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2,  g_AreaScript3,
                                            g_AreaScript4, g_AreaScript5, g_AreaScript6,  g_AreaScript7,
                                            g_AreaScript8, g_AreaScript9, g_AreaScript10, g_AreaScript11};

u8 g_AreaScript14_0[AREA015_SCRIPT_14_0_BYTES] = {3, 0, 4, 3, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA015_SCRIPT_14_1_BYTES] = {3, 0, 4, 3, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA015_SCRIPT_14_2_BYTES] = {3, 0, 4, 3, 6, 7, 8, 0};

u8 g_AreaScript14_3[AREA015_SCRIPT_14_3_BYTES] = {3, 0, 4, 3, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA015_SCRIPT_14_4_BYTES] = {131, 12, 13, 14};

u8 g_AreaScript14_5[AREA015_SCRIPT_14_5_BYTES] = {130, 15, 16, 0};

u8 g_AreaScript14_6[AREA015_SCRIPT_14_6_BYTES] = {3, 0, 4, 3, 17, 18, 19, 0};

u8 g_AreaScript14_7[AREA015_SCRIPT_14_7_BYTES] = {130, 20, 21, 0};

u8 g_AreaScript14_8[AREA015_SCRIPT_14_8_BYTES] = {3, 0, 4, 3, 22, 23, 24, 0};

u8 g_AreaScript14_9[AREA015_SCRIPT_14_9_BYTES] = {130, 25, 26, 0};

u8 g_AreaScript14_10[AREA015_SCRIPT_14_10_BYTES] = {3, 2, 7, 8, 27, 28, 29, 0};

u8 g_AreaScript14_11[AREA015_SCRIPT_14_11_BYTES] = {
    160, 0,  161, 2,  13, 55, 0,  81, 0,   26,  14, 21, 0,   0,  161, 4,  14, 1,   0,  0,   14, 21,
    0,   0,  90,  14, 1,  0,  0,  90, 161, 7,   14, 37, 0,   0,  84,  14, 1,  0,   0,  81,  14, 45,
    0,   0,  84,  14, 1,  0,  0,  81, 14,  37,  0,  0,  84,  14, 1,   0,  0,  81,  14, 45,  0,  0,
    84,  14, 1,   0,  0,  14, 16, 0,  0,   147, 0,  28, 159, 14, 1,   0,  0,  162, 95, 161, 8,  239};

u8 g_AreaScript14_12[AREA015_SCRIPT_14_12_BYTES] = {
    201, 1,  13, 54, 0, 81,  0,  30, 32, 48, 56,  162, 161, 3,   14, 33, 0,   0,   227, 48,  162, 161, 5, 227,
    49,  14, 5,  0,  0, 228, 64, 72, 16, 30, 162, 232, 4,   228, 31, 26, 235, 201, 0,   161, 99,  239, 0, 0};

u8 g_AreaScript14_13[AREA015_SCRIPT_14_13_BYTES] = {
    161, 1,  13, 54, 0, 81, 0,   162, 26, 14,  21, 0,  0,   162, 161, 4,   14, 1,  0,   0,   14,  21, 0,   0,
    90,  14, 1,  0,  0, 90, 162, 161, 6,  147, 0,  28, 159, 232, 4,   228, 31, 30, 162, 235, 161, 99, 239, 0};

u8 g_AreaScript14_14[AREA015_SCRIPT_14_14_BYTES] = {
    160, 0,   14,  51,  0,   0,   88,  14,  7,   0,  0,   84,  14, 43,  0,   0,   88,  14, 7,   0,  0,   84,
    14,  19,  0,   0,   253, 228, 247, 15,  0,   61, 0,   18,  1,  219, 44,  14,  39,  0,  0,   84, 14,  3,
    0,   0,   82,  14,  47,  0,   0,   84,  14,  3,  0,   0,   82, 14,  39,  0,   0,   84, 14,  3,  0,   0,
    82,  14,  47,  0,   0,   84,  14,  3,   0,   0,  162, 227, 54, 95,  14,  39,  0,   0,  161, 3,  228, 48,
    162, 161, 6,   228, 56,  66,  72,  162, 161, 21, 145, 0,   28, 159, 14,  27,  0,   0,  161, 30, 147, 0,
    30,  159, 161, 32,  14,  35,  0,   0,   90,  14, 7,   0,   0,  90,  161, 33,  14,  35, 0,   0,  88,  14,
    7,   0,   0,   88,  14,  35,  0,   0,   88,  14, 7,   0,   0,  88,  95,  162, 161, 99, 239, 0};

u8 g_AreaScript14_15[AREA015_SCRIPT_14_15_BYTES] = {
    13, 40,  0,   62, 0,   161, 1,   235, 232, 4,  77, 77,  77,  77,  162, 77,  77,  77,  77,  76,  161, 5,   232, 2,
    78, 162, 161, 7,  64,  56,  48,  14,  101, 0,  0,  253, 162, 227, 56,  160, 20,  161, 22,  146, 0,   48,  159, 162,
    88, 178, 2,   14, 102, 0,   0,   253, 161, 31, 13, 14,  0,   62,  0,   14,  103, 0,   0,   253, 14,  3,   0,   0,
    95, 14,  93,  0,  0,   253, 227, 59,  14,  3,  0,  0,   14,  31,  0,   0,   227, 60,  162, 32,  228, 32,  24,  16,
    72, 14,  43,  0,  0,   90,  14,  7,   0,   0,  90, 14,  51,  0,   0,   90,  14,  7,   0,   0,   90,  14,  43,  0,
    0,  90,  14,  7,  0,   0,   90,  14,  51,  0,  0,  90,  14,  7,   0,   0,   227, 61,  162, 161, 99,  239, 0,   0};

u8 g_AreaScript14_16[AREA015_SCRIPT_14_16_BYTES] = {
    13, 40,  0,   63,  0,   161, 2,   235, 232, 4,  77,  77, 77,  77, 77,  77,  77,  77,  162, 76, 161,
    4,  227, 55,  162, 161, 6,   232, 2,   16,  76, 161, 21, 145, 0,  28,  159, 14,  27,  0,   0,  227,
    57, 162, 161, 30,  147, 0,   30,  159, 232, 3,  228, 74, 14,  19, 0,   1,   227, 58,  14,  7,  0,
    0,  162, 161, 32,  14,  35,  0,   0,   90,  14, 7,   0,  0,   90, 161, 33,  14,  35,  0,   0,  88,
    14, 7,   0,   0,   88,  14,  35,  0,   0,   88, 14,  7,  0,   0,  88,  161, 99,  239, 0,   0};

u8 g_AreaScript14_17[AREA015_SCRIPT_14_17_BYTES] = {
    160, 0,   14,  51,  0,   0,   88,  14,  7,   0,  0,   84,  14, 43,  0,   0,   88,  14, 7,   0,  0,   84,
    14,  19,  0,   0,   253, 228, 247, 15,  0,   61, 0,   18,  1,  219, 44,  14,  39,  0,  0,   84, 14,  3,
    0,   0,   82,  14,  47,  0,   0,   84,  14,  3,  0,   0,   82, 14,  39,  0,   0,   84, 14,  3,  0,   0,
    82,  14,  47,  0,   0,   84,  14,  3,   0,   0,  162, 227, 54, 95,  14,  39,  0,   0,  161, 3,  228, 48,
    162, 161, 6,   228, 56,  66,  72,  162, 161, 21, 145, 0,   28, 159, 14,  27,  0,   0,  161, 30, 147, 0,
    30,  159, 161, 32,  14,  35,  0,   0,   90,  14, 7,   0,   0,  90,  161, 33,  14,  35, 0,   0,  88,  14,
    7,   0,   0,   88,  14,  35,  0,   0,   88,  14, 7,   0,   0,  88,  95,  162, 161, 99, 239, 0};

u8 g_AreaScript14_18[AREA015_SCRIPT_14_18_BYTES] = {
    13, 40,  0,   62, 0,   161, 1,   235, 232, 4,  77, 77,  77,  77,  162, 77,  77,  77,  77,  76,  161, 5,   232, 2,
    78, 162, 161, 7,  64,  56,  48,  14,  101, 0,  0,  253, 162, 227, 56,  160, 20,  161, 22,  146, 0,   48,  159, 162,
    88, 178, 2,   14, 102, 0,   0,   253, 161, 31, 13, 14,  0,   62,  0,   14,  103, 0,   0,   253, 14,  3,   0,   0,
    95, 14,  93,  0,  0,   253, 227, 59,  14,  3,  0,  0,   14,  31,  0,   0,   227, 60,  162, 32,  228, 32,  24,  16,
    72, 14,  43,  0,  0,   90,  14,  7,   0,   0,  90, 14,  51,  0,   0,   90,  14,  7,   0,   0,   90,  14,  43,  0,
    0,  90,  14,  7,  0,   0,   90,  14,  51,  0,  0,  90,  14,  7,   0,   0,   227, 61,  162, 161, 99,  239, 0,   0};

u8 g_AreaScript14_19[AREA015_SCRIPT_14_19_BYTES] = {
    13, 40,  0,   63,  0,   161, 2,   235, 232, 4,  77,  77, 77,  77, 77,  77,  77,  77,  162, 76, 161,
    4,  227, 55,  162, 161, 6,   232, 2,   16,  76, 161, 21, 145, 0,  28,  159, 14,  27,  0,   0,  227,
    57, 162, 161, 30,  147, 0,   30,  159, 232, 3,  228, 74, 14,  19, 0,   1,   227, 58,  14,  7,  0,
    0,  162, 161, 32,  14,  35,  0,   0,   90,  14, 7,   0,  0,   90, 161, 33,  14,  35,  0,   0,  88,
    14, 7,   0,   0,   88,  14,  35,  0,   0,   88, 14,  7,  0,   0,  88,  161, 99,  239, 0,   0};

u8 g_AreaScript14_20[AREA015_SCRIPT_14_20_BYTES] = {
    13, 8,  0,  5,  5,  72, 95, 95, 160, 0,   146, 0,  28, 159, 162, 161, 3,  74,  162, 227, 64,  162, 161, 7,  16,  82,
    72, 82, 64, 82, 72, 95, 95, 95, 95,  162, 161, 12, 64, 56,  48,  40,  48, 146, 0,   28,  159, 162, 161, 13, 239, 0};

u8 g_AreaScript14_21[AREA015_SCRIPT_14_21_BYTES] = {
    13,  5,  0,   3, 0,  72,  14, 83,  0,  1,   161, 1,   228, 16,  24,  32, 40,  162, 147, 0,   48,  159,
    161, 6,  147, 0, 48, 159, 14, 93,  0,  0,   253, 227, 65,  162, 161, 8,  147, 0,   48,  159, 161, 9,
    238, 14, 90,  0, 0,  232, 4,  161, 10, 228, 43,  43,  162, 58,  58,  42, 235, 161, 99,  239};

u8 g_AreaScript14_22[AREA015_SCRIPT_14_22_BYTES] = {
    13,  4,   0,   8,   0,  72,  14,  51,  0,   0,   88,  14,  7,   0,   0,   82,  14, 43,  0,   0,   88, 14,
    7,   0,   0,   82,  14, 51,  0,   0,   88,  14,  7,   0,   0,   82,  14,  43,  0,  0,   88,  14,  7,  0,
    0,   82,  14,  51,  0,  0,   88,  14,  7,   0,   0,   82,  14,  43,  0,   0,   88, 14,  7,   0,   0,  161,
    2,   228, 16,  24,  32, 40,  147, 0,   28,  159, 162, 161, 4,   14,  31,  0,   0,  161, 5,   228, 32, 24,
    162, 161, 8,   147, 0,  28,  159, 82,  162, 227, 66,  82,  162, 161, 11,  147, 0,  28,  159, 40,  14, 17,
    0,   0,   253, 227, 67, 232, 4,   228, 44,  44,  26,  26,  42,  235, 162, 161, 99, 239};

u8 g_AreaScript14_23[AREA015_SCRIPT_14_23_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_24[AREA015_SCRIPT_14_24_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_25[AREA015_SCRIPT_14_25_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_26[AREA015_SCRIPT_14_26_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_27[AREA015_SCRIPT_14_27_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_28[AREA015_SCRIPT_14_28_BYTES] = {13, 38, 0, 25, 0, 56, 222, 0, 95, 95, 239, 0};

u8 g_AreaScript14_29[AREA015_SCRIPT_14_29_BYTES] = {13, 39, 0, 25, 0, 56, 14, 91, 0, 0, 253, 228, 239, 0, 0, 0};

u8 g_AreaScript14_30[AREA015_SCRIPT_14_30_BYTES] = {13, 40, 0, 25, 0, 56, 95, 95, 239, 0, 0, 0};

u8 g_AreaScript14_31[AREA015_SCRIPT_14_31_BYTES] = {13, 38, 0, 25, 0, 56, 239, 0};

u8 g_AreaScript14_32[AREA015_SCRIPT_14_32_BYTES] = {13, 39, 0, 25, 0, 56, 239, 0};

u8 g_AreaScript14_33[AREA015_SCRIPT_14_33_BYTES] = {13, 17, 0, 62, 0, 56, 222, 0, 239, 0, 0, 0};

u8 g_AreaScript14_34[AREA015_SCRIPT_14_34_BYTES] = {13, 15, 0, 61, 0, 56, 239, 0};

u8 g_AreaScript14_35[AREA015_SCRIPT_14_35_BYTES] = {13, 15, 0, 63, 0, 56, 239, 0};

u8 g_AreaScript14_36[AREA015_SCRIPT_14_36_BYTES] = {13, 17, 0, 63, 0, 56, 84, 162, 161, 1, 239, 0};

u8 g_AreaScript14_37[AREA015_SCRIPT_14_37_BYTES] = {13, 17, 0, 62, 0, 56, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_38[AREA015_SCRIPT_14_38_BYTES] = {
    13, 0,   0,   0,   0,   130, 24, 218, 232, 2,   13,  54,  128, 81,  0,   131, 162, 30,  30,  95, 217, 227,
    69, 162, 161, 3,   30,  30,  30, 95,  217, 200, 5,   130, 227, 71,  162, 161, 5,   14,  107, 0,  0,   253,
    14, 74,  0,   0,   253, 227, 72, 162, 161, 7,   145, 0,   48,  159, 162, 228, 84,  200, 1,   2,  161, 17,
    13, 51,  128, 55,  128, 30,  14, 83,  0,   0,   253, 228, 162, 161, 26,  14,  37,  0,   0,   84, 162, 161,
    30, 228, 82,  162, 161, 36,  16, 72,  74,  200, 3,   130, 161, 44,  200, 1,   2,   162, 255, 239};

u8 g_AreaScript14_39[AREA015_SCRIPT_14_39_BYTES] = {
    13,  0,  0,  0,   0,   130, 24,  232, 2,   161, 1,   95,  13,  54, 128, 81,  0,   131, 30,  28,  161, 2,  14, 29,
    0,   0,  84, 95,  162, 95,  228, 30,  30,  30,  14,  21,  0,   0,  88,  161, 4,   228, 88,  14,  45,  0,  0,  84,
    14,  1,  0,  0,   84,  14,  37,  0,   0,   84,  14,  1,   0,   0,  84,  2,   236, 1,   162, 161, 6,   14, 29, 0,
    0,   84, 95, 162, 161, 8,   14,  21,  0,   0,   84,  161, 17,  13, 53,  0,   57,  0,   228, 30,  161, 18, 16, 162,
    161, 31, 14, 44,  0,   0,   82,  162, 161, 36,  228, 76,  200, 3,  130, 255, 239, 0,   0,   0};

u8 g_AreaScript14_40[AREA015_SCRIPT_14_40_BYTES] = {
    13,  50,  0,   38,  0,   56,  235, 161, 1,   227, 68,  161, 3,   227, 70,  161, 10,  235, 232, 2,   242, 5,
    22,  162, 48,  82,  40,  82,  161, 12,  14,  80,  0,   0,   253, 227, 74,  228, 162, 161, 14,  14,  31,  0,
    0,   83,  14,  3,   0,   0,   83,  2,   246, 1,   14,  81,  0,   0,   253, 227, 76,  228, 227, 77,  162, 145,
    0,   40,  159, 161, 16,  200, 5,   130, 162, 161, 19,  50,  56,  227, 78,  162, 161, 22,  200, 3,   2,   162,
    161, 24,  14,  47,  0,   0,   82,  14,  3,   0,   0,   82,  14,  39,  0,   0,   82,  14,  3,   0,   0,   82,
    95,  95,  162, 161, 27,  228, 200, 5,   130, 227, 79,  162, 161, 29,  14,  33,  0,   0,   82,  228, 82,  162,
    161, 32,  14,  82,  0,   0,   253, 148, 0,   35,  227, 80,  162, 161, 34,  228, 200, 3,   2,   14,  47,  0,
    0,   82,  88,  14,  39,  0,   0,   82,  95,  228, 200, 5,   130, 14,  33,  0,   0,   82,  228, 82,  227, 81,
    200, 3,   2,   162, 161, 37,  14,  47,  0,   0,   82,  14,  3,   0,   0,   82,  14,  39,  0,   0,   82,  14,
    3,   0,   0,   82,  2,   236, 1,   162, 161, 39,  14,  81,  0,   0,   253, 162, 161, 43,  228, 200, 5,   130,
    162, 161, 45,  14,  83,  0,   0,   253, 227, 83,  160, 0,   255, 239, 0,   0};

u8* g_AreaScripts14[AREA015_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40};

u8 g_AreaCameraScript0[AREA015_CAMERA_SCRIPT_0_BYTES] = {232, 3, 242, 1, 32, 162, 161, 42, 79, 162, 239, 0};

u8* g_AreaCameraScripts[AREA015_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

PanelPiece g_AreaDefTarget0[AREA015_DEF_TARGET_0_COUNT] = {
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

AreaDefRow g_AreaDefRows[AREA015_DEF_ROWS_COUNT] = {
    {{7, 0, 0, 0}, g_AreaDefTarget0}
};

u8 g_AreaSetupChain0[AREA015_SETUP_CHAIN_0_BYTES] = {208, 8, 128, 4, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA015_SETUP_CHAIN_1_BYTES] = {208, 8, 128, 5, 255, 0, 0, 0};

u8 g_AreaSetupChain2[AREA015_SETUP_CHAIN_2_BYTES] = {244, 4,   246, 0,   208, 0, 0,  52,  208, 8,   128, 6,
                                                     248, 246, 1,   208, 0,   0, 51, 248, 245, 255, 0,   0};

u8 g_AreaSetupChain3[AREA015_SETUP_CHAIN_3_BYTES] = {244, 5,   246, 0,   208, 0, 0,  50,  208, 8,   128, 7,
                                                     248, 246, 1,   208, 0,   0, 53, 248, 245, 255, 0,   0};

u8 g_AreaSetupChain4[AREA015_SETUP_CHAIN_4_BYTES] = {208, 8, 128, 14, 255, 0, 0, 0};

u8 g_AreaSetupChain5[AREA015_SETUP_CHAIN_5_BYTES] = {208, 8, 128, 14, 255, 0, 0, 0};

u8 g_AreaSetupChain6[AREA015_SETUP_CHAIN_6_BYTES] = {241, 2, 25, 208, 0, 0, 1, 253, 208, 0, 0, 16, 254, 255, 0, 0};

u8 g_AreaSetupChain7[AREA015_SETUP_CHAIN_7_BYTES] = {241, 2, 25, 208, 0, 0, 2, 253, 208, 0, 0, 17, 254, 255, 0, 0};

u8 g_AreaSetupChain8[AREA015_SETUP_CHAIN_8_BYTES] = {241, 2, 25, 208, 0, 0, 3, 253, 208, 0, 0, 18, 254, 255, 0, 0};

u8 g_AreaSetupChain9[AREA015_SETUP_CHAIN_9_BYTES] = {241, 2, 25, 208, 0, 0, 4, 253, 208, 0, 0, 19, 254, 255, 0, 0};

u8 g_AreaSetupChain10[AREA015_SETUP_CHAIN_10_BYTES] = {241, 2, 25, 208, 0, 0, 5, 253, 208, 0, 0, 20, 254, 255, 0, 0};

u8 g_AreaSetupChain11[AREA015_SETUP_CHAIN_11_BYTES] = {241, 2, 25, 208, 0, 0, 6, 253, 208, 0, 0, 21, 254, 255, 0, 0};

u8 g_AreaSetupChain12[AREA015_SETUP_CHAIN_12_BYTES] = {241, 2, 25, 208, 0, 0, 7, 253, 208, 0, 0, 22, 254, 255, 0, 0};

u8 g_AreaSetupChain13[AREA015_SETUP_CHAIN_13_BYTES] = {241, 2, 14, 208, 0, 0, 31, 253, 208, 0, 0, 89, 254, 255, 0, 0};

u8 g_AreaSetupChain14[AREA015_SETUP_CHAIN_14_BYTES] = {241, 2, 14, 208, 0, 0, 32, 253, 208, 0, 0, 86, 254, 255, 0, 0};

u8 g_AreaSetupChain15[AREA015_SETUP_CHAIN_15_BYTES] = {241, 2, 14, 208, 0, 0, 35, 253, 208, 0, 0, 90, 254, 255, 0, 0};

u8 g_AreaSetupChain16[AREA015_SETUP_CHAIN_16_BYTES] = {241, 2, 14, 208, 0, 0, 36, 253, 208, 0, 0, 87, 254, 255, 0, 0};

u8 g_AreaSetupChain17[AREA015_SETUP_CHAIN_17_BYTES] = {241, 2, 14, 208, 0, 0, 37, 253, 208, 0, 0, 91, 254, 255, 0, 0};

u8 g_AreaSetupChain18[AREA015_SETUP_CHAIN_18_BYTES] = {241, 2, 5,   208, 0,   0,  8,   253, 208, 0,
                                                       0,   9, 208, 8,   128, 19, 254, 255, 0,   0};

u8* g_AreaSetupLists[AREA015_SETUP_LISTS_COUNT] = {
    g_AreaSetupChain0,  g_AreaSetupChain1,  g_AreaSetupChain2,  g_AreaSetupChain3,  g_AreaSetupChain4,
    g_AreaSetupChain5,  g_AreaSetupChain6,  g_AreaSetupChain7,  g_AreaSetupChain8,  g_AreaSetupChain9,
    g_AreaSetupChain10, g_AreaSetupChain11, g_AreaSetupChain12, g_AreaSetupChain13, g_AreaSetupChain14,
    g_AreaSetupChain15, g_AreaSetupChain16, g_AreaSetupChain17, g_AreaSetupChain18};

PORT(const)
Callback g_AreaAreaScripts[AREA015_AREA_SCRIPTS_COUNT] = {Area_EnableAllDrawFlags, Area_SubCameraOffsetY20,
                                                          Area_AddCameraOffsetY20, Area_ResetCameraOffsetY,
                                                          Area_RunSubStep,         Area_RunPatrolStep};

PORT(const) Callback g_AreaSteps[AREA015_STEPS_COUNT] = {UI_MessageAnswerSelectValue};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[11],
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
                       g_AreaAreaScripts,
                       Area_SetEncounterRatesByFlag};

/* D_801F40F0 */
PORT(const) Callback g_AreaSubStepHandlers[AREA015_SUB_STEP_HANDLERS_COUNT] = {Area_GuardLookStart, Area_GuardLookWait};
/* D_801F40F8 */
u8 g_AreaGuardLookAnims[AREA015_GUARD_LOOK_ANIMS_BYTES]                     = {1, 1, 0, 1};
/* D_801F40FC */
PORT(const)
Callback g_AreaPatrolStepHandlers[AREA015_PATROL_STEP_HANDLERS_COUNT] = {Area_PatrolLookStart, Area_GuardLookWait};
/* D_801F4104 */
u8       g_AreaPatrolLookAnims[AREA015_PATROL_LOOK_ANIMS_BYTES]       = {1, 1, 0, 1};
