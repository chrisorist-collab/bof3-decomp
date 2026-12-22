/* The actor route move and the walk steps around it. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* Per-area route-point counts; AreaLoad stores no count, so the native port bounds the selector. */
PORT_HELPER static inline u8 Area_SafeRoutePointSelector(u16 area, u8 selector) {
    u8 count;

    switch ((AreaId)area) {
        case AREA_ID_DAUNA_MINE_WHELP:
            count = 9;
            break;
        case AREA_ID_TITLE_INTRO:
            count = 3;
            break;
        case AREA_ID_MOMO_TOWER_TOP:
            count = 6;
            break;
        case AREA_ID_PLANT:
            count = 1;
            break;
        case AREA_ID_MOUNT_BOUMORE_FIRST:
            count = 10;
            break;
        case AREA_ID_TIDAL_CAVES_INNER:
            count = 3;
            break;
        case AREA_ID_RELAY_POINT_A_PLATFORM:
            count = 4;
            break;
        case AREA_ID_BLACK_SHIP_EARLY:
            count = 7;
            break;
        case AREA_ID_COLONY_OUTSIDE:
            count = 1;
            break;
        case AREA_ID_CAER_XHAN_LIFT_AREA:
            count = 6;
            break;
        case AREA_ID_CAER_XHAN_LIFT_RIDE:
            count = 11;
            break;
        case AREA_ID_BLACK_SHIP:
            count = 3;
            break;
        default:
            count = 0;
            break;
    }
    return selector < count ? selector : 0;
}

/* func_801ABBA8 */
MATCH void Area_MoveActorRoute(ScriptState* sub, s32 route) {
    u8  rate;
    u8  masked;
    u8  slot;
    s32 high;
    s32 pos_x;
    s32 pos_y;
    s16 result;

    masked = route & BYTE_MASK;
    slot   = route & BYTE_MASK;
    rate   = g_RouteSpeedScale[sub->move_mode];
    if ((masked == 2) || (masked == 6)) {
        SELF(Actor)->timer = 32;
    } else {
        SELF(Actor)->timer = 16;
    }
    SELF(Actor)->timer = (SELF(Actor)->timer / (rate & BYTE_MASK));
    SELF(Actor)->vel.x = g_FacingOffsets[slot].x * rate;
    high               = g_FacingOffsets[slot].y * rate;
    SELF(Actor)->vel.y = high;
    pos_x              = SELF(Actor)->pos.x.fixed + SELF(Actor)->vel.x * SELF(Actor)->timer;
    pos_y              = SELF(Actor)->pos.y.fixed + high * SELF(Actor)->timer;
    if ((sub->flags & GAME_CURSOR_FLAG_MOVING) == 0) {
        result = Area_HeightGet(pos_x, pos_y, slot);
        if (g_ScratchPad.cells.bytes[0] != 0) {
            result = Area_HeightSample(pos_x, pos_y);
        }
        SELF(Actor)->vel.z = (result - COORD_INT(SELF(Actor)->pos.z)) / SELF(Actor)->timer;
    }
    SELF(Actor)->header.flags |= ACTOR_FLAG_STEP_MOVE;
}

/* func_801ABD68 */
MATCH u8 Area_StartActorWalkTo(s32 pos_x, s32 pos_y, s32 step_count, ScriptState* deltas) {
    Actor* work;
    Actor* work2;
    Actor* work3;
    s16    dist;
    s16    dz;
    s32    dx;
    s32    dy;
    u8     count;
    u8     ret;

    work  = SELF(Actor);
    count = step_count;
    ret   = work->direction;
    dx    = pos_x - work->pos.x.fixed;
    dy    = pos_y - work->pos.y.fixed;
    dist  = Area_HeightSample(pos_x, pos_y);
    work2 = SELF(Actor);
    dz    = dist - COORD_INT(work2->pos.z);
    if (deltas->move_mode != 0) {
        count                = count ? count : 1;
        work2->timer         = count;
        SELF(Actor)->counter = count + 1;
        work3                = SELF(Actor);
        work3->header.flags |= ACTOR_FLAG_STEP_MOVE;
        work3->vel.x = dx / count;
        work3->vel.y = dy / count;
        work3->vel.z = dz / count;
    }
    return ret;
}

/* func_801ABEE0 */
MATCH static void Area_ClearRouteStep(void) {
    SELF(Actor)->active_flags &= 0xDF;
    if (Actor_GetOwner() == 1) {
        ACTOR_CLEAR_STEP();
    }
}

/* Scratchpad spill slot for the incoming work pointer while the call runs. */
#define SAVE_SLOT SP_REF(Actor*, 0x10u)

/* func_801ABF30 */
MATCH VECTOR* Area_GetActorSelectorPos(VECTOR* out, s32 sel, s32 selector_type) {
    Actor* work;
    Actor* current;
    VECTOR buf;
    u8     i;
    u8     count;
    u8     key;

    SAVE_SLOT = SELF(Actor);
    key       = sel;
    if ((sel & 0x80) != 0) {
        key &= 0x3F;
        i     = 0;
        count = 0;
        for (; i < ENTITY_MAX; i++) {
            if (g_Actors[i].vars[3] == 0x0A) {
                if (count == key) {
                    break;
                }
                count += 1;
            }
        }
        work = &g_Actors[count];
        PORT(work = (i < ENTITY_MAX) ? &g_Actors[i] : &g_Actors[0];)
    } else {
        PORT(if (key >= PARTY_ACTOR_COUNT) { key = 0; })
        work = &g_PartyActors[key];
    }
    SELF_SET(work);
    /* FAKE: keeps the scratchpad store ahead of the call-argument setup. */
    FAKE_ORDER_FENCE();
    Area_GetRoutePointOffset((s32*)&buf.vx, selector_type);
    current = SELF(Actor);
    buf.vx += current->pos.x.fixed;
    buf.vy += current->pos.y.fixed;
    buf.vz += (s16)COORD_INT(current->pos.z);
#ifdef AVOID_UB
    /* Retail leaves buf.pad uninitialized before copying the whole VECTOR to *out. */
    buf.pad = 0;
#endif
    SELF_SET(SAVE_SLOT);
    *out = buf;
    return out;
}

/* func_801AC0A0 */
MATCH static void Area_SetVelocityToSelector(s8 tuning_delta) {
    Actor* work;
    VECTOR pos;
    s8     arg;
    s8     step;
    s8     next;

    arg  = tuning_delta;
    step = arg;
    Area_GetActorSelectorPos(&pos, LOBU(SELF(Actor)->args[0]), LOBU(SELF(Actor)->args[1]));
    next = step;
    if (arg == 0) {
        next = 1;
    }
    step               = next;
    SELF(Actor)->timer = step;
    work               = SELF(Actor);
    work->vel.x        = (pos.vx - work->pos.x.fixed) / step;
    work->vel.y        = (pos.vy - work->pos.y.fixed) / step;
    work->vel.z        = (pos.vz - COORD_INT(work->pos.z)) / step;
}

/* func_801AC1DC */
MATCH void Area_GetRoutePointOffset(s32* out, u8 selector) {
    SVECTOR rot;
    VECTOR  trans;
    MATRIX  matrix;
    s32     flags;
    u16     world;

    PushMatrix();
    setVector(&rot, SELF(Actor)->angle.x, SELF(Actor)->angle.y, SELF(Actor)->angle.z);
    RotMatrix(&rot, &matrix);
    trans.vz = 0;
    trans.vy = 0;
    trans.vx = 0;
    TransMatrix(&matrix, &trans);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    world = g_GameArea.area_id;
    PORT(selector = Area_SafeRoutePointSelector(world, selector);)
    setVector(&rot, *(u16*)(((AreaLoad*)g_AreaLoads[world])->route_points + (selector & BYTE_MASK) * 6),
              *(u16*)(((AreaLoad*)g_AreaLoads[world])->route_points + (selector & BYTE_MASK) * 6 + 2),
              *(u16*)(((AreaLoad*)g_AreaLoads[world])->route_points + (selector & BYTE_MASK) * 6 + 4));
    RotTrans(&rot, &trans, &flags);
    out[0] = trans.vx << 9;
    out[1] = trans.vy << 9;
    out[2] = -(trans.vz << 1);
    PopMatrix();
}

/* Plain scratchpad cell read; emits a fresh absolute load per use. */

/* func_801AC33C */
MATCH bool Area_StepActorWalk(s32 ease_in, s32 distance) {
    Actor* work;
    s32    step_x;
    s32    step_y;
    s32    delta;
    s32    pos_x;
    s32    pos_y;
    u8     route_index;
    u32    slot;
    s32    index;
    s8     old_a;
    s8     old_b;
    s32    reached_x;
    s32    reached_y;

    work                          = SELF(Actor);
    route_index                   = work->direction & 0x7;
    step_x                        = g_FacingOffsets[route_index].x * g_RouteSpeedScale[g_CurrentActor->move_mode];
    step_y                        = g_FacingOffsets[route_index].y * g_RouteSpeedScale[g_CurrentActor->move_mode];
    reached_y                     = 0;
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    reached_x                     = 0;
    if ((SELF(Actor)->args[0] + SELF(Actor)->args[1]) == 0) {
        g_CurrentActor->walk_dest_x =
            SELF(Actor)->pos.x.fixed +
            (g_FacingStepOffsets[SELF(Actor)->direction & 0x7].x << 1) * (distance & BYTE_MASK);
        g_CurrentActor->walk_dest_y =
            SELF(Actor)->pos.y.fixed +
            (g_FacingStepOffsets[SELF(Actor)->direction & 0x7].y << 1) * (distance & BYTE_MASK);
        if ((ease_in & BYTE_MASK) != 0) {
            SELF(Actor)->args[0] = step_x >> (distance & BYTE_MASK);
            SELF(Actor)->args[1] = step_y >> (distance & BYTE_MASK);
            SELF(Actor)->vel.x   = 0;
            SELF(Actor)->vel.y   = 0;
        } else {
            SELF(Actor)->args[0] = -(step_x >> (distance & BYTE_MASK));
            SELF(Actor)->args[1] = -(step_y >> (distance & BYTE_MASK));
            SELF(Actor)->vel.x   = step_x;
            SELF(Actor)->vel.y   = step_y;
        }
        SELF(Actor)->vel.z = 0;
    }
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    SELF(Actor)->vel.x += SELF(Actor)->args[0];
    SELF(Actor)->vel.y += SELF(Actor)->args[1];
    delta = SELF(Actor)->vel.y;
    if (SELF(Actor)->vars[3] == 0x0A) {
        pos_x = SELF(Actor)->pos.x.fixed;
        slot  = ((u32)((g_CurrentActor - g_PartyActors) * 8)) >> 3;
        if ((((pos_x ^ (pos_x + SELF(Actor)->vel.x)) & 0x8000) != 0) ||
            ((pos_y = SELF(Actor)->pos.y.fixed, (((pos_y ^ (pos_y + delta)) & 0x8000)) != 0))) {
            Actor_StartSlopeTurnRamp(g_CurrentActor, SELF(Actor)->direction & 0x7);
        }
        index = Seam_TurnRampSlot((s8)slot, ACTOR_TURN_RAMP_COUNT);
        old_a = g_ActorTurnRamps[index].frames_xy;
        if (old_a != 0) {
            g_ActorTurnRamps[index].frames_xy = old_a - 1;
            SELF(Actor)->angle.x += g_ActorTurnRamps[index].delta.x;
            SELF(Actor)->angle.y += g_ActorTurnRamps[index].delta.y;
        }
        old_b = g_ActorTurnRamps[index].frames_z;
        if (old_b != 0) {
            g_ActorTurnRamps[index].frames_z = old_b - 1;
            SELF(Actor)->angle.z += g_ActorTurnRamps[index].delta.z;
        }
    }
    if (step_x < 0) {
        if (!(SELF(Actor)->pos.x.fixed > g_CurrentActor->walk_dest_x)) {
            reached_x = 1;
        }
    } else {
        if (!(SELF(Actor)->pos.x.fixed < g_CurrentActor->walk_dest_x)) {
            reached_x = 1;
        }
    }
    if (step_y < 0) {
        if (!(SELF(Actor)->pos.y.fixed > g_CurrentActor->walk_dest_y)) {
            reached_y = 1;
        }
    } else {
        if (!(SELF(Actor)->pos.y.fixed < g_CurrentActor->walk_dest_y)) {
            reached_y = 1;
        }
    }
    if ((reached_x & reached_y) != 0) {
        SELF(Actor)->pos.x.fixed = g_CurrentActor->walk_dest_x;
        SELF(Actor)->pos.y.fixed = g_CurrentActor->walk_dest_y;
        SELF(Actor)->vel.x       = step_x;
        SELF(Actor)->vel.y       = step_y;
        SELF(Actor)->args[1]     = 0;
        SELF(Actor)->args[0]     = 0;
        return 0;
    }
    return 1;
}

/* func_801AC768 */
MATCH void Area_SetActorMode(ScriptState* cursor_state, s32 mode_byte, s32 value_18, s32 value_1C, s32 extra_value) {
    s32    status;
    Actor* slot;

    status = Actor_GetOwner();
    if (status != 1) {
        if (SELF(Actor)->header.mode == ACTOR_MODE_ATTACH) {
            Area_ClearRouteStep();
        }
        SELF(Actor)->header.mode = mode_byte;
        slot                     = SELF(Actor);
        if (slot->header.mode == ACTOR_MODE_ATTACH) {
            slot->args[0] = value_18 & BYTE_MASK;
            slot->args[1] = value_1C & BYTE_MASK;
            if (cursor_state->move_mode != 0) {
                Area_SetVelocityToSelector(extra_value);
            }
            cursor_state->cursor = cursor_state->cursor + 3;
            return;
        }
    } else {
        if (SELF(Actor)->header.step == status) {
            Area_ClearRouteStep();
        }
        if ((mode_byte & BYTE_MASK) == 7) {
            SELF(Actor)->header.step = 1;
            slot                     = SELF(Actor);
            slot->args[0]            = value_18 & BYTE_MASK;
            slot->args[1]            = value_1C & BYTE_MASK;
            if (cursor_state->move_mode != 0) {
                Area_SetVelocityToSelector(extra_value);
                cursor_state->steps = 1;
            }
            cursor_state->cursor = cursor_state->cursor + 3;
            return;
        }
        ACTOR_CLEAR_STEP();
    }
}
