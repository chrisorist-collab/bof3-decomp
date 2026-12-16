#include "shisu_00.h"

/* D_801D96DC */
PORT(const)
Callback g_ShisuStepHandlers[SHISU_STEP_COUNT] = {Shisu_Begin, Menu_UpdateShisuStep1, Menu_UpdateShisuStep2,
                                                  Menu_UpdateShisuStep3, Shisu_End};
/* D_801D96F0 */
PORT(const) Callback g_ShisuStep1SubStepHandlers[SHISU_STEP1_COUNT] = {Shisu_FadeInStart, Shisu_FadeInWait};
/* D_801D96F8 */
PORT(const) Callback g_ShisuStep3SubStepHandlers[SHISU_STEP3_COUNT] = {Shisu_FadeOutStart, Shisu_FadeOutWait};
/* D_801D9700 */
PORT(const)
Callback g_ShisuStep2SubStepHandlers[SHISU_STEP2_COUNT] = {Shisu_RunCommandMenu, Shisu_RunIngredientMenu,
                                                           Menu_RunShisuStep2Sub2};
/* D_801D970C */
PORT(const)
Callback g_ShisuStep2Sub2StepHandlers[SHISU_STEP2_SUB2_COUNT] = {
    Menu_SetState, Shisu_WaitModelsReady, Shisu_StartColorFade, Shisu_FadeColorsUp, Shisu_StepColorFade};
/* D_801D9720 */
PORT(const)
Callback g_ShisuBaseModeHandlers[SHISU_BASE_MODE_COUNT] = {Menu_DoNothing, Shisu_TurnBaseRight, Shisu_TurnBaseStep,
                                                           Shisu_DropBase, Shisu_BaseHold};
/* D_801D9734 */
PORT(const)
Callback g_ShisuToppingModeHandlers[SHISU_TOPPING_MODE_COUNT] = {Shisu_ToppingIdle,     Shisu_TurnToppingLeft,
                                                                 Shisu_TurnToppingStep, Shisu_ToppingFall,
                                                                 Shisu_ToppingHold,     Shisu_TurnToppingRight};
/* D_801D974C */
PORT(const)
Callback g_ShisuTaskStepHandlers[SHISU_TASK_COUNT] = {UI_CursorDrawPanel, Menu_UpdateShisuTask1,
                                                      Shisu_UpdateCommandPanel, Menu_UpdateShisuTask3};
/* D_801D975C */
PORT(const)
Callback g_ShisuTask1StepHandlers[SHISU_TASK1_STATE_COUNT] = {Shisu_TaskPanelIdle, Shisu_Task1PanelSlideOut,
                                                              Shisu_Task1PanelSlideIn};
/* D_801D9768 */
PORT(const)
Callback g_ShisuTask2StepHandlers[SHISU_TASK2_STATE_COUNT] = {Shisu_TaskPanelIdle, Shisu_Task2PanelSlideOut,
                                                              Menu_AdvancePanelY};

/* D_801D9774 */
PORT(const)
Callback g_ShisuTask3StepHandlers[SHISU_TASK3_STATE_COUNT] = {Shisu_TaskPanelIdle, Shisu_Task3PanelSlideOut,
                                                              Shisu_Task3PanelSetPosX};
