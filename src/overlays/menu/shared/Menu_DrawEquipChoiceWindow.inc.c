/* The equip list of the camp and shop menus. */
/* func_801E0A70 (start), func_801DD578 (shop), func_801D7AD0 (bate), func_801D8A78 (shisu) */
MATCH void Menu_DrawEquipChoiceWindow(MenuPanelTask* task) {
    u8   scroll_y;
    u8   scroll_rows;
    u8   slot;
    u8   choices;
    u8   i;
    u8*  ids;
    u8*  counts;
    s16  y;
    u8   first;
    u8** title;
    u8   length;
    s32  title_x;

    switch (task->v.equip.slot) {
        case EQUIP_SLOT_WEAPON:
        default:
            task->v.equip.category = ITEM_CATEGORY_WEAPON;
            break;
        case EQUIP_SLOT_SHIELD:
        case EQUIP_SLOT_HELMET:
        case EQUIP_SLOT_ARMOR:
            task->v.equip.category = ITEM_CATEGORY_ARMOR;
            break;
        case EQUIP_SLOT_ACCESSORY_1:
        case EQUIP_SLOT_ACCESSORY_2:
            task->v.equip.category = ITEM_CATEGORY_ACCESSORY;
            break;
    }

    i       = 0;
    choices = 0;
    ids     = g_ItemCategoryIds[task->v.equip.category];
    counts  = g_ItemCategoryCounts[task->v.equip.category];
    for (slot = 0; slot < INV_SLOTS_PER_CATEGORY; slot++) {
        if ((Item_PassesTest(ITEM_TEST_EQUIPPABLE,
                             g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][task->v.equip.member]],
                             task->v.equip.category, *ids) &
             BYTE_MASK) &&
            (task->v.equip.category != ITEM_CATEGORY_ARMOR ||
             task->v.equip.slot - EQUIP_SLOT_SHIELD ==
                 (Item_GetIcon(ITEM_CATEGORY_ARMOR, *ids) & BYTE_MASK) - ITEM_TYPE_SHIELD)) {
            choices++;
            g_MenuEquipChoiceIds[i]    = *ids;
            g_MenuEquipChoiceCounts[i] = *counts;
            i++;
        }
        ids++;
        counts++;
    }
    for (; i < INV_SLOTS_PER_CATEGORY; i++) {
        g_MenuEquipChoiceIds[i]    = 0;
        g_MenuEquipChoiceCounts[i] = 0;
    }
    task->flags = g_MenuEquipChoiceIds[task->v.equip.cursor];

    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 3, MENU_INVENTORY_WINDOW_WIDTH, MENU_INVENTORY_WINDOW_HEIGHT,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    first  = UI_ScrollList(&task->v.equip.first, &scroll_y, &scroll_rows, (u8*)&task->u.addr.cells[0]);
    ids    = &g_MenuEquipChoiceIds[first];
    counts = &g_MenuEquipChoiceCounts[first];
    y      = task->pos.vy + (s8)scroll_y;
    for (i = 0; i < scroll_rows + 9; i++) {
        if (*ids != 0) {
            if (task->v.equip.first + i == task->v.equip.cursor) {
                UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 26), UI_TEXT_DIM, task->v.equip.category, *ids, *counts,
                                   true);
                UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 24), UI_TEXT_NORMAL, task->v.equip.category, *ids,
                                   *counts, false);
            } else {
                UI_ListDrawItemRow(task->pos.vx + 7, (s16)(y + 26), UI_TEXT_NORMAL, task->v.equip.category, *ids,
                                   *counts, false);
            }
        }
        ids++;
        counts++;
        y += 13;
    }

    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 3, MENU_INVENTORY_WINDOW_WIDTH, MENU_INVENTORY_TOP_HEIGHT,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    UI_WindowDraw(task->pos.vx + 3, task->pos.vy + 146, MENU_INVENTORY_WINDOW_WIDTH, MENU_INVENTORY_BOTTOM_HEIGHT,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    title   = &g_MenuEquipTitles[task->v.equip.category];
    length  = Game_ReadCommand(*title);
    title_x = length * 4 - 78;
    UI_TextDraw(task->pos.vx - title_x, task->pos.vy + 7, UI_TEXT_NORMAL, MENU_LABEL_LENGTH, *title);
    TEXT_Format(g_UITextFormatBuffer, g_MenuInventoryCountFormat, choices, INV_SLOTS_PER_CATEGORY);
    UI_TextDrawGlyphString(task->pos.vx + 85, task->pos.vy + 146, UI_TEXT_NORMAL, g_UITextFormatBuffer);

    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, g_MenuListTab2OffSprites, UI_SPRITE_ALT_PAGE);
    UI_SpriteDrawRun(task->pos.vx, task->pos.vy, g_MenuInventoryTab1OffSprites, UI_SPRITE_ALT_PAGE);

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
    UI_SpriteDraw(task->pos.vx + 8, task->pos.vy, UI_SPRITE_MARK_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(task->pos.vx + 144, task->pos.vy, UI_SPRITE_MARK_TOP_RIGHT, UI_SPRITE_ALT_PAGE);

    UI_ListDrawScrollbar(g_MenuEquipChoiceIds, task->v.equip.first, task->pos.vx + 144, task->pos.vy + 24, 9,
                         INV_SLOTS_PER_CATEGORY, 116);
}
