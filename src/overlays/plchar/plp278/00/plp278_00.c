/* plp278: player character field program. */
#include "plp278_00.h"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.inc.c"

/* func_801CE404 */
MATCH void PlChar_UpdateGarrRouteMode(void) {
    g_PlCharGarrRouteStepHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurnGarr.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScriptGarr.inc.c"

/* func_801CE610 */
MATCH void PlChar_UpdateGarrFieldTaskMode(void) {
    SYS_DISPATCH_TASK(g_PlCharGarrFieldTaskStepHandlers, step, g_Self);
}

/* func_801CE654 */
static s8  PlChar_FindGarrActorSlot(void);
static s32 PlChar_FollowerInReach(u8 index);
static s32 PlChar_CheckFacingFollower(u8 index);

/* Shared code, placed here for link order. */

/* func_801CE654 */
MATCH void PlChar_RunGarrFieldTask(void) {
    PLCHAR_RUN_GARR_FIELD_TASK(PlChar_CheckFacingFollower);
}

/* func_801CE8AC */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_TickPauseTimer.inc.c"

/* func_801CE8AC */

#include "overlays/plchar/shared/PlChar_FollowerInReach.h"

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_CheckFacingFollower.inc.c"

/* func_801CEBFC */
MATCH void PlChar_UpdateRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CEE30 */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.inc.c"

/* func_801CF1C0 */
MATCH void PlChar_RunFacingInteract(void){PLCHAR_RUN_FACING_CHECK()}
#include "overlays/plchar/shared/PlChar_AdvanceScript.inc.c"

#include "overlays/plchar/shared/PlChar_PickUpCell.inc.c"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CF858 */
MATCH void PlChar_UpdateNinaAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharNinaAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.inc.c"

/* func_801CFA64 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_ClaimSpawnedSlotStep.h"

/* func_801CFAA8 */
MATCH void PlChar_StartSpawnedActorTurn(void) {
    PlChar_ClaimSpawnedSlotStep();
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.inc.c"

/* func_801CFC2C */
/* func_801CFC70 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFC70 */

/* D_801CFCB4 */
PORT(const)
Callback g_PlCharGarrRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnGarr, PlChar_RunStepScriptGarr,
                                                              Actor_EndRoute};

/* D_801CFCC0 */
PORT(const)
Callback g_PlCharGarrFieldTaskStepHandlers[PLCHAR_GARR_FIELD_STEPS] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

/* D_801CFCC8 */
PORT(const)
Callback g_PlCharRyuAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartFacingTurn, PlChar_RunStepScript,
                                                                  Actor_EndRoute};

/* D_801CFCD4 */
PORT(const)
Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS] = {PlChar_WalkStep, PlChar_RunFacingInteract,
                                                                         PlChar_AdvanceScript};

/* D_801CFCE0 */
PORT(const)
Callback g_PlCharNinaAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurn, PlChar_RunStepScriptNinaAdult,
                                                                   Actor_EndRoute};

/* D_801CFCEC */
PORT(const)
Callback g_PlCharSpawnedActorTurnStepHandlers[PLCHAR_SPAWN_TURN_STEPS] = {PlChar_StartSpawnedActorTurn,
                                                                          PlChar_ClearModeIfSlotFree};
/* D_801CFCF4 */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdateGarrRouteMode, PlChar_UpdateRyuAdultRouteMode,
                                                          PlChar_UpdateNinaAdultRouteMode};
/* D_801CFD00 */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {
    PlChar_UpdateGarrFieldTaskMode, PlChar_RunWalkInteractMode, PlChar_RunSpawnedActorTurnMode};
