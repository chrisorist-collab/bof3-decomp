#include "scena09_00.h"

/* D_801FE3EC */
Callback g_SceneStateHandlers[17] ALIGNED(4) = {
    (Callback)Scene_ModeIdle,           (Callback)Scene_RunEygnockRoad,   (Callback)Scene_RunPlantArrival,
    (Callback)Scene_RunYggdrasilMeet,   (Callback)Scene_RunPlantSwitches, (Callback)Scene_RunPlantTalk,
    (Callback)Scene_RunFactoryConsoles, (Callback)Scene_RunFactoryRooms,  (Callback)Scene_RunFactorySlug,
    (Callback)Scene_RunFactoryBoss,     (Callback)Scene_RunCastleTalk,    (Callback)Scene_RunAngelTower,
    (Callback)Scene_ModeIdleSlot14,     (Callback)Scene_ModeIdleSlot15,   (Callback)Scene_RunPlantCamp,
    (Callback)Scene_RunWyndiaEscape,    (Callback)Scene_RunRhapalaGate};
/* D_801FE430 */
u8                 g_SceneShakeOffsets[4] ALIGNED(4)   = {0x00, 0x01, 0x00, 0xFF};
/* D_801FE434 */
SceneActorCallback g_SceneActorDispatch[16] ALIGNED(4) = {(SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot0,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginPlantTalk,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginPlantPrompt,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginPlantSwitch,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginCastleTalk,
                                                          (SceneActorCallback)(void (*)(void))Scene_SkipCastleTalk,
                                                          (SceneActorCallback)(void (*)(void))Scene_ClearTriggerActor,
                                                          (SceneActorCallback)(void (*)(void))Scene_UnlockSecondConsole,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginFactoryRest,
                                                          (SceneActorCallback)(void (*)(void))Scene_UnlockThirdConsole,
                                                          (SceneActorCallback)(void (*)(void))Scene_MarkFactoryEvent,
                                                          (SceneActorCallback)(void (*)(void))Scene_UnlockFourthConsole,
                                                          (SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot12,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginWyndiaIntro,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginCastleArrival,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginCastleMeeting};
/* D_801FE474 */
u8                 g_SceneTriggerCells[72] ALIGNED(4)  = {
    0x75, 0x55, 0x2E, 0x07, 0x01, 0x75, 0x55, 0x2B, 0x07, 0x01, 0x75, 0x52, 0x30, 0x07, 0x01, 0x75, 0x52, 0x29,
    0x07, 0x01, 0x76, 0x41, 0x12, 0x07, 0x01, 0x76, 0x3C, 0x0D, 0x07, 0x01, 0x77, 0x4F, 0x43, 0x07, 0x01, 0x77,
    0x4F, 0x3F, 0x07, 0x01, 0x77, 0x4F, 0x3B, 0x07, 0x01, 0x77, 0x3C, 0x46, 0x07, 0x01, 0x77, 0x3C, 0x44, 0x07,
    0x01, 0x77, 0x48, 0x4C, 0x07, 0x01, 0x77, 0x0D, 0x0C, 0x05, 0x01, 0x27, 0x58, 0x0D, 0x01, 0x02, 0x00, 0x00};
s8 (*g_SceneTriggerHandlers[14])(void) ALIGNED(4) = {
    (s8 (*)(void))(void (*)(void))Scene_CheckFirstConsole, (s8 (*)(void))(void (*)(void))Scene_CheckSecondConsole,
    (s8 (*)(void))(void (*)(void))Scene_CheckThirdConsole, (s8 (*)(void))(void (*)(void))Scene_CheckFourthConsole,
    (s8 (*)(void))(void (*)(void))Scene_CheckUpperDoor,    (s8 (*)(void))(void (*)(void))Scene_CheckLowerDoor,
    (s8 (*)(void))(void (*)(void))Scene_ReadFirstTerminal, (s8 (*)(void))(void (*)(void))Scene_ReadSecondTerminal,
    (s8 (*)(void))(void (*)(void))Scene_ReadThirdTerminal, (s8 (*)(void))(void (*)(void))Scene_ReadFourthTerminal,
    (s8 (*)(void))(void (*)(void))Scene_ReadFifthTerminal, (s8 (*)(void))(void (*)(void))Scene_TogglePowerSwitch,
    (s8 (*)(void))(void (*)(void))Scene_CheckFactoryExit,  (s8 (*)(void))(void (*)(void))Scene_CheckReiLock,
};

/* D_801FE4F4 */
Callback g_Scenario09RunHandlers[SCENARIO_09_RUN_HANDLER_COUNT] = {
    Scene_JoinAdultNinaWithGarr, Scene_JoinGarrWithAdultNina,
    Scene_JoinAdultNinaMomo,     Scene_JoinMomo,
    Scene_JoinAdultNina,         Party_JoinPeco,
    Scene_JoinMomoPeco,          Scene_JoinPeco,
    Scene_JoinMomoWithPeco,      Scene_RebuildRyuGarrParty,
    Scene_JoinAdultNinaWithRei,  Scene_JoinReiAdultNina,
    Scene_JoinReiWithAdultNina,  Scene_JoinRyuAdult,
};

/* D_801FE52C */
Callback g_Scenario09DispatchHandlers[SCENARIO_09_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveRei,
    Scene_RemoveReiGarr,
    Scene_RemoveGarr,
    Scene_RemoveGarrAdultNina,
    Scene_RemoveReiAdultNina,
    Scene_RemoveAdultNina,
    Scene_StashPartyExceptRyuAdult,
    Scene_RemoveMomo,
    Scene_RemovePeco,
    Scene_RemoveRyuAdult,
};
/* D_801FE554 */
u8 g_SceneCameraActorSlot ALIGNED(4) = 0x00;
