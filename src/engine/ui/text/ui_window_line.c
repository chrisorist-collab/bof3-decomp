/* The window line and the text draw at a position. */
#include "engine/slus/slus.h"
#include "hooks/text.h"

/* Draws one flat-coloured line into the current prim: sets the rgb byte, writes both corner points, then appends the 0x10-byte prim to ordering table 1. */
/* func_8015A2B0 */
MATCH void UI_WindowDrawLine(s16 start_x, s16 start_y, s16 end_x, s16 end_y, u8 gray) {
    LINE_F2* prim;
    u8       color;
    s16      x0;
    s16      y0;
    s16      x1;
    s16      y1;

    prim  = GFX_CURSOR(LINE_F2);
    color = gray;
    x0    = start_x;
    y0    = start_y;
    x1    = end_x;
    y1    = end_y;
    SetLineF2(prim);
    setRGB0(prim, color, color, color);
    setXY2(prim, x0, y0, x1, y1);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* Draws the text described by a control stream and returns the byte after its terminator. */
/* func_8015A344 */
MATCH u8* UI_TextDrawAt(s32 x, s32 y, u8* text) {
    u8* saved;
    u8  flags;
    u8  count;
    u8  color;
    s32 column;
    u8  code;
    u8* p;
    s32 left;
    s32 row;
    HOOK_TEXT_PEN(x, TEXT_CHOICE_LINE_HEIGHT);

    p      = text;
    left   = x;
    row    = y;
    flags  = 0;
    saved  = NULL;
    count  = 0;
    color  = UI_TEXT_NORMAL;
    column = left;
    for (;;) {
        switch (*p) {
            case STRING_END:
                if (flags & TEXT_STREAM_IN_SUB) {
                    flags &= ~TEXT_STREAM_IN_SUB;
                    p = saved++;
                    break;
                }
                flags &= ~TEXT_STREAM_IN_SUB;
                return p + 1;
            case STRING_NEWLINE:
                HOOK_TextNewline(pen);
                column = left;
                row += TEXT_CHOICE_LINE_HEIGHT;
                break;
            case STRING_VAR:
                flags |= TEXT_STREAM_IN_SUB;
                p++;
                saved = p;
                count = TEXT_VARIABLE_LENGTH;
                p     = ((u8*)&g_TextVariables[0][0] - 1) + (*p << TEXT_VARIABLE_SHIFT);
                HOOK_TextObserve(p + 1, HOOK_TEXT_FIXED, HOOK_TEXT_VARIABLE, *saved);
                break;
            case STRING_GOTO:
                flags |= TEXT_STREAM_IN_SUB;
                saved = p;
                p     = (u8*)&g_Game + DECOMP_OFFSETOF(GameState, members[0].chr.name) - 1;
                count = CHARACTER_NAME_LENGTH;
                HOOK_TextObserve(p + 1, HOOK_TEXT_FIXED, HOOK_TEXT_LEADER, 0);
                break;
            case STRING_INSERT:
                flags |= TEXT_STREAM_IN_SUB;
                x = left;
                p++;
                saved = p;
                count = CHARACTER_NAME_LENGTH;
                p     = (u8*)&g_CharNameStreamBase + *p * PARTY_RECORD_STRIDE;
                HOOK_TextObserve(p + 1, HOOK_TEXT_FIXED, HOOK_TEXT_PARTY, *saved);
                break;
            case STRING_COLOR:
                p++;
                color = *p;
                break;
            case STRING_NOCOLOR:
                color = UI_TEXT_NORMAL;
                break;
            case STRING_LINK:
                flags |= TEXT_STREAM_IN_SUB;
                p++;
                saved = p;
                count = TEXT_LINK_MAX_LENGTH;
                {
                    u8   index;
                    u16* offsets;

                    index   = *p;
                    p       = MEM_PTR(u8, g_TextArenaLinkOffset + SLUS_LOAD_ADDRESS);
                    offsets = (u16*)((index << 1) + (uptr)p);
                    p += offsets[0];
                    HOOK_TextObserve(p + 1, HOOK_TEXT_LINK, 0, index);
                }
                break;
            case STRING_NOP:
                break;
            default:
                HOOK_TextDrawCell(pen, column, row, color, 1, p);
                code = *p;
                if ((code == STRING_SKIP) || (code == STRING_SKIP_ALT) || (code == STRING_NUM)) {
                    p++;
                }
                if (flags & TEXT_STREAM_IN_SUB) {
                    if (--count == 0) {
                        p = saved;
                        flags &= ~TEXT_STREAM_IN_SUB;
                    }
                }
                column += TEXT_GLYPH_WIDTH;
                break;
        }
        p++;
    }
}
