/* When any area draw mode is set, draws HUD sprites 4 and 5 side by side
 * and the value text at their corner.
 */
/* func_801F40FC (area065), func_801F40C4 (area045) */
MATCH void Area_DrawHUDValue(s16 x, s16 y) {
    if ((g_AreaDrawFlags & (AREA_DRAW_SORTED_RECORDS | AREA_DRAW_NEGATIVE_DEPTH | AREA_DRAW_APPEND_ACTOR_PRIMITIVES |
                            AREA_DRAW_APPEND_AREA_PRIMITIVES)) == 0) {
        return;
    }
    Area_DrawHUDSprite(x, y, 4);
    Area_DrawHUDSprite((s16)(x + 0x80), y, 5);
    UI_TextDraw(x + 4, y + 4, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                (u8*)AREA_MESSAGE_TABLE + (u16)(*(u16*)((u8*)&g_TextArenaOffset4 - 4)));
}
