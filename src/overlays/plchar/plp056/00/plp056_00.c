/* plp056: player character field program. */
#include "plp056_00.h"
#include "menu/save_data.h"

#include "overlays/plchar/shared/PlChar_RunFacingCheck.inc.c"

/* func_801CE404 */
MATCH void PlChar_UpdateRyuRouteMode(void) {
    g_PlCharRyuRouteModeStepHandlers[SELF(Actor)->header.step]();
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_RyuTurnScript.inc.c"

/* func_801CE72C */
MATCH void PlChar_RunWalkInteractMode(void) {
    SYS_DISPATCH_TASK(g_PlCharWalkInteractStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartFacingInteract.inc.c"

/* func_801CEA94 */
MATCH void PlChar_RunFacingInteract(void){PLCHAR_RUN_FACING_CHECK()}
#include "overlays/plchar/shared/PlChar_AdvanceScript.inc.c"

#include "overlays/plchar/shared/PlChar_PickUpCell.inc.c"

#include "overlays/plchar/shared/PlChar_SpawnActor.inc.c"

/* func_801CF12C */
MATCH void PlChar_UpdateMomoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharMomoRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurn.inc.c"

/* Runs one route step script: facing 5 requests script 0x41 and facing 3 requests 0x40, the reverse of the script ids in CHAR_RUN_STEP_SCRIPT (plchar.h). */
#include "overlays/plchar/shared/PlChar_AdvanceFacingTurn.inc.c"

/* func_801CF338 */
MATCH void PlChar_UpdateLinkSlotMode(void) {
    SYS_DISPATCH_TASK(g_PlCharLinkSlotStepHandlers, step, g_Self);
}

/* func_801CF37C */
MATCH void PlChar_StartFreeFacing(void) {
    CHAR_START_FREE_FACING;
}

/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_LinkSlotRequests.inc.c"

/* func_801CF728 */
MATCH void PlChar_UpdatePecoRouteMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPecoRouteStepHandlers, step, g_Self);
}

#include "overlays/plchar/shared/PlChar_StartTurnPeco.inc.c"

#include "overlays/plchar/shared/PlChar_RunStepScript.inc.c"

/* func_801CF934 */
MATCH void PlChar_RunAnimation(void) {
    Script_AnimStepLoop();
}

/* func_801CF954 */
MATCH void PlChar_RunPersonalActionMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionStepHandlers, step, g_Self);
}

/* func_801CF998 */
MATCH void PlChar_RunPersonalActionSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharPersonalActionSubStepHandlers, sub_step, g_Self);
}

/* func_801CF9DC */
MATCH void PlChar_FaceFreeDirection(void) {
    CHAR_FACE_FREE_DIRECTION(PlChar_CheckFacingBlocked, PlChar_CheckFacingClearance);
}

#include "overlays/plchar/shared/PlChar_RunPersonalAction.inc.c"

#include "overlays/plchar/shared/PlChar_PaletteFacingScripts.inc.c"

static void PlChar_SpawnLinkedActor(u8 type, s32 x, s32 y, s32 cell_code);

/* func_801CFF4C */
MATCH s32 PlChar_SpawnLinkedFromCell(s16 x, s16 y) {
    CHAR_PROBE_CELL_CODE(PlChar_SpawnLinkedActor);
}

/* func_801D0158 */
/* Shared code, placed here for link order. */
#include "overlays/plchar/shared/PlChar_SpawnLinkedActor.inc.c"

/* func_801D0244 */
MATCH void PlChar_RunFacingTurnSubMode(void) {
    SYS_DISPATCH_TASK(g_PlCharFacingTurnSubStepHandlers, sub_step, g_Self);
}

/* func_801D0288 */
MATCH void PlChar_StartFacingTurn(void) {
    CHAR_START_FACING_TURN(PlChar_CheckFacingClearance);
}

#include "overlays/plchar/shared/PlChar_ReleaseSpawnedActor.inc.c"

#include "overlays/plchar/shared/PlChar_CheckFacingBlocked.inc.c"
/* func_801D04C8 */
PLCHAR_DEFINE_CHECK_FACING_BLOCKED(PlChar_CheckFacingBlocked);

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
