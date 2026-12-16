/* Draw one save row. An empty slot draws only the frame and window. */
/* func_801D8208 (bate), func_801D91B0 (shisu), func_801DDCB0 (shop), func_801E11A8 (start/08) */
MATCH void SAVE_DrawSlot(u8 index, s32 left, s32 top, SaveSlotRow* slot) {
    s16 x;
    s16 y;
    s16 label_x;
    u8  i;
    u8  icon;

    x = left;
    y = top;
    UI_WindowDraw(left + 8, y, MENU_SAVE_SLOT_WINDOW_WIDTH, MENU_SAVE_SLOT_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN,
                  g_SaveData.window_style);
    if (slot != NULL) {
        GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
        Menu_DrawPanelIcon((left + 9), (top + 5), (u8)(index + 3), 0x1E, GetClut(16, STAGE_PALETTE_Y),
                           GFX_COLOR_NEUTRAL);
        for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
            icon = slot->bytes.party_order[i];
            if (icon != GAME_NONE) {
                Menu_DrawPortrait((u16)(left + 0x56 + i * 0x29), (u16)(y + 2), icon, 0);
            }
        }
        UI_TextDraw((x + 21), (y + 3), UI_TEXT_NORMAL, CHARACTER_NAME_LENGTH, slot->bytes.name);
        TEXT_Format(g_UITextFormatBuffer, g_SaveSlotLevelFormat, slot->bytes.level);
        UI_TextDrawGlyphString((x + 31), (y + 24), UI_TEXT_NORMAL, g_UITextFormatBuffer);
        TEXT_Format(g_UITextFormatBuffer, g_SaveSlotTimeFormat, slot->bytes.play_hours, slot->bytes.play_minutes);
        label_x = x + 0x27;
        UI_TextDrawGlyphString(label_x, (y + 37), UI_TEXT_NORMAL, g_UITextFormatBuffer);
        UI_TextDrawGlyphString(label_x, (y + 36), UI_TEXT_NORMAL, (u8*)g_SaveSlotTimeColon);
        UI_TextDrawGlyphString(label_x, (y + 39), UI_TEXT_NORMAL, (u8*)g_SaveSlotTimeColon);
        Menu_DrawExperienceLine((x + 0x14), (y + 0x12), 0, slot->bytes.level, (s32)slot->bytes.exp);
    }
#ifdef AVOID_UB
    UI_SpriteDrawRun(x, y, g_SaveSlotFrameSprites, slot != NULL && slot->bytes.event_flag ? UI_SPRITE_ALT_CLUT : 0);
#else
    /* @bug Retail reads slot->bytes.event_flag before it tests slot, so an empty slot reads address 0x14. */
    UI_SpriteDrawRun(x, y, g_SaveSlotFrameSprites, slot->bytes.event_flag && slot ? UI_SPRITE_ALT_CLUT : 0);
#endif
    if (slot != NULL && slot->bytes.event_flag != 0) {
        UI_SpriteDraw((x + 50), (y + 22), MENU_SAVE_SLOT_CLEAR_MARK, 0);
    }
}
