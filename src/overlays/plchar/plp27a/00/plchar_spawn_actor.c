/* plp27a: spawn actor. */
#include "plp27a_00.h"

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.inc.c"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CF858 */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF868 */
MATCH static void PlChar_ClearCharacterMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF878 */
/* func_801CF8BC */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CF8BC */

/* D_801CF900 */
PORT(const)
Callback g_PlCharGarrRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurn, PlChar_RunStepScriptGarr,
                                                              Actor_EndRoute};

/* D_801CF90C */
PORT(const)
Callback g_PlCharGarrFieldTaskStepHandlers[PLCHAR_GARR_FIELD_STEPS] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

/* D_801CF914 */
PORT(const)
Callback g_PlCharRyuAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartFacingTurn, PlChar_RunStepScript,
                                                                  Actor_EndRoute};

/* D_801CF920 */
PORT(const)
Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS] = {PlChar_WalkStep, PlChar_RunFacingInteract,
                                                                         PlChar_AdvanceScript};
/* D_801CF92C */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdateGarrRouteMode, PlChar_UpdateRyuAdultRouteMode,
                                                          PlChar_ClearFieldMode};
/* D_801CF938 */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {
    PlChar_UpdateGarrFieldTaskMode, PlChar_RunWalkInteractMode, PlChar_ClearCharacterMode};
