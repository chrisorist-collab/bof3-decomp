/* plp678: run personal action. */
#include "plp678_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CE610 */
MATCH void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CE630 */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionStepHandlers, step, g_Self);
}

/* func_801CE674 */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubStepHandlers, sub_step, g_Self);
}

/* func_801CE6B8 */
MATCH void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(PlChar_CheckFacingBlocked, PlChar_CheckFacingClearance);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.inc.c"
