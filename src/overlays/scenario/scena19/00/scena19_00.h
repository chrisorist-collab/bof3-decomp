#ifndef OVERLAY_SCENARIO_SCENA19_00_H
#define OVERLAY_SCENARIO_SCENA19_00_H

/* The scenario/scena19/00 overlay's local declarations. Only this image
 * includes the file. */

#define SCENE_ACTOR_DISPATCH_COUNT 1
#define SCENE_FRAME_HANDLER_COUNT  3
#define SCENE_STATE_HANDLER_COUNT  1
#include "overlays/scenario/scenario.h"

/* D_801F6DD0 */

/* D_801F6DE0 */

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
void Scene_SelectFrameHandler1(void);

void Scene_RunFrame(void);
void Scene_DispatchActor(Actor* entity);
s8   Scene_Scenario19TestStepTrigger(s32 x, s32 y);
s8   Scene_Scenario19TestArriveTrigger(s32 x, s32 y);
/* func_801F6CA4 */
void Scene_DebugSpawnActor(void);
void Scene_ActorIdleSlot0(void);
void Scene_SetPartyRyuYoungTeepoRei(void);
void Scene_DispatchIdle(void);

extern ScenarioHandlers g_Scenario19Handlers;

/* D_801F6DE4 */
extern PORT(const) Callback g_Scenario19RunHandlers[SCENARIO_19_RUN_HANDLER_COUNT];
/* D_801F6DE8 */
extern PORT(const) Callback g_Scenario19DispatchHandlers[SCENARIO_19_DISPATCH_HANDLER_COUNT];

#endif
