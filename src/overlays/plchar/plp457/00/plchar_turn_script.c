/* plp457: plchar turn script. */
#include "plp457_00.h"

/* func_801CE404 */
MATCH void PlChar_UpdateReiRouteMode(void) {
    g_PlCharReiRouteStepHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"
