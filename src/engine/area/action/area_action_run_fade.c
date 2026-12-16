/* The alternate action steps and rolls. */
#include "engine/game/00/game_00.h"

/* func_801AD69C */
MATCH void AreaAction_ClearPending(void) {
    Actor* work;

    work = (Actor*)GAME_WORK_AREA_PTR;
    work->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
}

/* func_801AD6BC */
MATCH void AreaAction_UpdateFadeSteps(void) {
    Actor*                     actor;
    AreaActionFadeStepHandlers table;

    actor = SELF(Actor);
    table = g_AreaActionFadeStepHandlers;
    table.steps[actor->vars[1]]();
}
