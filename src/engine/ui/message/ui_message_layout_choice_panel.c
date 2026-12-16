#include "engine/slus/slus.h"

/* Counts the row bytes of the D_801490B0 stream into the D_801490CF table and lays out the panel box from that count and D_801490C6. */
/* func_8015A554 */
MATCH void UI_MessageLayoutChoicePanel(void) {
    u8* cursor;
    u8  flag;
    u8  count;
    u32 height;
    s32 row;
    u32 x;
    s16 y;
    u8  i;

    count  = 0;
    cursor = g_UIMessageState.cursor;
    row    = 0;
    if (g_UIMessageWindow.last_row >= 0) {
        do {
            g_UIMessageChoiceRowY[row & BYTE_MASK] = count;
            flag                                   = 1;
            do {
                switch (*cursor) {
                    case STRING_END:
                        flag = 0;
                        /* fallthrough */
                    case STRING_NEWLINE:
                        count++;
                        break;
                    case STRING_INSERT:
                    case STRING_COLOR:
                    case STRING_VAR:
                    case STRING_LINK:
                    case STRING_NOP:
                    case STRING_SKIP:
                    case STRING_SKIP_ALT:
                        cursor++;
                        break;
                }
                cursor++;
            } while (flag);
            row++;
        } while (g_UIMessageWindow.last_row >= (row & BYTE_MASK));
    }

    g_UIPanelCurrent->v.box.w         = 220;
    height                            = count * TEXT_CHOICE_LINE_HEIGHT;
    g_UIPanelCurrent->v.box.h         = (s32)height + 8 + g_UIMessageWindow.last_row * 2;
    x                                 = g_UIPanelCurrent->v.box.w;
    g_UIPanelCurrent->u.addr.cells[4] = 48;
    x >>= 1;
    g_UIPanelCurrent->pos.vx          = (x + 48) * 16;
    y                                 = ((u32)g_UIPanelCurrent->v.box.h >> 1) + SCREEN_HALF_HEIGHT;
    g_UIPanelCurrent->pos.vy          = (y - (height >> 1)) << 4;
    g_UIPanelCurrent->u.addr.cells[5] = SCREEN_HALF_HEIGHT - ((s32)height + g_UIMessageWindow.last_row) / 2;
    g_UIPanelCurrent->u.addr.cells[0] = 0;
    g_UIPanelCurrent->u.addr.cells[1] = 0;
    g_UIPanelCurrent->u.addr.cells[2] = (g_UIPanelCurrent->v.box.w * 16) / 5;
    g_UIPanelCurrent->u.addr.cells[3] = (g_UIPanelCurrent->v.box.h * 16) / 5;
    count                             = (SCREEN_HALF_HEIGHT + 4) - ((s32)height + g_UIMessageWindow.last_row) / 2;
    for (i = 0; g_UIMessageWindow.last_row >= i; i++) {
        g_UIMessageChoiceRowY[i] = count + g_UIMessageChoiceRowY[i] * TEXT_CHOICE_LINE_HEIGHT + i * 2;
    }
}
