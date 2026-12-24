#include "area163_13.h"

/* area163: the overlay's own code, ahead of the first recurring or proven edge. */

#include "overlays/area/shared/Area_UpdateEvent.inc.c"

#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_SampleDoorStart(void) {
    AREA_START_WORK_AT_ENTRY_CELL_BODY(g_AreaSample6DoorCells, 256);
}

/* The party-triggered screen slide shared by the area overlays. */

/* func_801F2DB8 */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"

/* area163: code that recurs in other area overlays. */

#include "overlays/area/shared/Area_SlideScreenDown.inc.c"

/* area163: code that recurs in other area overlays. */

/* func_801F30D4 */
#include "overlays/area/shared/Area_UpdateFloorQuad.inc.c"
