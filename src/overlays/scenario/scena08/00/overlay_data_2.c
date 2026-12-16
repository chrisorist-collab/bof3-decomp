#include "scena08_00.h"

/* D_801FE970 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Scene_ModeIdle,      (Callback)Scene_RunAdultAwakening, (Callback)Scene_EnterDaunaMine,
    (Callback)Scene_RunMineDragon, (Callback)Scene_RunMineWages,      (Callback)Scene_RunMineDeparture,
    (Callback)Scene_OgreRoadRun,   (Callback)Scene_RunMcNeilRest,     (Callback)Scene_RunHouseMemory,
    (Callback)Scene_RunManorVisit, (Callback)Scene_RunSynCity,        (Callback)Scene_RunMikbaFight};
/* D_801FE9A0 */
u8 g_SceneReunionRecords[SCENA08_REUNION_RECORDS_COUNT] ALIGNED(4) = {
    0x61, 0x02, 0x03, 0x03, 0x00, 0x2F, 0x05, 0x20, 0x04, 0x02, 0x00, 0x48, 0x00, 0x03, 0x02, 0x01,
    0x65, 0x04, 0x03, 0x03, 0x00, 0x07, 0x00, 0x0B, 0x04, 0x02, 0x00, 0x40, 0x00, 0x00, 0x01, 0x02};
/* D_801FE9C0 */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    (SceneActorCallback)Scene_BeginMcNeilTalk,
    (SceneActorCallback)Scene_BeginMcNeilRest,
    (SceneActorCallback)Scene_BeginSynCity,
};

/* D_801FE9CC */
PORT(const)
Callback g_Scenario08RunHandlers[SCENARIO_08_RUN_HANDLER_COUNT] = {
    Scene_SetPartyWhelp,
    Scene_SetPartyRyuAdult,
    Party_JoinGarr,
    Party_LoadRyuGarr,
    Scene_SetPartyRyuAdultGarrNinaAdult,
    Party_JoinRyuNinaReiAdult,
    Party_LoadRyuNinaRei,
};

/* D_801FE9E8 */
PORT(const)
Callback g_Scenario08DispatchHandlers[SCENARIO_08_DISPATCH_HANDLER_COUNT] = {
    Party_RemoveGarr,
};
/* D_801FE9EC */
u16 g_SceneRippleWaves[SCENA08_RIPPLE_WAVES_COUNT] ALIGNED(4) = {
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000};
u8                    scena08_00_data[SCENE_RODATA_FILL_BYTES] ALIGNED(4)         = {0x00, 0x00, 0x00, 0x00};
/* D_801FEA70 */
u8 g_SceneSavedFacing ALIGNED(4)                                                  = 0x00;
/* D_801FEA74 */
s32 g_SceneSavedPosX  ALIGNED(4)                                                  = 0;
/* D_801FEA78 */
s32 g_SceneSavedPosY  ALIGNED(4)                                                  = 0;
/* D_801FEA7C */
u8                    g_SceneReunionOrder[SCENA08_REUNION_ORDER_COUNT] ALIGNED(4) = {0x00, 0x00};
