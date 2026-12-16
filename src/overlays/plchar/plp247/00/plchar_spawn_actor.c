/* plp247: plchar spawn actor. */
#include "plp247_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CFA74 */
/* func_801CFAB8 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFAB8 */

/* D_801CFAFC */
PORT(const)
Callback g_PlCharGarrRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnGarr, PlChar_RunStepScriptGarr,
                                                              Actor_EndRoute};

/* D_801CFB08 */
PORT(const)
Callback g_PlCharGarrFieldTaskStepHandlers[PLCHAR_GARR_FIELD_STEPS] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

/* D_801CFB10 */
PORT(const)
Callback g_PlCharReiRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};

/* D_801CFB1C */
PORT(const)
Callback g_PlCharRyuAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartFacingTurn, PlChar_RunStepScriptRyuAdult,
                                                                  Actor_EndRoute};

/* D_801CFB28 */
PORT(const)
Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS] = {PlChar_WalkStep, PlChar_RunFacingInteract,
                                                                         PlChar_AdvanceScript};
/* D_801CFB34 */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdateGarrRouteMode, PlChar_UpdateReiRouteMode,
                                                          PlChar_UpdateRyuAdultRouteMode};
/* D_801CFB40 */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {PlChar_UpdateGarrFieldTaskMode, PlChar_ClearFieldMode,
                                                                  PlChar_RunWalkInteractMode};
