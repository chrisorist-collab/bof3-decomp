#include "bate_00.h"

/* func_801D0E04 */

/* D_801D86E0 */
PORT(const)
Callback g_MenuBateStepHandlers[MENU_BATE_STEP_COUNT] = {Menu_BateStep0, Menu_ResetPanels, Menu_UpdateBateStep2,
                                                         Menu_RunBateStep3};

/* D_801D86F0 */
s8 g_BateWhelpName[BATE_CHARACTER_NAME_SIZE] = "Whelp";
/* D_801D86F8 */
s8 g_BateBeydName[BATE_CHARACTER_NAME_SIZE]  = "Beyd";

/* D_801D8700 */
PORT(const)
Callback g_MenuBateStep2SubStepHandlers[MENU_BATE_STEP2_COUNT] = {Menu_UpdateBateStep2Sub0, Menu_UpdateBateStep2Sub1,
                                                                  Menu_RunBateStep2Sub2};
/* D_801D870C */
PORT(const)
Callback g_MenuBateStep2Sub0StepHandlers[MENU_BATE_STEP2_SUB0_COUNT] = {Menu_StartFadeIn, Menu_BateOpenEquipPanels,
                                                                        Menu_BateWaitPanelsOpen};
/* D_801D8718 */
PORT(const)
Callback g_MenuBateStep2Sub1StepHandlers[MENU_BATE_STEP2_SUB1_COUNT] = {Menu_BateSelectEquipSlot,
                                                                        Menu_BateEquipChooseItem};
