#include "scena05_00.h"

/* D_801FD644 */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    (SceneActorCallback)(void (*)(void))Scene_ActorIdleSlot0,
    (SceneActorCallback)(void (*)(void))Scene_BeginArenaPan,
    (SceneActorCallback)(void (*)(void))Scene_BeginPlantRest,
    (SceneActorCallback)(void (*)(void))Scene_BeginContestWait,
    (SceneActorCallback)(void (*)(void))Scene_BeginPartnerSwap,
    (SceneActorCallback)(void (*)(void))Scene_ContestFirstFightBegin,
    (SceneActorCallback)(void (*)(void))Scene_EmitaiFightBegin,
    (SceneActorCallback)(void (*)(void))Scene_BeginGarrMatch,
    (SceneActorCallback)(void (*)(void))Scene_PromptPartnerSwap};
/* D_801FD668 */
u8 g_SceneDumpCellTriggers[SCENA05_DUMP_CELL_TRIGGERS_COUNT] ALIGNED(4)          = {0x34, 0x84, 0x10, 0x07, 0x02, 0x34,
                                                                                    0x84, 0x13, 0x07, 0x02, 0x00, 0x00};
s8 (*g_SceneDumpCellHandlers[SCENA05_DUMP_CELL_HANDLERS_COUNT])(void) ALIGNED(4) = {
    (s8 (*)(void))(void (*)(void))Scene_PullDumpLever,
    (s8 (*)(void))(void (*)(void))Scene_OpenDumpGate,
};

/* D_801FD67C */
PORT(const)
Callback g_Scenario05RunHandlers[SCENARIO_05_RUN_HANDLER_COUNT] = {
    Scene_JoinMomoNinaPeco, Party_JoinNinaYoung, Party_JoinMomo, Party_JoinPeco, Party_JoinRyuYoung,   Party_LoadMomo,
    Scene_JoinNinaYoung,    Party_LoadPeco,      Party_JoinGarr, Scene_JoinNina, Scene_JoinNinaSlot10,
};

/* D_801FD6A8 */
PORT(const)
Callback g_Scenario05DispatchHandlers[SCENARIO_05_DISPATCH_HANDLER_COUNT] = {
    Scene_RemoveMomoNina, Scene_RemoveNina, Scene_RemoveMomo, Scene_RemovePeco, Scene_RemoveRyuYoung,
};
static u8 s_gap_801FD6BC[SCENA05_GAP_BYTES] ALIGNED(4) = {0};

/* Contest battle HP/AP state persisted across rematches with Claw, Cawer, Patrio, and the Dodai pillars. */
/* D_801FD6FC */
ContestSavedStats g_SceneContestSavedStats = {0};
