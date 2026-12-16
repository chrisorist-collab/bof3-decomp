#define FAKE_DECL_SELF_VOLATILE
#include "engine/slus/slus.h"
#include "hooks/viewport.h"
#include "platform/platform.h"

/* Projects the area position through the GTE and registers visible actors. */
/* func_8015A9A4 */
MATCH void Actor_ProjectVisible(void) {
    SVECTOR vec;
    s16     sxy[SCREEN_AXIS_COUNT];
    Actor*  task;
    Actor*  actor;
    Actor*  view;
    s32     dx;
    s32     dy;
    u32     sum;
    u16     key;
    u16     cell;
    s32     x;
    s32     pad;
    u16     sy;

    task = SELF(Actor);
    dx   = COORD_INT(task->pos.x) - g_AreaTileOriginX;
    dy   = COORD_INT(task->pos.y) - g_AreaTileOriginY;
    if (COORD_FRAC(task->pos.x) != 0) {
        dy++;
    }
    /* FAKE: keeps dx in its own pseudo so the x delta loads first, as in Area_CellAddPrim; pure C best 11 rows. */
    FAKE(dx++; dx--);
    sum = dx + dy;
    /* FAKE: stops sched1 from sinking sum = dx + dy past the g_Self reload; pure C best 5 rows. */
    FAKE_ORDER_FENCE();
    if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
        cell = sum + 1;
    } else {
        cell = sum;
    }
    actor           = SELF(Actor);
    task->sort_key  = cell;
    key             = (actor->sort_key + (s8)actor->range_54.table[1]) << 8;
    actor->sort_key = key;
    if (g_AreaDrawMode == GFX_LAYER_BATTLE_SCENE) {
        if (g_AreaBattleSortX != 0) {
            actor->sort_key = key | ((actor->pos.x.fixed >> 15) & BYTE_MASK);
        } else {
            actor->sort_key = key | ((actor->pos.y.fixed >> 15) & BYTE_MASK);
        }
    } else {
        actor->sort_key = key | ((((u16)COORD_INT(actor->pos.z) >> 5) & BYTE_MASK) ^ 0x80);
    }
    if (!(SELF(Actor)->range_54.table[3] & 0x10)) {
        Actor_ReadValue();
    }
    view = SELF(Actor);
    setVector(&vec, (view->pos.x.fixed >> 9) - 0x4000, (view->pos.y.fixed >> 9) - 0x4000, -COORD_INT(view->pos.z) / 2);
    gte_ldv0(&vec);
    gte_rtps();
    gte_stsxy(sxy);
    gte_stszotz(&SELF(Actor)->screen_depth);
    actor           = SELF(Actor);
    actor->screen_x = sxy[0];
    sy              = sxy[1];
    actor->screen_y = sy;
    pad             = (actor->range_54.table[3] >> 3) & 1;
    x               = (s16)actor->screen_x;
    DECOMP_WS_ACTOR_CULL(actor, x, sy, g_ActorCullMargins[pad].right, g_ActorCullMargins[pad].left,
                         g_ActorCullMargins[pad].bottom, g_ActorCullMargins[pad].top);
    sum = g_AreaGridActorCount;
    if ((sum & BYTE_MASK) < AREA_GRID_ACTOR_CAPACITY) {
        g_AreaGridActorCount              = sum + 1;
        g_AreaGridActors[sum & BYTE_MASK] = (sptr)g_Self;
    }
}
