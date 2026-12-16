/* The ability stock: its list screen and the sort by cost. */
#include "shop_00.h"

/* Draws the ability stock panel. */
/* func_801E112C */
MATCH void Shop_DrawAbilityStock(MenuPanelTask* task) {
    u8       row_offset;
    u8       count;
    u8       offset;
    u8       shade;
    u8       i;
    u16      y;
    s32      mask;
    s32      level;
    s32      title_x;
    u8*      types;
    Ability* ability;

    UI_WindowDraw((task->pos.vx + 3) & HALF_MASK, (task->pos.vy + 3) & HALF_MASK, MENU_INVENTORY_WINDOW_WIDTH,
                  MENU_INVENTORY_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    types =
        g_SaveData.ability_stock + (UI_ScrollList(&task->v.rows.first, &row_offset, &count, &task->flags) & BYTE_MASK);
    y = task->pos.vy + (s8)row_offset;
    for (i = 0; i < count + 9; i++) {
        if (*types != 0) {
            ability = (Ability*)&g_Abilities[*types];
            mask    = ((u32)task->flags >> 4) ^ 0xF;
            mask    = (mask != 0) ? -1 : 0;
            offset  = count & mask;
            level   = Char_AbilityGetElement(*types);
            shade   = (task->v.rows.first + i == task->v.rows.mark + offset) * 2;
            if (task->v.rows.first + i == task->v.rows.cursor + offset ||
                task->v.rows.first + i == task->v.rows.mark + offset) {
                UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(y + 0x1A), UI_TEXT_DIM, level, ability->name,
                                      ability->cost, 1);
                UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(y + 0x18), shade, level, ability->name,
                                      ability->cost, 0);
            } else {
                UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(y + 0x1A), 0, level, ability->name, ability->cost,
                                      0);
            }
        }
        types++;
        y += 13;
    }
    UI_WindowDraw((task->pos.vx + 3) & HALF_MASK, (task->pos.vy + 3) & HALF_MASK, MENU_INVENTORY_WINDOW_WIDTH,
                  MENU_INVENTORY_TOP_HEIGHT, task->v.rows.shaded, g_SaveData.window_style);
    UI_WindowDraw((task->pos.vx + 3) & HALF_MASK, (task->pos.vy + 146) & HALF_MASK, MENU_INVENTORY_WINDOW_WIDTH,
                  MENU_INVENTORY_BOTTOM_HEIGHT, task->v.rows.shaded, g_SaveData.window_style);
    title_x = (Game_ReadCommand(g_SkillInkNoteTitle) & BYTE_MASK) * 4 - 0x4E;
    UI_TextDraw((task->pos.vx - title_x), (task->pos.vy + 7), UI_TEXT_NORMAL, MENU_LABEL_LENGTH, g_SkillInkNoteTitle);
    TEXT_Format(g_UITextFormatBuffer, g_MenuAbilityStockCountFormat,
                Party_CountAbilities(CHAR_INDEX_RYU, 0xFF, 0) & BYTE_MASK, 0x80);
    UI_TextDrawGlyphString((task->pos.vx + 85), (task->pos.vy + 146), UI_TEXT_NORMAL, g_UITextFormatBuffer);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, g_ShopLine1Run, UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, g_ShopLine2Run, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 10; i++) {
        UI_SpriteDraw(task->pos.vx + (i + 5) * 8, task->pos.vy, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);
    }
    for (i = 0; i < 15; i++) {
        UI_SpriteDraw(task->pos.vx, task->pos.vy + (i + 3) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx + 144, task->pos.vy + 24, UI_SPRITE_LIST_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 12; i++) {
        UI_SpriteDraw(task->pos.vx + 144, task->pos.vy + (i + 5) * 8, UI_SPRITE_LIST_RIGHT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx + 144, task->pos.vy + 136, UI_SPRITE_LIST_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(task->pos.vx, task->pos.vy + 144, UI_SPRITE_LIST_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 9; i++) {
        UI_SpriteDraw(task->pos.vx + (i + 1) * 8, task->pos.vy + 144, UI_SPRITE_LIST_BOTTOM_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx + 80, task->pos.vy + 144, UI_SPRITE_LIST_BOTTOM_JOIN, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 6; i++) {
        UI_SpriteDraw(task->pos.vx + (i + 11) * 8, task->pos.vy + 144, UI_SPRITE_LIST_COUNT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx + 136, task->pos.vy + 144, UI_SPRITE_LIST_COUNT_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_ListDrawScrollbar(g_SaveData.ability_stock, task->v.rows.first, task->pos.vx + 144, task->pos.vy + 24, 9, 0x80,
                         0x74);
}

/* Draws the skill-ability list panel of one character. */
/* func_801E1710 */
MATCH void Shop_DrawSkillList(MenuPanelTask* task) {
    Ability* ability;
    u8*      list;
    u8*      record;
    s32      level;
    u8       shade;
    s32      name_width;
    u16      y;
    u8       flags;
    u8       n;

    UI_WindowDraw((task->pos.vx + 3) & HALF_MASK, (task->pos.vy + 3) & HALF_MASK, 146, 160, UI_WINDOW_STYLE_PLAIN,
                  CHARACTER_BLOCK->window_style);
    n    = 0;
    y    = task->pos.vy;
    list = &CHARACTER_BLOCK->records[task->v.skills.member][DECOMP_OFFSETOF(Character, abilities.skill)];
    do {
        if (*list != 0) {
            level   = Char_AbilityGetElement(*list);
            shade   = (n == task->v.skills.mark) * 2;
            ability = (Ability*)&g_Abilities[*list];
            if (n == task->v.skills.cursor || n == task->v.skills.mark) {
                UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(y + 0x1A), UI_TEXT_DIM, level, ability->name,
                                      ability->cost, 1);
                UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(y + 0x18), shade, level, ability->name,
                                      ability->cost, 0);
            } else {
                UI_ListDrawAbilityRow((s16)(task->pos.vx + 7), (s16)(y + 0x1A), 0, level, ability->name, ability->cost,
                                      0);
            }
        }
        n++;
        y += 13;
        list++;
    } while (n < 10);
    record     = g_SaveData.characters[task->v.skills.member].name;
    name_width = Game_ReadCommand(record);
    if ((u8)name_width >= 6) {
        name_width = 5;
    }
    UI_TextDraw((task->pos.vx - (u32)((u8)name_width * 6 - 72)), (task->pos.vy + 7), UI_TEXT_NORMAL,
                CHARACTER_NAME_LENGTH, record);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy,
                     (task->flags & MENU_LIST_FLAG_TAB_2) ? g_ShopLine1FlagRun : g_ShopLine1Run, UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx - 8, task->pos.vy,
                     (task->flags & MENU_LIST_FLAG_TAB_1) ? g_ShopLine3FlagRun : g_ShopLine3Run, UI_SPRITE_ALT_PAGE);
    flags = task->flags;
    if (!(flags & MENU_LIST_FRAME_MASK)) {
        task->flags = 0;
    } else {
        task->flags = flags - MENU_LIST_FRAME_STEP;
    }
    for (n = 0; n < 9; n++) {
        UI_SpriteDraw(task->pos.vx + (n + 5) * 8, task->pos.vy, UI_SPRITE_FRAME_TOP_EDGE, UI_SPRITE_ALT_PAGE);
    }
    for (n = 0; n < 17; n++) {
        UI_SpriteDraw(task->pos.vx, task->pos.vy + (n + 3) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx + 136, task->pos.vy + 24, UI_SPRITE_FRAME_RIGHT_TOP, UI_SPRITE_ALT_PAGE);
    for (n = 0; n < 15; n++) {
        UI_SpriteDraw(task->pos.vx + 136, task->pos.vy + (n + 4) * 8, UI_SPRITE_FRAME_RIGHT_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(task->pos.vx, task->pos.vy + 160, UI_SPRITE_FRAME_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(task->pos.vx + 136, task->pos.vy + 152, UI_SPRITE_FRAME_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
    for (n = 0; n < 16; n++) {
        UI_SpriteDraw(task->pos.vx + (n + 1) * 8, task->pos.vy + 160, UI_SPRITE_FRAME_BOTTOM_EDGE, UI_SPRITE_ALT_PAGE);
    }
}

/* func_801E1B80 */
MATCH void Menu_UpdateAbilityStockSort(s32 cursor_row) {
    g_AbilityStockCommands[cursor_row & BYTE_MASK]();
}

/* func_801E1BB8 */
MATCH static void Shop_SwapSkillBytes(u8* first, u8* second) {
    Menu_SwapEntries(first, second);
}

/* func_801E1BCC */
MATCH void Menu_PackAbilityStock(void) {
    u8* abilities;
    u8  i;
    u8  j;

    for (i = 0; i < ABILITY_STOCK_SLOT_COUNT - 1; i++) {
        abilities = g_SaveData.ability_stock;
        for (j = 0; j < ABILITY_STOCK_SLOT_COUNT - 1 - i; j++) {
            if (*abilities == 0 && *(abilities + 1) != 0) {
                Shop_SwapSkillBytes(abilities, abilities + 1);
            }
            abilities++;
        }
    }
}

/* Indexed at each use so the symbol address rematerializes per access (no held base pointer). */

/* func_801E1C88 */
MATCH void Menu_SortAbilityStockByCostDescending(void) {
    u8* abilities;
    u8  i;
    u8  j;
    u8  current;
    u8  nxt;

    Menu_PackAbilityStock();
    for (i = 0; i < ABILITY_STOCK_SLOT_COUNT - 1; i++) {
        abilities = g_SaveData.ability_stock;
        for (j = 0; j < ABILITY_STOCK_SLOT_COUNT - 1 - i; j++) {
            current = *abilities;
            if (current != 0) {
                nxt = *(abilities + 1);
                if ((nxt != 0) && (g_Abilities[current].cost < g_Abilities[nxt].cost)) {
                    Shop_SwapSkillBytes(abilities, abilities + 1);
                }
            }
            abilities++;
        }
    }
}

/* Indexed at each use so the symbol address rematerializes per access (no held base pointer). */

/* func_801E1D84 */
MATCH void Menu_SortAbilityStockByCostAscending(void) {
    u8* abilities;
    u8  i;
    u8  j;
    u8  current;

    Menu_PackAbilityStock();
    for (i = 0; i < ABILITY_STOCK_SLOT_COUNT - 1; i++) {
        abilities = g_SaveData.ability_stock;
        for (j = 0; j < ABILITY_STOCK_SLOT_COUNT - 1 - i; j++) {
            current = *abilities;
            if ((current != 0) && (*(abilities + 1) != 0) &&
                (g_Abilities[current].cost > g_Abilities[*(abilities + 1)].cost)) {
                Shop_SwapSkillBytes(abilities, abilities + 1);
            }
            abilities++;
        }
    }
}

/* func_801E1E80 */
MATCH void Shop_DrawSkillInkCount(s16 panel_x, s16 panel_y) {
    s16 x;
    s16 y;
    s16 base_x;
    s16 base_y;
    s32 scaled_y;
    s32 value;
    u8  i;

    x      = panel_x;
    y      = panel_y;
    base_x = x;
    base_y = y;

    scaled_y = TO_COORD(y);
    UI_WindowDraw(x + 3, y + 3, MENU_PLAY_TIME_WINDOW_WIDTH, MENU_PLAY_TIME_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN,
                  g_SaveData.window_style);
    y += 4;
    UI_TextDraw(x + 4, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_SkillInkCountLabel);
    value = Item_Count(ITEM_CATEGORY_ITEM, ITEM_SKILL_INK, 0);
    TEXT_Format(g_UITextFormatBuffer, g_ShopSkillInkCountFormat, value & HALF_MASK);
    UI_TextDrawASCII(x + 52, y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    UI_SpriteDrawRun(x, FIX_INT(scaled_y), g_ShopSkillInkCaptionLeft, 0);
    for (i = 0; i < 9; i++) {
        UI_SpriteDrawRun((base_x + (i * 8)), FIX_INT(scaled_y), g_ShopSkillInkCaptionMiddle, 0);
    }
    UI_SpriteDrawRun(base_x, base_y, g_ShopSkillInkCaptionRight, 0);
}
