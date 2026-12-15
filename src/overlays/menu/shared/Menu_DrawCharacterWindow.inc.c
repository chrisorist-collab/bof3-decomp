/* Draws one party member's status window from g_SaveData.characters. */
#ifndef MENU_LABEL_POISON
#  define MENU_LABEL_POISON g_MenuLabelPoison
#endif
#ifndef MENU_LABEL_CONFUSION
#  define MENU_LABEL_CONFUSION g_MenuLabelConfusion
#endif
#ifndef MENU_FMT_CURRENT
#  define MENU_FMT_CURRENT g_MenuCurrentValueFormat
#endif
#ifndef MENU_FMT_MAX
#  define MENU_FMT_MAX g_MenuMaxValueFormat
#endif
#ifndef MENU_CHAR_FRAME_SPRITES
#  define MENU_CHAR_FRAME_SPRITES g_MenuCharacterFrameSprites
#endif

/* func_801D27C4 (bate), func_801D376C (shisu), func_801D826C (shop), func_801DB764 (start/08) */
MATCH void Menu_DrawCharacterWindow(s32 px, s32 py, u8 character_index, s32 shaded, s32 unused) {
    Character* records;
    Character* stats;
    u32        clut;
    u32        text_clut;
    s32        text_y;
    s32        x;
    s32        y;

    clut = (u8)shaded ? 7 : 0;
    UI_WindowDraw(px + 3, py + 3, MENU_CHARACTER_WINDOW_WIDTH, MENU_CHARACTER_WINDOW_HEIGHT, (u8)shaded,
                  g_SaveData.window_style);
    x = px;
    y = py;
    /* FAKE: the block keeps the x and y copies below the window call. */
    do {
        records = g_SaveData.characters;
        stats   = &records[character_index];
        Menu_DrawCharacterPortrait(px + 0x56, py + 2, stats->character_id,
                                   (u8)shaded == 0 ? (stats->status >> 6) & 2 : 1);
        text_clut = clut & BYTE_MASK;
        UI_TextDraw(x + 20, y + 3, text_clut, CHARACTER_NAME_LENGTH, stats->name);
    } while (0);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, stats->level);
    text_y = (s16)(y + 0x17);
    UI_TextDrawGlyphString(x + 22, text_y, text_clut, g_UITextFormatBuffer);
    if ((LOWU(stats->status) & (STATUS_CONFUSED | STATUS_POISONED)) == (STATUS_CONFUSED | STATUS_POISONED)) {
        if (g_FrameCount & 0x20) {
            UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, MENU_LABEL_POISON);
        } else {
            UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, MENU_LABEL_CONFUSION);
        }
    } else if (stats->status & STATUS_POISONED) {
        UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, MENU_LABEL_POISON);
    } else if (stats->status & STATUS_CONFUSED) {
        UI_TextDrawString(x + 46, text_y, text_clut != 0 ? text_clut : 1, MENU_LABEL_LENGTH, MENU_LABEL_CONFUSION);
    }
    if (stats->hp < (u32)(stats->stats.max_hp >> 2)) {
        stats->status |= STATUS_LOW_HP;
    } else {
        stats->status &= ~STATUS_LOW_HP;
    }
    if ((u8)shaded == 0) {
        if (stats->status & STATUS_LOW_HP) {
            clut = 4;
        }
        if (stats->hp < 2) {
            clut = 2;
        }
    } else {
        clut = 7;
    }
    TEXT_Format(g_UITextFormatBuffer, MENU_FMT_CURRENT, stats->hp);
    UI_TextDrawGlyphString(x + 22, y + 31, clut, g_UITextFormatBuffer);
    if ((u8)shaded == 0) {
        clut = (stats->fatigue != 0) * 4;
    } else {
        clut = 7;
    }
    TEXT_Format(g_UITextFormatBuffer, MENU_FMT_MAX, stats->stats.max_hp);
    UI_TextDrawGlyphString(x + 22, y + 31, clut, g_UITextFormatBuffer);
    clut = (u8)shaded ? 7 : 0;
    if ((u8)shaded == 0) {
        if (stats->ap < (u32)(stats->stats.max_ap >> 2)) {
            clut = 4;
        }
        if (stats->ap == 0) {
            clut = 2;
        }
    } else {
        clut = 7;
    }
    TEXT_Format(g_UITextFormatBuffer, MENU_FMT_CURRENT, stats->ap);
    UI_TextDrawGlyphString(x + 22, y + 39, clut, g_UITextFormatBuffer);
    clut = (u8)shaded ? 7 : 0;
    TEXT_Format(g_UITextFormatBuffer, MENU_FMT_MAX, stats->stats.max_ap);
    UI_TextDrawGlyphString(x + 22, y + 39, clut, g_UITextFormatBuffer);
    UI_SpriteDrawRun(x, y, MENU_CHAR_FRAME_SPRITES, 0);
    Menu_DrawExperienceLine(x + 0x14, y + 0x12, character_index, stats->level, stats->exp);
    /* FAKE: dead stores keep px and py the CSE heads of their x and y copies. */
    px = 0;
    py = 0;
}

#undef MENU_LABEL_POISON
#undef MENU_LABEL_CONFUSION
#undef MENU_FMT_CURRENT
#undef MENU_FMT_MAX
#undef MENU_CHAR_FRAME_SPRITES
