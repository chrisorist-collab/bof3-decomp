#ifndef GAME_SCRIPT_H
#define GAME_SCRIPT_H

#include "types.h"
#include "match/match.h"

/* The operand bits that select one of the four script variables. */
#define SCRIPT_VAR_MASK  0x0C
#define SCRIPT_VAR_SHIFT 2

/* The id of a script test: the index of g_AreaScriptTests, and the selector of the value Script_ReadValue returns. */
enum {
    SCRIPT_TEST_SCENE_RECORD         = 0,  /* the scene record byte */
    SCRIPT_TEST_AREA_ID              = 1,  /* the area id */
    SCRIPT_TEST_SCENE_FLAG           = 2,  /* a bit of the scene flag row */
    SCRIPT_TEST_VAR_0                = 3,  /* script variable 0, the scene's choice */
    SCRIPT_TEST_VAR_1                = 4,  /* script variable 1 */
    SCRIPT_TEST_VAR_2                = 5,  /* script variable 2 */
    SCRIPT_TEST_VAR_3                = 6,  /* script variable 3 */
    SCRIPT_TEST_SCENARIO_STATE       = 7,  /* the scenario state byte */
    SCRIPT_TEST_CELL_TYPE            = 8,  /* the type of the cell under the party */
    SCRIPT_TEST_SCENARIO_FLAG        = 9,  /* bit 0 of the scenario flags */
    SCRIPT_TEST_SCRIPT_PC            = 10, /* the position in the actor's script; a value only, its test row is empty */
    SCRIPT_TEST_LEADER               = 11, /* the character id of the party leader */
    SCRIPT_TEST_EVENT_FLAG           = 12, /* a bit of the scene event flags */
    SCRIPT_TEST_VITAL_ITEM           = 13, /* a vital item is held; as a value it reads 1 */
    SCRIPT_TEST_SCENE_RECORD_AT_MOST = 14, /* the scene record is at most the byte; as a value the scene record */
    SCRIPT_TEST_PARTY_FLAG           = 15, /* bit 0 of party_flags of a character */
    SCRIPT_TEST_UNKNOWN_FLAG         = 16, /* a bit of a flag mask whose owner is not proven */
    SCRIPT_TEST_VAR_SET              = 17, /* sets a script variable; the actor script opcode 0xA0 */
    SCRIPT_TEST_VAR_IS_EQUAL         = 18, /* a script variable equals the byte; opcode 0xA1 */
    SCRIPT_TEST_VAR_INCREMENT        = 19, /* adds one to a script variable; opcode 0xA2 */
    SCRIPT_TEST_NEVER                = 20, /* always false; opcode 0xA3 */
};

/* The bits of a setup stream byte that select the test. */
#define SCRIPT_TEST_MASK 0x1F

typedef u8 (*ScriptOpCallback)(u8** cursor);

/* One actor script variable op: the opcode's operand bytes in, the operand length (or -1 to hold the cursor) out. */
typedef s32 (*ScriptVarOpCallback)(u8* operand);

/* The bytes of one actor script; an opcode and its operands are read at ScriptState.cursor. */
typedef u8* ScriptStream;

/* The script variable bytes at 0x80146864. */
/* D_80146864 */
#define SCRIPT_VAR_COUNT                  4
#define SCRIPT_COPY_BLOCK_SIZE            16
#define AREA_SCRIPT_TEST_COUNT            17
#define SCRIPT_FLOW_OPERAND_HANDLER_COUNT 4

/* D_80146864 */
extern u8 g_ScriptVars[SCRIPT_VAR_COUNT];
/* The same four bytes as one word. */
FAKE_ALIAS_DECL(u32 g_ScriptVarsWord);

/* The four bytes and the word as one record: a store through it is a member store. */
typedef union {
    u8  bytes[SCRIPT_VAR_COUNT];
    u32 word;
} ScriptVars;

ASSERT_SIZE(ScriptVars, 0x4);

/* The script variable that holds the scene's choice. */
#define SCRIPT_VAR_CHOICE 0

/* Zero every script variable except the scene's choice. */
#define SCRIPT_VARS_CLEAR_EXCEPT_CHOICE() \
    g_ScriptVars[1] = 0;                  \
    g_ScriptVars[2] = 0;                  \
    g_ScriptVars[3] = 0

/* Zero every script variable, the scene's choice included. */
#define SCRIPT_VARS_CLEAR_ALL()          \
    g_ScriptVars[SCRIPT_VAR_CHOICE] = 0; \
    SCRIPT_VARS_CLEAR_EXCEPT_CHOICE()

#endif
