/* plp349: linked actor. */
#include "plp349_00.h"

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
