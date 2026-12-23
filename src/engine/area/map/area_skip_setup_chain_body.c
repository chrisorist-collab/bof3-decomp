#include "engine/game/00/game_00.h"

u32 D_801958F0 = 0;

/* func_801A46E8 */
/* Steps over the records of one if-chain branch up to its end code, or stops at the next else-if. */
/* func_801A46E8 */
MATCH u8* Area_SkipSetupChainBody(u8* cursor) {
    u8 keep_going;
    u8 opcode;

    keep_going = 1;
    while (keep_going) {
        opcode = *cursor;
        if (opcode >= AREA_SETUP_CONTROL_IF) {
            switch (opcode) {
                case AREA_SETUP_CONTROL_IF:
                case AREA_SETUP_CONTROL_IF_NOT:
                case AREA_SETUP_CONTROL_IF_CHAIN:
                case AREA_SETUP_CONTROL_SET_SCENARIO_ID_BYTE:
                case AREA_SETUP_CONTROL_SET_SCENARIO_ID:
                    cursor = Area_SkipSetupBranch(cursor);
                    break;
                case AREA_SETUP_CONTROL_CHAIN_ELSE_IF:
                    return cursor;
                case AREA_SETUP_CONTROL_CHAIN_BRANCH_END:
                    keep_going = 0;
                    cursor += 1;
                    break;
                case AREA_SETUP_CONTROL_CHAIN_ELSE:
                    cursor += 1;
                    break;
            }
        } else {
            cursor += s_ScriptOpcodeLengths[opcode >> 4];
        }
    }
    return cursor;
}
