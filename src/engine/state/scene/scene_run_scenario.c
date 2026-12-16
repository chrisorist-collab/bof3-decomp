#include "engine/game/00/game_00.h"

/* func_801C1DF0 */
MATCH void Scene_RunScenario(s32 handler_index) {
    g_ScenarioRunHandlers[g_ScenarioState.scenario_id][handler_index & BYTE_MASK]();
}
