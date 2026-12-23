#include "area166_13.h"

/* area166: the overlay's own code, ahead of the first recurring or proven edge. */

/* func_801F2C04 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaSample10DoorStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_SampleDoorStart(void) {
    AREA_START_WORK_AT_ENTRY_CELL_BODY(g_AreaSample10DoorCells, -256);
}

/* The party-triggered screen slide shared by the area overlays. */

/* func_801F2DB8 */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenOffBottom.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"

/* area166: code that recurs in other area overlays. */

#include "overlays/area/shared/Area_SlideScreenUp.inc.c"

/* area166: code that recurs in other area overlays. */

#include "overlays/area/shared/Area_FloorQuad.inc.c"

/* func_801F30D4 */
MATCH void Area_Update(void) {
    AREA_DRAW_FLOOR_QUAD((SELF(Actor)->direction << 21) | 0x151010F);
}

/* func_801F3418 */
MATCH static void Area_RunSampleGate(void) {
    SYS_DISPATCH_BYTE(g_AreaSample10GateStepHandlers, SELF(Actor)->header.step);
}

/* func_801F345C */
MATCH void Area_SampleGateStart(void) {
    Actor* scratch;
    Actor* work;
    s32    index;
    s16    screen_y;

    scratch                = SELF(Actor);
    index                  = COORD_INT(scratch->pos.x);
    scratch->direction     = (COORD_INT(scratch->pos.y) == 0);
    work                   = SELF(Actor);
    COORD_INT(work->pos.x) = g_AreaSample10GateTargets[index].x;
    COORD_INT(work->pos.y) = g_AreaSample10GateTargets[index].y;
    COORD_INT(work->pos.z) = -128;

    if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD(COORD_INT(work->pos.y) + 1) | COORD_HALF)) > COORD_HALF) {
        goto reset;
    }
    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x))) > TO_COORD(1) &&
        abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x) + 1)) > TO_COORD(1)) {
        goto reset;
    }
    screen_y       = -256;
    work->screen_y = screen_y;
    work->header.step++;
    return;

reset:
    SELF(Actor)->screen_y    = 0;
    SELF(Actor)->header.step = 3;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorAdvanceTimer.inc.c"

/* func_801F35B8 */
MATCH void Area_SampleGateClose(void) {
    u16 screen_y;

    screen_y              = SELF(Actor)->screen_y + 16;
    SELF(Actor)->screen_y = screen_y;
    if ((screen_y << 0x10) >= 0) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        SELF(Actor)->header.step += 1;
    }
    Area_Update();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

/* func_801F3674 */
MATCH void Area_AnswerSampleConfirm(void) {
    AREA_ANSWER_INN_OR_PICK_SPEC(g_AreaSample10AnswerArgs);
}
