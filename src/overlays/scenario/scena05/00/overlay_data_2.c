#include "scena05_00.h"

/* D_801FD644 */
SceneActorCallback g_SceneActorDispatch[9] ALIGNED(4) = {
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
u8 g_SceneDumpCellTriggers[12] ALIGNED(4) = {0x34, 0x84, 0x10, 0x07, 0x02, 0x34, 0x84, 0x13, 0x07, 0x02, 0x00, 0x00};
s8 (*g_SceneDumpCellHandlers[2])(void) ALIGNED(4) = {
    (s8 (*)(void))(void (*)(void))Scene_PullDumpLever,
    (s8 (*)(void))(void (*)(void))Scene_OpenDumpGate,
};

/* D_801FD67C */
Callback g_Scenario05RunHandlers[11] = {
    Scene_JoinMomoNinaPeco, Party_JoinNinaYoung, Party_JoinMomo, Party_JoinPeco, Party_JoinRyuYoung,   Party_LoadMomo,
    Scene_JoinNinaYoung,    Party_LoadPeco,      Party_JoinGarr, Scene_JoinNina, Scene_JoinNinaSlot10,
};

/* D_801FD6A8 */
Callback g_Scenario05DispatchHandlers[5] = {
    Scene_RemoveMomoNina, Scene_RemoveNina, Scene_RemoveMomo, Scene_RemovePeco, Scene_RemoveRyuYoung,
};
u8 D_801FD6BC[72] ALIGNED(4) = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
