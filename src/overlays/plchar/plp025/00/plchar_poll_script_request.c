/* plp025: poll script request. */
#include "plp025_00.h"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

#include "overlays/plchar/shared/PlChar_RunGarrFieldTask.inc.c"

/* Runs one route step script: facing 5 requests script 0x41 and facing 3 requests 0x40, the reverse of the script ids in CHAR_RUN_STEP_SCRIPT (plchar.h). */
#include "overlays/plchar/shared/PlChar_AdvanceFacingTurn.inc.c"

/* func_801CFB30 */
MATCH void PlChar_UpdateLinkSlotMode(void) {
    SYS_DISPATCH_TASK(g_PlCharLinkSlotStepHandlers, step, g_Self);
}

/* func_801CFB74 */
MATCH void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_LinkSlotRequests.inc.c"

/* func_801CFF20 */
/* func_801CFF64 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFF64 */

/* D_801CFFA8 */
PORT(const)
Callback g_PlCharRyuRouteModeStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnRyu, PlChar_RunStepScriptRyu,
                                                                 Actor_EndRoute};

/* D_801CFFB4 */
PORT(const)
Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS] = {
    PlChar_StartFacingInteract, PlChar_RunFacingInteract, PlChar_AdvanceScript};

/* D_801CFFC0 */
PORT(const)
Callback g_PlCharGarrRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};

/* D_801CFFCC */
PORT(const)
Callback g_PlCharGarrFieldTaskStepHandlers[PLCHAR_GARR_FIELD_STEPS] = {PlChar_RunGarrFieldTask, PlChar_TickPauseTimer};

/* D_801CFFD4 */
PORT(const)
Callback g_PlCharMomoRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnMomo, PlChar_AdvanceFacingTurn,
                                                              Actor_EndRoute};

/* D_801CFFE0 */
PORT(const)
Callback g_PlCharLinkSlotStepHandlers[PLCHAR_LINK_SLOT_STEPS] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot,
                                                                 PlChar_PollScriptRequest};
/* D_801CFFEC */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdateRyuRouteMode, PlChar_UpdateGarrRouteMode,
                                                          PlChar_UpdateMomoRouteMode};
/* D_801CFFF8 */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {
    PlChar_RunWalkInteractMode, PlChar_UpdateGarrFieldTaskMode, PlChar_UpdateLinkSlotMode};
