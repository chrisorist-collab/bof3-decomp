/* plp015: plchar advance facing turn. */
#include "plp015_00.h"

/* Runs one route step script: facing 5 requests script 0x41 and facing 3 requests 0x40, the reverse of the script ids in CHAR_RUN_STEP_SCRIPT (plchar.h). */
#include "overlays/plchar/shared/PlChar_AdvanceFacingTurn.inc.c"

/* func_801CF70C */
MATCH void PlChar_UpdateLinkSlotMode(void) {
    SYS_DISPATCH_TASK(g_PlCharLinkSlotStepHandlers, step, g_Self);
}

/* func_801CF750 */
MATCH void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_LinkSlotRequests.inc.c"

/* func_801CFAFC */
/* func_801CFB40 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801CFB40 */

/* D_801CFB84 */
PORT(const)
Callback g_PlCharRyuRouteModeStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnRyu, PlChar_RunStepScriptRyu,
                                                                 Actor_EndRoute};

/* D_801CFB90 */
PORT(const)
Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS] = {
    PlChar_StartFacingInteract, PlChar_RunFacingInteract, PlChar_AdvanceScript};

/* D_801CFB9C */
PORT(const)
Callback g_PlCharNinaRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurn, PlChar_RunStepScript, Actor_EndRoute};

/* D_801CFBA8 */
PORT(const)
Callback g_PlCharSpawnedActorTurnStepHandlers[PLCHAR_SPAWN_TURN_STEPS] = {PlChar_StartSpawnedActorTurn,
                                                                          PlChar_ClearModeIfSlotFree};

/* D_801CFBB0 */
PORT(const)
Callback g_PlCharMomoRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnMomo, PlChar_AdvanceFacingTurn,
                                                              Actor_EndRoute};

/* D_801CFBBC */
PORT(const)
Callback g_PlCharLinkSlotStepHandlers[PLCHAR_LINK_SLOT_STEPS] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot,
                                                                 PlChar_PollScriptRequest};
/* D_801CFBC8 */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdateRyuRouteMode, PlChar_UpdateNinaRouteMode,
                                                          PlChar_UpdateMomoRouteMode};
/* D_801CFBD4 */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {
    PlChar_RunWalkInteractMode, PlChar_RunSpawnedActorTurnMode, PlChar_UpdateLinkSlotMode};
