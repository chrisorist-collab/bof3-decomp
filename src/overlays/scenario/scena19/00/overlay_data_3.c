#include "scena19_00.h"

/* D_801F6DDC */
PORT(const) Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] ALIGNED(4) = {(Callback)Scene_DebugSpawnActor};
/* D_801F6DE0 */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4)  = {
    (SceneActorCallback)Scene_ActorIdleSlot0,
};

/* D_801F6DE4 */
PORT(const)
Callback g_Scenario19RunHandlers[SCENARIO_19_RUN_HANDLER_COUNT] = {
    Scene_SetPartyRyuYoungTeepoRei,
};

/* D_801F6DE8 */
PORT(const)
Callback g_Scenario19DispatchHandlers[SCENARIO_19_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
