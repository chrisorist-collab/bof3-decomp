#include "engine/slus/slus.h"

/* Clears the first eight words of the g_UITextFormatBuffer table. */
/* func_801660B0 */
MATCH void UI_TextClearFormatBuffer(void) {
    u32* p;
    u8   index;

    p     = (u32*)g_UITextFormatBuffer;
    index = 0;
    do {
        *p = 0;
        index++;
        p++;
    } while (index < TEXT_FORMAT_BUFFER_WORDS);
}
