/* The inventory panel of the camp, battle-camp, master and shop menus. */

/* func_801D6C54 (bate), func_801D7BFC (shisu), func_801DC6FC (shop), func_801DFBF4 (start/08) */
MATCH void Menu_DrawInventoryWindow(MenuPanelTask* task) {
    u8   scroll_y;
    u8   scroll_rows;
    u8   item;
    s32  dim;
    u8   i;
    u8   held;
    u8   unusable;
    s16  y;
    u8   first;
    s32  shade_value;
    u8   shade;
    s32  row;
    u8** title;
    u8*  ids;
    u8*  counts;
    u16  tabs;
    u8   length;
    s32  title_x;
    u8   scroll_shift;

    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 3, MENU_INVENTORY_WINDOW_WIDTH, MENU_INVENTORY_WINDOW_HEIGHT,
                  task->v.items.dimmed, g_SaveData.window_style);
    first  = UI_ScrollList(&task->v.items.first, &scroll_y, &scroll_rows, (u8*)&task->u.list.scroll);
    y      = task->pos.vy + (s8)scroll_y;
    ids    = g_ItemCategoryIds[task->v.items.group] + first;
    counts = g_ItemCategoryCounts[task->v.items.group] + first;
    for (i = 0; i < scroll_rows + 9; i++) {
        item = *ids;
        if (item != 0) {
            unusable = false;
            if (task->v.items.dimmed != 0 ||
                (Item_PassesTest(task->v.items.type,
                                 g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_PartyCursor]],
                                 task->v.items.group, item) &
                 BYTE_MASK) == 0) {
                unusable = true;
            }
            dim         = unusable;
            shade_value = -dim & UI_TEXT_DIM;
            if (((s16)task->u.list.scroll >> 4) != 0xF) {
                scroll_shift = scroll_rows;
            } else {
                scroll_shift = 0;
            }
            row = task->v.items.first + i;
            if (row == task->flags + scroll_shift) {
                shade_value = UI_TEXT_HIGHLIGHT;
            }
            shade = shade_value;
            held  = 1;
            if (task->v.items.group != ITEM_CATEGORY_VITAL) {
                held = *counts;
            }
            if (row == task->flags + scroll_shift || row == task->v.items.cursor + scroll_shift) {
                if (shade != UI_TEXT_DIM) {
                    UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 26), UI_TEXT_DIM, task->v.items.group, *ids, held,
                                       true);
                }
                UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 24), shade, task->v.items.group, *ids, held, dim);
            } else {
                UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 26), shade, task->v.items.group, *ids, held, dim);
            }
        }
        ids++;
        counts++;
        y += 13;
    }

    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 3, MENU_INVENTORY_WINDOW_WIDTH, MENU_INVENTORY_TOP_HEIGHT,
                  task->v.items.dimmed, g_SaveData.window_style);
    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 146, MENU_INVENTORY_WINDOW_WIDTH, MENU_INVENTORY_BOTTOM_HEIGHT,
                  task->v.items.dimmed, g_SaveData.window_style);
    title   = &g_MenuInventoryTitles[task->v.items.group];
    length  = Game_ReadCommand(*title);
    title_x = length * 4 - 78;
    UI_TextDraw(task->pos.vx - title_x, task->pos.vy + 7, -(task->v.items.dimmed != 0) & UI_TEXT_DIM, MENU_LABEL_LENGTH,
                *title);
    TEXT_Format(g_UITextFormatBuffer, g_MenuInventoryCountFormat, Item_CountHeld(task->v.items.group) & BYTE_MASK,
                task->v.items.group != ITEM_CATEGORY_VITAL ? INV_SLOTS_PER_CATEGORY : INV_VITAL_ITEM_SLOTS);
    UI_TextDrawGlyphString(task->pos.vx + 85, task->pos.vy + 146, -(task->v.items.dimmed != 0) & UI_TEXT_DIM,
                           g_UITextFormatBuffer);

    UI_SpriteDrawRun(task->pos.vx, task->pos.vy,
                     (task->u.list.tabs & MENU_LIST_FLAG_TAB_2) ? g_MenuListTab2OnSprites : g_MenuListTab2OffSprites,
                     UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy,
                     (task->u.list.tabs & MENU_LIST_FLAG_TAB_1) ? g_MenuInventoryTab1OnSprites
                                                                : g_MenuInventoryTab1OffSprites,
                     UI_SPRITE_ALT_PAGE);
    tabs = task->u.list.tabs;
    if ((tabs & MENU_LIST_FRAME_MASK) == 0) {
        task->u.list.tabs = 0;
    } else {
        task->u.list.tabs = tabs - MENU_LIST_FRAME_STEP;
    }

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
    if (task->v.items.group == ITEM_CATEGORY_VITAL) {
        UI_SpriteDraw(task->pos.vx + 8, task->pos.vy, UI_SPRITE_MARK_LEFT, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw(task->pos.vx + 144, task->pos.vy, UI_SPRITE_MARK_TOP_RIGHT, UI_SPRITE_ALT_PAGE);
    }

    UI_ListDrawScrollbar(
        g_ItemCategoryIds[task->v.items.group], task->v.items.first, task->pos.vx + 144, task->pos.vy + 24, 9,
        task->v.items.group != ITEM_CATEGORY_VITAL ? INV_SLOTS_PER_CATEGORY : INV_VITAL_ITEM_SLOTS, 116);
}
