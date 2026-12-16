#ifndef OVERLAY_SCENARIO_SCENA09_00_H
#define OVERLAY_SCENARIO_SCENA09_00_H

/* The scenario/scena09/00 overlay's local declarations. */

#define SCENE_ACTOR_DISPATCH_COUNT  16
#define SCENE_ENTITY_DISPATCH_COUNT 2
#define SCENE_FRAME_HANDLER_COUNT   3
#define SCENE_STATE_HANDLER_COUNT   17
#include "overlays/scenario/scenario.h"

enum {
    SCENA09_SPARK_OFFSETS_COUNT    = 8,
    SCENA09_TRIGGER_HANDLERS_COUNT = 14,
    SCENA09_TRIGGER_CELLS_COUNT    = 72,
};

FAKE_ALIAS_DECL(u8 g_StashedPartyIds[PARTY_SLOT_COUNT]);
/* D_801FE384 */

/* D_801FE38C */
extern TriangleOffset g_SceneSparkOffsets[SCENA09_SPARK_OFFSETS_COUNT];
/* D_801FE430 */
extern u8             g_SceneShakeOffsets[SCENE_SHAKE_OFFSET_COUNT];

#define SCENE_SPARK_COUNT 32

/* One pool of sparks; the work memory at AREA_WORK + 0x800 holds two, picked by the actor's vars[3]. */
typedef SparkParticle SceneSparkPool[SCENE_SPARK_COUNT];

#define SCENE_SPARK_POOLS ((SceneSparkPool*)(AREA_WORK_AS(u8) + 0x800))

/* D_801FE434 */

/* D_801FE474 */
extern u8 g_SceneTriggerCells[SCENA09_TRIGGER_CELLS_COUNT];
/* D_801FE4BC */
extern s8 (*g_SceneTriggerHandlers[SCENA09_TRIGGER_HANDLERS_COUNT])(void);
/* D_801FE554 */
extern u8 g_SceneCameraActorSlot;

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
/* func_801F790C */
void Scene_ModeStart(void);

void Scene_SparkInit(void);
void Scene_SparkUpdate(void);
void Scene_DispatchActor(Actor* entity);
s8   Scene_Scenario9TestStepTrigger(s32 x, s32 y);
s8   Scene_CheckNever(s32 x, s32 y);
s8   Scene_Scenario9TestCellTrigger(s32 x, s32 y);
void Scene_ModeIdle(void);
void Scene_RunEygnockRoad(void);
void Scene_RunPlantArrival(void);
void Scene_RunYggdrasilMeet(void);
void Scene_RunPlantSwitches(void);
void Scene_RunPlantTalk(void);
void Scene_RunFactoryConsoles(void);
void Scene_RunFactoryRooms(void);
void Scene_RunFactorySlug(void);
void Scene_RunFactoryBoss(void);
void Scene_RunCastleTalk(void);
void Scene_RunAngelTower(void);
void Scene_ModeIdleSlot14(void);
void Scene_ModeIdleSlot15(void);
void Scene_RunPlantCamp(void);
void Scene_RunWyndiaEscape(void);
void Scene_RunRhapalaGate(void);
void Scene_ActorIdleSlot0(void);
void Scene_BeginPlantTalk(void);
void Scene_BeginPlantPrompt(void);
void Scene_BeginPlantSwitch(void);
void Scene_BeginCastleTalk(void);
void Scene_SkipCastleTalk(void);
void Scene_ClearTriggerActor(void);
void Scene_UnlockSecondConsole(void);
void Scene_BeginFactoryRest(void);
void Scene_UnlockThirdConsole(void);
void Scene_MarkFactoryEvent(void);
void Scene_UnlockFourthConsole(void);
void Scene_ActorIdleSlot12(void);
void Scene_BeginWyndiaIntro(void);
void Scene_BeginCastleArrival(void);
void Scene_BeginCastleMeeting(void);
s32  Scene_CheckFirstConsole(void);
s32  Scene_CheckSecondConsole(void);
s32  Scene_CheckThirdConsole(void);
s32  Scene_CheckFourthConsole(void);
s32  Scene_CheckUpperDoor(void);
s32  Scene_CheckLowerDoor(void);
s32  Scene_ReadFirstTerminal(void);
s32  Scene_ReadSecondTerminal(void);
s32  Scene_ReadThirdTerminal(void);
s32  Scene_ReadFourthTerminal(void);
s32  Scene_ReadFifthTerminal(void);
s32  Scene_TogglePowerSwitch(void);
s32  Scene_CheckFactoryExit(void);
s32  Scene_CheckReiLock(void);
void Scene_JoinAdultNinaWithGarr(void);
void Scene_JoinGarrWithAdultNina(void);
void Scene_JoinAdultNinaMomo(void);
void Scene_JoinMomo(void);
void Scene_JoinAdultNina(void);
void Party_JoinPeco(void);
void Scene_JoinMomoPeco(void);
void Scene_JoinPeco(void);
void Scene_JoinMomoWithPeco(void);
void Scene_RebuildRyuGarrParty(void);
void Scene_JoinAdultNinaWithRei(void);
void Scene_JoinReiAdultNina(void);
void Scene_JoinReiWithAdultNina(void);
void Scene_JoinRyuAdult(void);
void Scene_RemoveRei(void);
void Scene_RemoveReiGarr(void);
void Scene_RemoveGarr(void);
void Scene_RemoveGarrAdultNina(void);
void Scene_RemoveReiAdultNina(void);
void Scene_RemoveAdultNina(void);
void Scene_StashPartyExceptRyuAdult(void);
void Scene_RemoveMomo(void);
void Scene_RemovePeco(void);
void Scene_RemoveRyuAdult(void);

void                    Scene_RunFrame(void);
extern ScenarioHandlers g_Scenario09Handlers;
/* D_801FE4F4 */
extern PORT(const) Callback g_Scenario09RunHandlers[SCENARIO_09_RUN_HANDLER_COUNT];
/* D_801FE52C */
extern PORT(const) Callback g_Scenario09DispatchHandlers[SCENARIO_09_DISPATCH_HANDLER_COUNT];

#endif
