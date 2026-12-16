#ifndef OVERLAY_SCENARIO_SCENA01_00_H
#define OVERLAY_SCENARIO_SCENA01_00_H

/* The scenario/scena01/00 overlay's local declarations. Only this image
 * includes the file. */

#define SCENE_FRAME_HANDLER_COUNT 3
#define SCENE_STATE_HANDLER_COUNT 24
#include "overlays/scenario/scenario.h"

enum {
    SCENA01_WOODS_CELL_HANDLERS_COUNT  = 2,
    SCENA01_MODE_TASKS_COUNT           = 5,
    SCENA01_PARTY_SEED_IDS_COUNT       = 8,
    SCENA01_WOODS_CELL_TRIGGERS_COUNT  = 12,
    SCENA01_CHEST_ALIAS_BYTES          = 16,
    SCENA01_FLAG_ALIAS_BYTES           = 16,
    SCENA01_WOODS_ACTOR_HANDLERS_COUNT = 18,
    SCENA01_CAMERA_WORK_BYTES          = 48,
};

FAKE_ALIAS_DECL(u8 g_Scenario1Flags[SCENA01_FLAG_ALIAS_BYTES]);
FAKE_ALIAS_DECL(u8 g_ChestFlags[SCENA01_CHEST_ALIAS_BYTES]);

FAKE_ALIAS_DECL(u8 g_ScenarioFlags);

/* g_SceneModeTasks */
/* D_801FE26C */
extern Callback           g_SceneModeTasks[SCENA01_MODE_TASKS_COUNT];
/* D_801FE280 */
extern u8                 g_ScenePartySeedIds[SCENA01_PARTY_SEED_IDS_COUNT];
/* D_801FE308 */
extern SceneActorCallback g_SceneWoodsActorHandlers[SCENA01_WOODS_ACTOR_HANDLERS_COUNT];

/* D_801FE350 */
extern u8 g_SceneWoodsCellTriggers[SCENA01_WOODS_CELL_TRIGGERS_COUNT];
extern s8 (*g_SceneWoodsCellHandlers[SCENA01_WOODS_CELL_HANDLERS_COUNT])(void);

/* func_801F7AE4 */
void Area_AddSpark(void);

/* func_801FD28C */
void Scene_SeedLeadActor(s32 script_id);

void Scene_ModeRun(void);

void Scene_InitDragonBeam(void);
void Scene_BrightenDragonBeam(void);
void Scene_HoldDragonBeam(void);
void Scene_FadeDragonBeam(void);
void Scene_ClearDragonBeam(void);
void Scene_EnterCedarWoods(void);
void Scene_DispatchWoodsActor(Actor* record);
s8   Scene_StartPositionEvent(s32 x, s32 y);
s8   Scene_CheckNever(s32 x, s32 y);
s8   Scene_CheckWoodsCell(s32 x, s32 y);
void Scene_ModeIdle(void);
void Scene_RunWoodsArrival(void);
void Scene_RunWakingCabin(void);
void Scene_RunYraallAmbush(void);
void Scene_ModeIdleSlot4(void);
void Scene_BunyanPlateRun(void);
void Scene_RunBunyanRaid(void);
void Scene_ModeIdleSlot7(void);
void Scene_RooftopConfrontationRun(void);
void Scene_RunNueHunt(void);
void Scene_RunNueExit(void);
void Scene_RunMcneilArrival(void);
void Scene_RunCabinMorning(void);
void Scene_McneilRun(void);
void Scene_RunManorDeparture(void);
void Scene_RunFarmRest(void);
void Scene_ModeIdleSlot16(void);
void Scene_RunHouseRest(void);
void Scene_RunCubsScene(void);
void Scene_ModeIdleSlot19(void);
void Scene_ShowHouseWarning(void);
void Scene_ShowBunyanWarning(void);
void Scene_ShowWoodsWarning(void);
void Scene_RunCabinRest(void);
void Scene_ActorIdleSlot0(void);
void Scene_BeginCubsScene(void);
void Scene_BeginCabinRest(void);
void Scene_BeginNightRest(void);
void Scene_BeginCabinShop(void);
void Scene_BeginHouseShop(void);
void Scene_StartMcneilTalk(Actor* actor);
void Scene_PromptMcneilTalk(Actor* actor);
void Scene_StartGuardTalk(Actor* actor);
void Scene_ResumeGuardTalk(Actor* actor);
void Scene_SelectConfirmChoice(void);
void Scene_SelectSecondChoice(void);
void Scene_SelectThirdChoice(void);
void Scene_SelectFourthChoice(void);
void Scene_EnterInnerCave(void);
void Scene_BeginHouseRest(void);
void Scene_BeginShopRest(void);
void Scene_DepartToFarm(void);
s32  Scene_BunyanPlateBegin(void);
void Scene_InitOpeningParty(void);
void Scene_SetPartyRyuTeepoRei(void);
void Party_JoinRei(void);
void Scene_RemoveRei(void);

void                    Scene_RunFrame(void);
extern ScenarioHandlers g_Scenario01Handlers;

/* D_801FE364 */
extern PORT(const) Callback g_Scenario01RunHandlers[SCENARIO_01_RUN_HANDLER_COUNT];
/* D_801FE370 */
extern PORT(const) Callback g_Scenario01DispatchHandlers[SCENARIO_01_DISPATCH_HANDLER_COUNT];

u8 Area_StepSparks(void);

#endif
