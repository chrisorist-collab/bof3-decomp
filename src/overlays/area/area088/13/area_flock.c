/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area088_13.h"

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F4CD8 */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_UrkanTapaMapFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F512C */
MATCH static void Area_DispatchMode(void) {
    SYS_DISPATCH_BYTE(g_AreaDispatchModeHandlers, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F5170 */
MATCH void Area_StartCellActor(void) {
    AREA_START_CELL_ACTOR(D_801F591C, D_801F591D);
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
