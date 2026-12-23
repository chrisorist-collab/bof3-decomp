/* plp349: player character field program. */
#include "plp349_00.h"

/* func_801CE404 */
MATCH void PlChar_UpdateTeepoRouteMode(void) {
    g_PlCharTeepoRouteStepHandlers[SELF(Actor)->header.step]();
}

/* func_801CE448 */
MATCH void PlChar_StartTurnTeepo(void) {
    CHAR_START_TURN(CHARACTER_FACING_BACK, CHARACTER_FACING_AWAY);
}

#include "overlays/plchar/shared/PlChar_RunStepScriptTeepo.inc.c"

/* func_801CE610 */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionStepHandlers, step, g_Self);
}

/* func_801CE654 */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubStepHandlers, sub_step, g_Self);
}

/* func_801CE698 */
MATCH void PlChar_FaceFreeDirection(void) {
    PLCHAR_START_PERSONAL_SWING(PlChar_CheckFacingBlocked);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.inc.c"

#include "overlays/plchar/shared/PlChar_PaletteFacingScripts.inc.c"

static void PlChar_SpawnLinkedActor(u8 type, s32 x, s32 y, s32 cell_code);

/* func_801CEC18 */
MATCH s32 PlChar_SpawnLinkedFromCell(s16 x, s16 y) {
    CHAR_PROBE_CELL_CODE(PlChar_SpawnLinkedActor);
}

/* func_801CEE24 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_SpawnLinkedActor.inc.c"

/* func_801CEF10 */
MATCH void PlChar_RunFacingTurnSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharFacingTurnSubStepHandlers, sub_step, g_Self);
}

/* func_801CEF54 */
MATCH void PlChar_StartFacingTurn(void) {
    SND_PlaySectionSE(SELF(Actor)->script_section);
    Script_Request(((SELF(Actor)->direction - 1) / 2) + 0x42);
    SELF(Actor)->counter = 8;
    SELF(Actor)->vars[0] = 1;
}

#include "overlays/plchar/shared/PlChar_LinkedFacing.inc.c"

#include "overlays/plchar/shared/PlChar_CheckFacingBlocked.inc.c"
/* func_801CF184 */
PLCHAR_DEFINE_CHECK_FACING_BLOCKED(PlChar_CheckFacingBlocked);

/* func_801CF328 */
MATCH void PlChar_UpdateReiRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharReiRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"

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
