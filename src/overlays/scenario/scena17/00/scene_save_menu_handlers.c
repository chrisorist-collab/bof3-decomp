#include "scena17_00.h"

/* D_801F9DBC */
PORT(const)
Callback g_SceneSaveMenuStepHandlers[SCENA17_SAVE_MENU_STEP_HANDLERS_COUNT] = {
    Scene_EnterSaveMenu,
    Scene_UpdateSaveMenu,
    Scene_ExitToTitle,
};

/* D_801F9DC8 */
PORT(const)
Callback g_Scenario17RunHandlers[SCENARIO_17_RUN_HANDLER_COUNT] = {
    Scene_SetPartyRyuYoungTeepoRei,
};

/* D_801F9DCC */
PORT(const)
Callback g_Scenario17DispatchHandlers[SCENARIO_17_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
