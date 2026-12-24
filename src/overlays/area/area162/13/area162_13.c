#include "area162_13.h"

/* area162: the overlay's own code, ahead of the first recurring or proven edge. */

#include "overlays/area/shared/Area_UpdateEvent.inc.c"

#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_SampleDoorStart(void) {
    AREA_START_WORK_AT_ENTRY_CELL_BODY(g_AreaSample5DoorCells, -256);
}

/* The party-triggered screen slide shared by the area overlays. */

/* func_801F2DB8 */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenOffBottom.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"

/* area162: code that recurs in other area overlays. */

#include "overlays/area/shared/Area_SlideScreenUp.inc.c"

/* area162: code that recurs in other area overlays. */

/* func_801F30D4 */
#include "overlays/area/shared/Area_UpdateFloorQuad.inc.c"
