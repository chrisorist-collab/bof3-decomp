#include "scena12_00.h"

/* D_801FD1EC */
SceneActorCallback g_SceneActorDispatch[15] ALIGNED(4) = {(SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot0,
                                                          (SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot1,
                                                          (SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot2,
                                                          (SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot3,
                                                          (SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot4,
                                                          (SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot5,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginShipEvent,
                                                          (SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot7,
                                                          (SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot8,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginShipBoarding,
                                                          (SceneActorCallback)(void (*)(void))Scene_CheckBoostCount,
                                                          (SceneActorCallback)(void (*)(void))Scene_ShowBoostCounter,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginCabinRest,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginCabinTalk,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginShipTalk};
/* D_801FD228 */
u8                 g_SceneTriggerCells[20] ALIGNED(4)  = {0x88, 0x09, 0x59, 0x87, 0x02, 0x88, 0x09, 0x5A, 0x87, 0x02,
                                                          0x88, 0x09, 0x5B, 0x87, 0x02, 0xBC, 0x0F, 0x3B, 0x01, 0x02};
s8 (*g_SceneTriggerHandlers[4])(void) ALIGNED(4)       = {
    (s8 (*)(void))(void (*)(void))Scene_CheckBoostConsole,
    (s8 (*)(void))(void (*)(void))Scene_CheckBoostConsole,
    (s8 (*)(void))(void (*)(void))Scene_CheckBoostConsole,
    (s8 (*)(void))(void (*)(void))Scene_ToggleShipSwitch,
};

/* D_801FD24C */
Callback g_Scenario12RunHandlers[SCENARIO_12_RUN_HANDLER_COUNT] = {
    Scene_JoinAdultNinaMomo, Scene_JoinAdultNina, Scene_JoinMomo,     Scene_JoinAdultNinaMomoSlot3,
    Scene_JoinMomoWithGarr,  Scene_JoinMomoSlot5, Scene_JoinMomoPeco, Scene_JoinPeco,
    Scene_JoinReiGarr,       Party_JoinGarrMomo,
};

/* D_801FD274 */
Callback g_Scenario12DispatchHandlers[SCENARIO_12_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveRei, Scene_RemoveGarr, Scene_RemovePeco, Scene_RemoveMomo, Scene_RemoveAdultNina,
};
