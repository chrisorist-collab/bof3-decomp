#include "scena13_00.h"

/* D_801FBFB8 */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    (SceneActorCallback)(void (*)(void))Scene_AdvanceActor,
    (SceneActorCallback)(void (*)(void))Scene_BeginColonyTalk,
    (SceneActorCallback)(void (*)(void))Scene_BeginDragnierReunion,
    (SceneActorCallback)(void (*)(void))Scene_BeginElderEvent,
};

/* D_801FBFC8 */
PORT(const)
Callback g_Scenario13RunHandlers[SCENARIO_13_RUN_HANDLER_COUNT] = {
    Scene_JoinPartyRyuAdultPecoMomo,     Party_SwapToRyuReiNina,      Scene_LoadPartyRyuAdult, Party_RestoreSavedParty,
    Scene_SetPartyRyuAdultMomoNinaAdult, Party_ReplaceWithRyuReiGarr, Scene_JoinRei,           Scene_JoinGarr,
};

/* D_801FBFE8 */
PORT(const)
Callback g_Scenario13DispatchHandlers[SCENARIO_13_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
