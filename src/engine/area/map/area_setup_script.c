/* The area setup stream: records, branches and block steps. */
#include "engine/game/00/game_00.h"
#include "hooks/online.h"

static u8* Area_SkipSetupBlockStep(u8* cursor, s8* in_else, u8* ends_left);

static u8* Area_RunSetupBlockStep(u8* cursor, s8* in_else, u8* ends_left);

/* func_801A3E50 */
MATCH void Area_RunSetupStream(u8* cursor) {
    s16 index;
    s16 slot;

    g_ScratchPad.cells.halves[0] = 0;
    g_ScratchPad.cells.halves[1] = 0;
    do {
        g_PartyActors[(s16)g_ScratchPad.cells.halves[1]].header.flags = 0;
        index                                                         = (s16)g_ScratchPad.cells.halves[1] + 1;
        g_ScratchPad.cells.halves[1]                                  = index;
    } while (index < 4);
    #ifdef BOF3_GODOT_ONLINE
    Online_SetupStreamBegin(cursor);
#endif
    Area_RunSetupRecords(cursor);
#ifdef BOF3_GODOT_ONLINE
    Online_SetupStreamEnd();
#endif
    if (g_ScratchPad.cells.halves[0] < ENTITY_MAX) {
        do {
            g_Actors[g_ScratchPad.cells.halves[0]].header.flags = 0;
            slot                                                = g_ScratchPad.cells.halves[0] + 1;
            g_ScratchPad.cells.halves[0]                        = slot;
        } while (slot < ENTITY_MAX);
    }
}

/* func_801A3F3C */
/* Runs the setup stream records until the end byte. */
/* func_801A3F3C */
MATCH void Area_RunSetupRecords(u8* script) {
    u16 op;

    /* Native builds skip the setup chains retail leaves NULL instead of reading address 0. */
    PORT(if (script == NULL) return;)
    g_ScriptScenarioId = (s8)g_ScenarioState.scenario_id;
    op                 = *script;
    while ((u8)op != AREA_SETUP_CONTROL_STREAM_END) {
        if (op < AREA_SETUP_CONTROL_IF) {
            script = Area_RunSetupRecord(script);
        } else {
            script = Area_RunSetupBranch(script);
        }
        op = *script;
    }
}

/* func_801A3FC0 */
/* Runs a 0xF0 block when the area test holds. */
/* func_801A3FC0 */
MATCH u8* Area_RunSetupIf(u8* cursor) {
    u8 flag;
    u8 count;

    count = 0;
    flag  = 0;
    if (g_AreaScriptTests[*cursor++ & SCRIPT_TEST_MASK](&cursor) & BYTE_MASK) {
        count++;
        cursor++;
        if ((count & BYTE_MASK) != 0 || cursor[0] != AREA_SETUP_CONTROL_BLOCK_END) {
        loop_forward:
            if (flag == 0) {
                cursor = Area_RunSetupBlockStep(cursor, (s8*)&flag, &count);
            } else {
                cursor = Area_SkipSetupBlockStep(cursor, (s8*)&flag, &count);
            }
            if (count != 0) {
                goto loop_forward;
            }
            if (cursor[0] != AREA_SETUP_CONTROL_BLOCK_END) {
                goto loop_forward;
            }
        }
    } else {
        count++;
        cursor++;
        if ((count & BYTE_MASK) != 0 || cursor[0] != AREA_SETUP_CONTROL_BLOCK_END) {
        loop_backward:
            if (flag != 0) {
                cursor = Area_RunSetupBlockStep(cursor, (s8*)&flag, &count);
            } else {
                cursor = Area_SkipSetupBlockStep(cursor, (s8*)&flag, &count);
            }
            if (count != 0) {
                goto loop_backward;
            }
            if (cursor[0] != AREA_SETUP_CONTROL_BLOCK_END) {
                goto loop_backward;
            }
        }
    }
    cursor++;
    return cursor;
}

/* func_801A4158 */
/* Runs a 0xF1 block when the area test fails. */
/* func_801A4158 */
MATCH u8* Area_RunSetupIfNot(u8* cursor) {
    u8 flag;
    u8 count;

    count = 0;
    flag  = 0;
    if (!(g_AreaScriptTests[*cursor++ & SCRIPT_TEST_MASK](&cursor) & BYTE_MASK)) {
        count++;
        cursor++;
        if ((count & BYTE_MASK) != 0 || cursor[0] != AREA_SETUP_CONTROL_BLOCK_END) {
        loop_forward:
            if (flag == 0) {
                cursor = Area_RunSetupBlockStep(cursor, (s8*)&flag, &count);
            } else {
                cursor = Area_SkipSetupBlockStep(cursor, (s8*)&flag, &count);
            }
            if (count != 0) {
                goto loop_forward;
            }
            if (cursor[0] != AREA_SETUP_CONTROL_BLOCK_END) {
                goto loop_forward;
            }
        }
    } else {
        count++;
        cursor++;
        if ((count & BYTE_MASK) != 0 || cursor[0] != AREA_SETUP_CONTROL_BLOCK_END) {
        loop_backward:
            if (flag != 0) {
                cursor = Area_RunSetupBlockStep(cursor, (s8*)&flag, &count);
            } else {
                cursor = Area_SkipSetupBlockStep(cursor, (s8*)&flag, &count);
            }
            if (count != 0) {
                goto loop_backward;
            }
            if (cursor[0] != AREA_SETUP_CONTROL_BLOCK_END) {
                goto loop_backward;
            }
        }
    }
    cursor++;
    return cursor;
}

/* func_801A42F0 */
/* Runs the next record or control code of an if block: its end code counts down, its else code sets the flag. */
/* func_801A42F0 */
MATCH static u8* Area_RunSetupBlockStep(u8* cursor, s8* in_else, u8* ends_left) {
    u8 opcode;

    opcode = *cursor;
    if (opcode >= AREA_SETUP_CONTROL_IF) {
        if (opcode < AREA_SETUP_CONTROL_BLOCK_ELSE) {
            cursor = Area_RunSetupBranch(cursor);
        } else if (opcode == AREA_SETUP_CONTROL_BLOCK_END) {
            *ends_left -= 1;
        } else {
            if (opcode == AREA_SETUP_CONTROL_BLOCK_ELSE) {
                *in_else = 1;
            }
            cursor += 1;
        }
    } else {
        cursor = Area_RunSetupRecord(cursor);
    }
    return cursor;
}

/* func_801A4374 */
/* Steps over the next record or control code of an if block: its end code counts down, its else code sets the flag. */
/* func_801A4374 */
MATCH static u8* Area_SkipSetupBlockStep(u8* cursor, s8* in_else, u8* ends_left) {
    u8 opcode;

    opcode = *cursor;
    if (opcode >= AREA_SETUP_CONTROL_IF) {
        if (opcode < AREA_SETUP_CONTROL_BLOCK_ELSE) {
            cursor = Area_SkipSetupBranch(cursor);
        } else if (opcode == AREA_SETUP_CONTROL_BLOCK_END) {
            *ends_left -= 1;
        } else {
            if (opcode == AREA_SETUP_CONTROL_BLOCK_ELSE) {
                *in_else = 1;
            }
            cursor += 1;
        }
    } else {
        cursor = &cursor[s_ScriptOpcodeLengths[opcode >> 4]];
    }
    return cursor;
}
