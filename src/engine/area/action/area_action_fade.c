/* The fade action steps, the find display and the fade. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* func_801AD90C */
MATCH void AreaAction_ShowFind(void) {
    u8     message_id;
    Actor* spad;

    spad = SELF(Actor);
    if (!(Seam_ActorSlotValid(spad->param.actor_slot, ACTOR_SLOT_COUNT) &&
          ACTOR_IN_USE(g_SpawnedActors[spad->param.actor_slot]))) {
        message_id = g_FindZenny[spad->vars[1]];
        if (message_id != 0) {
            TEXT_Format(&g_TextVariables[0], g_AreaActionFindFormat, message_id);
            UI_MessageRequest(MSG_SYSTEM_FOUND_ZENNY);
            g_SysThreads[0].tail.game_entry.request = GAME_REQUEST_MESSAGE;
            SELF(Actor)->vars[1]                    = AREA_ACTION_FADE_STEP_MESSAGE;
            return;
        }
        spad->vars[1] = AREA_ACTION_FADE_STEP_FADE;
    }
}

/* func_801AD9C4 */
MATCH void AreaAction_WaitMessageFade(void) {
    if (g_SysThreads[0].tail.game_entry.request == GAME_REQUEST_MESSAGE) {
        return;
    }

    SELF(Actor)->vars[1] = AREA_ACTION_FADE_STEP_FADE;
}

/* func_801AD9F0 */
MATCH void AreaAction_Fade(void) {
    Actor* work;
    Actor* area;
    s8     count;

    work  = SELF(Actor);
    count = work->tint.delta.r;
    if (count == 0) {
        if ((work->option_flags & ACTOR_OPT_ROUTE_LOCKED) == 0) {
            Script_DispatchSelector(work->direction);
        }
        area = (Actor*)GAME_WORK_AREA_PTR;
        area->interaction_flags &= ~ACTOR_INTERACTION_PENDING;
        g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
        area          = SELF(Actor);
        area->vars[1] = AREA_ACTION_FADE_STEP_ROLL;
    } else {
        work->tint.delta.r = (count + 0x10);
        work               = SELF(Actor);
        work->tint.rgb.b   = (work->tint.rgb.b + 0x10);
        work               = SELF(Actor);
        work->tint.rgb.g   = (work->tint.rgb.g + 0x10);
    }
}
