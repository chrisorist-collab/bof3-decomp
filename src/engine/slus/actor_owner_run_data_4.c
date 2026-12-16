#include "engine/slus/slus.h"

/* Colour matrix, 16-byte copy block and the script handler table of the resident executable; the emi/etc/game/00 script interpreter indexes the handlers and its tail (g_ScriptFlowOperandHandlers). */

/* D_8018214C */
const MATRIX g_AreaDefaultColorMatrix = {
    {{3096, 0, 0}, {3096, 0, 0}, {3096, 0, 0}},
    {0,            0,            0           },
};

/* D_8018216C */
const u8 s_ScriptCopyBlock[SCRIPT_COPY_BLOCK_SIZE] = {
    0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x50, 0x50, 0x50, 0x50, 0x64, 0x64, 0xA0, 0x64,
};

/* D_8018217C */
const ScriptOpCallback g_AreaScriptTests[AREA_SCRIPT_TEST_COUNT] = {
    (ScriptOpCallback)Game_IsScenarioEqual,
    (ScriptOpCallback)Game_IsAreaEqual,
    (ScriptOpCallback)Game_TestSceneFlag,
    (ScriptOpCallback)Game_IsScriptVar0Equal,
    (ScriptOpCallback)Game_IsScriptVar1Equal,
    (ScriptOpCallback)Game_IsScriptVar2Equal,
    (ScriptOpCallback)Game_IsScriptVar3Equal,
    (ScriptOpCallback)Game_IsScenarioStateEqual,
    (ScriptOpCallback)Game_IsCellTypeEqual,
    (ScriptOpCallback)Game_TestScenarioFlag,
    0,
    (ScriptOpCallback)Game_IsLeaderEqual,
    (ScriptOpCallback)Game_TestEventFlag,
    (ScriptOpCallback)Game_HasVitalItem,
    (ScriptOpCallback)Game_IsScenarioAtMost,
    (ScriptOpCallback)Game_HasPartyFlag,
    (ScriptOpCallback)Game_IsGeneFound,
};

/* The script variable ops by opcode & 3; the table g_AreaScriptTests ends where it begins. */
/* D_801821C0 */
const ScriptVarOpCallback g_ScriptFlowOperandHandlers[SCRIPT_FLOW_OPERAND_HANDLER_COUNT] = {
    Game_ScriptVarSet,
    Game_ScriptVarIsEqual,
    Game_ScriptVarInc,
    Game_TestNever,
};
