#include "engine/slus/slus.h"
#include "hooks/text.h"

#define MS_DELTA(from, to) ((s32)DECOMP_OFFSETOF(MessageState, to) - (s32)DECOMP_OFFSETOF(MessageState, from))

/* The window state block whose flags word sits at g_UIWindowChannel; the palette and glyph deltas follow, then the x/y cursor the script advances. */
typedef struct GameUITextState {
    volatile u16 flags; /* 0x00 */
    u8           pad_02[DECOMP_OFFSETOF(MessageState, phase) - DECOMP_OFFSETOF(MessageState, flags) - sizeof(u16)];
    u8           palette; /* 0x14 (32-bit) / 0x24 (64-bit) */
    u8           index;   /* 0x15 */
    s8           dx;      /* 0x16 */
    s8           dy;      /* 0x17 */
    u16          x;       /* 0x18 */
    u16          y;       /* 0x1A */
} GameUITextState;

/* Walks the message script at g_UIMessageScript, drawing each glyph through func_8014F800 until D_801490B9 characters were drawn. */
/* func_80150470 */
MATCH void UI_MessageDrawScript(void) {
    u8*              p;
    u8*              saved;
    u8*              base;
    u16*             cursor;
    GameUITextState* state;
    u8               flags;
    u8               count;
    u8               color;
    u8               drawn;
    HOOK_TEXT_PEN(g_UIMessageWindow.origin.x, TEXT_DIALOGUE_LINE_HEIGHT);

    flags                    = 0;
    saved                    = NULL;
    count                    = 0;
    drawn                    = 0;
    base                     = (u8*)&g_UIMessageState.entry;
    p                        = *(u8**)base;
    g_UIMessageWindow.text.x = g_UIMessageWindow.origin.x;
    g_UIMessageWindow.text.y = g_UIMessageWindow.origin.y;
    color                    = UI_TEXT_NORMAL;
    if (g_UIMessageState.index != 0) {
        cursor = (u16*)(base + MS_DELTA(entry, window.text.x));
        state  = (GameUITextState*)(base + MS_DELTA(entry, flags));
        do {
            if (flags & TEXT_STREAM_IN_SUB) {
                if (--count == 0) {
                    p = saved + 1;
                    flags &= ~TEXT_STREAM_IN_SUB;
                }
            }
            switch (*p) {
                case STRING_SE:
                case STRING_BOX:
                case STRING_STYLE:
                case STRING_CHOICE:
                    p++;
                    break;
                case STRING_END:
                    if (flags & TEXT_STREAM_IN_SUB) {
                        p = saved++;
                        flags &= ~TEXT_STREAM_IN_SUB;
                    }
                    break;
                case STRING_NEWLINE:
                    HOOK_TextNewline(pen);
                    cursor[0] = cursor[2];
                    cursor[1] += TEXT_DIALOGUE_LINE_HEIGHT;
                    break;
                case STRING_VAR:
                    flags |= TEXT_STREAM_IN_SUB;
                    p++;
                    saved = p;
                    count = TEXT_VARIABLE_LENGTH + 1;
                    p     = ((u8*)&g_TextVariables[0][0] - 1) + (*p << TEXT_VARIABLE_SHIFT);
                    HOOK_TextObserve(p + 1, HOOK_TEXT_FIXED, HOOK_TEXT_VARIABLE, *saved);
                    break;
                case STRING_GOTO:
                    flags |= TEXT_STREAM_IN_SUB;
                    saved = p;
                    count = CHARACTER_NAME_LENGTH + 1;
                    p     = (u8*)&g_CharNameStreamBase +
                            g_CharSlot[g_Game.members[0].chr.character_id] * PARTY_RECORD_STRIDE;
                    HOOK_TextObserve(p + 1, HOOK_TEXT_FIXED, HOOK_TEXT_PARTY,
                                     g_CharSlot[g_Game.members[0].chr.character_id]);
                    break;
                case STRING_INSERT:
                    flags |= TEXT_STREAM_IN_SUB;
                    p++;
                    saved = p;
                    count = CHARACTER_NAME_LENGTH + 1;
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
                    count = TEXT_LINK_MAX_LENGTH + 1;
                    {
                        u8 index;

                        index = *p;
                        p     = MEM_PTR(u8, g_TextArenaLinkOffset + SLUS_LOAD_ADDRESS);
                        p += *(u16*)((index << 1) + (uptr)p);
                        HOOK_TextObserve(p + 1, HOOK_TEXT_LINK, 0, index);
                    }
                    break;
                case STRING_PAGE:
                case STRING_NOP:
                case STRING_GAP:
                case STRING_STYLE_ALT:
                case STRING_WAIT:
                case STRING_BOXEND:
                    break;
                case STRING_OFFSET:
                    flags |= TEXT_STREAM_ANIMATED;
                    break;
                case STRING_CURSOR:
                    flags &= ~TEXT_STREAM_ANIMATED;
                    break;
                default:
                    if (*p == STRING_BACKSPACE && cursor[0] == cursor[2]) {
                        cursor[0] -= TEXT_GLYPH_WIDTH;
                    }
                    /* The flagged path offsets the state cursor by its deltas; the other reads the cursor signed and its palette from the byte before it. */
                    if (flags & TEXT_STREAM_ANIMATED) {
                        if (state->flags & FRONTEND_FLAG_REQUEST_PENDING) {
                            HOOK_TextDrawAnimated(pen, color, p);
                        } else {
                            HOOK_TextDrawCell(pen, state->x + state->dx, state->y + state->dy,
                                              (color + state->palette * 0x10) & BYTE_MASK, 1, p);
                        }
                    } else {
                        HOOK_TextDrawCell(pen, ((s16*)cursor)[0], ((s16*)cursor)[1],
                                          (color + ((u8*)cursor)[MS_DELTA(window.text.x, phase)] * 0x10) & BYTE_MASK, 1,
                                          p);
                    }
                    if (*p == STRING_SKIP || *p == STRING_SKIP_ALT || *p == STRING_NUM) {
                        p++;
                    }
                    drawn++;
                    cursor[0] += TEXT_GLYPH_WIDTH;
                    break;
            }
            p++;
        } while (g_UIMessageState.index != (drawn & BYTE_MASK));
    }
}
