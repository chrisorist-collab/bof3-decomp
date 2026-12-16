/* The message preset and text rows and the cursors. */
#include "engine/slus/slus.h"

typedef struct {
    u8 row;
    s8 count;
} PanelRowIndex;

/* Emits the D_801490C6+1 glyphs of the D_801490C5 row at the panel position. */
/* func_8015A098 */
MATCH void UI_MessageDrawPresetRows(void) {
    MenuPanelTask* panel;
    u8*            state;
    PanelRowIndex* rowp;
    u8*            cursor;
    s32            row;
    s32            table_offset;
    s32            i;

    state  = (u8*)&g_UIMessageState.cursor;
    cursor = *(u8**)state;
    i      = 0;
    if (g_UIMessageWindow.last_row >= 0) {
        rowp = (PanelRowIndex*)(state + (DECOMP_OFFSETOF(MessageState, window.panel_index) -
                                         DECOMP_OFFSETOF(MessageState, cursor)));
        do {
            row          = rowp->row;
            table_offset = row * 6;
            panel        = g_UIPanelCurrent;
            cursor =
                UI_TextDrawAt((*(u16*)((u8*)&g_UIPresetRowLayouts + table_offset) + (panel->pos.vx >> 4)) & HALF_MASK,
                              (*(u16*)((u8*)&g_UIPresetRowOffsets + table_offset) + (panel->pos.vy >> 4) +
                               *(s16*)((u8*)&g_UIPresetRowScales + table_offset) * i) &
                                  HALF_MASK,
                              cursor);
            i++;
        } while (rowp->count >= i);
    }
}

/* Walks the D_801490CF table's D_801490C6+1 entries through UI_TextDrawAt. */
/* func_8015A170 */
MATCH void UI_MessageDrawTextRows(void) {
    u8* cursor;
    s32 i;

    cursor = g_UIMessageState.cursor;
    for (i = 0; i <= g_UIMessageWindow.last_row; i++) {
        cursor = UI_TextDrawAt(58, D_801490CF[i], cursor);
    }
}

/* Places the front-end panel cursor through UI_CursorDraw at the panel record's tile column and tile row, the row adding the 6-byte row-table entry the panel index byte D_801490C5 selects and that entry's scale halfword times g_UIMessageChoice. */
/* func_8015A1D8 */
MATCH void UI_MessageDrawPresetCursor(void) {
    MenuPanelTask* panel;
    s32            index;
    s32            row_offset;

    index      = g_UIMessageWindow.panel_index;
    row_offset = g_UIPresetRowOffsets[index].scale * g_UIMessageWindow.selection_index;
    panel      = g_UIPanelCurrent;
    /* Masking the coordinates replaces the nop at +0x30 with move a2,zero. */
    FAKE_NO_PROTO(UI_CursorDraw)((panel->pos.vx >> 4) + 4,
                                 (panel->pos.vy >> 4) + g_UIPresetRowOffsets[index].row_offset + row_offset, 0);
}

/* func_8015A264 */
MATCH void UI_MessageDrawChoiceCursor(void) {
    /* Zero-extending the signed x coordinate changes lui to addiu at +0x28. */
    FAKE_NO_PROTO(UI_CursorDraw)((g_UIPanelCurrent->pos.vx >> 4) + 4, D_801490CF[g_UIMessageWindow.selection_index], 0);
}
