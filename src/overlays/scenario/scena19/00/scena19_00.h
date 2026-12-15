#ifndef OVERLAY_SCENARIO_SCENA19_00_H
#define OVERLAY_SCENARIO_SCENA19_00_H

/* The scenario/scena19/00 overlay's local declarations. Only this image
 * includes the file. */

#include "overlays/scenario/scenario.h"

/* D_801F6DD0 */
extern Callback g_SceneFrameHandlers[];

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
void Scene_ModeIdle_801F6D50(void);
void Scene_SetPartyRyuYoungTeepoRei(void);
void Scene_ModeIdle_801F6DB4(void);

extern ScenarioHandlers g_Scenario19Handlers;

/* D_801F6DE4 */
extern Callback g_Scenario19RunHandlers[];
/* D_801F6DE8 */
extern Callback g_Scenario19DispatchHandlers[];

#endif
