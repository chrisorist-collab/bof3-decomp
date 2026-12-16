/* area157: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area157_13.h"

/* area157's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaCaerXhanLockDoorStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_LockDoorInit(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;
    work                   = SELF(Actor);
    work->counter          = ((u16)COORD_INT(work->pos.y) >> 1) & 1;
    entry                  = COORD_INT(work->pos.x);
    pair                   = entry * 2;
    SELF(Actor)->direction = (COORD_INT(SELF(Actor)->pos.y) ^ 1) & 1;
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.x) = AREA_PAYLOAD_FIELD(g_AreaCaerXhanLockDoorSpawns, u8, 0, pair);
    COORD_INT(cell->pos.y) = AREA_PAYLOAD_FIELD(g_AreaCaerXhanLockDoorSpawns, u8, 1, pair);
    COORD_INT(cell->pos.z) = AREA_PAYLOAD_FIELD(g_AreaCaerXhanLockDoorSpawns, u16, 0x20, pair);
    cell->screen_y         = 0;
    cell->header.step += 1;
    AREA_ENTRY_CELL_AWAY_STEP(256, 1)
    Area_Update();
}

/* func_801F2DEC */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"
