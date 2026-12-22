/* The area action runner: steps, rolls, finds, reactions and waits. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

#define AREA_ACTION_HANDLER_COUNT 2

static void AreaAction_React(void);

/* func_801AD0EC */
MATCH void AreaAction_ShowSmallZenny(void) {
    s32 ui_mode;

    ui_mode = GAME_REQUEST_MESSAGE;
    if (!(Seam_ActorSlotValid(SELF(Actor)->param.actor_slot, ACTOR_SLOT_COUNT) &&
          ACTOR_IN_USE(g_SpawnedActors[SELF(Actor)->param.actor_slot]))) {
        TEXT_Format(&g_TextVariables[0], g_AreaActionFindFormat, 2);
        UI_MessageRequest(MSG_SYSTEM_FOUND_ZENNY);
        g_SysThreads[0].tail.game_entry.request = ui_mode;
        SELF(Actor)->vars[1]                    = AREA_ACTION_STEP_MESSAGE;
    }
}

/* func_801AD184 */
MATCH void AreaAction_ShowLargeZenny(void) {
    if (!(Seam_ActorSlotValid(SELF(Actor)->param.actor_slot, ACTOR_SLOT_COUNT) &&
          ACTOR_IN_USE(g_SpawnedActors[SELF(Actor)->param.actor_slot]))) {
        TEXT_Format(&g_TextVariables[0], g_AreaActionFindFormat, 5);
        UI_MessageRequest(MSG_SYSTEM_FOUND_ZENNY);
        g_SysThreads[0].tail.game_entry.request = GAME_REQUEST_MESSAGE;
        SELF(Actor)->vars[1]                    = AREA_ACTION_STEP_MESSAGE;
    }
}

/* func_801AD218 */
MATCH void AreaAction_End(void) {
    Actor*          work;
    volatile Actor* area;

    work = SELF(Actor);
    if (Seam_ActorSlotValid(work->param.actor_slot, ACTOR_SLOT_COUNT) &&
        ACTOR_IN_USE(g_SpawnedActors[work->param.actor_slot])) {
        return;
    }
    if ((work->option_flags & ACTOR_OPT_ROUTE_LOCKED) == 0) {
        Script_DispatchSelector(work->direction);
    }
    area = GAME_WORK_AREA_PTR;
    area->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
    g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
    area          = SELF(Actor);
    area->vars[1] = 0;
}

/* func_801AD2CC */
MATCH void AreaAction_WaitMessage(void) {
    Actor* work;

    if (g_SysThreads[0].tail.game_entry.request != GAME_REQUEST_MESSAGE) {
        work = SELF(Actor);
        if (!(work->option_flags & ACTOR_OPT_ROUTE_LOCKED)) {
            Script_DispatchSelector(work->direction);
        }
        g_CurrentActor->interaction_flags = (g_CurrentActor->interaction_flags & ~ACTOR_INTERACTION_PENDING);
        g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
        SELF(Actor)->vars[1] = 0;
    }
}

/* func_801AD35C */
MATCH void AreaAction_UpdateReact(void) {
    Actor*   actor                               = SELF(Actor);
    Callback handlers[AREA_ACTION_HANDLER_COUNT] = {AreaAction_React, AreaAction_End};

    handlers[actor->vars[1]]();
}

/* func_801AD3B4 */
MATCH static void AreaAction_React(void) {
    u32 choice;

    choice = RANDOM_MASK(0xF);
    if ((SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_LOCKED) == 0) {
        Script_DispatchSelector(((g_Game.members[0].facing ^ 0x4) & 0x7));
    }
    Actor_SpawnSceneActor(choice >= 7 ? 2 : 3);
    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
    SELF(Actor)->vars[1] = 1;
}

/* func_801AD44C */
MATCH void AreaAction_None(void) {
    Actor* work;

    work = (Actor*)GAME_WORK_AREA_PTR;
    work->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
}

/* func_801AD46C */
MATCH void AreaAction_UpdateAltSteps(void) {
    Actor*                 actor;
    AreaActionStepHandlers table;

    actor = SELF(Actor);
    table = g_AreaActionAltStepHandlers;
    table.steps[actor->vars[1]]();
}
