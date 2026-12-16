#include "scena17_00.h"

/* D_801F9DBC */
Callback g_SceneSaveMenuStepHandlers[3] = {
    Scene_EnterSaveMenu,
    Scene_UpdateSaveMenu,
    Scene_ExitToTitle,
};

/* D_801F9DC8 */
Callback g_Scenario17RunHandlers[SCENARIO_17_RUN_HANDLER_COUNT] = {
    Scene_SetPartyRyuYoungTeepoRei,
};

/* D_801F9DCC */
Callback g_Scenario17DispatchHandlers[SCENARIO_17_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
