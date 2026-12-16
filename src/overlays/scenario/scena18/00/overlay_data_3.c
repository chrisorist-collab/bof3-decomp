#include "scena18_00.h"

/* D_801F6D78 */
Callback           g_SceneStateHandlers[1] ALIGNED(4) = {(Callback)Scene_ModeIdle};
/* D_801F6D7C */
SceneActorCallback g_SceneActorDispatch[1] ALIGNED(4) = {
    (SceneActorCallback)Scene_ActorIdleSlot0,
};

/* D_801F6D80 */
Callback g_Scenario18RunHandlers[1] = {
    Scene_SetPartyRyuYoungTeepoRei,
};

/* D_801F6D84 */
Callback g_Scenario18DispatchHandlers[1] = {
    Scene_DispatchIdle,
};
