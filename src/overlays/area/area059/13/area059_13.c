/* area059: one source file; the bytes show no boundary inside this image. */
#include "area059_13.h"

#define AREA059_EXITS_BYTES           60
#define AREA059_SETUP_STREAM_BYTES    172
#define AREA059_SCRIPT_0_BYTES        4
#define AREA059_SCRIPT_1_BYTES        16
#define AREA059_SCRIPT_2_BYTES        4
#define AREA059_SCRIPTS_COUNT         3
#define AREA059_SCRIPT_14_0_BYTES     4
#define AREA059_SCRIPT_14_1_BYTES     4
#define AREA059_SCRIPT_14_2_BYTES     8
#define AREA059_SCRIPT_14_3_BYTES     8
#define AREA059_SCRIPT_14_4_BYTES     56
#define AREA059_SCRIPT_14_5_BYTES     48
#define AREA059_SCRIPT_14_6_BYTES     48
#define AREA059_SCRIPT_14_7_BYTES     56
#define AREA059_SCRIPT_14_8_BYTES     52
#define AREA059_SCRIPT_14_9_BYTES     52
#define AREA059_SCRIPT_14_10_BYTES    156
#define AREA059_SCRIPT_14_11_BYTES    72
#define AREA059_SCRIPT_14_12_BYTES    76
#define AREA059_SCRIPT_14_13_BYTES    44
#define AREA059_SCRIPTS_14_COUNT      14
#define AREA059_AREA_SCRIPTS_COUNT    4
#define AREA059_SETUP_CHAIN_0_BYTES   12
#define AREA059_SETUP_LISTS_COUNT     1
#define AREA059_STEPS_COUNT           5
#define AREA059_CAMERA_SCRIPT_0_BYTES 4
#define AREA059_CAMERA_SCRIPTS_COUNT  1

/* func_801F2C04 */
MATCH static void UI_MessageAnswerOpen(void) {
    WORLD_ARM_ANSWER_MESSAGE_IDLE(MSG_AREA059_MASTER_ACCEPT_APPRENTICE, MSG_AREA059_MASTER_FAREWELL);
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
MATCH static void Area_AnswerMasterFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA059_MASTER_FAREWELL);
}

/* func_801F2CEC */
MATCH static void Area_AnswerFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA059_MASTER_FAREWELL);
}

/* func_801F2D30 */
/* Enters the Wyndia basement teleporter area. */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_EnterWyndiaTeleporter.inc.c"

#include "overlays/area/shared/Area_ActorRunAreaStep.inc.c"

/* func_801F2D90 */
MATCH static void Area_ClearCellCodes(void) {
    Area_CellSetCode(71, 8, 0);
    Area_CellSetCode(72, 8, 0);
    Area_CellSetCode(73, 8, 0);
    Area_CellSetCode(71, 9, 0);
    Area_CellSetCode(72, 9, 0);
    Area_CellSetCode(73, 9, 0);
}

/* func_801F2E08 */
MATCH static void Area_SetCellCodes(void) {
    Area_CellSetCode(71, 8, 192);
    Area_CellSetCode(72, 8, 192);
    Area_CellSetCode(73, 8, 192);
    Area_CellSetCode(71, 9, 161);
    Area_CellSetCode(72, 9, 161);
    Area_CellSetCode(73, 9, 161);
}

/* func_801F2E80 */
MATCH static s32 Area_TestStepTrigger(s32 x, s32 y) {
    return Area_StepIntoTrigger(x, y, 0x29);
}

/* func_801F2F34 */
MATCH s32 Area_StartDurandalMasterEvent(void) {
    /* FAKE: the product needs the retail temporary registers. */
    FAKE_REG(s32, step, "v1");
    FAKE_REG(s32, part, "a0");
    s32    request;
    Actor* record1;
    Actor* record2;
    /* FAKE: pin carries the record row in a1 so the difference recycles
     * into it (subu a1,a1,v1). */
    FAKE_REG(Actor*, record, "a1");
    /* FAKE: pin carries the g_Actors row in v1; unpinned the address
     * materialization sinks and the schedule breaks. */
    FAKE_REG(sptr, base, "v1");

    Game_SetScriptActive();
    record1               = g_ScriptActor;
    request               = 4;
    record1->header.mode  = request;
    record2               = g_ScriptActor;
    base                  = (sptr)g_Actors;
    record2->script_index = 0;
    /* FAKE: a block boundary keeps the g_Actors row materialized before the unk_77
     * store. */
    FAKE_ORDER_FENCE();
    record                = g_ScriptActor;
    record->script_cursor = 0;
    AREA_WRITE_SCRIPT_RECORD_INDEX(record, base, part, step);
    step                             = 5;
    g_SaveData.scene_event.mode      = request;
    g_SaveData.scene_event.selection = step;
    return 0;
}

/* func_801F2FD0 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorSnapToGround.inc.c"

static void Area_DrawLightPillar(s32* pos);

#include "overlays/area/shared/Area_DrawLinkedLightPillar.inc.c"

#include "overlays/area/shared/Area_DrawLightPillar.inc.c"

u8 g_AreaExits[AREA059_EXITS_BYTES] = {16, 19, 59,  0, 0,  72, 0,  8, 0,  2,  1,   0,  71, 9,  59, 0,  128, 16, 0,  20,
                                       0,  3,  5,   0, 70, 3,  59, 0, 0,  67, 128, 37, 1,  2,  3,  0,  66,  37, 59, 0,
                                       0,  69, 128, 3, 1,  2,  7,  0, 44, 17, 45,  0,  0,  28, 0,  20, 1,   8,  4,  0};

u8 g_AreaSetupStream[AREA059_SETUP_STREAM_BYTES] = {
    244, 0,   246, 3,   246, 6,   246, 7,   246, 8,   246, 10,  246, 11,  246, 12,  246, 13,  246, 14,  246, 15,
    244, 8,   246, 1,   21,  0,   2,   0,   6,   6,   0,   73,  0,   4,   3,   2,   1,   64,  192, 0,   248, 245,
    248, 246, 9,   244, 8,   246, 1,   241, 2,   47,  21,  0,   2,   0,   6,   6,   0,   73,  0,   4,   3,   2,
    1,   64,  192, 0,   253, 241, 2,   35,  253, 21,  0,   2,   0,   6,   6,   0,   73,  0,   4,   3,   2,   1,
    64,  192, 0,   254, 254, 241, 2,   57,  253, 241, 2,   58,  253, 241, 2,   34,  7,   0,   2,   0,   1,   1,
    0,   70,  0,   2,   4,   2,   0,   129, 255, 255, 2,   254, 254, 254, 248, 246, 2,   241, 2,   57,  253, 241,
    2,   58,  7,   0,   204, 0,   3,   3,   0,   76,  0,   41,  4,   2,   0,   192, 255, 255, 1,   254, 254, 248,
    245, 248, 245, 240, 12,  64,  224, 182, 0,   71,  0,   42,  0,   254, 255, 0,   0,   0};

u8 g_AreaScript0[AREA059_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA059_SCRIPT_1_BYTES] = {161, 2, 56, 227, 22, 162, 161, 5, 58, 235, 160, 6, 230, 0, 0, 0};

u8 g_AreaScript2[AREA059_SCRIPT_2_BYTES] = {222, 2, 255, 0};

u8* g_AreaScripts[AREA059_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2};

u8 g_AreaScript14_0[AREA059_SCRIPT_14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA059_SCRIPT_14_1_BYTES] = {195, 3, 4, 5};

u8 g_AreaScript14_2[AREA059_SCRIPT_14_2_BYTES] = {2, 4, 8, 6, 7, 0, 0, 0};

u8 g_AreaScript14_3[AREA059_SCRIPT_14_3_BYTES] = {2, 8, 4, 8, 9, 0, 0, 0};

u8 g_AreaScript14_4[AREA059_SCRIPT_14_4_BYTES] = {130, 40,  13,  71,  128, 42, 0, 131, 95,  95,  95,  192, 0,  0,
                                                  0,   1,   193, 2,   2,   2,  2, 252, 15,  196, 2,   0,   32, 0,
                                                  0,   2,   250, 4,   195, 2,  0, 0,   0,   32,  2,   250, 4,  178,
                                                  0,   178, 1,   244, 6,   0,  8, 235, 222, 0,   239, 0,   0,  0};

u8 g_AreaScript14_5[AREA059_SCRIPT_14_5_BYTES] = {
    130, 40, 13, 70, 128, 41, 0, 131, 95, 95,  95, 87, 192, 0, 0,  0, 1,   193, 2,   2, 2, 2, 252, 15,
    196, 2,  0,  32, 0,   0,  2, 250, 4,  195, 2,  0,  0,   0, 32, 2, 250, 4,   244, 6, 0, 8, 235, 239};

u8 g_AreaScript14_6[AREA059_SCRIPT_14_6_BYTES] = {
    130, 40, 13, 70, 128, 43, 0, 131, 95, 95,  95, 95, 192, 0, 0,  0, 1,   193, 2,   2, 2, 2, 252, 15,
    196, 2,  0,  32, 0,   0,  2, 250, 4,  195, 2,  0,  0,   0, 32, 2, 250, 4,   244, 6, 0, 8, 235, 239};

u8 g_AreaScript14_7[AREA059_SCRIPT_14_7_BYTES] = {13, 71,  128, 42,  0,   244, 6,   0,   0,   40, 192, 0,   0, 0,
                                                  1,  193, 32,  32,  32,  178, 0,   244, 2,   0,  8,   196, 2, 0,
                                                  0,  0,   32,  2,   250, 4,   195, 2,   0,   32, 0,   0,   2, 250,
                                                  4,  193, 254, 254, 254, 2,   252, 15,  222, 1,  239, 0,   0, 0};

u8 g_AreaScript14_8[AREA059_SCRIPT_14_8_BYTES] = {
    13, 70, 128, 41, 0, 244, 6, 0,   0, 40, 192, 0, 0, 0, 1,   193, 32,  32,  32,  84,  244, 2,   0,  8,   196, 2,
    0,  0,  0,   32, 2, 250, 4, 195, 2, 0,  32,  0, 0, 2, 250, 4,   193, 254, 254, 254, 2,   252, 15, 222, 1,   239};

u8 g_AreaScript14_9[AREA059_SCRIPT_14_9_BYTES] = {
    13, 70, 128, 43, 0, 244, 6, 0,   0, 40, 192, 0, 0, 0, 1,   193, 32,  32,  32,  88,  244, 2,   0,  8,   196, 2,
    0,  0,  0,   32, 2, 250, 4, 195, 2, 0,  32,  0, 0, 2, 250, 4,   193, 254, 254, 254, 2,   252, 15, 222, 1,   239};

u8 g_AreaScript14_10[AREA059_SCRIPT_14_10_BYTES] = {
    13,  72, 0,   42,  0,  40,  192, 0,   0,  0,  1,   193, 32,  32,  32,  178, 0,   244, 2,   0,   8,  196, 2,
    0,   0,  0,   32,  2,  250, 4,   195, 2,  0,  32,  0,   0,   2,   250, 4,   193, 254, 254, 254, 2,  252, 15,
    95,  95, 245, 147, 0,  48,  159, 161, 1,  14, 45,  0,   0,   82,  14,  1,   0,   0,   80,  14,  37, 0,   0,
    82,  14, 1,   0,   0,  80,  14,  45,  0,  0,  82,  14,  1,   0,   0,   80,  14,  37,  0,   0,   82, 14,  1,
    0,   0,  80,  14,  45, 0,   0,   82,  14, 1,  0,   0,   80,  14,  37,  0,   0,   82,  14,  1,   0,  0,   80,
    227, 21, 228, 44,  44, 32,  24,  14,  52, 0,  253, 162, 161, 4,   14,  1,   0,   0,   228, 16,  72, 227, 23,
    161, 4,  14,  35,  0,  0,   84,  14,  7,  0,  0,   82,  162, 161, 6,   239, 0,   0};

u8 g_AreaScript14_11[AREA059_SCRIPT_14_11_BYTES] = {
    13,  70,  5,  42, 5,   40,  192, 0,  0,  0,  1,  193, 32, 32,  32,  178, 0,   244, 2,   0,   8,   196, 2,  0,
    0,   0,   32, 2,  250, 4,   195, 2,  0,  32, 0,  0,   2,  250, 4,   193, 254, 254, 254, 2,   252, 15,  95, 95,
    245, 147, 0,  40, 159, 162, 48,  56, 64, 72, 16, 24,  32, 40,  161, 3,   45,  45,  162, 161, 6,   239, 0,  0};

u8 g_AreaScript14_12[AREA059_SCRIPT_14_12_BYTES] = {
    13, 16, 5, 20, 0,   56,  95,  95, 145, 0,   38,  159, 14, 49, 0,  0,  82,  14,  5,   0,  0,   81, 14, 41,  0,   0,
    82, 14, 5, 0,  0,   81,  228, 46, 46,  162, 161, 2,   48, 56, 64, 72, 162, 161, 4,   14, 97,  0,  0,  253, 227, 24,
    14, 7,  0, 0,  162, 227, 25,  14, 35,  0,   0,   84,  14, 7,  0,  0,  82,  162, 161, 7,  239, 0,  0,  0};

u8 g_AreaScript14_13[AREA059_SCRIPT_14_13_BYTES] = {13,  16,  5, 20, 0,  56,  235, 161, 1,   235, 162, 161, 3, 48, 40,
                                                    162, 161, 5, 14, 64, 0,   0,   253, 161, 6,   14,  31,  0, 0,  84,
                                                    14,  3,   0, 0,  82, 160, 7,   222, 3,   161, 7,   239, 0, 0};

u8* g_AreaScripts14[AREA059_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3, g_AreaScript14_4,
    g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8, g_AreaScript14_9,
    g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13};

Callback g_AreaAreaScripts[AREA059_AREA_SCRIPTS_COUNT] = {Area_EnterWyndiaTeleporter, Area_ActorRunAreaStep,
                                                          Area_ClearCellCodes, Area_SetCellCodes};

u8 g_AreaSetupChain0[AREA059_SETUP_CHAIN_0_BYTES] = {208, 0, 255, 255, 208, 8, 128, 24, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA059_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

Callback g_AreaSteps[AREA059_STEPS_COUNT] = {UI_MessageAnswerOpen, Area_AnswerMasterSubStep3, Area_AnswerMasterSubStep5,
                                             Area_AnswerMasterFarewell, Area_AnswerFarewell};

u8 g_AreaCameraScript0[AREA059_CAMERA_SCRIPT_0_BYTES] = {239, 0, 0, 0};

u8* g_AreaCameraScripts[AREA059_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[4],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       4,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F3824 */
Callback g_AreaModeHandlers[AREA059_MODE_HANDLERS_COUNT] = {Area_ActorSnapToGround, Area_DrawLinkedLightPillar};
