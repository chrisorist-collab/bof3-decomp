#include "engine/game/00/game_00.h"
#include "engine/area/action/AreaAction_Roll.inc.c"

/* D_80195ED4 */
PORT(const)
AreaActionStepHandlers g_AreaActionStepHandlers = {
    AreaAction_RollStep, AreaAction_ShowSmallZenny, AreaAction_ShowLargeZenny, AreaAction_End, AreaAction_WaitMessage,
};

/* D_80195EE8 */
#define AREA_ACTION_STEP_GAP_BYTES 4
/* D_80195EE8 */
static u8 s_gap_80195EE8[AREA_ACTION_STEP_GAP_BYTES] = {0};

/* func_801ACF2C */
MATCH void AreaAction_RollStep(void) {
    AreaAction_Roll(3);
}
