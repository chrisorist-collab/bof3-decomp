#include "engine/game/00/game_00.h"

/* func_801A4AA8 */
MATCH void Actor_ResetMotion(void) {
    Actor* actor;
    Actor* motion;
    Actor* animation;

    SELF(Actor)->vars[1]             = 0;
    SELF(Actor)->vars[0]             = 0;
    SELF(Actor)->active_flags        = 0;
    actor                            = SELF(Actor);
    actor->counter                   = 0;
    actor->timer                     = 0;
    motion                           = SELF(Actor);
    animation                        = g_CurrentActor;
    motion->scale.y                  = COORD_ONE;
    motion->scale.x                  = COORD_ONE;
    motion->angle.z                  = 0;
    motion->angle.y                  = 0;
    motion->angle.x                  = 0;
    /* 0x74 is a flag byte and 0x75 a byte timer (Actor.interaction_flags / timer_75); every access in the module is byte-wide, so both stores are byte-wide. */
    animation->interaction_flags     = 0;
    g_CurrentActor->timer_75         = 0;
    g_CurrentActor->script_count     = 0;
    g_CurrentActor->target_direction = 0;
    g_CurrentActor->callback_index   = GAME_NONE;
    g_CurrentActor->move_timer       = 0;
    g_CurrentActor->script_cursor    = 0;
    g_CurrentActor->roll_90          = 0;
}
