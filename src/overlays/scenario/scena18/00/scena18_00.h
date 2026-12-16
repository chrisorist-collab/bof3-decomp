#ifndef OVERLAY_SCENARIO_SCENA18_00_H
#define OVERLAY_SCENARIO_SCENA18_00_H

/* The scenario/scena18/00 overlay's local declarations. Only this image
 * includes the file. */

#define SCENE_ACTOR_DISPATCH_COUNT 1
#define SCENE_FRAME_HANDLER_COUNT  3
#define SCENE_STATE_HANDLER_COUNT  1
#include "overlays/scenario/scenario.h"

/* D_801F6D6C */

/* D_801F6D7C */

void Scene_ModeEnterArea(void);
void Scene_ModeRun(void);
void Scene_SelectFrameHandler1(void);

void Scene_RunFrame(void);
void Scene_DispatchActor(Actor* entity);
s8   Scene_Scenario18TestStepTrigger(s32 x, s32 y);
s8   Scene_Scenario18TestArriveTrigger(s32 x, s32 y);
void Scene_ModeIdle(void);
void Scene_ActorIdleSlot0(void);
void Scene_SetPartyRyuYoungTeepoRei(void);
void Scene_DispatchIdle(void);

extern ScenarioHandlers g_Scenario18Handlers;

/* D_801F6D80 */
extern PORT(const) Callback g_Scenario18RunHandlers[SCENARIO_18_RUN_HANDLER_COUNT];
/* D_801F6D84 */
extern PORT(const) Callback g_Scenario18DispatchHandlers[SCENARIO_18_DISPATCH_HANDLER_COUNT];

#endif
