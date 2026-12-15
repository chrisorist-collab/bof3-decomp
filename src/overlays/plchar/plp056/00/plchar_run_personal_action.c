/* plp056: run personal action. */
#include "plp056_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CF934 */
MATCH void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CF954 */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionStepHandlers, step, g_Self);
}

/* func_801CF998 */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubStepHandlers, sub_step, g_Self);
}

/* func_801CF9DC */
MATCH void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(PlChar_CheckFacingBlocked, PlChar_CheckFacingClearance);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.inc.c"
