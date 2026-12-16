#include "scena17_00.h"

/* D_801F9DBC */
Callback g_SceneSaveMenuStepHandlers[3] = {
    Scene_EnterSaveMenu,
    Scene_UpdateSaveMenu,
    Scene_ExitToTitle,
};

/* D_801F9DC8 */
Callback g_Scenario17RunHandlers[1] = {
    Scene_SetPartyRyuYoungTeepoRei,
};

/* D_801F9DCC */
Callback g_Scenario17DispatchHandlers[1] = {
    Scene_DispatchIdle,
};
