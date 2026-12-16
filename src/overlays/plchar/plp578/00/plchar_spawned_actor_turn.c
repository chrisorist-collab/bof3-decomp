/* plp578: spawned actor turn. */
#include "plp578_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.inc.c"

/* func_801CF868 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
}

/* func_801CF8AC */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_StartSpawnedActorTurn.inc.c"

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.inc.c"

/* func_801CFA30 */
/* func_801CFA74 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFA74 */

/* D_801CFAB8 */
PORT(const)
Callback g_PlCharMomoRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnMomo, PlChar_RunStepScriptMomo,
                                                              Actor_EndRoute};

/* D_801CFAC4 */
PORT(const)
Callback g_PlCharLinkSlotStepHandlers[PLCHAR_LINK_SLOT_STEPS] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot,
                                                                 PlChar_PollScriptRequest};

/* D_801CFAD0 */
PORT(const)
Callback g_PlCharRyuAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartFacingTurn, PlChar_RunStepScript,
                                                                  Actor_EndRoute};

/* D_801CFADC */
PORT(const)
Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS] = {PlChar_WalkStep, PlChar_RunFacingInteract,
                                                                         PlChar_AdvanceScript};

/* D_801CFAE8 */
PORT(const)
Callback g_PlCharNinaAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurn, PlChar_RunStepScriptNinaAdult,
                                                                   Actor_EndRoute};

/* D_801CFAF4 */
PORT(const)
Callback g_PlCharSpawnedActorTurnStepHandlers[PLCHAR_SPAWN_TURN_STEPS] = {PlChar_StartSpawnedActorTurn,
                                                                          PlChar_ClearModeIfSlotFree};
/* D_801CFAFC */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdateMomoRouteMode, PlChar_UpdateRyuAdultRouteMode,
                                                          PlChar_UpdateNinaAdultRouteMode};
/* D_801CFB08 */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {PlChar_UpdateLinkSlotMode, PlChar_RunWalkInteractMode,
                                                                  PlChar_RunSpawnedActorTurnMode};
