#include "area118_13.h"
#include "overlays/area/shared/Area_FindTriggerBox.h"
#include "overlays/area/shared/Area_TriggerWalkSync.inc.c"

/* func_801F4C08 */
MATCH static u8 Area_FactoryFindTriggerBox(u8 member) {
    AREA_FIND_FLAGGED_TRIGGER_BOX_DO(member, g_AreaFactoryTriggerBoxes, 0);
}

/* func_801F4CD0 */
MATCH void Area_FactoryTriggerWalkSync(void) {
    AREA_TRIGGER_WALK_SYNC_FLAGGED_BOX(Area_FactoryFindTriggerBox, g_AreaFactoryTriggerBoxes);
}

/* func_801F502C */
MATCH s32 Area_FactorySwitchHook(s32 x, s32 y) {
    AREA_TOGGLE_TRIGGER_SWITCH(x, y, g_AreaFactorySwitchTriggers, (g_AreaFactorySwitchTriggers + 1),
                               (g_AreaFactorySwitchTriggers + 2), (g_AreaFactorySwitchTriggers + 3));
}
