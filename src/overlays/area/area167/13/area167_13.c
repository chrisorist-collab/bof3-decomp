/* area167: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area167_13.h"

/* func_801F2C88 */
MATCH static void Area_MyriaWorkersLiftUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaWorkersLiftStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2CCC */
MATCH void Area_MyriaWorkersLiftStart(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;
    s32    height;

    work                          = SELF(Actor);
    entry                         = COORD_INT(work->pos.x);
    pair                          = entry * 2;
    work->direction               = COORD_INT(work->pos.y) == 0;
    cell                          = SELF(Actor);
    COORD_INT(cell->pos.x)        = AREA167_ENTRY_TABLE(u8, 0x18, pair);
    COORD_INT(cell->pos.y)        = AREA167_ENTRY_TABLE(u8, 0x19, pair);
    height                        = Area_HeightSample(cell->pos.x.fixed, cell->pos.y.fixed);
    COORD_INT(SELF(Actor)->pos.z) = -height / 2 - AREA167_ENTRY_TABLE(u16, 0x00, pair);
    SELF(Actor)->gravity          = AREA167_ENTRY_TABLE(s32, 0x08, entry * 4);
    SELF(Actor)->screen_y         = 0;
    SELF(Actor)->header.step += 1;
    AREA_ENTRY_CELL_AWAY_STEP(0x80, 1)
    Area_Update();
}
