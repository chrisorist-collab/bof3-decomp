#include "scena01_00.h"

/* D_801FE2A8 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Scene_ModeIdle,          (Callback)Scene_RunWoodsArrival,  (Callback)Scene_RunWakingCabin,
    (Callback)Scene_RunYraallAmbush,   (Callback)Scene_ModeIdleSlot4,    (Callback)Scene_BunyanPlateRun,
    (Callback)Scene_RunBunyanRaid,     (Callback)Scene_ModeIdleSlot7,    (Callback)Scene_RooftopConfrontationRun,
    (Callback)Scene_RunNueHunt,        (Callback)Scene_RunNueExit,       (Callback)Scene_RunMcneilArrival,
    (Callback)Scene_RunCabinMorning,   (Callback)Scene_McneilRun,        (Callback)Scene_RunManorDeparture,
    (Callback)Scene_RunFarmRest,       (Callback)Scene_ModeIdleSlot16,   (Callback)Scene_RunHouseRest,
    (Callback)Scene_RunCubsScene,      (Callback)Scene_ModeIdleSlot19,   (Callback)Scene_ShowHouseWarning,
    (Callback)Scene_ShowBunyanWarning, (Callback)Scene_ShowWoodsWarning, (Callback)Scene_RunCabinRest};
/* D_801FE308 */
SceneActorCallback g_SceneWoodsActorHandlers[SCENA01_WOODS_ACTOR_HANDLERS_COUNT] ALIGNED(4) = {
    (SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot0,
    (SceneActorCallback)(void (*)(void))Scene_BeginCubsScene,
    (SceneActorCallback)(void (*)(void))Scene_BeginCabinRest,
    (SceneActorCallback)(void (*)(void))Scene_BeginNightRest,
    (SceneActorCallback)(void (*)(void))Scene_BeginCabinShop,
    (SceneActorCallback)(void (*)(void))Scene_BeginHouseShop,
    (SceneActorCallback)(void (*)(void))Scene_StartMcneilTalk,
    (SceneActorCallback)(void (*)(void))Scene_PromptMcneilTalk,
    (SceneActorCallback)(void (*)(void))Scene_StartGuardTalk,
    (SceneActorCallback)(void (*)(void))Scene_ResumeGuardTalk,
    (SceneActorCallback)(void (*)(void))Scene_SelectConfirmChoice,
    (SceneActorCallback)(void (*)(void))Scene_SelectSecondChoice,
    (SceneActorCallback)(void (*)(void))Scene_SelectThirdChoice,
    (SceneActorCallback)(void (*)(void))Scene_SelectFourthChoice,
    (SceneActorCallback)(void (*)(void))Scene_EnterInnerCave,
    (SceneActorCallback)(void (*)(void))Scene_BeginHouseRest,
    (SceneActorCallback)(void (*)(void))Scene_BeginShopRest,
    (SceneActorCallback)(void (*)(void))Scene_DepartToFarm};
/* D_801FE350 */
u8 g_SceneWoodsCellTriggers[SCENA01_WOODS_CELL_TRIGGERS_COUNT] ALIGNED(4) = {0x08, 0x32, 0x16, 0x07, 0x02, 0x08,
                                                                             0x32, 0x16, 0x07, 0x02, 0x00, 0x00};
s8 (*g_SceneWoodsCellHandlers[SCENA01_WOODS_CELL_HANDLERS_COUNT])(void) ALIGNED(4) = {
    (s8 (*)(void))(void (*)(void))(void (*)(void))Scene_BunyanPlateBegin,
    (s8 (*)(void))(void (*)(void))(void (*)(void))Scene_BunyanPlateBegin,
};

/* D_801FE364 */
PORT(const)
Callback g_Scenario01RunHandlers[SCENARIO_01_RUN_HANDLER_COUNT] = {
    Scene_InitOpeningParty,
    Scene_SetPartyRyuTeepoRei,
    Party_JoinRei,
};

/* D_801FE370 */
PORT(const)
Callback g_Scenario01DispatchHandlers[SCENARIO_01_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveRei,
};
