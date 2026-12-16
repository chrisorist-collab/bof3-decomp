/* plp056: probe facing clearance. */
#include "plp056_00.h"

/* func_801D066C */
#include "overlays/plchar/shared/PlChar_CheckFacingClearance.inc.c"

/* func_801D07D0 */
/* func_801D0814 */
#include "overlays/plchar/shared/PlChar_UpdateCharacterModes.inc.c"

/* func_801D0814 */

/* D_801D0858 */
PORT(const)
Callback g_PlCharRyuRouteModeStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnRyu, PlChar_RunStepScriptRyu,
                                                                 Actor_EndRoute};

/* D_801D0864 */
PORT(const)
Callback g_PlCharWalkInteractStepHandlers[PLCHAR_WALK_INTERACT_STEPS] = {
    PlChar_StartFacingInteract, PlChar_RunFacingInteract, PlChar_AdvanceScript};

/* D_801D0870 */
PORT(const)
Callback g_PlCharMomoRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurn, PlChar_AdvanceFacingTurn,
                                                              Actor_EndRoute};

/* D_801D087C */
PORT(const)
Callback g_PlCharLinkSlotStepHandlers[PLCHAR_LINK_SLOT_STEPS] = {PlChar_StartFreeFacing, PlChar_ClaimLinkSlot,
                                                                 PlChar_PollScriptRequest};
/* D_801D0888 */
PORT(const)
Callback g_PlCharPecoRouteStepHandlers[PLCHAR_ROUTE_STEPS] = {PlChar_StartTurnPeco, PlChar_RunStepScript,
                                                              PlChar_RunAnimation};
/* D_801D0894 */
PORT(const)
Callback g_PlCharPersonalActionStepHandlers[PLCHAR_PERSONAL_ACTION_STEPS] = {PlChar_RunPersonalActionSubMode,
                                                                             PlChar_RunFacingTurnSubMode};
/* D_801D089C */
PORT(const)
Callback g_PlCharPersonalActionSubStepHandlers[PLCHAR_PERSONAL_ACTION_SUBSTEPS] = {
    PlChar_FaceFreeDirection, PlChar_RunPersonalAction, PlChar_AdvancePaletteScript, PlChar_StartFacingScript,
    PlChar_ClearSlotRefIfUnused};
/* D_801D08B0 */
PORT(const)
Callback g_PlCharFacingTurnSubStepHandlers[PLCHAR_FACING_TURN_SUBSTEPS] = {
    PlChar_StartFacingTurn, PlChar_ReleaseSpawnedActor, PlChar_ClearModeIfUnused};
/* D_801D08BC */
PORT(const)
Callback g_PlCharRouteModeHandlers[PLCHAR_ROUTE_MODES] = {PlChar_UpdateRyuRouteMode, PlChar_UpdateMomoRouteMode,
                                                          PlChar_UpdatePecoRouteMode};
/* D_801D08C8 */
PORT(const)
Callback g_PlCharCharacterModeHandlers[PLCHAR_CHARACTER_MODES] = {PlChar_RunWalkInteractMode, PlChar_UpdateLinkSlotMode,
                                                                  PlChar_RunPersonalActionMode};
