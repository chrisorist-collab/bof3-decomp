/* The facing choice of an actor: flee, chase and leader distance, and the attach run. */
#include "engine/game/00/game_00.h"

/* func_801A2C94 */
/* Picks the free facing farthest from the leader while the leader is inside the actor's box, else a random one. */
/* func_801A2C94 */
MATCH s32 Actor_PickFleeFacing(Actor* actor) {
    s32    dx;
    s32    dy;
    Actor* entity;
    u8     status;
    s32    delta;
    u8     route;
    Actor* work;

    entity = actor;
    work   = SELF(Actor);
    route  = work->direction;
    delta  = work->pos.x.fixed;
    dx     = g_Game.members[0].pos.x.fixed - delta;
    dx     = ABS(dx);
    if ((dx >> 0x10) < entity->ext.bounds.half_width) {
        dy    = g_Game.members[0].pos.y.fixed;
        delta = work->pos.y.fixed;
        dy -= delta;
        dy = ABS(dy);
        if ((dy >> 0x10) < entity->ext.bounds.half_height) {
            status = Actor_PickFacingByLeaderDistance(entity, 1U);
            if ((status & BYTE_MASK) == GAME_NONE) {
                SELF(Actor)->timer = 0;
                return 0xFFU;
            }
            if ((route & 0x7) != (status & BYTE_MASK)) {
                /* FAKE: basic-block boundary pins handler status. */
                /* FAKE: the block keeps this statement in place; without it the match is 93.06%. */
                do {
                    SELF(Actor)->direction = status;
                } while (0);
                entity->interaction_flags |= ACTOR_INTERACTION_MOVING;
            }
            return SELF(Actor)->direction;
        }
    }
    Actor_TurnRandom(entity);
    return Actor_FindFreeFacing(entity) & BYTE_MASK;
}

/* func_801A2DB4 */
/* Picks the free facing nearest to the leader while the leader is inside the actor's box, else a random one. */
/* func_801A2DB4 */
MATCH u8 Actor_PickChaseFacing(Actor* entity) {
    s32    dx;
    s32    dy;
    u8     status;
    s32    delta;
    u8     route;
    Actor* work;

    work  = SELF(Actor);
    route = work->direction;
    delta = g_Game.members[0].pos.x.fixed;
    dx    = work->pos.x.fixed - delta;
    dx    = ABS(dx);
    if ((dx >> 0x10) < entity->ext.bounds.half_width) {
        dy    = work->pos.y.fixed;
        delta = g_Game.members[0].pos.y.fixed;
        dy -= delta;
        dy = ABS(dy);
        if ((dy >> 0x10) < entity->ext.bounds.half_height) {
            status = Actor_PickFacingByLeaderDistance(entity, 0U);
            if ((status & BYTE_MASK) == GAME_NONE) {
                SELF(Actor)->timer = 0;
                return 0xFFU;
            }
            if ((route & 0x7) != (status & BYTE_MASK)) {
                /* FAKE: basic-block boundary pins handler status. */
                /* FAKE: the block keeps this statement in place; without it the match is 93.06%. */
                do {
                    SELF(Actor)->direction = status;
                } while (0);
                entity->interaction_flags |= ACTOR_INTERACTION_MOVING;
            }
            return SELF(Actor)->direction;
        }
    }
    Actor_TurnRandom(entity);
    return Actor_FindFreeFacing(entity) & BYTE_MASK;
}

/* func_801A2ED4 */
/* Returns the free facing of the odd or even four that is nearest to, or with the flag farthest from, the leader. */
/* func_801A2ED4 */
MATCH s32 Actor_PickFacingByLeaderDistance(Actor* entity, u8 route_step) {
    u32        target_x;
    u32        target_y;
    u8         best;
    u8         i;
    s32        route;
    s32        wx;
    s32        wy;
    const s32* px;
    s32*       py;
    s32        dx;
    s32        dy;
    u32        dist;

    target_x = g_Game.members[0].pos.x.fixed + g_Game.members[0].vars[0] * g_Game.members[0].arg.count;
    target_y = g_Game.members[0].pos.y.fixed + g_Game.members[0].vars[1] * g_Game.members[0].arg.count;
    if ((SELF(Actor)->direction & 0x1) == 0) {
        SELF(Actor)->direction++;
    }
    best = 0xFF;
    if ((route_step & BYTE_MASK) == 0u) {
        entity->best_dist_sq = 0x01000000u;
    } else {
        entity->best_dist_sq = 0u;
    }
    for (i = 0; i < 4; i++) {
        if ((Actor_IsAheadBlocked(entity) & BYTE_MASK) == 0) {
            route = SELF(Actor)->direction;
            wx    = SELF(Actor)->pos.x.fixed;
            /* FAKE: preserves the retail register allocation. */
            wy    = SELF(Actor)->pos.y.fixed;
            route &= 7;
            px = &g_FacingStepOffsets[route].x;
            py = (s32*)&g_FacingStepY[route * 2];
            dx = wx + *px;
            dy = wy + *py;
            dx -= target_x;
            dx = ABS(dx);
            dy -= target_y;
            dy   = ABS(dy);
            dist = (dx + dy);
            if ((route_step & BYTE_MASK) != 0u) {
                if (entity->best_dist_sq < dist) {
                    entity->best_dist_sq = dist;
                    best                 = SELF(Actor)->direction;
                }
            } else if (dist < entity->best_dist_sq) {
                entity->best_dist_sq = dist;
                best                 = SELF(Actor)->direction;
            }
        }
        SELF(Actor)->direction = (SELF(Actor)->direction + 2) & 0x7;
    }
    return best;
}

/* func_801A3080 */
MATCH void Actor_StartSlopeTurnRamp(Actor* actor, u8 facing) {
    Actor* work;
    s32    angle_x;
    s32    angle_y;
    s8     n;
    s16    rise;
    u16    angle;
    s32    slope;
    s32    shifted;

    n       = actor - g_PartyActors;
    work    = SELF(Actor);
    angle_x = work->angle.x;
    angle_y = work->angle.y;
    if (n < 0) {
        n = 4;
    }
    if (g_ActorTurnRamps[n].flags & 1) {
        return;
    }
    if (work->vel.x + work->vel.y != 0) {
        rise = Area_HeightSample(work->pos.x.fixed + g_FacingStepOffsets[(u8)facing].x,
                                 work->pos.y.fixed + g_FacingStepOffsets[(u8)facing].y) -
               COORD_INT(SELF(Actor)->pos.z);
        if (facing & 2) {
            slope                = rise;
            SELF(Actor)->angle.x = 0;
            if ((u8)facing != 3) {
                slope = -slope;
            }
            shifted = slope << 16;
            angle_y = ratan2(shifted >> 16, 0x80);
        } else {
            slope   = rise;
            shifted = slope << 16;
            if ((u8)facing != 1) {
                slope   = -slope;
                shifted = slope << 16;
            }
            angle_x              = ratan2(shifted >> 16, 0x80);
            SELF(Actor)->angle.y = 0;
        }
    }
    if (SELF(Actor)->counter != 0) {
        g_ActorTurnRamps[n].frames_xy = SELF(Actor)->counter * 2;
        g_ActorTurnRamps[n].frames_z  = SELF(Actor)->counter * 4;
        work                          = SELF(Actor);
        g_ActorTurnRamps[n].delta.x   = (angle_x - work->angle.x) / (work->counter * 2);
        g_ActorTurnRamps[n].delta.y   = (angle_y - work->angle.y) / (work->counter * 2);
        if ((u8)(facing - 5) < 2 && g_ActorFacingAngles[3] < (work->angle.z & ANGLE_MASK)) {
            angle = g_ActorFacingAngles[(u8)facing] + ONE;
        } else {
            angle = g_ActorFacingAngles[(u8)facing];
        }
        g_ActorTurnRamps[n].delta.z = ((s16)angle - (SELF(Actor)->angle.z & ANGLE_MASK)) / (SELF(Actor)->counter * 4);
        return;
    }
    g_ActorTurnRamps[n].delta.x = g_ActorTurnRamps[n].delta.y = g_ActorTurnRamps[n].delta.z = 0;
    SELF(Actor)->angle.z = g_ActorFacingAngles[(u8)facing];
}

/* func_801A3410 */
/* Mode 7: copies the position of another actor plus an offset row, then runs the route. */
/* func_801A3410 */
MATCH void Actor_RunAttach(void* work_index) {
    Actor* actor;
    Actor* tail;
    s32    delta[VEC3_AXIS_COUNT];
    u8     index;

    index = Script_FindSlot(LOBU(SELF(Actor)->args[0]));
    actor = SELF(Actor);
    if (actor->timer == 0) {
        actor->active_flags |= 0x20;
        actor              = SELF(Actor);
        actor->pos.x.fixed = g_Actors[index].pos.x.fixed;
        actor->pos.y.fixed = g_Actors[index].pos.y.fixed;
        actor->pos.z.fixed = g_Actors[index].pos.z.fixed;
        if (actor->vars[3] != 0xA) {
            actor->angle.x = g_Actors[index].angle.x;
            actor->angle.y = g_Actors[index].angle.y;
            actor->angle.z = g_Actors[index].angle.z;
        }
        Area_GetRoutePointOffset(delta, LOBU(SELF(Actor)->args[1]));
        actor = SELF(Actor);
        actor->pos.x.fixed += delta[0];
        actor->pos.y.fixed += delta[1];
        COORD_INT(actor->pos.z) += delta[2];
    }
    Actor_RunRoute(work_index);
    tail = SELF(Actor);
    tail->direction &= 7;
}
