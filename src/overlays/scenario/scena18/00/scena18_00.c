/* scena18: one source file; the bytes show no boundary inside this image. */
#include "scena18_00.h"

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

/* D_801F6D6C */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_SelectFrameHandler1, Scene_ModeEnterArea,
                                                            Scene_ModeRun};
