/* area113: one source file; the bytes show no boundary inside this image. */
#include "area113_13.h"

#define AREA113_EXITS_BYTES           12
#define AREA113_SETUP_STREAM_BYTES    20
#define AREA113_GIOTTO_SCRIPT_0_BYTES 4
#define AREA113_SCRIPTS_COUNT         1
#define AREA113_SETUP_CHAIN_0_BYTES   12
#define AREA113_SETUP_LISTS_COUNT     1
#define AREA113_STEPS_COUNT           5

/* area113's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH void Area_AnswerGiottoFishingRank(void) {
    u16 request;

    if (MENU_SELECTION_ARMED()) {
        request = 4;
    } else if (g_FishingRank < 6) {
        request = 3;
    } else {
        request                  = 2;
        g_UIMessageState.request = request;
        return;
    }
    g_UIMessageState.request = request;
    g_MenuMasterStep         = MASTER_STEP_APPLY_MODE;
}

/* Area_AnswerMasterSubStep3 */
/* func_801F2C60 */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_AnswerMasterSubStep5 */
/* func_801F2C90 */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CC0 */
MATCH static void Area_AnswerMasterFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA113_MASTER_FAREWELL);
}

/* func_801F2D04 */
MATCH static void Area_AnswerFarewell(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA113_MASTER_FAREWELL);
}

/* func_801F2D48 */
MATCH static void Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = SCENE_EVENT_MASTER;
    g_SaveData.scene_event.selection = 6;
}

/* Payload data after the last function. */
u8 g_AreaExits[AREA113_EXITS_BYTES] = {
    0x2C, 0x12, 0x57, 0x00, 0x00, 0x2F, 0x00, 0x3A, 0x01, 0x07, 0x04, 0x00,
};

u8 g_AreaSetupStream[AREA113_SETUP_STREAM_BYTES] = {
    0x10, 0x01, 0xF6, 0x00, 0x03, 0x03, 0x00, 0x12, 0x00, 0x13,
    0x06, 0x00, 0x00, 0x48, 0xC0, 0x00, 0xFF, 0x00, 0x00, 0x00,
};

/* D_801F2DA0 */
u8 g_AreaGiottoScript0[AREA113_GIOTTO_SCRIPT_0_BYTES] = {
    0xFF,
    0x00,
    0x00,
    0x00,
};

u8* g_AreaScripts[AREA113_SCRIPTS_COUNT] = {g_AreaGiottoScript0};

u8 g_AreaSetupChain0[AREA113_SETUP_CHAIN_0_BYTES] = {
    0xD0, 0x00, 0xFF, 0xFF, 0xD0, 0x08, 0x80, 0x1B, 0xFF, 0x00, 0x00, 0x00,
};

u8* g_AreaSetupLists[AREA113_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

PORT(const)
Callback g_AreaSteps[AREA113_STEPS_COUNT] = {
    (Callback)Area_AnswerGiottoFishingRank,
    Area_AnswerMasterSubStep3,
    Area_AnswerMasterSubStep5,
    Area_AnswerMasterFarewell,
    Area_AnswerFarewell,
};

/* D_801F2DCC */
AreaLoad g_AreaLoad = {
    g_AreaSetupStream,
    g_AreaSetupLists,
    g_AreaSetupChain0,
    g_AreaSetupChain0,
    g_AreaScripts,
    NULL,
    NULL,
    NULL,
    g_AreaExits,
    NULL,
    NULL,
    NULL,
    0,
    0,
    0,
    0,
    g_AreaSteps,
    NULL,
    NULL,
    NULL,
};
