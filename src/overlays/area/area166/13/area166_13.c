/* area166: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area166_13.h"

/* func_801F2C04 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSample10DoorStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_SampleDoorStart(void) {
    AREA_START_WORK_AT_ENTRY_CELL_BODY(g_AreaSample10DoorCells, -256);
}
