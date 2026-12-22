#include "scena18_00.h"

/* scena18: one source file; the bytes show no boundary inside this image. */

/* func_801F6C04 */
MATCH void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneFrameHandlers, SCENARIO_MODE);
}

/* func_801F6C40 */
MATCH void Scene_SelectFrameHandler1(void) {
    g_ScenarioMode = 1;
}

/* func_801F6C54 */
MATCH void Scene_ModeEnterArea(void) {
    g_ScenarioMode = 2;
}

/* func_801F6C68 */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F6CA4 */
MATCH void Scene_ModeIdle(void) {
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801F6CEC */
MATCH void Scene_ActorIdleSlot0(void) {
}

/* func_801F6CF4 */
MATCH s8 Scene_Scenario18TestArriveTrigger(s32 x, s32 y) {
    return 0;
}

/* func_801F6CFC */
MATCH s8 Scene_Scenario18TestStepTrigger(s32 x, s32 y) {
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SetPartyRyuYoungTeepoRei.inc.c"

/* func_801F6D50 */
MATCH void Scene_DispatchIdle(void) {
}

/* D_801F6D58 */
ScenarioHandlers g_Scenario18Handlers ALIGNED(4) = {
    Scene_RunFrame, Scene_DispatchActor, Scene_Scenario18TestStepTrigger, Scene_Scenario18TestArriveTrigger, NULL,
};

/* D_801F6D6C */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_SelectFrameHandler1, Scene_ModeEnterArea,
                                                            Scene_ModeRun};

/* D_801F6D78 */
PORT(const) Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] ALIGNED(4) = {(Callback)Scene_ModeIdle};
/* D_801F6D7C */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4)  = {
    (SceneActorCallback)Scene_ActorIdleSlot0,
};

/* D_801F6D80 */
PORT(const)
Callback g_Scenario18RunHandlers[SCENARIO_18_RUN_HANDLER_COUNT] = {
    Scene_SetPartyRyuYoungTeepoRei,
};

/* D_801F6D84 */
PORT(const)
Callback g_Scenario18DispatchHandlers[SCENARIO_18_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
