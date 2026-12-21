/* The area action runner: steps, rolls, finds, reactions and waits. */
#include "engine/game/00/game_00.h"

PORT_HELPER static inline int AreaAction_HasScripts(void) {
    AreaLoad* area = (AreaLoad*)g_AreaLoads[g_GameArea.area_id];

    return area != NULL && area->area_scripts != NULL;
}

/* func_801ACE10 */
MATCH void AreaAction_Run(s32 step_index) {
    volatile Actor*    work;
    s32                index;
    AreaActionCallback handler;

    work  = GAME_WORK_AREA_PTR;
    index = work->action_index & 0x7F;
    if (index != 127) {
        PORT(if (!AreaAction_HasScripts()) return;)
        handler = ((AreaActionCallback*)((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->area_scripts)[index];
    } else {
        handler = g_AreaActions[(s16)step_index];
    }
    PORT(if (handler != NULL))
    handler(step_index, index);
}

/* func_801ACE9C */
MATCH s32 Area_GetSceneActorDefId(s32 index) {
    return g_SceneActorDefs[(u16)index].id;
}

/* func_801ACEBC */
MATCH void AreaAction_UpdateSteps(void) {
    Actor*                 actor;
    AreaActionStepHandlers table;

    actor = SELF(Actor);
    table = g_AreaActionStepHandlers;
    table.steps[actor->vars[1]]();
}
