#include "scena11_00.h"

/* D_801FAF24 */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    (SceneActorCallback)Scene_ActorIdleSlot0,        (SceneActorCallback)Scene_BeginBoatArrival,
    (SceneActorCallback)Scene_ShisuIngredientsBegin, (SceneActorCallback)Scene_CafeBegin,
    (SceneActorCallback)Scene_CheckShisuItems,       (SceneActorCallback)Scene_BeginParchShisu,
    (SceneActorCallback)Scene_BeginIdleWait,         (SceneActorCallback)Scene_BeginVoyageTalk,
    (SceneActorCallback)Scene_BeginVoyageEnd,        (SceneActorCallback)Scene_StartHarborEvent,
    (SceneActorCallback)Scene_StartDeckEvent,        (SceneActorCallback)Scene_ResetDeckEvent,
    (SceneActorCallback)Scene_StartSeaEvent,         (SceneActorCallback)Scene_ResumeSeaEvent,
    (SceneActorCallback)Scene_RetryCafeGame,
};

/* D_801FAF60 */
PORT(const)
Callback g_Scenario11RunHandlers[SCENARIO_11_RUN_HANDLER_COUNT] = {
    Scene_JoinAdultNinaMomo,      Scene_JoinAdultNina,    Scene_JoinMomo,
    Scene_JoinAdultNinaMomoSlot3, Scene_JoinMomoWithGarr, Scene_JoinMomoSlot5,
    Scene_JoinMomoPeco,           Scene_JoinPeco,         Scene_JoinReiGarr,
};

/* D_801FAF84 */
PORT(const)
Callback g_Scenario11DispatchHandlers[SCENARIO_11_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveRei, Scene_RemoveGarr, Scene_RemovePeco, Scene_RemoveMomo, Scene_RemoveAdultNina,
};
