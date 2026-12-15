/* plp678: linked actor. */
#include "plp678_00.h"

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
