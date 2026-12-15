#include "engine/game/00/game_00.h"

/* Counts visible glyphs in an encoded item/ability name (up to TEXT_NAME_MAX_LENGTH
 * raw bytes), skipping operand bytes of two-byte text control codes. */
/* func_801AF20C */
MATCH s32 Game_ReadCommand(u8* command_stream) {
    s32 command;
    s32 count;
    s32 index;
    s32 extended_command;
    u8* cursor;
    s32 byte;

    cursor           = command_stream;
    count            = 0;
    index            = 0;
    extended_command = STRING_NUM;
loop:
    byte    = *cursor;
    command = byte & BYTE_MASK;
    if (command != STRING_END) {
        count++;
        if (((byte - STRING_SKIP) < 2U) || (command == extended_command)) {
            cursor += 2;
            index++;
        } else {
            cursor += 1;
        }
        index++;
        if ((index & BYTE_MASK) < TEXT_NAME_MAX_LENGTH) {
            goto loop;
        }
    }
    return count & BYTE_MASK;
}
