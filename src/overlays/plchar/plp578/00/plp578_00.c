/* plp578: player character field program. */
#include "plp578_00.h"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

/* func_801CE404 */
MATCH void PlChar_UpdateMomoRouteMode(void) {
    g_PlCharMomoRouteStepHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurnMomo.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScriptMomo.inc.c"

/* func_801CE610 */
MATCH void PlChar_UpdateLinkSlotMode(void) {
    SYS_DISPATCH_TASK(g_PlCharLinkSlotStepHandlers, step, g_Self);
}

/* func_801CE654 */
MATCH void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_LinkSlotRequests.inc.c"

/* func_801CEA00 */
MATCH void PlChar_UpdateRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CEC34 */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.inc.c"

/* func_801CEFC4 */
MATCH void PlChar_RunFacingInteract(void){PLCHAR_RUN_FACING_CHECK()}
#include "overlays/plchar/shared/PlChar_AdvanceScript.inc.c"

#include "overlays/plchar/shared/PlChar_PickUpCell.inc.c"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CF65C */
MATCH void PlChar_UpdateNinaAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharNinaAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"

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
