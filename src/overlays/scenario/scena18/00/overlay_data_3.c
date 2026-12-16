#include "scena18_00.h"

/* D_801F6D78 */
PORT(const) Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] ALIGNED(4) = {(Callback)Scene_ModeIdle};
/* D_801F6D7C */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4)  = {
    (SceneActorCallback)Scene_ActorIdleSlot0,
};

/* D_801F6D80 */
PORT(const)
Callback g_Scenario18RunHandlers[SCENARIO_18_RUN_HANDLER_COUNT] = {
    Scene_SetPartyRyuYoungTeepoRei,
};

/* D_801F6D84 */
PORT(const)
Callback g_Scenario18DispatchHandlers[SCENARIO_18_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
