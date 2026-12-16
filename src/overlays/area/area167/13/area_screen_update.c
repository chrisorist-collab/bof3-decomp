/* The screen slide and area update shared by the area overlays. */
#include "area167_13.h"

#include "overlays/area/shared/Area_SlideScreenDown16.inc.c"

/* Draws the area167 floor quad twice, once per sprite row: the four corner vectors the GTE
 * projects, the row's screen scale, and the cell primitive before and after each quad. */
/* func_801F31BC */
#include "overlays/area/shared/Area_UpdateTerrainPair.inc.c"

/* func_801F31BC */
MATCH void Area_Update(void) {
    AREA_UPDATE_TERRAIN_PAIR(g_AreaMyriaWorkersTerrainScales, (void)0);
}
