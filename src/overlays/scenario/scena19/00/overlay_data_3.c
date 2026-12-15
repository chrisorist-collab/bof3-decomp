#include "scena19_00.h"

/* D_801F6DDC */
Callback           g_SceneStateHandlers[1] ALIGNED(4) = {(Callback)Scene_DebugSpawnActor};
/* D_801F6DE0 */
SceneActorCallback g_SceneActorDispatch[1] ALIGNED(4) = {
    (SceneActorCallback)Scene_ModeIdle_801F6D50,
};

/* D_801F6DE4 */
Callback g_Scenario19RunHandlers[1] = {
    Scene_SetPartyRyuYoungTeepoRei,
};

/* D_801F6DE8 */
Callback g_Scenario19DispatchHandlers[1] = {
    Scene_ModeIdle_801F6DB4,
};
