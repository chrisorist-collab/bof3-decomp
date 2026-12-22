#include "scena19_00.h"

/* scena19: one source file; the bytes show no boundary inside this image. */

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
MATCH void Scene_DebugSpawnActor(void) {
    SpawnedActor* slot;
    s32           index;

    if (g_PadStates[0].pressed & PADR1) {
        index = Actor_FindFreeSpawned();
        if (index != GAME_NONE) {
            slot               = &g_SpawnedActors[index];
            slot->header.flags = ACTOR_FLAG_IN_USE;
            slot->type         = 0x2F;
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

/* func_801F6D50 */
MATCH void Scene_ActorIdleSlot0(void) {
}

/* func_801F6D58 */
MATCH s8 Scene_Scenario19TestArriveTrigger(s32 x, s32 y) {
    return 0;
}

/* func_801F6D60 */
MATCH s8 Scene_Scenario19TestStepTrigger(s32 x, s32 y) {
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SetPartyRyuYoungTeepoRei.inc.c"

/* func_801F6DB4 */
MATCH void Scene_DispatchIdle(void) {
}

/* D_801F6DBC */
ScenarioHandlers g_Scenario19Handlers ALIGNED(4) = {
    Scene_RunFrame, Scene_DispatchActor, Scene_Scenario19TestStepTrigger, Scene_Scenario19TestArriveTrigger, NULL,
};

/* D_801F6DD0 */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_SelectFrameHandler1, Scene_ModeEnterArea,
                                                            Scene_ModeRun};

/* D_801F6DDC */
PORT(const) Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] ALIGNED(4) = {(Callback)Scene_DebugSpawnActor};
/* D_801F6DE0 */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4)  = {
    (SceneActorCallback)Scene_ActorIdleSlot0,
};

/* D_801F6DE4 */
PORT(const)
Callback g_Scenario19RunHandlers[SCENARIO_19_RUN_HANDLER_COUNT] = {
    Scene_SetPartyRyuYoungTeepoRei,
};

/* D_801F6DE8 */
PORT(const)
Callback g_Scenario19DispatchHandlers[SCENARIO_19_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
