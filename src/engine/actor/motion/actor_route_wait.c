/* The route wait and the mode run of an actor. */
#include "engine/game/00/game_00.h"

/* func_801A271C */
/* Mode 5: counts down the wait the route script set, then returns to the saved mode. */
/* func_801A271C */
MATCH void Actor_RunRouteWait(Actor* record) {
    u8 timer;

    timer = record->timer_75;
    if (timer == 0) {
        SELF(Actor)->header.mode = SELF(Actor)->vars[0];
        return;
    }
    record->timer_75 = timer - 1;
    record->interaction_flags |= ACTOR_INTERACTION_SCRIPT_REQUEST;
}

/* func_801A275C */
/* Saves the current mode in unk_03 and switches the actor to the route wait mode. */
/* func_801A275C */
MATCH void Actor_StartRouteWait(void* unused) {
    SELF(Actor)->vars[0]     = SELF(Actor)->header.mode;
    SELF(Actor)->header.mode = ACTOR_MODE_ROUTE_WAIT;
}

/* func_801A2788 */
/* Runs the handler of the given mode once on the current actor. */
/* func_801A2788 */
MATCH void Actor_DispatchMode(s32 mode_index) {
    PORT(const) ActorModeCallback* slot;

    slot = &g_ActorModeHandlers[mode_index & BYTE_MASK];
    (*slot)(g_CurrentActor);
}

/* func_801A27C4 */
MATCH void Actor_TryStepAside(Actor* entity) {
    s32 mode;
    u8  saved;
    u8  i;

    mode            = entity->move_mode;
    entity->roll_90 = 0;
    if (mode != 0 && SELF(Actor)->header.mode != ACTOR_MODE_REQUEST_SCRIPT &&
        SELF(Actor)->header.mode != ACTOR_MODE_ROUTE && SELF(Actor)->vars[0] != ACTOR_MODE_ROUTE) {
        Actor_PaceFree(entity, g_RouteSpeedScale[mode], 2);
        saved = SELF(Actor)->direction;
        for (i = 0; i < 4; i++) {
            SELF(Actor)->direction = s_EntityRouteIndices[g_Game.members[0].facing & 0x7][i];
            if ((Actor_IsAheadBlocked(entity) & BYTE_MASK) != 0) {
                continue;
            }
            if ((SELF(Actor)->header.mode == ACTOR_MODE_WANDER_HOME ||
                 SELF(Actor)->vars[0] == ACTOR_MODE_WANDER_HOME) &&
                (Actor_IsAheadInHomeBox(entity) & BYTE_MASK) == 0) {
                continue;
            }
            break;
        }
        if (i < 4 && SELF(Actor)->timer != 0) {
            if (entity->timer_75 != 0) {
                if (SELF(Actor)->vars[0] == ACTOR_MODE_ROUTE) {
                    SELF(Actor)->direction = saved;
                    return;
                }
                entity->timer_75         = 0;
                SELF(Actor)->header.mode = SELF(Actor)->vars[0];
            }
            Area_MoveActorRoute((ScriptState*)&entity->interaction_flags, SELF(Actor)->direction);
            SELF(Actor)->direction |= 8;
            if (!(SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_LOCKED)) {
                entity->interaction_flags |= ACTOR_INTERACTION_MOVING;
            }
        } else {
            SELF(Actor)->direction = saved & 0x7;
            SELF(Actor)->timer     = 0;
        }
    }
}

/* func_801A2A04 */
/* Turns by two facings up to four times to the first one with a free cell ahead; returns it or 0xFF. */
/* func_801A2A04 */
MATCH u8 Actor_FindFreeFacing(Actor* entity) {
    u8 saved;
    u8 i;

    saved = SELF(Actor)->direction & 0x7;
    i     = 0;

    while (i < 4u) {
        if ((Actor_IsAheadBlocked(entity) & BYTE_MASK) == 0u) {
            break;
        }
        SELF(Actor)->direction = (SELF(Actor)->direction + 2) & 0x7;
        i++;
    }

    if (saved != SELF(Actor)->direction) {
        entity->interaction_flags |= ACTOR_INTERACTION_MOVING;
    }

    if (i < 4u) {
        return SELF(Actor)->direction & 0x7;
    }
    return 0xFF;
}

/* func_801A2AE4 */
MATCH void Actor_SyncRouteMovingState(Actor* entity, u8 route_flag) {
    u8* flag;

    if (SELF(Actor)->vars[3] == 0x0A) {
        if (SELF(Actor)->timer != 0 && (GAME_WORK_AREA_PTR->interaction_flags & ACTOR_INTERACTION_MOVING) != 0) {
            Actor_StartSlopeTurnRamp(entity, SELF(Actor)->direction & 0x7);
            entity->interaction_flags &= ~ACTOR_INTERACTION_MOVING;
        }
    } else if ((SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_LOCKED) != 0) {
        entity->interaction_flags &= ~ACTOR_INTERACTION_MOVING;
    } else {
        entity->interaction_flags |= ACTOR_INTERACTION_MOVING;
        if (SELF(Actor)->timer != 0) {
            SELF(Actor)->direction |= 8;
        } else {
            SELF(Actor)->direction &= 7;
        }
        flag = &g_ScratchPad.cells.bytes[3];
        if (*flag != GAME_NONE) {
            if ((route_flag & BYTE_MASK) == SELF(Actor)->direction) {
                entity->interaction_flags &= ~ACTOR_INTERACTION_MOVING;
            }
        } else {
            *flag = 0;
        }
    }
}
