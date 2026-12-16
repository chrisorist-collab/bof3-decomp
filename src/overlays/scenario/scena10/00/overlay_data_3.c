#include "scena10_00.h"

/* D_801FE97C */
SceneActorCallback g_SceneActorDispatch[10] ALIGNED(4) = {(SceneActorCallback)(void (*)(void))Scene_SetupDockParty,
                                                          (SceneActorCallback)(void (*)(void))Scene_SetupPartsParty,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDeisMeeting,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDockBriefing,
                                                          (SceneActorCallback)(void (*)(void))Scene_UnlockPartsHunt,
                                                          (SceneActorCallback)(void (*)(void))Scene_PickUpItem,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginShipLaunch,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginShipReturn,
                                                          (SceneActorCallback)(void (*)(void))Scene_AdvanceVoyageStep,
                                                          (SceneActorCallback)(void (*)(void))Scene_MarkVoyageFlag};
u8                 D_801FE9A4[4] ALIGNED(4)            = {0x00, 0x00, 0x00, 0x00};
/* D_801FE9A8 */
Callback           g_Scenario10TriggerHandlers[SCENARIO10_TRIGGER_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Scene_BeginCaveTrigger,
    (Callback)Scene_BeginGaistTalk,
};

/* D_801FE9B0 */
Callback g_Scenario10RunHandlers[SCENARIO_10_RUN_HANDLER_COUNT] = {
    Scene_JoinPartyRyuAdultGarrNinaAdult,
    Party_LoadRyuMomo,
    Party_JoinNinaAdult,
    Party_JoinMomo,
    Party_RestoreSavedMembers,
    Scene_RebuildRyuGarrParty,
};

/* D_801FE9C8 */
Callback g_Scenario10DispatchHandlers[SCENARIO_10_DISPATCH_HANDLER_COUNT] = {
    Party_RemoveMomo,
    Scene_RemoveMomo,
    Party_KeepOnlyRyuAdult,
    Scene_StashPartyExceptRyuAdult,
};
/* D_801FE9D8 */
u8 g_SceneCameraActorSlot ALIGNED(4) = 0x00;
/* D_801FE9DC */
u8 g_SceneCameraShaking   ALIGNED(4) = 0x00;
