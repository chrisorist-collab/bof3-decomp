#include "scena06_00.h"

/* D_801FE42C */
SceneActorCallback g_SceneActorDispatch[14] ALIGNED(4) = {(SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot0,
                                                          (SceneActorCallback)(void (*)(void))Scene_WyndiaCastleBegin,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginWyndiaCourt,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginCourtWalk,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginCourtLook,
                                                          (SceneActorCallback)(void (*)(void))Scene_MarkDockVisited,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDockArrival,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDockWarn,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginShisuDock,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginDockPay,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginBeydReward,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginLighthouseTalk,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginWeaponLoot,
                                                          (SceneActorCallback)(void (*)(void))Scene_BeginArmorLoot};
/* D_801FE464 */
u8                 g_SceneBeydStats[8] ALIGNED(4)      = {0x32, 0x32, 0x1E, 0x18, 0x00, 0x0C, 0x00, 0x00};
/* D_801FE46C */
ActorMovementCallback g_SceneJumpCallbacks[3] ALIGNED(4) = {(ActorMovementCallback)(void (*)(void))Scene_InitJumpMove,
                                                            (ActorMovementCallback)(void (*)(void))Scene_FlyJumpMove,
                                                            (ActorMovementCallback)(void (*)(void))Scene_LandJumpMove};
/* D_801FE478 */
u8                    g_SceneRhapalaCells[20] ALIGNED(4) = {0x4D, 0x5D, 0x34, 0x01, 0x02, 0x4D, 0x5E, 0x34, 0x01, 0x02,
                                                            0x4D, 0x5D, 0x2E, 0x01, 0x02, 0x4D, 0x74, 0x06, 0x01, 0x02};
s8 (*g_SceneRhapalaHooks[4])(void) ALIGNED(4)            = {
    (s8 (*)(void))(void (*)(void))Scene_CheckFlameChrysm,
    (s8 (*)(void))(void (*)(void))Scene_RhapalaHookIdle,
    (s8 (*)(void))(void (*)(void))Scene_TriggerGenerator,
    (s8 (*)(void))(void (*)(void))Scene_TriggerBeacon,
};

/* D_801FE49C */
Callback g_Scenario06RunHandlers[SCENARIO_06_RUN_HANDLER_COUNT] = {
    Party_LoadRyuMomo, Party_LoadMomo, Party_LoadNinaYoung, Party_LoadNinaMomo,  Party_JoinMomo,
    Party_JoinPeco,    Scene_JoinNina, Party_LoadGarr,      Scene_JoinNinaSlot8, Party_LoadNinaGarr,
};

/* D_801FE4C4 */
Callback g_Scenario06DispatchHandlers[SCENARIO_06_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveRyuGarr, Scene_RemoveRyuMomo,  Scene_RemoveRyuPeco, Scene_RemoveGarr,
    Scene_RemovePeco,    Scene_RemovePecoGarr, Scene_RemoveMomo,    Scene_RemoveMomoPeco,
};
/* D_801FE4E4 */
u8 g_SceneSavedPartySize ALIGNED(4)                                                         = 0x00;
static u8                s_gap_801FE4E8[4]                                                  = {0x00, 0x00, 0x00, 0x00};
/* D_801FE4EC */
u8                       g_SceneSavedBattleOrder[SCENE_SAVED_BATTLE_ORDER_BYTES] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00,
                                                                                               0x00, 0x00, 0x00, 0x00};
