/* area162: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area162_13.h"

#include "overlays/area/shared/Area_UpdateEvent.inc.c"

#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_SampleDoorStart(void) {
    AREA_START_WORK_AT_ENTRY_CELL_BODY(g_AreaSample5DoorCells, -256);
}
