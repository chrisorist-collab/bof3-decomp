/* plp567: plchar spawn actor. */
#include "plp567_00.h"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801D0704 */
/* func_801D0748 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0748 */

/* D_801D078C */
PORT(const)
Callback g_PlCharMomoRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurn, PlChar_RunStepScriptMomo,
                                                              Actor_EndRoute};

/* D_801D0798 */
PORT(const)
Callback g_PlCharLinkSlotStepHandlers[PLCHAR_LINK_SLOT_STEPS] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot,
                                                                 PlChar_PollScriptRequest};
/* D_801D07A4 */
PORT(const)
Callback g_PlCharPecoRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnPeco, PlChar_RunStepScript,
                                                              PlChar_RunAnimation};
/* D_801D07B0 */
PORT(const)
Callback g_PlCharPersonalActionStepHandlers[PLCHAR_PERSONAL_ACTION_STEPS] = {PlChar_RunPersonalActionSubMode,
                                                                             PlChar_RunFacingTurnSubMode};
/* D_801D07B8 */
PORT(const)
Callback g_PlCharPersonalActionSubStepHandlers[PLCHAR_PERSONAL_ACTION_SUBSTEPS] = {
    PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript,
    PlChar_ClearSlotRefIfUnused};
/* D_801D07CC */
PORT(const)
Callback g_PlCharFacingTurnSubStepHandlers[PLCHAR_FACING_TURN_SUBSTEPS] = {
    PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};

/* D_801D07D8 */
PORT(const)
Callback g_PlCharRyuAdultRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartNearestFacingTurn,
                                                                  PlChar_RunStepScriptRyuAdult, Actor_EndRoute};

/* D_801D07E4 */
PORT(const)
Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS] = {PlChar_WalkStep, PlChar_RunFacingInteract,
                                                                         PlChar_AdvanceScript};
/* D_801D07F0 */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdateMomoRouteMode, PlChar_UpdatePecoRouteMode,
                                                          PlChar_UpdateRyuAdultRouteMode};
/* D_801D07FC */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {
    PlChar_UpdateLinkSlotMode, PlChar_RunPersonalActionMode, PlChar_RunWalkInteractMode};
