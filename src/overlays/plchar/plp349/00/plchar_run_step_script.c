/* plp349: run step script. */
#include "plp349_00.h"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CF534 */
MATCH void PlChar_ClearFieldMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF544 */
MATCH static void PlChar_ClearRouteMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF554 */
MATCH static void PlChar_ClearCharacterMode(void) {
    g_Game.current->u.field.mode.value = 0;
}

/* func_801CF564 */
/* func_801CF5A8 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CF5A8 */

/* D_801CF5EC */
PORT(const)
Callback g_PlCharTeepoRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnTeepo, PlChar_RunStepScriptTeepo,
                                                               Actor_EndRoute};

/* D_801CF5F8 */
PORT(const)
Callback g_PlCharPersonalActionStepHandlers[PLCHAR_PERSONAL_ACTION_STEPS] = {PlChar_RunPersonalActionSubMode,
                                                                             PlChar_RunFacingTurnSubMode};
/* D_801CF600 */
PORT(const)
Callback g_PlCharPersonalActionSubStepHandlers[PLCHAR_PERSONAL_ACTION_SUBSTEPS] = {
    PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript,
    PlChar_ClearSlotRefIfUnused};
/* D_801CF614 */
PORT(const)
Callback g_PlCharFacingTurnSubStepHandlers[PLCHAR_FACING_TURN_SUBSTEPS] = {
    PlChar_StartFacingTurn, PlChar_UpdateLinkedFacing, PlChar_ClearPanelModeIfUnused};

/* D_801CF620 */
PORT(const)
Callback g_PlCharReiRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};

/* D_801CF62C */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdateTeepoRouteMode, PlChar_UpdateReiRouteMode,
                                                          PlChar_ClearRouteMode};
/* D_801CF638 */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {PlChar_RunPersonalActionMode, PlChar_ClearFieldMode,
                                                                  PlChar_ClearCharacterMode};
