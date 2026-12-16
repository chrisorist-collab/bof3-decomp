/* The screen slide and area update shared by the area overlays. */
#include "area168_13.h"

#include "overlays/area/shared/Area_SlideScreenDown16.inc.c"

/* Draws the area168 floor quad twice, once per sprite row: the corners start level with the
 * work record's ground, then each pass lifts them to the terrain and queues its cell primitive. */
/* func_801F3914 */
#include "overlays/area/shared/Area_UpdateTerrainPair.inc.c"

/* func_801F3914 */
MATCH void Area_Update(void) {
    AREA_UPDATE_TERRAIN_PAIR(g_MyriaMainHallTerrainScales, g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz =
                                                               (u16)COORD_INT(SELF(Actor)->pos.z) - 0x180;
                             g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz =
                                 (u16)COORD_INT(SELF(Actor)->pos.z));
}
