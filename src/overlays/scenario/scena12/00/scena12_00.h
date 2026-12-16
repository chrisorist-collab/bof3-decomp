#ifndef OVERLAY_SCENARIO_SCENA12_00_H
#define OVERLAY_SCENARIO_SCENA12_00_H

/* The scenario/scena12/00 overlay's local declarations. */

#define SCENE_ACTOR_DISPATCH_COUNT     15
#define SCENE_ACTOR_MODE_HANDLER_COUNT 3
#define SCENE_ACTOR_STEP_HANDLER_COUNT 3
#define SCENE_ENTITY_DISPATCH_COUNT    3
#define SCENE_FRAME_HANDLER_COUNT      3
#define SCENE_STATE_HANDLER_COUNT      10
#include "overlays/scenario/scenario.h"
#include "platform/platform.h"

enum {
    SCENA12_COUNTER_STEP_HANDLERS_COUNT = 2,
    SCENA12_TRIGGER_HANDLERS_COUNT      = 4,
    SCENA12_COUNTER_FORMAT_BYTES        = 8,
    SCENA12_TRIGGER_CELLS_COUNT         = 20,
};

FAKE_ALIAS_DECL(u8 g_ScriptVar1);
FAKE_ALIAS_DECL(u8 g_ScriptVar2);
FAKE_ALIAS_DECL(u8 g_ScriptVar3);
/* D_80147B28 declared in sys/actor.h. */

/* D_801FD178 */
/* D_801FD190 */
extern PORT(const) Callback g_SceneCounterStepHandlers[SCENA12_COUNTER_STEP_HANDLERS_COUNT];
/* D_801FD1EC */

/* D_801F6C04 */
extern const char g_SceneCounterFormat[SCENA12_COUNTER_FORMAT_BYTES];

void Menu_DrawHeaderBar(s32 x, s32 y, s32 width, s32 height, u8 window_style);

/* D_801FD228 */
extern u8 g_SceneTriggerCells[SCENA12_TRIGGER_CELLS_COUNT];
/* D_801FD23C */
extern s8 (*g_SceneTriggerHandlers[SCENA12_TRIGGER_HANDLERS_COUNT])(void);
/* D_801FD288 */
extern u16 g_SceneBoostCounter;

void                    Scene_ClearActor(void);
void                    Scene_DispatchActor(Actor* entity);
void                    Scene_ModeIdle(void);
void                    Scene_ModeIdleSlot3(void);
void                    Scene_ModeRun(void);
void                    Scene_RunFrame(void);
extern ScenarioHandlers g_Scenario12Handlers;
s8                      Scene_Scenario12TestArriveTrigger(s32 y, s32 unused);
s8                      Scene_Scenario12TestCellTrigger(s32 x, s32 y);
s8                      Scene_Scenario12TestStepTrigger(s32 x, s32 y);
/* func_801F7F64 */
void                    Scene_ModeStart(void);
/* func_801F7BEC */
void                    Scene_BeamStart(void);
/* func_801F7C24 */
void                    Scene_BeamUpdate(void);
/* func_801F7F78 */
void                    Scene_ModeEnterArea(void);
/* func_801F88B0 */
void                    Scene_RunShipTalk(void);
/* func_801F894C */
void                    Scene_RunBeachPrompt(void);
/* func_801F8A04 */
void                    Scene_RunShipBoarding(void);
/* func_801F9680 */
void                    Scene_RunBoostGame(void);
/* func_801F9F0C */
void                    Scene_RunShipLaunch(void);
/* func_801FA7DC */
void                    Scene_RunShipDeck(void);
/* func_801FAE04 */
void                    Scene_RunShipCabins(void);
/* func_801FB864 */
void                    Scene_RunAmmonite(void);

void Scene_BoostCounterRun(void);
void Scene_RunActorStep(void);
void Scene_RunCounterStep(void);
void Scene_StartScript(void);
void Scene_StartBoostScript(void);
void Scene_StepCounter(void);
void Scene_StepBoostCounter(void);
/* func_801F71FC */
void Scene_BoostCounterInit(void);

void Scene_ActorIdleSlot0(void);
void Scene_ActorIdleSlot1(void);
void Scene_ActorIdleSlot2(void);
void Scene_ActorIdleSlot3(void);
void Scene_ActorIdleSlot4(void);
void Scene_ActorIdleSlot5(void);
void Scene_BeginShipEvent(void);
void Scene_ActorIdleSlot7(void);
void Scene_ActorIdleSlot8(void);
void Scene_BeginShipBoarding(void);
void Scene_CheckBoostCount(void);
void Scene_ShowBoostCounter(void);
void Scene_BeginCabinRest(void);
void Scene_BeginCabinTalk(void);
void Scene_BeginShipTalk(void);
s32  Scene_CheckBoostConsole(void);
s32  Scene_ToggleShipSwitch(void);
void Scene_JoinAdultNinaMomo(void);
void Scene_JoinAdultNina(void);
void Scene_JoinMomo(void);
void Scene_JoinAdultNinaMomoSlot3(void);
void Scene_JoinMomoSlot5(void);
void Scene_JoinMomoPeco(void);
void Scene_JoinPeco(void);
void Scene_JoinReiGarr(void);
void Party_JoinGarrMomo(void);
void Scene_RemoveRei(void);
void Scene_RemoveGarr(void);
void Scene_RemovePeco(void);
void Scene_RemoveMomo(void);
void Scene_RemoveAdultNina(void);

void Scene_JoinMomoWithGarr(void);
/* D_801FD24C */
extern PORT(const) Callback g_Scenario12RunHandlers[SCENARIO_12_RUN_HANDLER_COUNT];
/* D_801FD274 */
extern PORT(const) Callback g_Scenario12DispatchHandlers[SCENARIO_12_DISPATCH_HANDLER_COUNT];

#endif
