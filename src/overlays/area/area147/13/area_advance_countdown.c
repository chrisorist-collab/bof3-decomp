/* The countdown step and area update shared by the area overlays. */
#include "area147_13.h"

#include "overlays/area/shared/Area_AdvanceCountdown.inc.c"

/* Draws the area147 floor quad once per part row, then the extra quad the work
 * record's unk_32 row selects, and queues each cell primitive. */
/* func_801F313C */
#include "overlays/area/shared/Area_UpdateFloorPair.inc.c"

/* func_801F313C */
MATCH void Area_Update(s32 arg) {
    AREA_UPDATE_FLOOR_PAIR(0x180, (u8*)g_AreaHoneyRoomFloorPartTiles,
                           (SELF(Actor)->direction << 21) | AREA147_FLOOR_PART_WORD | ((s16)SELF(Actor)->screen_x + i),
                           g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz =
                               (u16)COORD_INT(SELF(Actor)->pos.z) - 0x140,
                           g_AreaHoneyRoomFloorPartTiles);
}
