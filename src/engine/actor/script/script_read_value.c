#include "engine/slus/slus.h"

/* D_80149BF0 */
const VECTOR g_SysZeroVector = {0, 0, 0, 0};

/* func_8015B870 */
/* Returns the value the script test id selects; 0xFF for an id with no value. */
/* func_8015B870 */
MATCH s32 Script_ReadValue(u32 type) {
    switch (type & BYTE_MASK) {
        case SCRIPT_TEST_SCENE_RECORD:
        case SCRIPT_TEST_SCENE_RECORD_AT_MOST:
            return g_SceneRecord.sbyte;
        case SCRIPT_TEST_AREA_ID:
            return g_GameArea.area_id;
        case SCRIPT_TEST_SCENE_FLAG:
            return *g_SceneFlags;
        case SCRIPT_TEST_VAR_0:
            return g_ScriptVars[0];
        case SCRIPT_TEST_VAR_1:
            return g_ScriptVars[1];
        case SCRIPT_TEST_VAR_2:
            return g_ScriptVars[2];
        case SCRIPT_TEST_VAR_3:
            return g_ScriptVars[3];
        case SCRIPT_TEST_SCENARIO_STATE:
            /* FAKE: retail reads g_ScenarioState.step as RecordKey. */
            return (*(RecordKey*)&g_ScenarioState.step).sbyte;
        case SCRIPT_TEST_CELL_TYPE:
            return g_GameArea.cell_type;
        case SCRIPT_TEST_SCENARIO_FLAG:
            return g_ScenarioState.flags_01 & 0x1;
        case SCRIPT_TEST_SCRIPT_PC:
            return SELF(Actor)->script_pc;
        case SCRIPT_TEST_LEADER:
            return g_Game.members[0].chr.character_id;
        case SCRIPT_TEST_EVENT_FLAG:
            /* FAKE: retail reads g_SceneEventFlags as u32. */
            return (*(u32*)g_SaveData.scene_event_flags);
        case SCRIPT_TEST_VITAL_ITEM:
            return 1;
        default:
            return 0xFF;
    }
}
