#include "area161_13.h"

/* area161: the overlay's own code, ahead of the first recurring or proven edge. */

/* func_801F2C04 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSample4DoorStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_SampleDoorStart(void) {
    AREA_START_WORK_AT_ENTRY_CELL_BODY(g_AreaSample4DoorCells, -256);
}

/* The party-triggered screen slide shared by the area overlays. */

/* func_801F2DB8 */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenOffBottom.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"

/* The screen slide and area update shared by the area overlays. */

#include "overlays/area/shared/Area_SlideScreenUp.inc.c"

#include "overlays/area/shared/Area_FloorQuad.inc.c"

/* func_801F30D4 */
MATCH void Area_Update(void) {
    AREA_DRAW_FLOOR_QUAD((SELF(Actor)->direction << 21) | 0x150010F | (SELF(Actor)->direction == 0 ? 0x10000 : 0));
}
