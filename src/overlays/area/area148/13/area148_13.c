/* area148: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area148_13.h"
#include "overlays/area/shared/Area_WorldMapAdvanceWhenPartyNear.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C5C */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_CaerXhanLiftDoorStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2CA0 */
MATCH void Area_LiftDoorStart(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s16    screen_y;
    work                   = SELF(Actor);
    entry                  = COORD_INT(work->pos.x);
    work->direction        = COORD_INT(work->pos.y) == 0;
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.x) = g_CaerXhanLiftDoorCells[entry].x;
    COORD_INT(cell->pos.y) = g_CaerXhanLiftDoorCells[entry].y;
    COORD_INT(cell->pos.z) = g_CaerXhanLiftDoorHeights[entry];
    cell->gravity          = g_CaerXhanLiftDoorTileOffsets[entry];
    cell->screen_x         = g_CaerXhanLiftDoorScreenX[entry];
    cell->sort_key         = g_CaerXhanLiftDoorSortKeys[entry];
    cell->header.step += 1;
    cell->screen_y = 0;
    AREA_ENTRY_CELL_AWAY_STEP(128, 1)
    Area_Update(0);
}

#include "overlays/area/shared/Area_ScreenSlide.inc.c"
