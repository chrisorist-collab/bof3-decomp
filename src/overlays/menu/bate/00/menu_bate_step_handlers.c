#include "bate_00.h"

/* func_801D0E04 */

/* D_801D86E0 */
Callback g_MenuBateStepHandlers[MENU_BATE_STEP_COUNT] = {Menu_BateStep0, Menu_ResetPanels, Menu_UpdateBateStep2,
                                                         Menu_RunBateStep3};

/* D_801D86F0 */
s8 g_BateWhelpName[8] = "Whelp";
/* D_801D86F8 */
s8 g_BateBeydName[8]  = "Beyd";

/* D_801D8700 */
Callback g_MenuBateStep2SubStepHandlers[3]  = {Menu_UpdateBateStep2Sub0, Menu_UpdateBateStep2Sub1,
                                               Menu_RunBateStep2Sub2};
/* D_801D870C */
Callback g_MenuBateStep2Sub0StepHandlers[3] = {Menu_StartFadeIn, Menu_BateOpenEquipPanels, Menu_BateWaitPanelsOpen};
/* D_801D8718 */
Callback g_MenuBateStep2Sub1StepHandlers[2] = {Menu_BateSelectEquipSlot, Menu_BateEquipChooseItem};
