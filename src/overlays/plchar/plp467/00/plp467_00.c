/* plp467: player character field program. */
#include "plp467_00.h"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

/* func_801CE404 */
MATCH void PlChar_UpdateReiRouteMode(void) {
    g_PlCharReiRouteStepHandlers[SELF(Actor)->header.step]();
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CE610 */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CE620 */
MATCH void PlChar_UpdatePecoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPecoRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnPeco.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScriptPeco.inc.c"

/* func_801CE82C */
MATCH void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CE84C */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionStepHandlers, step, g_Self);
}

/* func_801CE890 */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubStepHandlers, sub_step, g_Self);
}

/* func_801CE8D4 */
MATCH void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(PlChar_CheckFacingBlocked, PlChar_CheckFacingClearance);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.inc.c"

#include "overlays/plchar/shared/PlChar_PaletteFacingScripts.inc.c"

static void PlChar_SpawnLinkedActor(u8 type, s32 x, s32 y, s32 cell_code);

/* func_801CEE44 */
MATCH s32 PlChar_SpawnLinkedFromCell(s16 x, s16 y) {
    CHAR_PROBE_CELL_CODE(PlChar_SpawnLinkedActor);
}

/* func_801CF050 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_SpawnLinkedActor.inc.c"

/* func_801CF13C */
MATCH void PlChar_RunFacingTurnSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharFacingTurnSubStepHandlers, sub_step, g_Self);
}

/* func_801CF180 */
MATCH void PlChar_StartLinkedFacingTurn(void) {
    CHAR_START_FACING_TURN(PlChar_CheckFacingClearance);
}

#include "overlays/plchar/shared/PlChar_ReleaseSpawnedActor.inc.c"

#include "overlays/plchar/shared/PlChar_CheckFacingBlocked.inc.c"
/* func_801CF3C0 */
PLCHAR_DEFINE_CHECK_FACING_BLOCKED(PlChar_CheckFacingBlocked);

/* func_801CF564 */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801CF6C8 */
MATCH void PlChar_UpdateRyuAdultRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharRyuAdultRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingTurn.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScriptRyuAdult.inc.c"

/* func_801CF8FC */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_WalkStep.inc.c"

/* func_801CFC8C */
MATCH void PlChar_RunFacingInteract(void){PLCHAR_RUN_FACING_CHECK()}

#include "overlays/plchar/shared/PlChar_AdvanceScript.inc.c"

#include "overlays/plchar/shared/PlChar_PickUpCell.inc.c"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801D0324 */
/* func_801D0368 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0368 */

/* D_801D03AC */
PORT(const) Callback g_PlCharReiRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {
    PlChar_StartTurn,
    PlChar_RunStepScript,
    Actor_EndRoute
};

/* D_801D03B8 */
PORT(const)
Callback g_PlCharPecoRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnPeco, PlChar_RunStepScriptPeco,
                                                              PlChar_RunAnimation};
/* D_801D03C4 */
PORT(const)
Callback g_PlCharPersonalActionStepHandlers[PLCHAR_PERSONAL_ACTION_STEPS] = {PlChar_RunPersonalActionSubMode,
                                                                             PlChar_RunFacingTurnSubMode};
/* D_801D03CC */
PORT(const)
Callback g_PlCharPersonalActionSubStepHandlers[PLCHAR_PERSONAL_ACTION_SUBSTEPS] = {
    PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript,
    PlChar_ClearSlotRefIfUnused};
/* D_801D03E0 */
PORT(const)
Callback g_PlCharFacingTurnSubStepHandlers[PLCHAR_FACING_TURN_SUBSTEPS] = {
    PlChar_StartLinkedFacingTurn, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};

/* D_801D03EC */
PORT(const)
Callback g_PlCharRyuAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartFacingTurn, PlChar_RunStepScriptRyuAdult,
                                                                  Actor_EndRoute};

/* D_801D03F8 */
PORT(const)
Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS] = {PlChar_WalkStep, PlChar_RunFacingInteract,
                                                                         PlChar_AdvanceScript};
/* D_801D0404 */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdateReiRouteMode, PlChar_UpdatePecoRouteMode,
                                                          PlChar_UpdateRyuAdultRouteMode};
/* D_801D0410 */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {PlChar_ClearFieldMode, PlChar_RunPersonalActionMode,
                                                                  PlChar_RunWalkInteractMode};
