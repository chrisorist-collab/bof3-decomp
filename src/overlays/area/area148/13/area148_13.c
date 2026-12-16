/* area148: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area148_13.h"
#include "overlays/area/shared/Area_WorldMapAdvanceWhenPartyNear.h"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F2C5C */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_CaerXhanLiftDoorStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/func_801F2C48.inc.c"

/* func_801F2CA0 */
MATCH void Area_LiftDoorStart(void) {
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
    COORD_INT(cell->pos.x) = AREA_PAYLOAD_FIELD(g_CaerXhanLiftDoorSpawns, u8, 0x2C, pair);
    COORD_INT(cell->pos.y) = AREA_PAYLOAD_FIELD(g_CaerXhanLiftDoorSpawns, u8, 0x2D, pair);
    COORD_INT(cell->pos.z) = AREA_PAYLOAD_FIELD(g_CaerXhanLiftDoorSpawns, u16, 0x0, pair);
    cell->gravity          = AREA_PAYLOAD_FIELD(g_CaerXhanLiftDoorSpawns, s32, 0x18, entry * 4);
    cell->screen_x         = AREA_PAYLOAD_FIELD(g_CaerXhanLiftDoorSpawns, u16, 0xC, pair);
    cell->sort_key         = AREA_PAYLOAD_FIELD(g_CaerXhanLiftDoorSpawns, u8, 0x38, entry);
    cell->header.step += 1;
    cell->screen_y = 0;
    AREA_ENTRY_CELL_AWAY_STEP(128, 1)
    Area_Update(0);
}

#include "overlays/area/shared/Area_ScreenSlide.inc.c"
