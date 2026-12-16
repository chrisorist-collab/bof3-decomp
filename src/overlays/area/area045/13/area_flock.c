#include "area045_13.h"

#include "overlays/area/shared/Area_DrawHUDValue.inc.c"

/* func_801F4178 */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F45CC */
MATCH static void Area_UpdateMode2(void) {
    SYS_DISPATCH_BYTE(g_AreaWyndiaWorldMapCloudModeHandlers, SELF(Actor)->header.mode);
}

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */
#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4610 */
MATCH void Area_StartCellActor(void) {
    AREA_START_CELL_ACTOR(D_801F4DA4, (D_801F4DA4 + 1))
}

#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateClouds.inc.c"
