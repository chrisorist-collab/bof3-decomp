/* The countdown step and area update shared by the area overlays. */
#include "area148_13.h"

#include "overlays/area/shared/Area_AdvanceCountdown.inc.c"

/* Draws the area148 floor quad once per part row, then the extra quad the work
 * record's unk_32 row selects, and queues each part's cell primitive. */
/* func_801F31AC */
#include "overlays/area/shared/Area_UpdateFloorPair.inc.c"

/* func_801F31AC */
MATCH void Area_Update(s32 arg) {
    AREA_UPDATE_FLOOR_PAIR(SELF(Actor)->screen_x, ((u8*)g_CaerXhanLiftFloorPartTiles),
                           (SELF(Actor)->direction << 21) | (SELF(Actor)->gravity + i), (void)0,
                           g_CaerXhanLiftFloorPartTiles);
}
