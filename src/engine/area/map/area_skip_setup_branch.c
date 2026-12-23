#include "engine/game/00/game_00.h"

u32 D_80195890 = 0;

/* func_801A44A4 */
/* Steps over a control record without running it. */
/* func_801A44A4 */
MATCH u8* Area_SkipSetupBranch(u8* script) {
    switch (script[0]) {
        case AREA_SETUP_CONTROL_IF:
        case AREA_SETUP_CONTROL_IF_NOT:
            script = Area_SkipSetupIf(script);
            break;
        case AREA_SETUP_CONTROL_IF_CHAIN:
            script = Area_SkipSetupIfChain(script);
            break;
        case AREA_SETUP_CONTROL_SET_SCENARIO_ID_BYTE:
            script++;
            /* fallthrough */
        case AREA_SETUP_CONTROL_SET_SCENARIO_ID:
            script++;
            break;
    }
    return script;
}
