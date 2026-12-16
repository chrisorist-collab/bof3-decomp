#include "scena02_00.h"

/* D_801FE26C */
u8 g_PartySlotSelection[SCENA02_PARTY_SLOT_SELECTION_COUNT] ALIGNED(4) = {0x1C, 0x00, 0x00, 0x1C,
                                                                          0x30, 0x00, 0x00, 0x00};
/* D_801FE274 */
ScenarioHandlers g_Scenario02Handlers ALIGNED(4)                       = {
    Scene_RunFrame, Scene_DispatchManorActor, Scene_CheckManorStep, Scene_CheckNever, NULL,
};
/* D_801FE288 */
Callback g_SceneManorFrameHandlers[SCENA02_MANOR_FRAME_HANDLERS_COUNT] ALIGNED(4) = {
    (Callback)Scene_InitManorChapter, (Callback)Scene_ModeEnterArea, (Callback)Scene_ModeRun};
/* D_801FE294 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Scene_CheckCourtyardGuards, (Callback)Scene_ModeIdle,
    (Callback)Scene_RunManorApproach,     (Callback)Scene_ModeIdleSlot3,
    (Callback)Scene_RunWallInfiltration,  (Callback)Scene_ShowManorBoundary,
    (Callback)Scene_RunCourtyardRetreat,  (Callback)Scene_RunGuardCapture,
    (Callback)Scene_RunCourtyardGate,     (Callback)Scene_RunManorEntry,
    (Callback)Scene_RunHallAmbush,        (Callback)Scene_CedarWoodsHouseRun,
    (Callback)Scene_RunManorFight,        (Callback)Scene_RunGalleryFight,
    (Callback)Scene_RunUpperFight,        (Callback)Scene_ManorCutsceneRun,
    (Callback)Scene_ManorRoofRun,         (Callback)Scene_RunMcneilHeist,
    (Callback)Scene_RunFarmReturn,        (Callback)Scene_RunCabinAttack,
    (Callback)Scene_ModeIdleSlot20,       (Callback)Scene_RunBunyanRecovery,
    (Callback)Scene_ModeIdleSlot22,       (Callback)Scene_GrantManorZenny,
    (Callback)Scene_RunGuardBribe,        (Callback)Scene_RunWalletEvent,
    (Callback)Scene_RunManorAlarm,        (Callback)Scene_RunManorRest};
/* D_801FE304 */
SceneActorCallback g_SceneManorActorHandlers[SCENA02_MANOR_ACTOR_HANDLERS_COUNT] ALIGNED(4) = {
    (SceneActorCallback)Scene_ActorIdleSlot0,     (SceneActorCallback)Scene_BeginManorShop,
    (SceneActorCallback)Scene_BeginWoodsShop,     (SceneActorCallback)Scene_ActorIdleSlot3,
    (SceneActorCallback)Scene_BeginWallClimb,     (SceneActorCallback)Scene_BeginSideClimb,
    (SceneActorCallback)Scene_FlagFirstSwitch,    (SceneActorCallback)Scene_FlagSecondSwitch,
    (SceneActorCallback)Scene_MarkGuardSignal,    (SceneActorCallback)Scene_MarkManorHall,
    (SceneActorCallback)Scene_MarkManorVault,     (SceneActorCallback)Scene_BeginGuardCapture,
    (SceneActorCallback)Scene_BeginWoodsRest,     (SceneActorCallback)Scene_BeginWoodsSleep,
    (SceneActorCallback)Scene_EnterCourtyardGate, (SceneActorCallback)Scene_ManorCutsceneBegin,
    (SceneActorCallback)Scene_OpenRoofHatch,      (SceneActorCallback)Scene_BeginFarmReturn,
    (SceneActorCallback)Scene_ActorIdleSlot18,    (SceneActorCallback)Scene_BeginManorCamp,
    (SceneActorCallback)Scene_OpenManorShop,      (SceneActorCallback)Scene_BeginManorZenny,
    (SceneActorCallback)Scene_ReturnManorWallet,  (SceneActorCallback)Scene_TakeManorWallet,
    (SceneActorCallback)Scene_MarkAlarmCleared,   (SceneActorCallback)Scene_DistractManorGuard,
    (SceneActorCallback)Scene_BeginManorRest,
};

/* D_801FE370 */
PORT(const)
Callback g_Scenario02RunHandlers[SCENARIO_02_RUN_HANDLER_COUNT] = {
    Party_JoinRei,
};

/* D_801FE374 */
PORT(const)
Callback g_Scenario02DispatchHandlers[SCENARIO_02_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveRei,
    Scene_RemoveReiTeepo,
};
