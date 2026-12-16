#include "scena14_00.h"

/* D_801FC468 */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    (SceneActorCallback)(void (*)(void))Scene_TalkNinaCamp,
    (SceneActorCallback)(void (*)(void))Scene_TalkReiCamp,
    (SceneActorCallback)(void (*)(void))Scene_TalkGarrCamp,
    (SceneActorCallback)(void (*)(void))Scene_TalkMomoCamp,
    (SceneActorCallback)(void (*)(void))Scene_TalkPecoCamp,
    (SceneActorCallback)(void (*)(void))Scene_BeginStationScroll,
    (SceneActorCallback)(void (*)(void))Scene_BeginCardKeyB,
    (SceneActorCallback)(void (*)(void))Scene_BeginCardKeyA,
};

/* D_801FC488 */
PORT(const)
Callback g_Scenario14RunHandlers[SCENARIO_14_RUN_HANDLER_COUNT] = {
    Scene_JoinPartyRyuAdultReiNinaAdult,
    Scene_SetPartyRyuAdultReiPeco,
    Scene_SetPartyRyuAdultMomoPeco,
    Party_SwapToWhelp,
    Party_JoinRyuReiNinaAdult,
    Party_JoinRyuNinaMomoYoung,
    Scene_SetPartyRyuAdultGarrPeco,
    Scene_SetPartyRyuAdultGarrNinaAdult,
    Party_JoinRyuReiSaved,
    Party_SwapToRyuNinaRei,
    Party_LoadRyuGarrPecoAdult,
    Scene_SetPartyRyuAdultNinaAdultRei,
    Party_JoinRyuReiSavedCompanion,
};

/* D_801FC4BC */
PORT(const)
Callback g_Scenario14DispatchHandlers[SCENARIO_14_DISPATCH_HANDLER_COUNT] = {
    Party_KeepOnlyRyuAdult,
};
/* D_801FC4C0 */
u8 g_SceneActorSlot ALIGNED(4) = 0x00;
