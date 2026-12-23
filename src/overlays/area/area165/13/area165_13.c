#include "area165_13.h"

/* area165: the overlay's own code, ahead of the first recurring or proven edge. */

/* func_801F2C04 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSample9DoorStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_SampleDoorStart(void) {
    AREA_START_WORK_AT_ENTRY_CELL_BODY(g_AreaSample9DoorCells, 256);
}

/* The party-triggered screen slide shared by the area overlays. */

/* func_801F2DB8 */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"

/* area165: code that recurs in other area overlays. */

#include "overlays/area/shared/Area_SlideScreenDown.inc.c"

/* area165: code that recurs in other area overlays. */

/* func_801F30D4 */
#include "overlays/area/shared/Area_UpdateFloorQuad.inc.c"

/* func_801F3418 */
MATCH static void Area_RunSampleGate(void) {
    SYS_DISPATCH_BYTE(g_AreaSample9GateStepHandlers, SELF(Actor)->header.step);
}

/* func_801F345C */
MATCH void Area_SampleGateStart(void) {
    Actor* work;
    Actor* check;
    s32    index;
    s32    next_x;
    s32    next_y;
    u8     state;

    work                    = SELF(Actor);
    work->direction         = COORD_INT(work->pos.y) == 0;
    index                   = COORD_INT(work->pos.x);
    check                   = SELF(Actor);
    next_x                  = g_AreaSample9GateTargets[index].x;
    COORD_INT(check->pos.x) = next_x;
    next_y                  = g_AreaSample9GateTargets[index].y;
    state                   = check->header.step;
    COORD_INT(check->pos.z) = -128;
    check->screen_y         = 256;
    COORD_INT(check->pos.y) = next_y;
    check->header.step      = state + 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorAdvanceTimer.inc.c"

/* func_801F3518 */
MATCH void Area_SampleGateClose(void) {
    u16 screen_y;

    screen_y              = SELF(Actor)->screen_y - 0x10;
    SELF(Actor)->screen_y = screen_y;
    if ((screen_y << 0x10) <= 0) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        SELF(Actor)->header.step += 1;
    }
    Area_Update();
}
