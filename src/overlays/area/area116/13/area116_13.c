/* area116: one source file; the bytes show no boundary inside this image. */
#include "area116_13.h"

#define AREA116_EXITS_BYTES         60
#define AREA116_UNK_2_C_BYTES       8
#define AREA116_SETUP_STREAM_BYTES  76
#define AREA116_SCRIPTS_COUNT       1
#define AREA116_SCRIPT_14_0_BYTES   4
#define AREA116_SCRIPT_14_1_BYTES   4
#define AREA116_SCRIPT_14_2_BYTES   56
#define AREA116_SCRIPT_14_3_BYTES   48
#define AREA116_SCRIPT_14_4_BYTES   48
#define AREA116_SCRIPT_14_5_BYTES   56
#define AREA116_SCRIPT_14_6_BYTES   52
#define AREA116_SCRIPT_14_7_BYTES   52
#define AREA116_SCRIPTS_14_COUNT    8
#define AREA116_AREA_SCRIPTS_COUNT  2
#define AREA116_SETUP_CHAIN_0_BYTES 12
#define AREA116_SETUP_LISTS_COUNT   1
#define AREA116_STEPS_COUNT         5

/* area116's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH void Area_AnswerEmitaiFee(void) {
    s32  message;
    u32* zenny;

    if (g_UIMessageChoice != 0) {
        message = 4;
    } else {
        zenny = &g_SaveData.zenny;
        if (*zenny < 10000u) {
            message = 3;
        } else {
            *zenny -= 10000;
            g_UIMessageState.request = MSG_AREA116_MASTER_ACCEPT_PAYMENT;
            return;
        }
    }
    g_UIMessageState.request = message;
    g_MenuMasterStep         = MASTER_STEP_APPLY_MODE;
}

/* Area_AnswerMasterSubStep3 */
/* func_801F2C6C */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_AnswerMasterSubStep5 */
/* func_801F2C9C */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CCC */
MATCH static void Area_AnswerDeclineLater(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA116_DECLINE_LATER);
}

/* func_801F2D10 */
MATCH static void Area_AnswerDeclineLaterAlt(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA116_DECLINE_LATER);
}

/* func_801F2D54 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_EnterWyndiaTeleporter.inc.c"

#include "overlays/area/shared/Area_ActorRunAreaStep.inc.c"

/* func_801F2DB4 */
MATCH static s32 Area_TestStepTrigger(s32 x, s32 y) {
    return Area_StepIntoTrigger(x, y, 0x33);
}

/* func_801F2E68 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = SCENE_EVENT_MASTER;
    g_SaveData.scene_event.selection = 8;
    return 0;
}

/* func_801F2EA0 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorSnapToGround.inc.c"

static void Area_DrawLightPillar(s32* pos);

#include "overlays/area/shared/Area_DrawActorLightPillar.inc.c"

#include "overlays/area/shared/Area_DrawLightPillar.inc.c"

u8 g_AreaExits[AREA116_EXITS_BYTES] = {21,  27, 116, 0,   0,  75,  128, 6,  1,   2,  7,  0,   76,  6, 116,
                                       0,   0,  22,  128, 27, 1,   2,   3,  0,   72, 3,  116, 0,   0, 67,
                                       128, 47, 1,   2,   3,  0,   66,  47, 116, 0,  0,  71,  128, 3, 1,
                                       2,   7,  0,   15,  47, 115, 0,   0,  39,  0,  27, 0,   4,   4, 0};

u8 g_AreaUnk2C[AREA116_UNK_2_C_BYTES] = {66, 10, 135, 2, 1, 128, 0, 0};

u8 g_AreaSetupStream[AREA116_SETUP_STREAM_BYTES] = {
    16, 2, 101, 0,  3, 3,  1,  74, 0,   10, 6,   0, 0,   72, 0,  21,  16,  0, 247, 0,  3,  3,  0,   66, 0,  6,
    6,  0, 0,   72, 0, 19, 21, 0,  156, 0,  3,   3, 0,   69, 0,  11,  3,   2, 1,   64, 0,  20, 16,  1,  35, 0,
    3,  3, 0,   66, 1, 4,  6,  0,  0,   72, 192, 0, 240, 12, 64, 224, 184, 0, 71,  0,  52, 0,  254, 255};

void* g_AreaScripts[AREA116_SCRIPTS_COUNT] = {g_AreaScripts};

u8 g_AreaScript14_0[AREA116_SCRIPT_14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA116_SCRIPT_14_1_BYTES] = {195, 3, 4, 5};

u8 g_AreaScript14_2[AREA116_SCRIPT_14_2_BYTES] = {130, 40,  13,  71,  128, 52, 0, 131, 95,  95,  95,  192, 0,  0,
                                                  0,   1,   193, 2,   2,   2,  2, 252, 15,  196, 2,   0,   32, 0,
                                                  0,   2,   250, 4,   195, 2,  0, 0,   0,   32,  2,   250, 4,  178,
                                                  0,   178, 1,   244, 6,   0,  8, 235, 222, 0,   239, 0,   0,  0};

u8 g_AreaScript14_3[AREA116_SCRIPT_14_3_BYTES] = {
    130, 40, 13, 70, 128, 51, 0, 131, 95, 95,  95, 87, 192, 0, 0,  0, 1,   193, 2,   2, 2, 2, 252, 15,
    196, 2,  0,  32, 0,   0,  2, 250, 4,  195, 2,  0,  0,   0, 32, 2, 250, 4,   244, 6, 0, 8, 235, 239};

u8 g_AreaScript14_4[AREA116_SCRIPT_14_4_BYTES] = {
    130, 40, 13, 70, 128, 53, 0, 131, 95, 95,  95, 95, 192, 0, 0,  0, 1,   193, 2,   2, 2, 2, 252, 15,
    196, 2,  0,  32, 0,   0,  2, 250, 4,  195, 2,  0,  0,   0, 32, 2, 250, 4,   244, 6, 0, 8, 235, 239};

u8 g_AreaScript14_5[AREA116_SCRIPT_14_5_BYTES] = {13, 71,  128, 52,  0,   244, 6,   0,   0,   40, 192, 0,   0, 0,
                                                  1,  193, 32,  32,  32,  178, 0,   244, 2,   0,  8,   196, 2, 0,
                                                  0,  0,   32,  2,   250, 4,   195, 2,   0,   32, 0,   0,   2, 250,
                                                  4,  193, 254, 254, 254, 2,   252, 15,  222, 1,  239, 0,   0, 0};

u8 g_AreaScript14_6[AREA116_SCRIPT_14_6_BYTES] = {
    13, 70, 128, 51, 0, 244, 6, 0,   0, 40, 192, 0, 0, 0, 1,   193, 32,  32,  32,  84,  244, 2,   0,  8,   196, 2,
    0,  0,  0,   32, 2, 250, 4, 195, 2, 0,  32,  0, 0, 2, 250, 4,   193, 254, 254, 254, 2,   252, 15, 222, 1,   239};

u8 g_AreaScript14_7[AREA116_SCRIPT_14_7_BYTES] = {
    13, 70, 128, 53, 0, 244, 6, 0,   0, 40, 192, 0, 0, 0, 1,   193, 32,  32,  32,  88,  244, 2,   0,  8,   196, 2,
    0,  0,  0,   32, 2, 250, 4, 195, 2, 0,  32,  0, 0, 2, 250, 4,   193, 254, 254, 254, 2,   252, 15, 222, 1,   239};

u8* g_AreaScripts14[AREA116_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                 g_AreaScript14_3, g_AreaScript14_4, g_AreaScript14_5,
                                                 g_AreaScript14_6, g_AreaScript14_7};

PORT(const)
Callback g_AreaAreaScripts[AREA116_AREA_SCRIPTS_COUNT] = {Area_EnterWyndiaTeleporter, Area_ActorRunAreaStep};

u8 g_AreaSetupChain0[AREA116_SETUP_CHAIN_0_BYTES] = {208, 0, 255, 255, 208, 8, 128, 26, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA116_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

PORT(const)
Callback g_AreaSteps[AREA116_STEPS_COUNT] = {Area_AnswerEmitaiFee, Area_AnswerMasterSubStep3, Area_AnswerMasterSubStep5,
                                             Area_AnswerDeclineLater, Area_AnswerDeclineLaterAlt};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[2],
                       NULL,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       4,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F34E8 */
PORT(const)
Callback g_AreaModeHandlers[AREA116_MODE_HANDLERS_COUNT] = {Area_ActorSnapToGround, Area_DrawActorLightPillar};
