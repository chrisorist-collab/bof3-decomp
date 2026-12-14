/* The list rows and the scrollbar. */
#include "engine/game/00/game_00.h"
#include "hooks/text.h"

/* func_801AF800 */
/* Draws an item row: icon, name and a count of two or more. */
/* func_801AF800 */
MATCH void UI_ListDrawItemRow(s16 record_x, s32 record_y, u8 text_shade, u8 category, s32 item_id, s32 quantity,
                              s32 sprite_flag) {
    s16   x;
    s32   row;
    u8    item_category;
    u32   count;
    u8    flag;
    u8*   entry;
    u8    item_id_byte;
    u8    text_color;
    u8    quantity_byte;
    u8    icon;
    char* buffer;
    u16   ux;

    item_id_byte  = item_id;
    quantity_byte = quantity;
    x             = record_x;
    item_category = category;
    flag          = sprite_flag;
    text_color    = text_shade;
    icon          = Item_GetIcon(item_category, item_id_byte);
    row           = record_y + 2;
    ux            = x;
    UI_IconDraw(ux, row & HALF_MASK, s_ItemSpriteIds[icon], flag);
    entry = Item_GetRecord(item_category, item_id_byte);
    HOOK_TextObserve(entry, HOOK_TEXT_FIXED, item_category, item_id_byte);
    text_color &= BYTE_MASK;
    UI_TextDraw(x + 10, record_y, text_color, Game_ReadCommand(entry) & BYTE_MASK, entry);
    count = quantity_byte & BYTE_MASK;
    if (count >= 2U) {
        buffer = (char*)g_UITextFormatBuffer;
        TEXT_Format(buffer, g_UIListCountFormat, count);
        UI_TextDrawGlyphString((x + 109), row, text_color, (const u8*)buffer);
    }
}

/* func_801AF930 */
MATCH void UI_ListDrawAbilityRow(s32 x, s32 y, u8 shade, u8 element, u8* name, u8 cost, u8 flags) {
    s32 y2;
    u8* buffer;
    s32 count;

    y2 = y + 2;
    UI_IconDraw(x & HALF_MASK, y2 & HALF_MASK, s_ItemIconIds[element], flags);
    count = Game_ReadCommand(name) & BYTE_MASK;
    UI_TextDraw((x + 10), y, shade, count, name);
    buffer = g_UITextFormatBuffer;
    TEXT_Format(buffer, g_UIListAbilityRowFormat, cost);
    UI_TextDrawGlyphString((x + 109), y2, shade, buffer);
}

/* func_801AFA1C */
/* Draws a list scrollbar with its row marks and thumb. */
/* func_801AFA1C */
MATCH void UI_ListDrawScrollbar(u8* marks, u8 thumb_top, s16 x, s16 y, u8 thumb_size, u8 total, u8 track_size) {
    s32       i;
    TILE*     tile;
    POLY_FT4* poly;
    u16       top;
    u16       n;
    u16       mark_y;

    i = 0;
    n = total;
    if (n != 0) {
        do {
            if (marks[(u16)i] != 0) {
                tile = GFX_CURSOR(TILE);
                SetTile(tile);
                mark_y = (track_size * (u16)i) / total + 3;
                setXY0(tile, x + 4, y + mark_y);
                mark_y = (track_size * ((u16)i + 1)) / total + 3;
                setWH(tile, 3, y + mark_y - tile->y0);
                setRGB0(tile, 0x80, 0, 0);
                GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
            }
            i++;
        } while ((u16)i < total);
    }
#ifdef AVOID_UB
    /* Retail divides by total even when total == 0 (MIPS div does not trap on zero). */
    if (total == 0) {
        return;
    }
#endif
    poly = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(poly);
    top      = (u8)((track_size * thumb_top * 2 + total) / (total * 2)) + 3;
    poly->x0 = x;
    poly->x2 = x;
    poly->x1 = x + 8;
    poly->x3 = x + 8;
    poly->y0 = y + top;
    poly->y1 = y + top;
    poly->y2 = y + top + thumb_size * track_size / total;
    poly->y3 = poly->y2;
    setUV4(poly, 0x58, 0x98, 0x60, 0x98, 0x58, 0x9F, 0x60, 0x9F);
    poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 832, 256);
    poly->clut  = GetClut(176, STAGE_PALETTE_Y + 1);
    PSX_SET_NEUTRAL_RGB(poly);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}
