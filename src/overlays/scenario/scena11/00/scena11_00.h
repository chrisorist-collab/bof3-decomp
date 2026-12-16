#ifndef OVERLAY_SCENARIO_SCENA11_00_H
#define OVERLAY_SCENARIO_SCENA11_00_H

/* The scenario/scena11/00 overlay's local declarations. */

#define SCENE_ACTOR_DISPATCH_COUNT 15
#define SCENE_FRAME_HANDLER_COUNT  3
#define SCENE_STATE_HANDLER_COUNT  10
#include "overlays/scenario/scenario.h"
#include "platform/platform.h"

enum {
    SCENA11_ENTITY_TYPE_HANDLERS_COUNT = 3,
    SCENA11_TREE_DROP_MODES_COUNT      = 16,
};

FAKE_ALIAS_DECL(s16 g_AreaCameraAngleY);
/* D_801FAEC0 */
extern PORT(const) Callback g_SceneEntityTypeHandlers[SCENA11_ENTITY_TYPE_HANDLERS_COUNT];
/* D_801FAF24 */

/* D_801FAECC */
extern u8               g_SceneTreeDropModes[SCENA11_TREE_DROP_MODES_COUNT];
extern ScenarioHandlers g_Scenario11Handlers;
FAKE_ALIAS_DECL(u16 g_AreaCameraOffsetZHalf);

void Scene_CafeRun(void);
void Scene_IngredientHuntRun(void);
void Scene_ModeEnterArea(void);
void Scene_ModeIdle(void);
void Scene_ModeIdleSlot7(void);
void Scene_ModeRun(void);
void Scene_ModeStart(void);
void Scene_RunParchShisu(void);
void Scene_ShisuIngredientsRun(void);
void Scene_RunBoatVoyage(void);
void Scene_RunBoatArrival(void);
/* func_801F9184 */
void Scene_RunMarinerVoyage(void);
/* func_801FA3A4 */
void Scene_RunVoyageEnd(void);

s8   Scene_CheckNever(s32 x, s32 y);
s8   Scene_Scenario11TestArriveTrigger(s32 y, s32 unused);
s8   Scene_Scenario11TestCellTrigger(s32 x, s32 y);
void Scene_DispatchActor(Actor* entity);
void Scene_ActorIdleSlot0(void);
void Scene_BeginBoatArrival(void);
void Scene_ShisuIngredientsBegin(void);
void Scene_CafeBegin(void);
void Scene_CheckShisuItems(void);
void Scene_BeginParchShisu(void);
void Scene_BeginIdleWait(void);
void Scene_BeginVoyageTalk(void);
void Scene_BeginVoyageEnd(void);
void Scene_StartHarborEvent(void);
void Scene_StartDeckEvent(void);
void Scene_ResetDeckEvent(void);
void Scene_StartSeaEvent(void);
void Scene_ResumeSeaEvent(void);
void Scene_RetryCafeGame(void);
void Scene_JoinAdultNinaMomo(void);
void Scene_JoinAdultNina(void);
void Scene_JoinMomo(void);
void Scene_JoinAdultNinaMomoSlot3(void);
void Scene_JoinMomoSlot5(void);
void Scene_JoinMomoPeco(void);
void Scene_JoinPeco(void);
void Scene_JoinReiGarr(void);
void Scene_RemoveRei(void);
void Scene_RemoveGarr(void);
void Scene_RemovePeco(void);
void Scene_RemoveMomo(void);
void Scene_RemoveAdultNina(void);

void Scene_JoinMomoWithGarr(void);
/* D_801FAF60 */
extern PORT(const) Callback g_Scenario11RunHandlers[SCENARIO_11_RUN_HANDLER_COUNT];
/* D_801FAF84 */
extern PORT(const) Callback g_Scenario11DispatchHandlers[SCENARIO_11_DISPATCH_HANDLER_COUNT];

#endif
