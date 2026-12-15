/* plp27a: plchar. */
#include "plp27a_00.h"

/* func_801CE404 */
MATCH void PlChar_UpdateGarrRouteMode(void) {
    g_PlCharGarrRouteStepHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"
