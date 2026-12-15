/* The route request of an actor. */
#include "engine/game/00/game_00.h"

/* func_801B5BDC */
MATCH void Actor_RequestRoute(u8 route_index) {
    u32 index;

    if (!(g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP)) {
        Script_Request(route_index);
        return;
    }
    index = route_index * 2;
    Script_Request(s_RouteStepScratch[index]);
    SELF(Actor)->mirror = s_RouteStepScratch[index + 1];
}

/* func_801B5C54 */
MATCH void* Actor_FindExamineRecord(void) {
    Actor*    work;
    AreaLoad* entry;
    TileRun*  run;
    TileRun*  current;
    s32       index;
    s32       sub;
    s32       limit;
    s32       i;
    s32       pos;
    s32       x;
    s32       y;
    s32       origin;
    s8        delta;

    entry = (AreaLoad*)g_AreaLoads[g_GameArea.area_id];
    index = entry->last_run;
    run   = (TileRun*)entry->tile_runs;
    PORT(if (run == NULL) { return NULL; })
    if (index < 0)
        return NULL;
    work    = SELF(Actor);
    /* Spelled run - -index: retail adds the scaled index before the base (&run[index] swaps the addu). */
    current = run - -index;
    for (; index >= 0; index--, current--) {
        sub = current->length - 1;
        run = current;
        for (; sub >= 0; sub--) {
            if (work->voice_flags.scene_flag == 0) {
                limit = 1;
                pos   = work->direction * 2;
                /* FAKE: volatile u8 reads keep retail's lbu + sll/sra pair; an s8 read folds to lb (63.57%). */
                x     = (u16)COORD_INT(work->pos.x) + (s8)((volatile u8*)g_FacingCellSteps)[pos];
                y     = (u16)COORD_INT(work->pos.y) + (s8)((volatile u8*)g_FacingCellStepsY)[pos];
                if (COORD_FRAC(work->pos.x) == 0)
                    limit = (COORD_FRAC(work->pos.y) != 0);
            } else {
                delta  = g_FacingCellSteps[work->direction][0];
                origin = COORD_INT(work->pos.x);
                if (delta == 1)
                    x = origin + 2;
                else
                    x = origin + delta;
                delta  = g_FacingCellSteps[work->direction][1];
                origin = COORD_INT(work->pos.y);
                if (delta == 1)
                    y = origin + 2;
                else
                    y = origin + delta;
                if ((work->direction == FACING_UP) || (work->direction == FACING_DOWN))
                    limit = (COORD_FRAC(work->pos.x) != 0);
                else
                    limit = (COORD_FRAC(work->pos.y) != 0);
            }
            for (i = 0; i <= limit; i++) {
                if (((run->flags & TILE_RUN_FLAG_VERTICAL) && (x & BYTE_MASK) == run->x &&
                     (y & BYTE_MASK) == run->y + sub) ||
                    (!(run->flags & TILE_RUN_FLAG_VERTICAL) && (x & BYTE_MASK) == run->x + sub &&
                     (y & BYTE_MASK) == run->y))
                    return run;
                if ((work->direction == FACING_UP) || (work->direction == FACING_DOWN))
                    x += 1;
                else
                    y += 1;
            }
        }
    }
    return NULL;
}
