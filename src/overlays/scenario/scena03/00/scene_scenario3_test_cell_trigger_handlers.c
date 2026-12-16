#include "scena03_00.h"

/* D_801FD038 */
Callback g_SceneWyndiaCellHandlers[1] = {
    Scene_PromptBoumoreBurst,
};

/* D_801FD03C */
Callback g_Scenario03RunHandlers[SCENARIO_03_RUN_HANDLER_COUNT] = {
    Party_ResetToRyuYoung,
    Party_JoinNinaYoung,
};

/* D_801FD044 */
Callback g_Scenario03DispatchHandlers[SCENARIO_03_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveNina,
};
