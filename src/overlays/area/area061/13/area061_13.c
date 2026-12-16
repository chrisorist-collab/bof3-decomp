/* area061: one source file; the bytes show no boundary inside this image. */
#include "area061_13.h"

#define AREA061_EXITS_BYTES         12
#define AREA061_SETUP_STREAM_BYTES  32
#define AREA061_SCRIPTS_COUNT       1
#define AREA061_DEF_TARGET_0_COUNT  14
#define AREA061_DEF_ROWS_COUNT      1
#define AREA061_SETUP_CHAIN_0_BYTES 12
#define AREA061_SETUP_LISTS_COUNT   1
#define AREA061_STEPS_COUNT         5

/* func_801F2C04 */
MATCH static void Area_AnswerMasterApprenticeOffer(void) {
    s8 sel;

    sel = g_UIMessageChoice;
    if (sel == 0) {
        g_SaveData.zenny         = 0;
        g_UIMessageState.request = MSG_AREA061_MASTER_OFFER_APPRENTICE;
    } else {
        g_UIMessageState.request = MSG_AREA061_MASTER_ASK_QUIT;
        g_MenuMasterStep         = MASTER_STEP_APPLY_MODE;
    }
}

/* Area_RingSlotsStart */
/* func_801F2C50 */
MATCH static void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_StepSceneModes */
/* func_801F2C80 */
MATCH static void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F2CB0 */
MATCH static void Area_AnswerMasterComeBackStronger(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA061_MASTER_COME_BACK_STRONGER);
}

/* func_801F2CF4 */
MATCH static void Area_AnswerComeBackStronger(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA061_MASTER_COME_BACK_STRONGER);
}

/* func_801F2D38 */
MATCH static s32 Area_StartMasterEvent(void) {
    Game_SetScriptActive();
    g_SaveData.scene_event.mode      = 4;
    g_SaveData.scene_event.selection = 1;
    return 0;
}

u8 g_AreaExits[AREA061_EXITS_BYTES] = {45, 17, 16, 0, 0, 37, 0, 39, 1, 5, 4, 0};

u8 g_AreaSetupStream[AREA061_SETUP_STREAM_BYTES] = {183, 1, 16, 1, 18, 6,  0, 0,  0, 0, 0, 0, 255, 255, 16,  2,
                                                    71,  0, 3,  3, 0,  18, 1, 16, 6, 0, 0, 8, 192, 0,   255, 0};

void* g_AreaScripts[AREA061_SCRIPTS_COUNT] = {g_AreaScripts};

PanelPiece g_AreaDefTarget0[AREA061_DEF_TARGET_0_COUNT] = {
    {3,
     {{-32, 112, -80}, {-32, -128, -80}, {32, 112, -80}, {32, -128, -80}},
     {0, 0, -ONE},
     {0xCA1C, 0xFD1C, 0xCA10, 0xFD10}                                                                                    },
    {3,
     {{-80, 80, -80}, {-64, -96, -80}, {-32, 112, -80}, {-32, -128, -80}},
     {0, 0, -ONE},
     {0xD127, 0xF624, 0xCA1C, 0xFD1C}                                                                                    },
    {3,
     {{80, 80, -80}, {32, 112, -80}, {64, -96, -80}, {32, -128, -80}},
     {0, 0, -ONE},
     {0xD104, 0xCA10, 0xF607, 0xFD10}                                                                                    },
    {3,
     {{-96, 32, -80}, {-96, -48, -80}, {-80, 80, -80}, {-64, -96, -80}},
     {0, 0, -ONE},
     {0xDC2B, 0xEC2B, 0xD127, 0xF624}                                                                                    },
    {3, {{96, 32, -80}, {80, 80, -80}, {96, -48, -80}, {64, -96, -80}},    {0, 0, -ONE}, {0xDC01, 0xD104, 0xEC01, 0xF607}},
    {3,
     {{-48, -160, 0}, {48, -160, 0}, {-32, -128, -80}, {32, -128, -80}},
     {0, -3826, -1462},
     {0x67C7, 0x67B9, 0x54C7, 0x54B9}                                                                                    },
    {3,
     {{-32, -128, -80}, {-64, -96, -80}, {-48, -160, 0}, {-96, -112, 0}},
     {-2234, -3136, -1398},
     {0x54C8, 0x54D7, 0x67C8, 0x67D7}                                                                                    },
    {3,
     {{32, -128, -80}, {48, -160, 0}, {64, -96, -80}, {96, -112, 0}},
     {2370, -2957, -1554},
     {0x53B7, 0x67B7, 0x53A8, 0x67A8}                                                                                    },
    {3,
     {{-64, -96, -80}, {-96, -48, -80}, {-96, -112, 0}, {-128, -48, 0}},
     {-3299, -2150, -1126},
     {0x54D8, 0x54E7, 0x67D8, 0x67E7}                                                                                    },
    {3,
     {{64, -96, -80}, {96, -112, 0}, {96, -48, -80}, {128, -48, 0}},
     {3439, -1609, -1537},
     {0x53A7, 0x67A7, 0x5398, 0x6798}                                                                                    },
    {3,
     {{-128, -48, 0}, {-96, -48, -80}, {-128, 32, 0}, {-96, 32, -80}},
     {-3876, 65, -1323},
     {0x6777, 0x5477, 0x6768, 0x5468}                                                                                    },
    {3,
     {{128, -48, 0}, {128, 32, 0}, {96, -48, -80}, {96, 32, -80}},
     {3857, 0, -1379},
     {0x6797, 0x6788, 0x5397, 0x5388}                                                                                    },
    {3,
     {{128, 32, 0}, {96, 96, 0}, {96, 32, -80}, {80, 80, -80}},
     {3605, 1687, -967},
     {0x6787, 0x6778, 0x5387, 0x5378}                                                                                    },
    {3,
     {{96, 96, 0}, {48, 144, 0}, {80, 80, -80}, {32, 112, -80}},
     {2370, 2957, -1554},
     {0x6777, 0x6768, 0x5477, 0x5468}                                                                                    },
};

AreaDefRow g_AreaDefRows[AREA061_DEF_ROWS_COUNT] = {
    {{14, 0, 1, 0}, g_AreaDefTarget0}
};

u8 g_AreaSetupChain0[AREA061_SETUP_CHAIN_0_BYTES] = {208, 0, 255, 255, 208, 8, 128, 21, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA061_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

PORT(const)
Callback g_AreaSteps[AREA061_STEPS_COUNT] = {Area_AnswerMasterApprenticeOffer, Area_AnswerMasterSubStep3,
                                             Area_AnswerMasterSubStep5, Area_AnswerMasterComeBackStronger,
                                             Area_AnswerComeBackStronger};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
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
                       NULL};
