/* area147: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area147_13.h"
#include "overlays/area/shared/Area_WorldMapAdvanceWhenPartyNear.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C04 */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_HoneyRoomDoorStart(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s16    screen_y;

    work                   = SELF(Actor);
    entry                  = COORD_INT(work->pos.x);
    work->direction        = COORD_INT(work->pos.y) == 0;
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.x) = g_AreaHoneyRoomDoorCells[entry].x;
    COORD_INT(cell->pos.y) = g_AreaHoneyRoomDoorCells[entry].y;
    COORD_INT(cell->pos.z) = g_AreaHoneyRoomDoorHeights[entry];
    cell->screen_x         = g_AreaHoneyRoomDoorTileOffsets[entry];
    cell->sort_key         = g_AreaHoneyRoomDoorSortKeys[entry];
    cell->header.step += 1;
    cell->screen_y = 0;
    AREA_ENTRY_CELL_AWAY_STEP(128, 1)
    Area_Update(0);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ScreenSlide.inc.c"

/* D_801F358C */
PORT(const)
Callback g_AreaStepHandlers[AREA147_STEP_HANDLER_COUNT] = {
    Area_HoneyRoomDoorStart, Area_WorldMapAdvanceAreaWhenPartyNear, Area_SlideScreenToEdge,
    Area_ActorAdvanceOutsidePartyCell, Area_AdvanceCountdown};
