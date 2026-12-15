/* The actor motion modes: wander, flee, chase, route and the request script. */
#include "engine/game/00/game_00.h"

static s32 Actor_CheckAheadEdgeWide(s32 x, s32 y, s32 route, s32 unused);

static s32 Actor_CheckAheadCells(Actor* record);
static s32 Actor_CheckAheadEdgeNarrow(s32 x, s32 y, s32 route, s32 unused);

/* func_801A0AE4 */
MATCH void Actor_UpdateWander(Actor* record) {
    u8     result;
    u8     mode;
    u8     param;
    u8     saved;
    u8     timer;
    Actor* spad_a;
    Actor* spad_b;
    Actor* spad_c;
    Actor* spad_d;
    Actor* spad_e;

    spad_a = SELF(Actor);
    saved  = spad_a->direction;
    g_ActorPaceStepHandlers[spad_a->header.step](record, 0, 1);
    spad_b = SELF(Actor);
    if (spad_b->timer == 0) {
        mode  = record->move_mode;
        param = g_RouteSpeedScale[mode];
        if (record->move_timer == 0) {
            if ((mode != 0) && (g_ActorPaceStepHandlers[spad_b->header.step](record, param, 2) & BYTE_MASK)) {
                Actor_TurnRandom(record);
                if (SELF(Actor)->timer != 0) {
                    timer = RANDOM_MASK(3) + 3;
                    goto next_step;
                }
            }
        } else {
            g_ActorPaceStepHandlers[spad_b->header.step](record, param, 2);
            timer = record->move_timer - 1;
        next_step:
            record->move_timer = timer;
        }
        result = Actor_FindFreeFacing(record);
        if (((result & BYTE_MASK) != GAME_NONE) && (SELF(Actor)->timer != 0)) {
            spad_c                   = SELF(Actor);
            spad_c->vars[0]          = spad_c->header.mode;
            SELF(Actor)->header.mode = ACTOR_MODE_TURN;
            record->target_direction = result;
            SELF(Actor)->direction   = (saved & 0x7);
            spad_d                   = SELF(Actor);
            spad_d->counter          = 0;
            spad_d->timer            = 0U;
            Actor_RunTurn(record);
            spad_e = SELF(Actor);
            if (spad_e->header.mode != ACTOR_MODE_TURN) {
                spad_e->direction = saved;
                goto after_check;
            }
        } else {
            SELF(Actor)->timer     = 0U;
            SELF(Actor)->direction = saved;
        after_check:
            Actor_SyncRouteMovingState(record, saved);
            goto end_step;
        }
    } else {
    end_step:
        Area_SetXFixed(record);
    }
}

/* func_801A0CFC */
/* Mode 1: walks away from the leader once the leader is inside the actor's box. */
/* func_801A0CFC */
MATCH void Actor_RunFlee(Actor* entity) {
    s32    value;
    Actor* work;
    u8     saved;
    u8     mode;
    u8     param;

    saved = SELF(Actor)->direction;
    g_ActorPaceStepHandlers[SELF(Actor)->header.step](entity, 0, 1);
    if (SELF(Actor)->timer != 0) {
        Area_SetXFixed(entity);
        return;
    }
    mode  = entity->move_mode;
    param = g_RouteSpeedScale[mode];
    if (entity->move_timer == 0) {
        if (mode == 0) {
            return;
        }
        if (g_ActorPaceStepHandlers[SELF(Actor)->header.step](entity, param, 2) != 0) {
            value = Actor_PickFleeFacing(entity);
            if (SELF(Actor)->timer != 0) {
                entity->move_timer = (RANDOM_MASK(3) + 3);
            }
        } else {
            value = 0xFF;
        }
    } else {
        g_ActorPaceStepHandlers[SELF(Actor)->header.step](entity, param, 2);
        value = Actor_PickFacingByLeaderDistance(entity, 1);
        entity->move_timer -= 1;
    }
    if (((value & BYTE_MASK) != GAME_NONE) && (SELF(Actor)->timer != 0)) {
        SELF(Actor)->vars[0]     = SELF(Actor)->header.mode;
        SELF(Actor)->header.mode = ACTOR_MODE_TURN;
        entity->target_direction = (value & 0x7);
        SELF(Actor)->direction   = (saved & 0x7);
        work                     = SELF(Actor);
        work->counter            = 0;
        work->timer              = 0;
        Actor_RunTurn(entity);
        if (SELF(Actor)->header.mode == ACTOR_MODE_TURN) {
            return;
        }
        SELF(Actor)->direction = saved;
    } else {
        SELF(Actor)->timer     = 0;
        SELF(Actor)->direction = saved;
    }
    Actor_SyncRouteMovingState(entity, saved);
    Area_SetXFixed(entity);
}

/* func_801A0F24 */
/* Mode 2: walks toward the leader once the leader is inside the actor's box. */
/* func_801A0F24 */
MATCH void Actor_UpdateChase(Actor* record) {
    u8     result;
    u8     mode;
    u8     param;
    u8     saved;
    Actor* spad_e;
    Actor* spad_d;
    Actor* spad_c;
    Actor* spad_a;
    Actor* spad_b;

    spad_a = SELF(Actor);
    saved  = spad_a->direction;
    g_ActorPaceStepHandlers[spad_a->header.step](record, 0, 1);
    spad_b = SELF(Actor);
    if (spad_b->timer == 0) {
        mode  = record->move_mode;
        param = g_RouteSpeedScale[mode];
        if (record->move_timer == 0) {
            if (mode != 0) {
                if (g_ActorPaceStepHandlers[spad_b->header.step](record, param, 2) & BYTE_MASK) {
                    result = Actor_PickChaseFacing(record);
                    if (SELF(Actor)->timer != 0) {
                        record->move_timer = RANDOM_MASK(3) + 3;
                    }
                } else {
                    result = 0xFF;
                }
                goto next_step;
            }
        } else {
            g_ActorPaceStepHandlers[spad_b->header.step](record, param, 2);
            result = Actor_PickFacingByLeaderDistance(record, 0U);
            record->move_timer -= 1;
        next_step:
            if (((result & BYTE_MASK) != GAME_NONE) && (spad_c = SELF(Actor), (spad_c->timer != 0))) {
                spad_c->vars[0]          = spad_c->header.mode;
                SELF(Actor)->header.mode = ACTOR_MODE_TURN;
                record->target_direction = result & 0x7;
                SELF(Actor)->direction   = (saved & 0x7);
                spad_d                   = SELF(Actor);
                spad_d->counter          = 0;
                spad_d->timer            = 0U;
                Actor_RunTurn(record);
                spad_e = SELF(Actor);
                if (spad_e->header.mode != ACTOR_MODE_TURN) {
                    spad_e->direction = saved;
                    goto after_check;
                }
            } else {
                SELF(Actor)->timer     = 0U;
                SELF(Actor)->direction = saved;
            after_check:
                Actor_SyncRouteMovingState(record, saved);
                goto end_step;
            }
        }
    } else {
    end_step:
        Area_SetXFixed(record);
    }
}

/* func_801A114C */
/* Mode 3: walks as mode 0 but turns only to facings that stay inside its box around the spawn position. */
/* func_801A114C */
MATCH void Actor_UpdateWanderHome(Actor* record) {
    u8     result;
    u8     mode;
    u8     param;
    u8     saved;
    u8     timer;
    Actor* spad_e;
    Actor* spad_d;
    Actor* spad_c;
    Actor* spad_a;
    Actor* spad_b;

    spad_a = SELF(Actor);
    saved  = spad_a->direction;
    g_ActorPaceStepHandlers[spad_a->header.step](record, 0, 1);
    spad_b = SELF(Actor);
    if (spad_b->timer == 0) {
        mode  = record->move_mode;
        param = g_RouteSpeedScale[mode];
        if (record->move_timer == 0) {
            if ((mode != 0) && (g_ActorPaceStepHandlers[spad_b->header.step](record, param, 2) & BYTE_MASK)) {
                Actor_TurnRandom(record);
                if (SELF(Actor)->timer != 0) {
                    timer = RANDOM_MASK(3) + 3;
                    goto next_step;
                }
            }
        } else {
            g_ActorPaceStepHandlers[spad_b->header.step](record, param, 2);
            timer = record->move_timer - 1;
        next_step:
            record->move_timer = timer;
        }
        result = Actor_FindFreeFacing(record);
        if (((result & BYTE_MASK) != GAME_NONE) && (SELF(Actor)->timer != 0) &&
            (Actor_IsAheadInHomeBox(record) & BYTE_MASK)) {
            spad_c                   = SELF(Actor);
            spad_c->vars[0]          = spad_c->header.mode;
            SELF(Actor)->header.mode = ACTOR_MODE_TURN;
            record->target_direction = result;
            SELF(Actor)->direction   = (saved & 0x7);
            spad_d                   = SELF(Actor);
            spad_d->counter          = 0;
            spad_d->timer            = 0U;
            Actor_RunTurn(record);
            spad_e = SELF(Actor);
            if (spad_e->header.mode != ACTOR_MODE_TURN) {
                spad_e->direction = saved;
                goto after_check;
            }
        } else {
            SELF(Actor)->timer     = 0U;
            SELF(Actor)->direction = saved;
        after_check:
            Actor_SyncRouteMovingState(record, saved);
            goto end_step;
        }
    } else {
    end_step:
        Area_SetXFixed(record);
    }
}

/* func_801A1384 */
/* Mode 4: runs the route script row of the area, starting its moves and fades. */
/* func_801A1384 */
MATCH void Actor_RunRoute(void* entity) {
    Actor*       rec;
    ScriptState* sub;
    u8           sel;
    u8           rate;
    u8           saved_flag;
    u16          saved_state;
    u8           saved_route;
    u8           mode;

    rec         = (Actor*)entity;
    saved_route = SELF(Actor)->direction;
    saved_state = rec->script_cursor;
    saved_flag  = rec->pad_76;
    if (SELF(Actor)->timer != 0) {
        goto only_update;
    }
    mode = rec->move_mode;
    rate = g_RouteSpeedScale[mode];
    if (rec->move_timer == 0) {
        do {
            sub = (ScriptState*)&rec->interaction_flags;
        } while (0); /* FAKE: the block holds the pointer setup. */
        if (mode != 0) {
            sel = Script_Run(
                sub, (ScriptStream)(((u8**)((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->scripts)[rec->script_index]));
            if (rec->timer_75 != 0) {
                Actor_StartRouteWait((u8*)sub);
            }
            if (sel == GAME_NONE) {
                return;
            }
            if (SELF(Actor)->direction != sel) {
                SELF(Actor)->direction = sel;
                rec->interaction_flags |= ACTOR_INTERACTION_MOVING;
            }
            if (rec->move_timer != 0) {
                Actor* spad;
                SELF(Actor)->counter = (0x10 / rate);
                rec->move_timer--;
                if (((SELF(Actor)->option_flags & ACTOR_OPT_NO_TARGET) == 0) &&
                    ((Actor_IsAheadOccupied(rec) << 0x18) != 0)) {
                    SELF(Actor)->direction &= 7;
                    rec->pad_76     = saved_flag;
                    rec->move_timer = 0;
                    rec->interaction_flags |= ACTOR_INTERACTION_MOVING | ACTOR_INTERACTION_SCRIPT_REQUEST;
                    spad               = SELF(Actor);
                    rec->script_cursor = saved_state;
                    spad->timer        = 0;
                    return;
                }
            } else if ((SELF(Actor)->vars[3] == 0x0A) && ((LOW(rec->interaction_flags) & 0x88) == 8)) {
                SELF(Actor)->counter = (0x10 / rate);
                SELF(s32)[3]         = 0;
                SELF(s32)[4]         = 0;
                SELF(s32)[5]         = 0;
            }
            if ((rec->interaction_flags & ACTOR_INTERACTION_FADE_WHITE) != 0) {
                SELF(Actor)->vars[0]     = SELF(Actor)->header.mode;
                SELF(Actor)->header.mode = ACTOR_MODE_FADE_WHITE;
                SELF(Actor)->vars[1]     = 0;
            }
            if ((rec->interaction_flags & ACTOR_INTERACTION_FADE_BLACK) != 0) {
                SELF(Actor)->vars[0]     = SELF(Actor)->header.mode;
                SELF(Actor)->header.mode = ACTOR_MODE_FADE_BLACK;
                SELF(Actor)->vars[1]     = 0;
            }
        }
    } else {
        if (((SELF(Actor)->option_flags & ACTOR_OPT_NO_TARGET) == 0) && ((Actor_IsAheadOccupied(rec) << 0x18) != 0)) {
            SELF(Actor)->direction &= 7;
            rec->interaction_flags =
                rec->interaction_flags | ACTOR_INTERACTION_MOVING | ACTOR_INTERACTION_SCRIPT_REQUEST;
            SELF(Actor)->timer = 0;
            return;
        }
        SELF(Actor)->counter = (0x10 / rate);
        rec->move_timer--;
        Area_MoveActorRoute((ScriptState*)&rec->interaction_flags, SELF(Actor)->direction & 0x7);
        SELF(Actor)->direction |= 8;
        rec->interaction_flags |= ACTOR_INTERACTION_MOVING;
    }
    Actor_SyncRouteMovingState(rec, saved_route);
only_update:
    Area_SetXFixed(rec);
}

/* func_801A17A0 */
MATCH s32 Actor_StartMessage(ScriptState* entry_record) {
    u16       flags;
    AreaLoad* entry;
    u8**      list;
    u16       mode;
    s32       result;
    Actor*    work;

    flags = entry_record->message_id;
    entry_record->flags &= ~ACTOR_INTERACTION_SCRIPT_REQUEST;
    if (flags == 0xFFFF) {
        return 0;
    }
    if (flags & 0x8000) {
        entry = g_AreaLoads[g_GameArea.area_id];
        list  = entry->setup_lists;
        Area_RunSetupRecords(list[flags & 0xFFF]);
        if ((u16)entry_record->message_id & 0x8000) {
            goto stored;
        }
    }
    mode = entry_record->message_id;
    if ((mode & 0x2000) == 0) {
        UI_MessageStartArea((s16)mode);
    } else {
        UI_MessageRequest(mode & 0xFFF);
    }
    g_GameRequest = GAME_REQUEST_MESSAGE;
stored:
    work                     = SELF(Actor);
    entry_record->message_id = flags;
    if (work->option_flags & ACTOR_OPT_NO_SCRIPT_START) {
        entry_record->flags &= ~ACTOR_INTERACTION_SCRIPT_PENDING;
        result = 1;
    } else {
        result = 1;
    }
    g_ScriptActor = g_CurrentActor;
    return result;
}

/* func_801A18C8 */
MATCH void Actor_EndInteraction(Actor* record) {
    u8*    game_state;
    Actor* work;
    s32    state;

    work       = record;
    game_state = &g_GameRequest;
    state      = GAME_REQUEST_MESSAGE;
    if (*game_state != state) {
        if (work->callback_index != GAME_NONE) {
            Game_ScenarioDispatchRecord(record);
        }
        if (*game_state != state) {
            if (SELF(Actor)->vars[3] == 5) {
                g_MenuFontParam     = work - g_Actors;
                g_MenuStep.step     = 0;
                g_MenuStep.sub_step = 0;
                g_GameMode          = GAME_MODE_SHOP;
                return;
            }
            if ((g_ScenarioState.flags_01 & SCENARIO_STATE_SCRIPT_ACTIVE) == 0) {
                if ((SELF(Actor)->option_flags & ACTOR_OPT_ROUTE_LOCKED) == 0) {
                    SELF(Actor)->direction = work->target_direction;
                    work->interaction_flags |= ACTOR_INTERACTION_MOVING;
                }
                g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            }
            work->interaction_flags &= ~ACTOR_INTERACTION_SCRIPT_PENDING;
        }
    }
}

/* func_801A1A24 */
/* Mode 6: raises the script request bit every frame unless the live flag is 8. */
/* func_801A1A24 */
MATCH void Actor_RunRequestScript(u8* record) {
    Actor* actor = SELF(Actor);

    if (actor->vars[3] != 8) {
        ((Actor*)record)->interaction_flags |= ACTOR_INTERACTION_SCRIPT_REQUEST;
    }
}

/* func_801A1A58 */
/* Returns whether the cell ahead lies inside the actor's half extents around its spawn position. */
/* func_801A1A58 */
MATCH bool Actor_IsAheadInHomeBox(Actor* actor) {
    /* FAKE: entity base in a2. */
    FAKE_REG(Actor*, entity, "a2");
    /* FAKE: x delta in v0. */
    FAKE_REG(s32, dx, "v0");
    s32 dy_sum;
    /* FAKE: retail resolves the y delta in v1. */
    FAKE_REG(s32, dy_delta, "v1");
    s32 bound_x;
    s32 bound_y;
    u8  route;

    entity = actor;
    route  = entity->direction;
    /* FAKE: retail loads the route byte before the coordinate loads. */
    FAKE_BARRIER();
    dx = entity->pos.x.fixed;
    dx += g_FacingStepOffsets[(route & 0x7)].x;
    dy_sum = entity->pos.y.fixed;
    dy_sum += g_FacingStepOffsets[route & 0x7].y;
    dx      = FIX_INT(dx) - HIH(entity->walk_dest_x);
    bound_x = entity->ext.bounds.half_width;
    dx      = ABS(dx);
    /* The comparison result reuses bound_x's register in retail. */
    bound_x = (bound_x < dx);
    if (bound_x != 0) {
        return 0;
    }
    dy_delta = FIX_INT(dy_sum) - HIH(entity->walk_dest_y);
    bound_y  = entity->ext.bounds.half_height;
    if (dy_delta < 0) {
        dy_delta = -dy_delta;
    }
    return bound_y >= dy_delta;
}

/* func_801A1AE4 */
/* Returns whether the area cell test rejects the cells ahead or an actor or party member stands there. */
/* func_801A1AE4 */
MATCH bool Actor_IsAheadBlocked(Actor* arg) {
    u8  route;
    s32 pos_x;
    s32 pos_y;
    s32 x;
    s32 y;

    route = arg->direction & 0x7;
    pos_x = arg->pos.x.fixed + g_FacingStepOffsets[route].x;
    x     = pos_x;
    pos_y = arg->pos.y.fixed + g_FacingStepOffsets[route].y;
    y     = pos_y;

    if ((Actor_CheckAheadCells(arg) & BYTE_MASK) != 0u) {
        return 1;
    }

    if (Actor_FindInRange(pos_x, pos_y, SELF(Actor)->voice_flags.scene_flag) == -1) {
        return Game_FindPartyMemberAt(x, y, SELF(Actor)->voice_flags.scene_flag) != -1;
    }

    return 1;
}

/* Route movement step table in main-exe data: one 8-byte record per route {x step, y step}. */

/* func_801A1BC0 */
MATCH static s32 Actor_CheckAheadCells(Actor* record) {
    Actor* work;
    u8     route;
    s32    xstep;
    s32    ystep;
    s32    steps;
    s32    x;
    s32    y;
    s32    result;
    s32    next_x;
    s32    next_y;

    work   = SELF(Actor);
    route  = work->direction & 0x7;
    xstep  = g_FacingStepOffsets[route].x;
    ystep  = g_FacingStepOffsets[route].y;
    next_x = record->pos.x.fixed + xstep * (steps = work->voice_flags.scene_flag + 1);
    x      = next_x;
    next_y = record->pos.y.fixed + ystep * steps;
    y      = next_y;

    if (work->voice_flags.scene_flag == 0u) {
        result = Actor_CheckAheadEdgeNarrow(x, y, route, route);
    } else {
        result = Actor_CheckAheadEdgeWide(x, y, route, route);
    }
    return result & BYTE_MASK;
}

/* Accumulates the blocked-cell and step-height probes across the edge the route faces. */
/* func_801A1C5C */
MATCH static s32 Actor_CheckAheadEdgeWide(s32 x, s32 y, s32 route, s32 unused) {
    u8  sum;
    s32 along;

    switch (route & BYTE_MASK) {
        case FACING_UP: {
            s32 row;

            along = FIX_INT(x);
            row   = FIX_INT(y) & HALF_MASK;
            sum   = AREA_CELL_BLOCKED(along & HALF_MASK, row);
            sum += AREA_CELL_BLOCKED((along + 1) & HALF_MASK, row);
            if (!(x & HALF_MASK)) {
                sum += AREA_CELL_BLOCKED((along - 1) & HALF_MASK, row);
            }
            sum += Area_IsStepTooHighAt(x, y);
            sum += Area_IsStepTooHighAt(x + COORD_HALF, y);
            sum += Area_IsStepTooHighAt(x - COORD_HALF, y);
            break;
        }
        case FACING_DOWN:
            if (y & HALF_MASK) {
                s32 col = FIX_INT(x);

                sum = AREA_CELL_BLOCKED(col & HALF_MASK, (FIX_INT(y) + 1) & HALF_MASK);
                sum += AREA_CELL_BLOCKED((col + 1) & HALF_MASK, (FIX_INT(y) + 1) & HALF_MASK);
                if (!(x & HALF_MASK)) {
                    sum += AREA_CELL_BLOCKED((col - 1) & HALF_MASK, (FIX_INT(y) + 1) & HALF_MASK);
                }
            } else {
                s32 row;

                along = FIX_INT(x);
                row   = FIX_INT(y) & HALF_MASK;
                sum   = AREA_CELL_BLOCKED(along & HALF_MASK, row);
                sum += AREA_CELL_BLOCKED((along + 1) & HALF_MASK, row);
                if (!(x & HALF_MASK)) {
                    sum += AREA_CELL_BLOCKED((along - 1) & HALF_MASK, row);
                }
            }
            sum += Area_IsStepTooHighAt(x, y);
            sum += Area_IsStepTooHighAt(x + COORD_HALF, y);
            sum += Area_IsStepTooHighAt(x - COORD_HALF, y);
            break;
        case FACING_RIGHT:
            if (x & HALF_MASK) {
                s32 col = (FIX_INT(x) + 1) & HALF_MASK;
                s32 row = FIX_INT(y);

                sum = AREA_CELL_BLOCKED(col, row & HALF_MASK);
                sum += AREA_CELL_BLOCKED(col, (row + 1) & HALF_MASK);
                if (!(y & HALF_MASK)) {
                    sum += AREA_CELL_BLOCKED(col, (row - 1) & HALF_MASK);
                }
            } else {
                s32 col = FIX_INT(x) & HALF_MASK;
                s32 row = FIX_INT(y);

                sum = AREA_CELL_BLOCKED(col, row & HALF_MASK);
                sum += AREA_CELL_BLOCKED(col, (row + 1) & HALF_MASK);
                if (!(y & HALF_MASK)) {
                    sum += AREA_CELL_BLOCKED(col, (row - 1) & HALF_MASK);
                }
            }
            sum += Area_IsStepTooHighAt(x, y);
            sum += Area_IsStepTooHighAt(x, y + COORD_HALF);
            sum += Area_IsStepTooHighAt(x, y - COORD_HALF);
            break;
        case FACING_LEFT: {
            s32 col = FIX_INT(x) & HALF_MASK;
            s32 row = FIX_INT(y);

            sum = AREA_CELL_BLOCKED(col, row & HALF_MASK);
            sum += AREA_CELL_BLOCKED(col, (row + 1) & HALF_MASK);
            if (!(y & HALF_MASK)) {
                sum += AREA_CELL_BLOCKED(col, (row - 1) & HALF_MASK);
            }
            sum += Area_IsStepTooHighAt(x, y);
            sum += Area_IsStepTooHighAt(x, y + COORD_HALF);
            sum += Area_IsStepTooHighAt(x, y - COORD_HALF);
            break;
        }
        default:
            sum = 1;
            break;
    }
    return sum != 0;
}

/* Accumulates the blocked-cell probes around a 16.16 point for the route's facing. */
/* func_801A1ED8 */
MATCH static s32 Actor_CheckAheadEdgeNarrow(s32 x, s32 y, s32 route, s32 unused) {
    u8 sum;

    switch (route & BYTE_MASK) {
        case FACING_UP: {
            s32 col = FIX_INT(x);
            s32 row = FIX_INT(y) & HALF_MASK;

            sum = AREA_CELL_BLOCKED(col & HALF_MASK, row);
            if (x & HALF_MASK) {
                sum += AREA_CELL_BLOCKED((col + 1) & HALF_MASK, row);
                sum += Area_CheckStepTooHigh(x & ~HALF_MASK, y);
                sum += Area_CheckStepTooHigh(x + COORD_HALF, y);
            }
            break;
        }
        case FACING_DOWN:
            if (y & HALF_MASK) {
                s32 col = FIX_INT(x);
                s32 row = (FIX_INT(y) + 1) & HALF_MASK;

                sum = AREA_CELL_BLOCKED(col & HALF_MASK, row);
                if (x & HALF_MASK) {
                    sum += AREA_CELL_BLOCKED((col + 1) & HALF_MASK, row);
                    sum += Area_CheckStepTooHigh(x & ~HALF_MASK, y);
                    sum += Area_CheckStepTooHigh(x + COORD_HALF, y);
                }
            } else {
                s32 col = FIX_INT(x);
                s32 row = FIX_INT(y) & HALF_MASK;

                sum = AREA_CELL_BLOCKED(col & HALF_MASK, row);
                if (x & HALF_MASK) {
                    sum += AREA_CELL_BLOCKED((col + 1) & HALF_MASK, row);
                    sum += Area_CheckStepTooHigh(x & ~HALF_MASK, y);
                    sum += Area_CheckStepTooHigh(x + COORD_HALF, y);
                }
            }
            break;
        case FACING_LEFT: {
            u16 column = FIX_INT(x);
            s32 row    = FIX_INT(y);

            sum = AREA_CELL_BLOCKED(column, row & HALF_MASK);
            if (y & HALF_MASK) {
                sum += AREA_CELL_BLOCKED(column, (row + 1) & HALF_MASK);
                sum += Area_CheckStepTooHigh(x, y & ~HALF_MASK);
                sum += Area_CheckStepTooHigh(x, y + COORD_HALF);
            }
            break;
        }
        case FACING_RIGHT:
            if (x & HALF_MASK) {
                u16 column = (FIX_INT(x) + 1) & HALF_MASK;
                s32 row    = FIX_INT(y);

                sum = AREA_CELL_BLOCKED(column, row & HALF_MASK);
                if (y & HALF_MASK) {
                    sum += AREA_CELL_BLOCKED(column, (row + 1) & HALF_MASK);
                    sum += Area_CheckStepTooHigh(x, y & ~HALF_MASK);
                    sum += Area_CheckStepTooHigh(x, y + COORD_HALF);
                }
            } else {
                u16 column = FIX_INT(x);
                s32 row    = FIX_INT(y);

                sum = AREA_CELL_BLOCKED(column, row & HALF_MASK);
                if (y & HALF_MASK) {
                    sum += AREA_CELL_BLOCKED(column, (row + 1) & HALF_MASK);
                    sum += Area_CheckStepTooHigh(x, y & ~HALF_MASK);
                    sum += Area_CheckStepTooHigh(x, y + COORD_HALF);
                }
            }
            break;
        default:
            sum = 1;
            goto done;
    }
    sum += Area_IsStepTooHighAt(x, y);
done:
    return sum != 0;
}
