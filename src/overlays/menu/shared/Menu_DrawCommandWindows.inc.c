/* Draws the experience progress line of a character from x, y. */
/* func_801D4730 (bate), func_801D56D8 (shisu), func_801DA1D8 (shop), func_801DD6D0 (start/08) */
MATCH void Menu_DrawExperienceLine(u16 x, u16 y, u8 type, u8 level, u32 exp) {
    LINE_F2* line;
    s16      x0;
    s32      first;
    s32      second;

    line = (LINE_F2*)g_GfxPrimCursor;
    SetLineF2(line);
    SetSemiTrans(line, 0);
    x0 = x;
    setXY0(line, x0, y);
    first  = Char_GetExpForLevel(type, level);
    second = Char_GetExpForLevel(type, (u8)(level + 1));
    if (second != first) {
        line->x1 = x + (exp - first) * 57 / (second - first);
    } else {
        line->x1 = x0;
    }
    line->y1 = y;
    setRGB0(line, 128, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* Draw the caption string, its icon and the glyph rows.toml. */
/* func_801D484C (bate), func_801D57F4 (shisu), func_801DA2F4 (shop), func_801DD7EC (start) */
MATCH void Menu_DrawZennyWindow(s32 panel_x, s32 panel_y, s32 panel_type, s32 caption_value) {
    s16 y;
    s16 base_x;
    s16 base_y;
    s32 scaled_y;
    u8  i;

    y        = panel_y;
    base_x   = panel_x;
    base_y   = y;
    scaled_y = y << 16;
    UI_WindowDraw(panel_x + 3, y + 3, MENU_ZENNY_WINDOW_WIDTH, MENU_ZENNY_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN,
                  g_SaveData.window_style);
    TEXT_Format(g_UITextFormatBuffer, g_MenuZennyFormat, caption_value);
    y += 4;
    UI_TextDrawASCII((s16)(panel_x + 20), y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    UI_TextDraw(panel_x + 76, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuCaptionIcon);
    UI_SpriteDrawRun((s16)panel_x, (s16)FIX_INT(scaled_y), g_MenuCaptionLeft, 0);
    for (i = 0; i < 11; i++) {
        UI_SpriteDrawRun((s16)(base_x + (i * 8)), (s16)FIX_INT(scaled_y), g_MenuCaptionMiddle, 0);
    }
    UI_SpriteDrawRun(base_x, base_y, g_MenuCaptionRight, 0);
}

/* Draw the play time window: hours and minutes of g_PlayClock with a colon that blinks on the clock's thirtieths count, and the caption row. */
/* func_801DD974 (start), func_801D49D4 (bate), func_801D597C (shisu), func_801DA47C (shop) */
MATCH void Menu_DrawPlayTimeWindow(u16 panel_x, u16 panel_y) {
    u16 x;
    u16 y;
    s16 window_y;
    s16 text_y;
    s16 caption_x;
    u8  i;

    x        = panel_x;
    y        = panel_y;
    window_y = y + 3;
    text_y   = y + 4;
    UI_WindowDraw((u16)(x + 3), (u16)window_y, MENU_PLAY_TIME_WINDOW_WIDTH, MENU_PLAY_TIME_WINDOW_HEIGHT,
                  UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    TEXT_Format(g_UITextFormatBuffer, g_MenuClockFormat, g_SaveData.play_clock.hours);
    UI_TextDrawASCII(x + 33, text_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_MenuClockFormat, g_SaveData.play_clock.minutes);
    UI_TextDrawASCII(x + 60, text_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    if (g_SaveData.play_clock.thirtieths < 0xF) {
        UI_TextDrawString(x + 52, window_y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuClockColon);
        UI_TextDrawString(x + 52, y + 7, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuClockColon);
    }
    UI_SpriteDrawRun(x, y, g_MenuClockCaption, 0);
    for (i = 0, caption_x = x + 24; i < 6; i++) {
        UI_SpriteDrawRun(caption_x + i * 8, y, g_MenuCaptionMiddle, 0);
    }
    UI_SpriteDrawRun(x - 16, y, g_MenuCaptionRight, 0);
}

/* Draws the yes/no prompt: left or right flips the choice, Cancel picks No; returns true once Confirm or Cancel is pressed. */
/* func_801D4BD0 (bate), func_801D5B78 (shisu), func_801DA678 (shop), func_801DDB70 (start) */
MATCH u8 Menu_ChooseYesNo(void) {
    s8* flag;
    u16 pad;
    u16 confirm;

    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0xF);
    flag = &g_MenuYesNoCursor;
    UI_CursorDraw((u16)(((31 - (*flag * 4)) * 8) + 27), 24, 0);
    pad = g_PadStates[0].pressed;
    if (pad & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        *flag = 0;
        return true;
    }
    if (pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        confirm = 0x106;
        if (*flag != 0) {
            confirm = 0x104;
        }
        SND_SEPlay(confirm);
        return true;
    }
    if (pad & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        *flag = (u8)*flag ^ 1;
    }
    return false;
}

/* Draw a row of up to four command buttons from g_MenuCommandRows[row]. */
/* func_801DDC74 (start), func_801D4CD4 (bate), func_801D5C7C (shisu), func_801DA77C (shop) */
MATCH void Menu_DrawCommandRow(s16 x, s16 y, u8 row, u8 selected, s32 unused) {
    u8  i;
    u8* label;
    u16 color;
    s32 offset;
    s32 col;
    s32 label_width;

    row &= BYTE_MASK;
    selected &= BYTE_MASK;
    i = 0;
    if (g_MenuCommandRows[row][0] == 0) {
        return;
    }
    do {
        UI_WindowDraw((s32)(u16)(x + i * 48), (s32)(u16)y, 45, 20, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
        color = UI_TEXT_NORMAL;
        if (selected < g_MenuCommandRows[row][0]) {
            color = (i != selected) ? UI_TEXT_DIM : UI_TEXT_NORMAL;
        }
        if (g_MenuCommandRows[row][1 + i] == 0x12 && (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) == 0) {
            color = UI_TEXT_DIM;
        }
        if (g_MenuCommandRows[row][1 + i] == 8 && (u8)Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN) == 0 &&
            (Item_Count(ITEM_CATEGORY_ITEM, ITEM_SKILL_INK, 0) & HALF_MASK) == 0) {
            color = UI_TEXT_DIM;
        }
        label       = g_MenuCommandLabels[g_MenuCommandRows[row][1 + i]];
        label_width = Game_ReadCommand(label);
        col         = i * 0x30;
        offset      = (4 - (label_width & BYTE_MASK)) * 4 + 6;
        UI_TextDraw((s16)(x + col + offset), (s16)(y + 3), color, MENU_LABEL_LENGTH, label);
        UI_SpriteDrawRun((s16)(x + col), (s16)y, (i != selected) ? g_MenuCommandFrame : g_MenuCommandFrameSelected, 0);
        i++;
    } while (i < g_MenuCommandRows[row][0]);
}

/* Read the u16 value of one entry from the four item category tables. */
/* func_801D4F1C (bate), func_801D5EC4 (shisu), func_801DA9C4 (shop), func_801DDEBC (start) */
MATCH u16 Item_GetPrice(ItemCategory category, s32 item_id) {
    s32 category_byte;

    category_byte = category;
    switch (category_byte & BYTE_MASK) {
        case ITEM_CATEGORY_ITEM:
        default:
            return g_Items[item_id & BYTE_MASK].price;
        case ITEM_CATEGORY_WEAPON:
            return g_Weapons[item_id & BYTE_MASK].price;
        case ITEM_CATEGORY_ARMOR:
            return g_Armors[item_id & BYTE_MASK].price;
        case ITEM_CATEGORY_ACCESSORY:
            return g_Accessories[item_id & BYTE_MASK].price;
    }
}
