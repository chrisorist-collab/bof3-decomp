/* plp457: run step script. */
#include "plp457_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CE610 */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CE620 */
MATCH void PlChar_UpdateMomoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharMomoRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnMomo.inc.c"
