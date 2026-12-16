/* area169: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area169_13.h"

/* func_801F2C04 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaHealDoorStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_HealDoorStart(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;
    work                   = SELF(Actor);
    entry                  = COORD_INT(work->pos.x);
    pair                   = entry * 2;
    work->direction        = COORD_INT(work->pos.y) == 0;
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.x) = AREA_PAYLOAD_FIELD(g_AreaHealDoorSpawns, u8, 4, pair);
    COORD_INT(cell->pos.y) = AREA_PAYLOAD_FIELD(g_AreaHealDoorSpawns, u8, 5, pair);
    COORD_INT(cell->pos.z) = AREA_PAYLOAD_FIELD(g_AreaHealDoorSpawns, u16, 0, pair);
    cell->screen_y         = 0;
    cell->header.step += 1;
    AREA_ENTRY_CELL_AWAY_STEP(192, 1)
    Area_Update();
}

/* func_801F2DCC */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"
