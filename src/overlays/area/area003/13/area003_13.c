/* area003: one source file; the bytes show no boundary inside this image. */
#include "area003_13.h"

#define AREA003_EXITS_BYTES                           140
#define AREA003_EXIT_COUNTS_BYTES                     4
#define AREA003_EXIT_LISTS_COUNT                      1
#define AREA003_UNK_2_C_BYTES                         48
#define AREA003_SETUP_STREAM_BYTES                    264
#define AREA003_MASTER_ACCEPT_SETUP_STREAM_TAIL_BYTES 372
#define AREA003_SCRIPT_0_BYTES                        8
#define AREA003_SCRIPT_1_BYTES                        12
#define AREA003_SCRIPT_2_BYTES                        120
#define AREA003_SCRIPT_3_BYTES                        4
#define AREA003_SCRIPTS_COUNT                         4
#define AREA003_SCRIPT_14_0_BYTES                     4
#define AREA003_SCRIPT_14_1_BYTES                     4
#define AREA003_SCRIPT_14_2_BYTES                     32
#define AREA003_SCRIPT_14_3_BYTES                     148
#define AREA003_SCRIPTS_14_COUNT                      4
#define AREA003_CAMERA_SCRIPT_0_BYTES                 20
#define AREA003_CAMERA_SCRIPTS_COUNT                  1
#define AREA003_SETUP_CHAIN_0_BYTES                   16
#define AREA003_SETUP_CHAIN_1_BYTES                   16
#define AREA003_SETUP_CHAIN_2_BYTES                   16
#define AREA003_SETUP_CHAIN_3_BYTES                   12
#define AREA003_SETUP_LISTS_COUNT                     4
#define AREA003_AREA_SCRIPTS_COUNT                    2
#define AREA003_STEPS_COUNT                           5

/* func_801F2C04 */
MATCH static void UI_MessageAnswerOpen(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA003_MASTER_ACCEPT_APPRENTICE, MSG_AREA003_MASTER_COME_BACK_STRONGER);
}

/* Area_RingSlotsStart */
/* func_801F2C48 */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
/* func_801F2C78 */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CA8 */
MATCH static void Area_AnswerMasterComeBackStronger(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA003_MASTER_COME_BACK_STRONGER);
}

/* func_801F2CEC */
MATCH static void Area_AnswerComeBackStronger(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA003_MASTER_COME_BACK_STRONGER);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ClearCellCodes.inc.c"

/* func_801F2D88 */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(85, 28, 0xC0);
    Area_CellSetCode(85, 29, 0xC0);
    Area_CellSetCode(84, 28, 0xA1);
    Area_CellSetCode(84, 29, 0xA1);
}

/* func_801F2DE0 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = 4;
    g_SaveData.scene_event.selection = 0;
    return 0;
}

u8 g_AreaExits[AREA003_EXITS_BYTES] = {
    50, 21, 3,   0,   0,  84, 128, 28, 1,  2,  7, 0,  85, 28, 3,   0,  0,   51, 128, 21, 1, 2,  3,  0,  75, 25, 3, 0,
    0,  74, 128, 50,  1,  2,  3,   0,  73, 50, 3, 0,  0,  74, 128, 25, 1,   2,  7,   0,  1, 10, 16, 0,  0,  22, 0, 24,
    1,  3,  4,   0,   23, 1,  16,  0,  0,  27, 0, 20, 0,  2,  4,   0,  57,  36, 16,  0,  0, 31, 0,  27, 1,  3,  4, 0,
    1,  48, 255, 255, 0,  0,  0,   0,  1,  2,  7, 0,  27, 58, 6,   0,  128, 78, 0,   19, 0, 2,  5,  0,  12, 0,  0, 58,
    0,  33, 2,   32,  7,  0,  11,  0,  0,  58, 0, 33, 2,  28, 7,   0,  5,   0,  0,   58, 0, 33, 0,  0,  7,  0,  0, 0};

u8 g_AreaExitCounts[AREA003_EXIT_COUNTS_BYTES] = {2, 0, 0, 0};

u8* g_AreaExitLists[AREA003_EXIT_LISTS_COUNT] = {g_AreaExits + 0x6C};

u8 g_AreaUnk2C[AREA003_UNK_2_C_BYTES] = {79, 49, 1,   2, 4,   39,  0, 0, 73, 29, 135, 2, 1,   128, 0, 0,
                                         4,  9,  135, 1, 253, 128, 1, 0, 20, 4,  129, 1, 254, 128, 1, 0,
                                         25, 56, 135, 1, 255, 128, 1, 0, 42, 45, 5,   1, 255, 9,   0, 0};

u8 g_AreaSetupStream[AREA003_SETUP_STREAM_BYTES] = {
    244, 0,   246, 1,  19,  0,   2,   0,   3,   3,   0,   39,  0,   43,  3,  0,   1,  0,  0,   2,  16,  0,   128, 0,
    1,   1,   0,   43, 0,   44,  6,   0,   0,   8,   0,   3,   0,   0,   51, 0,   1,  1,  0,   52, 0,   22,  4,   2,
    0,   8,   0,   1,  0,   0,   0,   51,  0,   1,   1,   0,   52,  0,   22, 4,   2,  0,  137, 0,  39,  1,   128, 0,
    72,  0,   0,   51, 0,   23,  6,   0,   0,   8,   129, 0,   72,  0,   1,  52,  0,  21, 6,   0,  0,   8,   248, 246,
    2,   240, 9,   1,  253, 241, 2,   31,  244, 8,   246, 0,   19,  0,   2,  0,   3,  3,  0,   39, 0,   43,  3,   0,
    1,   0,   128, 0,  16,  0,   128, 0,   1,   1,   0,   43,  0,   44,  6,  0,   0,  8,  128, 1,  241, 2,   56,  0,
    0,   51,  0,   1,  1,   0,   52,  0,   22,  4,   2,   0,   8,   128, 2,  0,   0,  0,  51,  0,  1,   1,   0,   52,
    0,   22,  4,   2,  0,   137, 255, 255, 1,   128, 0,   72,  0,   0,   51, 0,   23, 6,  0,   0,  8,   129, 0,   72,
    0,   1,   52,  0,  21,  6,   0,   0,   8,   254, 248, 246, 2,   240, 2,  30,  3,  0,  51,  0,  1,   1,   0,   78,
    0,   24,  4,   2,  0,   1,   255, 255, 3,   254, 248, 245, 253, 244, 8,  246, 0,  19, 0,   2,  0,   3,   3,   0,
    39,  0,   43,  3,  0,   0,   0,   128, 0,   16,  0,   128, 0,   1,   1,  0,   43, 0,  44,  6,  0,   0,   8,   128};

/* D_801F2FE0 */
u8 g_AreaMasterAcceptSetupStreamTail[AREA003_MASTER_ACCEPT_SETUP_STREAM_TAIL_BYTES] = {
    1,   248, 245, 241, 2,   32,  244, 8,   246, 0,   5,  0,   51, 0,   1,   1,   0,  51,  0,  20,  4,   2,   0,   0,
    0,   30,  2,   248, 246, 2,   3,   0,   51,  0,   1,  1,   0,  78,  0,   24,  4,  2,   0,  1,   255, 255, 3,   248,
    245, 253, 244, 8,   246, 0,   1,   0,   51,  0,   1,  1,   0,  52,  0,   22,  4,  2,   0,  0,   0,   35,  0,   128,
    0,   72,  0,   0,   51,  0,   23,  6,   0,   0,   8,  129, 0,  72,  0,   1,   52, 0,   21, 6,   0,   0,   8,   248,
    245, 254, 254, 254, 248, 246, 3,   246, 4,   246, 5,  19,  0,  2,   0,   3,   3,  0,   39, 0,   43,  3,   0,   1,
    0,   0,   38,  16,  0,   128, 0,   1,   1,   0,   43, 0,   44, 6,   0,   0,   8,  0,   37, 0,   0,   51,  0,   1,
    1,   0,   52,  0,   22,  4,   2,   0,   8,   192, 3,  0,   0,  0,   51,  0,   1,  1,   0,  52,  0,   22,  4,   2,
    0,   137, 192, 3,   1,   128, 0,   72,  0,   0,   51, 0,   23, 6,   0,   0,   8,  129, 0,  72,  0,   1,   52,  0,
    21,  6,   0,   0,   8,   248, 246, 6,   19,  0,   2,  0,   3,  3,   0,   39,  0,  43,  3,  0,   1,   0,   0,   40,
    16,  0,   128, 0,   1,   1,   0,   43,  0,   44,  6,  0,   0,  8,   0,   41,  0,  0,   51, 0,   1,   1,   0,   52,
    0,   22,  4,   2,   0,   8,   192, 3,   0,   0,   0,  51,  0,  1,   1,   0,   52, 0,   22, 4,   2,   0,   137, 192,
    3,   1,   128, 0,   72,  0,   0,   51,  0,   23,  6,  0,   0,  8,   129, 0,   72, 0,   1,  52,  0,   21,  6,   0,
    0,   8,   248, 246, 7,   246, 8,   246, 9,   246, 10, 246, 11, 246, 12,  246, 13, 246, 14, 246, 15,  0,   0,   51,
    0,   1,   1,   0,   52,  0,   22,  4,   2,   0,   8,  192, 3,  0,   0,   0,   51, 0,   1,  1,   0,   52,  0,   22,
    4,   2,   0,   137, 192, 3,   1,   128, 0,   72,  0,  0,   51, 0,   23,  6,   0,  0,   8,  129, 0,   72,  0,   1,
    52,  0,   21,  6,   0,   0,   8,   248, 245, 255, 0,  0};

u8 g_AreaScript0[AREA003_SCRIPT_0_BYTES] = {14, 14, 0, 1, 255, 0, 0, 0};

u8 g_AreaScript1[AREA003_SCRIPT_1_BYTES] = {14, 14, 0, 1, 209, 18, 0, 18, 3, 1, 255, 251};

u8 g_AreaScript2[AREA003_SCRIPT_2_BYTES] = {
    161, 3,   14,  10, 1,   0,   253, 227, 32,  162, 161, 5,   14, 1,  1,   0,   253, 14,  12,  1,   0,   253, 227, 33,
    14,  1,   1,   0,  80,  14,  0,   0,   0,   80,  14,  1,   0,  0,  80,  14,  9,   0,   0,   253, 95,  95,  162, 161,
    7,   145, 0,   40, 159, 14,  2,   0,   0,   253, 14,  3,   0,  0,  253, 227, 34,  162, 161, 9,   145, 0,   40,  159,
    95,  95,  227, 35, 162, 161, 11,  14,  2,   0,   0,   80,  14, 1,  0,   0,   80,  14,  0,   0,   0,   80,  14,  1,
    1,   0,   88,  14, 9,   1,   0,   253, 162, 227, 36,  228, 58, 14, 1,   1,   0,   226, 0,   30,  255, 0,   0,   0};

u8 g_AreaScript3[AREA003_SCRIPT_3_BYTES] = {222, 0, 230, 0};

u8* g_AreaScripts[AREA003_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3};

u8 g_AreaScript14_0[AREA003_SCRIPT_14_0_BYTES] = {129, 0, 0, 0};

u8 g_AreaScript14_1[AREA003_SCRIPT_14_1_BYTES] = {129, 1, 0, 0};

u8 g_AreaScript14_2[AREA003_SCRIPT_14_2_BYTES] = {13,  74,  0,   32,  0,  56,  14,  136, 0,   0,   253,
                                                  161, 1,   95,  95,  14, 137, 0,   0,   253, 146, 0,
                                                  38,  159, 228, 232, 1,  44,  162, 161, 3,   239};

u8 g_AreaScript14_3[AREA003_SCRIPT_14_3_BYTES] = {
    13,  51,  5,   21, 5,  24,  95,  95, 95,  227, 31, 95,  95, 162, 161, 2,  14,  45, 0,   0,   84,  14, 1,  0,   0,
    82,  14,  37,  0,  0,  84,  14,  1,  0,   0,   82, 14,  45, 0,   0,   84, 14,  1,  0,   0,   82,  14, 37, 0,   0,
    84,  14,  1,   0,  0,  82,  95,  95, 162, 161, 4,  228, 32, 40,  14,  87, 0,   1,  162, 161, 6,   14, 82, 0,   0,
    253, 162, 228, 43, 29, 29,  161, 8,  32,  48,  56, 95,  95, 14,  33,  0,  0,   84, 14,  5,   0,   0,  82, 162, 161,
    10,  14,  33,  0,  0,  84,  14,  5,  0,   0,   82, 14,  33, 0,   0,   84, 14,  5,  0,   0,   82,  95, 95, 162, 161,
    12,  14,  87,  0,  1,  217, 14,  33, 0,   0,   84, 14,  5,  0,   0,   82, 222, 1,  160, 15,  161, 15, 239};

u8* g_AreaScripts14[AREA003_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                 g_AreaScript14_3};

u8 g_AreaCameraScript0[AREA003_CAMERA_SCRIPT_0_BYTES] = {95,  232, 1,  13, 73, 5,  31, 5,   131, 162,
                                                         161, 2,   13, 76, 0,  32, 0,  131, 162, 239};

u8* g_AreaCameraScripts[AREA003_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

u8 g_AreaSetupChain0[AREA003_SETUP_CHAIN_0_BYTES] = {241, 2, 25, 208, 0, 0, 2, 253, 208, 0, 0, 17, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA003_SETUP_CHAIN_1_BYTES] = {241, 2, 25, 208, 0, 0, 3, 253, 208, 0, 0, 18, 254, 255, 0, 0};

u8 g_AreaSetupChain2[AREA003_SETUP_CHAIN_2_BYTES] = {241, 2, 25, 208, 0, 0, 1, 253, 208, 0, 0, 16, 254, 255, 0, 0};

u8 g_AreaSetupChain3[AREA003_SETUP_CHAIN_3_BYTES] = {208, 0, 255, 255, 208, 8, 128, 22, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA003_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3};

Callback g_AreaAreaScripts[AREA003_AREA_SCRIPTS_COUNT] = {Area_ClearCellCodes, Area_SetCellCodes};

Callback g_AreaSteps[AREA003_STEPS_COUNT] = {UI_MessageAnswerOpen, Area_AnswerMasterSubStep3, Area_AnswerMasterSubStep5,
                                             Area_AnswerMasterComeBackStronger, Area_AnswerComeBackStronger};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaSetupChain0,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[2],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       (u8*)g_AreaExitLists,
                       g_AreaExitCounts,
                       g_AreaUnk2C,
                       8,
                       5,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
