/* plp034: probe facing blocked. */
#include "plp034_00.h"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

#include "overlays/plchar/shared/PlChar_CheckFacingBlocked.inc.c"
/* func_801CFEAC */
PLCHAR_DEFINE_CHECK_FACING_BLOCKED(PlChar_CheckFacingBlocked);

/* func_801D0050 */
MATCH void PlChar_UpdateReiRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharReiRouteStepHandlers, step, g_Self);
}

/* func_801D0094 */
MATCH void PlChar_StartTurnRei(void) {
    CHAR_START_TURN(CHARACTER_FACING_BACK, CHARACTER_FACING_AWAY);
}
