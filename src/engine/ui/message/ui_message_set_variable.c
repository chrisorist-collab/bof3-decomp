#include "engine/slus/slus.h"

/* The text buffer is an array of 32-byte slots: the shop call sites pass slot 0 with a byte length of 8 or 0xC, and the length clamp below (0x20 -> 0x1F) is what leaves room for the terminator. */

/* Copies `length` bytes of `text` into the 32-byte text-buffer slot `slot` and NUL-terminates the copy; a length of 32 or more is clamped to 31 so the terminator still fits the slot. */
/* func_8016620C */
MATCH void UI_MessageSetVariable(u8 slot, u8 length, const u8* text) {
    u8 i;

    if (length >= TEXT_VARIABLE_LENGTH) {
        length = TEXT_VARIABLE_MAX_LENGTH;
    }
    for (i = 0; i < length; i++) {
        g_TextVariables[slot][i] = text[i];
    }
    g_TextVariables[slot][i] = STRING_END;
}
