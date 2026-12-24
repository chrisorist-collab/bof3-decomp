#include "engine/slus/slus.h"

/* Draws the missing-file notice and the three scratchpad ID bytes, yields one scheduler tick, and repeats forever. */
/* func_80166DF4 */
MATCH void SYS_ShowFileNotFound(void) {
    while (1) {
        UI_TextDrawGlyphString(SCREEN_HALF_WIDTH, 100, UI_TEXT_NORMAL, (const u8*)g_SysMissingFileText);
        TEXT_Format(g_UITextFormatBuffer, g_SysFileIdFormat, g_ScratchPad.cells.bytes[0], g_ScratchPad.cells.bytes[1],
                    g_ScratchPad.cells.bytes[2]);
        UI_TextDrawGlyphString(SCREEN_HALF_WIDTH, 116, UI_TEXT_NORMAL, (const u8*)g_UITextFormatBuffer);
        SYS_ThreadWait(1);
    }
}

/* D_80149F9C */
const char g_SysMissingFileText[SYS_MISSING_FILE_TEXT_BYTES] = "FILE NOT FOUND";
/* D_80149FAC */
const char g_SysFileIdFormat[SYS_FILE_ID_FORMAT_BYTES]       = "ID %02X/%02X/%02X";
