/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area087_13.h"

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F41A8 */
MATCH static void Area_RunFlockMode(void) {
    SYS_DISPATCH_BYTE(g_AreaRhapalaFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F45FC */
#define AREA_DISPATCH_MODE_HANDLERS g_AreaRhapalaCellActorModeHandlers
#include "overlays/area/shared/Area_DispatchMode.inc.c"

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4640 */
MATCH void Area_StartCellActor(void) {
    AREA_START_CELL_ACTOR(D_801F4DD4, D_801F4DD5);
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
