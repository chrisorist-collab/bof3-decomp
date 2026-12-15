/* plp467: linked actor. */
#include "plp467_00.h"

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
