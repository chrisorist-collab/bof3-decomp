/* plp678: player character field program. */
#include "plp678_00.h"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

/* func_801CE404 */
MATCH void PlChar_UpdatePecoRouteMode(void) {
    g_PlCharPecoRouteStepHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"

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

#include "overlays/plchar/shared/PlChar_PaletteFacingScripts.inc.c"

static void PlChar_SpawnLinkedActor(u8 type, s32 x, s32 y, s32 cell_code);

/* func_801CEC28 */
MATCH s32 PlChar_SpawnLinkedFromCell(s16 x, s16 y) {
    CHAR_PROBE_CELL_CODE(PlChar_SpawnLinkedActor);
}

/* func_801CEE34 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_SpawnLinkedActor.inc.c"

/* func_801CEF20 */
MATCH void PlChar_RunFacingTurnSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharFacingTurnSubStepHandlers, sub_step, g_Self);
}

/* func_801CEF64 */
MATCH void PlChar_StartLinkedFacingTurn(void) {
    CHAR_START_FACING_TURN(PlChar_CheckFacingClearance);
}

#include "overlays/plchar/shared/PlChar_ReleaseSpawnedActor.inc.c"

#include "overlays/plchar/shared/PlChar_CheckFacingBlocked.inc.c"
/* func_801CF1A4 */
PLCHAR_DEFINE_CHECK_FACING_BLOCKED(PlChar_CheckFacingBlocked);

/* func_801CF348 */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801CF4AC */
MATCH void PlChar_UpdateRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.inc.c"

/* func_801CF6E0 */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.inc.c"

/* func_801CFA70 */
MATCH void PlChar_RunFacingInteract(void){PLCHAR_RUN_FACING_CHECK()}
#include "overlays/plchar/shared/PlChar_AdvanceScript.inc.c"

#include "overlays/plchar/shared/PlChar_PickUpCell.inc.c"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801D0108 */
MATCH void PlChar_UpdateNinaAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharNinaAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnNinaAdult.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScriptNinaAdult.inc.c"

/* func_801D0314 */
MATCH void PlChar_RunSpawnedActorTurnMode(void) {
    SYS_DISPATCH_TASK(g_PlCharSpawnedActorTurnStepHandlers, step, g_Self);
}

/* func_801D0358 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_StartSpawnedActorTurn.inc.c"

#include "overlays/plchar/shared/PlChar_ClearModeIfSlotFree.inc.c"

/* func_801D04DC */
/* func_801D0520 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0520 */

/* D_801D0564 */
PORT(const)
Callback g_PlCharPecoRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurn, PlChar_RunStepScript,
                                                              PlChar_RunAnimation};
/* D_801D0570 */
PORT(const)
Callback g_PlCharPersonalActionStepHandlers[PLCHAR_PERSONAL_ACTION_STEPS] = {PlChar_RunPersonalActionSubMode,
                                                                             PlChar_RunFacingTurnSubMode};
/* D_801D0578 */
PORT(const)
Callback g_PlCharPersonalActionSubStepHandlers[PLCHAR_PERSONAL_ACTION_SUBSTEPS] = {
    PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript,
    PlChar_ClearSlotRefIfUnused};
/* D_801D058C */
PORT(const)
Callback g_PlCharFacingTurnSubStepHandlers[PLCHAR_FACING_TURN_SUBSTEPS] = {
    PlChar_StartLinkedFacingTurn, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};

/* D_801D0598 */
PORT(const)
Callback g_PlCharRyuAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartFacingTurn, PlChar_RunStepScriptRyuAdult,
                                                                  Actor_EndRoute};

/* D_801D05A4 */
PORT(const)
Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS] = {PlChar_WalkStep, PlChar_RunFacingInteract,
                                                                         PlChar_AdvanceScript};

/* D_801D05B0 */
PORT(const)
Callback g_PlCharNinaAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnNinaAdult,
                                                                   PlChar_RunStepScriptNinaAdult, Actor_EndRoute};

/* D_801D05BC */
PORT(const)
Callback g_PlCharSpawnedActorTurnStepHandlers[PLCHAR_SPAWN_TURN_STEPS] = {PlChar_StartSpawnedActorTurn,
                                                                          PlChar_ClearModeIfSlotFree};
/* D_801D05C4 */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdatePecoRouteMode, PlChar_UpdateRyuAdultRouteMode,
                                                          PlChar_UpdateNinaAdultRouteMode};
/* D_801D05D0 */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {
    PlChar_RunPersonalActionMode, PlChar_RunWalkInteractMode, PlChar_RunSpawnedActorTurnMode};
