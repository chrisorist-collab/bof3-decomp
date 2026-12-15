#include "shisu_00.h"

/* D_801D96DC */
Callback g_ShisuStepHandlers[5] = {Shisu_Begin, Menu_UpdateShisuStep1, Menu_UpdateShisuStep2, Menu_UpdateShisuStep3,
                                   Shisu_End};
/* D_801D96F0 */
Callback g_ShisuStep1SubStepHandlers[2]  = {Shisu_FadeInStart, Shisu_FadeInWait};
/* D_801D96F8 */
Callback g_ShisuStep3SubStepHandlers[2]  = {Shisu_FadeOutStart, Shisu_FadeOutWait};
/* D_801D9700 */
Callback g_ShisuStep2SubStepHandlers[3]  = {Shisu_RunCommandMenu, Shisu_RunIngredientMenu, Menu_RunShisuStep2Sub2};
/* D_801D970C */
Callback g_ShisuStep2Sub2StepHandlers[5] = {Menu_SetState, Shisu_WaitModelsReady, Shisu_StartColorFade,
                                            Shisu_FadeColorsUp, Shisu_StepColorFade};
/* D_801D9720 */
Callback g_ShisuBaseModeHandlers[5]      = {Menu_DoNothing, Shisu_TurnBaseRight, Shisu_TurnBaseStep, Shisu_DropBase,
                                            Shisu_BaseHold};
/* D_801D9734 */
Callback g_ShisuToppingModeHandlers[6]   = {Menu_DoNothing_801D2DE4, Shisu_TurnToppingLeft, Shisu_TurnToppingStep,
                                            Shisu_ToppingFall,       Shisu_ToppingHold,     Shisu_TurnToppingRight};
/* D_801D974C */
Callback g_ShisuTaskStepHandlers[4]      = {UI_CursorDrawPanel, Menu_UpdateShisuTask1, Shisu_UpdateCommandPanel,
                                            Menu_UpdateShisuTask3};
/* D_801D975C */
Callback g_ShisuTask1StepHandlers[3]     = {Menu_DoNothing_801D2FE0, Shisu_Task1PanelSlideOut, Shisu_Task1PanelSlideIn};
/* D_801D9768 */
Callback g_ShisuTask2StepHandlers[3]     = {Menu_DoNothing_801D2FE0, Shisu_Task2PanelSlideOut, Menu_AdvancePanelY};

/* D_801D9774 */
Callback g_ShisuTask3StepHandlers[3] = {Menu_DoNothing_801D2FE0, Shisu_Task3PanelSlideOut, Shisu_Task3PanelSetPosX};
