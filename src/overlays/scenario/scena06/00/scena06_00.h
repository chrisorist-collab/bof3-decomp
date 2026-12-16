#ifndef OVERLAY_SCENARIO_SCENA06_00_H
#define OVERLAY_SCENARIO_SCENA06_00_H

/* The scenario/scena06/00 overlay's local declarations. Only this image
 * includes the file. */

#define SCENE_ACTOR_DISPATCH_COUNT 14
#define SCENE_STATE_HANDLER_COUNT  18
#include "overlays/scenario/scenario.h"
#include "engine/slus/slus.h"
#include "platform/platform.h"

enum {
    SCENA06_JUMP_CALLBACKS_COUNT       = 3,
    SCENA06_RHAPALA_MODES_COUNT        = 3,
    SCENA06_RHAPALA_HOOKS_COUNT        = 4,
    SCENA06_BEYD_STATS_COUNT           = 8,
    SCENA06_PARTY_SLOT_SELECTION_COUNT = 8,
    SCENA06_RHAPALA_CELLS_COUNT        = 20,
};

/* func_801FD29C */
void Scene_InitBeydStats(void);

/* D_801FE3BC */
extern u8                    g_PartySlotSelection[SCENA06_PARTY_SLOT_SELECTION_COUNT];
extern ScenarioHandlers      g_Scenario06Handlers;
/* D_801FE3D8 */
extern Callback              g_SceneRhapalaModes[SCENA06_RHAPALA_MODES_COUNT];
/* D_801FE42C */
/* D_801FE464 */
extern u8                    g_SceneBeydStats[SCENA06_BEYD_STATS_COUNT];
/* D_801FE46C */
extern ActorMovementCallback g_SceneJumpCallbacks[SCENA06_JUMP_CALLBACKS_COUNT];

/* D_801FE478 */
extern u8 g_SceneRhapalaCells[SCENA06_RHAPALA_CELLS_COUNT];
extern s8 (*g_SceneRhapalaHooks[SCENA06_RHAPALA_HOOKS_COUNT])(void);
/* D_801FE4E4 */
/* D_801FE4EC */

/* func_801FCB80 */
void Scene_SeedRhapalaActor(s32 script_id);
/* func_801FCD38 */
void Scene_SyncRhapalaParty(void);

void Scene_RunLighthouseBoss(void);
void Scene_RunBeaconLight(void);
void Scene_RunBeydSparring(void);
void Scene_RunZigDuel(void);
void Scene_RunBeydReward(void);
void Scene_BeydTrainingRun(void);
void Scene_RunFlameChrysm(void);
void Scene_RunMaekyssGorge(void);
void Scene_RunGenerator(void);
void Scene_ModeIdle(void);
void Scene_RunBeydGearLoot(void);
void Scene_RunCheckpoint(void);
void Scene_WyndiaCastleRun(void);

void Scene_RunFrame(void);
void Scene_DispatchActor(Actor* entity);
s8   Scene_CheckRhapalaStep(s32 x, s32 y);
s8   Scene_CheckNever(s32 x, s32 y);
s8   Scene_CheckRhapalaCell(s32 x, s32 y);
void Scene_InitRhapalaChapter(void);
void Scene_ModeEnterArea(void);
void Scene_ActorIdleSlot0(void);
void Scene_WyndiaCastleBegin(void);
void Scene_BeginWyndiaCourt(void);
void Scene_BeginCourtWalk(void);
void Scene_BeginCourtLook(void);
void Scene_MarkDockVisited(void);
void Scene_BeginDockArrival(void);
void Scene_BeginDockWarn(void);
void Scene_BeginShisuDock(void);
void Scene_BeginDockPay(void);
void Scene_BeginBeydReward(void);
void Scene_BeginLighthouseTalk(void);
void Scene_BeginWeaponLoot(void);
void Scene_BeginArmorLoot(void);
s8   Scene_InitJumpMove(Actor* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags);
s8   Scene_FlyJumpMove(Actor* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags);
s8   Scene_LandJumpMove(s32 entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script, u8 flags);
s32  Scene_CheckFlameChrysm(void);
void Scene_RhapalaHookIdle(void);
s32  Scene_TriggerGenerator(void);
s32  Scene_TriggerBeacon(void);
void Party_LoadRyuMomo(void);
void Party_LoadMomo(void);
void Party_LoadNinaYoung(void);
void Party_LoadNinaMomo(void);
void Party_JoinMomo(void);
void Party_JoinPeco(void);
void Scene_JoinNina(void);
void Party_LoadGarr(void);
void Scene_JoinNinaSlot8(void);
void Party_LoadNinaGarr(void);
void Scene_RemoveRyuGarr(void);
void Scene_RemoveRyuMomo(void);
void Scene_RemoveRyuPeco(void);
void Scene_RemoveGarr(void);
void Scene_RemovePeco(void);
void Scene_RemovePecoGarr(void);
void Scene_RemoveMomo(void);
void Scene_RemoveMomoPeco(void);

void Scene_ModeRun(void);

/* D_801FE49C */
extern PORT(const) Callback g_Scenario06RunHandlers[SCENARIO_06_RUN_HANDLER_COUNT];
/* D_801FE4C4 */
extern PORT(const) Callback g_Scenario06DispatchHandlers[SCENARIO_06_DISPATCH_HANDLER_COUNT];

#endif
