#include "engine/game/00/game_00.h"

/* D_80195858 */
char g_ItemCapacityFormat[ITEM_CAPACITY_FORMAT_SIZE]          = "%3d/%3d";
/* D_80195860 */
char g_ActorValueDigitsFormat[ACTOR_VALUE_DIGITS_FORMAT_SIZE] = "%d";

/* func_801A4400 */
/* Runs one control record 0xF0 to 0xFA. */
/* func_801A4400 */
MATCH u8* Area_RunSetupBranch(u8* script) {
    u8 scenario_id;

    switch (script[0]) {
        case AREA_SETUP_CONTROL_IF:
            script = Area_RunSetupIf(script + 1);
            break;
        case AREA_SETUP_CONTROL_IF_NOT:
            script = Area_RunSetupIfNot(script + 1);
            break;
        case AREA_SETUP_CONTROL_IF_CHAIN:
            script = Area_RunSetupIfChain(script + 1);
            break;
        case AREA_SETUP_CONTROL_SET_SCENARIO_ID_BYTE:
            scenario_id = script[1];
            script += 2;
            (LOH(g_ScriptScenarioId)) = scenario_id;
            break;
        case AREA_SETUP_CONTROL_SET_SCENARIO_ID:
            scenario_id = g_ScenarioState.scenario_id;
            script += 1;
            (LOH(g_ScriptScenarioId)) = (s8)scenario_id;
            break;
    }
    return script;
}
