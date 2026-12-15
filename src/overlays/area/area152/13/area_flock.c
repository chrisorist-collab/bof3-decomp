/* The flock of birds and the world map clouds shared by the area overlays. */
#include "area152_13.h"

#include "overlays/area/shared/Area_DrawHUDBanner.inc.c"

/* func_801F4038 */
MATCH static void Area_UpdateMode_801F4038(void) {
    SYS_DISPATCH_BYTE(D_801F4E04, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F448C */
MATCH static void Area_UpdateMode_801F448C(void) {
    SYS_DISPATCH_BYTE(D_801F4E28, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */

#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F44D0 */
MATCH void Area_WorldMapStartCellActor(void) {
    AREA_START_CELL_ACTOR(D_801F4C48, (D_801F4C48 + 1))
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
