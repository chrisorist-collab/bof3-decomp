/* The blocked-step test. */
#include "engine/game/00/game_00.h"
#include "hooks/online.h"

/* func_801A7914 */
MATCH s32 Area_IsStepBlocked(s32 handler_x, s32 handler_y) {
    Actor* saved;
    s8     result;

    PORT(if (HOOK_ONLINE_BLANK_ACTIVE()) return 0;)
    GAME_RUN_SCENARIO_ENTRY(step_test);
    if ((result & BYTE_MASK) == 0) {
        result = Area_RunCellHook(handler_x, handler_y);
    }
    SELF_SET(saved);
    return result;
}

/* func_801A79A4 */
MATCH s32 Area_TestStepHooks(s32 handler_x, s32 handler_y) {
    Actor* saved;
    s8     result;

    PORT(if (HOOK_ONLINE_BLANK_ACTIVE()) return 0;)
    GAME_RUN_SCENARIO_ENTRY(cell_test);
    if ((result & BYTE_MASK) == 0) {
        result = Scene_RunReturnPointHook(handler_x, handler_y);
    }
    SELF_SET(saved);
    return result;
}
