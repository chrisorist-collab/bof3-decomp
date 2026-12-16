/* plp457: plchar spawn actor. */
#include "plp457_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CF878 */
/* func_801CF8BC */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CF8BC */

/* D_801CF900 */
PORT(const)
Callback g_PlCharReiRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};
/* D_801CF90C */
PORT(const)
Callback g_PlCharMomoRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnMomo, PlChar_RunStepScriptMomo,
                                                              Actor_EndRoute};

/* D_801CF918 */
PORT(const)
Callback g_PlCharLinkSlotStepHandlers[PLCHAR_LINK_SLOT_STEPS] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot,
                                                                 PlChar_PollScriptRequest};

/* D_801CF924 */
PORT(const)
Callback g_PlCharRyuAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartNearestFacingTurn,
                                                                  PlChar_RunStepScriptRyuAdult, Actor_EndRoute};

/* D_801CF930 */
PORT(const)
Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS] = {PlChar_WalkStep, PlChar_RunFacingInteract,
                                                                         PlChar_AdvanceScript};
/* D_801CF93C */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdateReiRouteMode, PlChar_UpdateMomoRouteMode,
                                                          PlChar_UpdateRyuAdultRouteMode};
/* D_801CF948 */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {PlChar_ClearFieldMode, PlChar_UpdateLinkSlotMode,
                                                                  PlChar_RunWalkInteractMode};
