#define MENU_EQUIP_COMPARE_WINDOW_WIDTH  120
#define MENU_EQUIP_COMPARE_WINDOW_HEIGHT 163
#define MENU_EQUIP_COMPARE_STATS         4 /* power, defense, intelligence and agility */

/* func_801DE5D4 (start), func_801DB0DC (shop), func_801D5634 (bate), func_801D65DC (shisu) */
MATCH void Menu_DrawEquipCompareWindow(u8 index, s32 x, s32 y, u8* patch, u8 hide_changes, MenuPanelTask* task) {
    struct {
        u8  flags[MENU_EQUIP_COMPARE_FLAG_COUNT];
        u16 values[MENU_EQUIP_COMPARE_STATS];
        u8* names[EQUIP_SLOT_COUNT];
    } compare;

    Character* chr;
    Stats*     stats;
    u8         i;
    s32        icon;
    s32        label_y;
    u16        left;
    u16        top;

    left = x;
    top  = y;
    UI_WindowDraw(x + 4, y + 4, MENU_EQUIP_COMPARE_WINDOW_WIDTH, MENU_EQUIP_COMPARE_WINDOW_HEIGHT,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    chr   = &g_SaveData.characters[index];
    stats = &chr->stats;
    UI_TextDraw(x + 32, y + 7, UI_TEXT_NORMAL, CHARACTER_NAME_LENGTH, chr->name);
    for (i = 0, label_y = y + 26; i < MENU_EQUIP_COMPARE_STATS; i++) {
        UI_TextDraw(x + 5, label_y + i * 13, UI_TEXT_NORMAL, 4,
                    &g_MenuEquipCompareLabels[i * MENU_EQUIP_STAT_LABEL_SIZE]);
    }
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, stats->power);
    UI_TextDrawGlyphString(left + 49, top + 28, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, stats->defense);
    UI_TextDrawGlyphString(left + 49, top + 41, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, stats->intelligence);
    UI_TextDrawGlyphString(left + 49, top + 54, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, stats->agility);
    UI_TextDrawGlyphString(left + 49, top + 67, UI_TEXT_NORMAL, g_UITextFormatBuffer);

    if (hide_changes == 0) {
        Char_PreviewEquipStats(index, patch, compare.flags, compare.values);
        for (i = 0; i < MENU_EQUIP_COMPARE_STATS; i++) {
            if (compare.flags[i] == 4) {
                icon = 0x11;
            } else if (compare.flags[i] == 1) {
                icon = 0x12;
            } else {
                icon = 0x13;
            }
            GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
            Menu_DrawPanelIcon(left + 81, top + 26 + i * 13 + 2, icon, 0x1C, GetClut(0, STAGE_PALETTE_Y),
                               GFX_COLOR_NEUTRAL);
            TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, compare.values[i]);
            UI_TextDrawGlyphString(left + 89, top + 26 + i * 13 + 2, compare.flags[i], g_UITextFormatBuffer);
        }
    }

    compare.names[EQUIP_SLOT_WEAPON]      = g_Weapons[chr->equip.weapon].header.name;
    compare.names[EQUIP_SLOT_SHIELD]      = g_Armors[chr->equip.shield].header.name;
    compare.names[EQUIP_SLOT_HELMET]      = g_Armors[chr->equip.helmet].header.name;
    compare.names[EQUIP_SLOT_ARMOR]       = g_Armors[chr->equip.armor].header.name;
    compare.names[EQUIP_SLOT_ACCESSORY_1] = (u8*)g_Accessories[chr->equip.accessories[0]].header.name;
    compare.names[EQUIP_SLOT_ACCESSORY_2] = (u8*)g_Accessories[chr->equip.accessories[1]].header.name;
    for (i = 0; i < EQUIP_SLOT_COUNT; i++) {
        if (i == task->v.selection.selected) {
            UI_IconDraw((u16)(left + 6), (u16)(top + (i * 13 + 87)), g_MenuEquipSlotIcons[i], 1);
            UI_TextDraw(left + 17, top + 85 + i * 13, UI_TEXT_DIM, Game_ReadCommand(compare.names[i]) & BYTE_MASK,
                        compare.names[i]);
            UI_IconDraw((u16)(left + 6), (u16)(top + i * 13 + 85), g_MenuEquipSlotIcons[i], 0);
            UI_TextDraw(left + 17, top + 85 + i * 13 - 2, UI_TEXT_HIGHLIGHT,
                        Game_ReadCommand(compare.names[i]) & BYTE_MASK, compare.names[i]);
        } else if (i == task->v.selection.cursor) {
            UI_IconDraw((u16)(left + 6), (u16)(top + (i * 13 + 87)), g_MenuEquipSlotIcons[i], 1);
            UI_TextDraw(left + 17, top + 85 + i * 13, UI_TEXT_DIM, Game_ReadCommand(compare.names[i]) & BYTE_MASK,
                        compare.names[i]);
            UI_IconDraw((u16)(left + 6), (u16)(top + i * 13 + 85), g_MenuEquipSlotIcons[i], 0);
            UI_TextDraw(left + 17, top + 85 + i * 13 - 2, UI_TEXT_NORMAL,
                        Game_ReadCommand(compare.names[i]) & BYTE_MASK, compare.names[i]);
        } else {
            UI_IconDraw((u16)(left + 6), (u16)(top + (i * 13 + 87)), g_MenuEquipSlotIcons[i], 0);
            UI_TextDraw(left + 17, top + 85 + i * 13, UI_TEXT_NORMAL, Game_ReadCommand(compare.names[i]) & BYTE_MASK,
                        compare.names[i]);
        }
    }

    UI_SpriteDrawRun(left, top, g_MenuEquipCompareSprites, UI_SPRITE_ALT_PAGE);
    for (i = 0; i < 7; i++) {
        UI_SpriteDraw(left, top + (i + 3) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw(left + 120, top + (i + 3) * 8, UI_SPRITE_FRAME_RIGHT_SIDE, UI_SPRITE_ALT_PAGE);
    }
    for (i = 0; i < 9; i++) {
        UI_SpriteDraw(left, top + (i + 11) * 8, UI_SPRITE_FRAME_LEFT_EDGE, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw(left + 120, top + (i + 11) * 8, UI_SPRITE_FRAME_RIGHT_SIDE, UI_SPRITE_ALT_PAGE);
    }
    for (i = 0; i < 14; i++) {
        UI_SpriteDraw(left + (i + 1) * 8, top + 80, UI_SPRITE_COMPARE_DIVIDER_EDGE, UI_SPRITE_ALT_PAGE);
        UI_SpriteDraw(left + (i + 1) * 8, top + 160, UI_SPRITE_COMPARE_BOTTOM_EDGE, UI_SPRITE_ALT_PAGE);
    }
    UI_SpriteDraw(left, top + 80, UI_SPRITE_COMPARE_DIVIDER_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(left + 120, top + 80, UI_SPRITE_COMPARE_DIVIDER_RIGHT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(left, top + 160, UI_SPRITE_COMPARE_BOTTOM_LEFT, UI_SPRITE_ALT_PAGE);
    UI_SpriteDraw(left + 120, top + 160, UI_SPRITE_COMPARE_BOTTOM_RIGHT, UI_SPRITE_ALT_PAGE);
}

/* Draw the row's equipment and item icons. */
/* func_801D5E90 (bate), func_801D6E38 (shisu), func_801DB938 (shop), func_801DEE30 (start) */
MATCH static void Menu_DrawRowIcons(u8* entry, s32 palette_index) {
    u8 palette;

    palette = palette_index & BYTE_MASK;
    UI_WindowDraw(*(u16*)(entry + 4), *(u16*)(entry + 6), 139, 159, (palette_index + 0xF0) & BYTE_MASK,
                  g_SaveData.window_style);
    Menu_DrawEquipment(*(u16*)(entry + 4), *(u16*)(entry + 6), g_Game.members[entry[0xC]].character_index, palette);
    Menu_DrawItemRow(*(u16*)(entry + 4), *(u16*)(entry + 6), g_Game.members[entry[0xC]].character_index, palette);
}
