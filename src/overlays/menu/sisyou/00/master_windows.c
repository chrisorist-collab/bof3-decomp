/* The stat, party, experience and portrait windows the master menu shares with the other menu overlays. */
#include "sisyou_00.h"

void        Menu_DrawPortrait(u16 x, u16 y, u8 sprite_id, u8 shade);
static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color);
s32         Char_GetExpForLevel(s32 character, s32 level);

/* "%3d" format and the stat-label strings in this overlay. */

/* Stat glyph-row templates in this overlay. */

/* func_801D1444 */
MATCH void Menu_DrawStatPanel(u16 panel_x, u16 panel_y, u8 palette_index) {
    u8*        base;
    Character* entryp;
    s16        xb;
    s16        x30;
    s16        x53;
    s16        x78;
    s16        y8;
    s16        y10;
    s16        y15;
    s16        y17;
    u8         i;
    base = &g_SaveData.window_style;
    y15  = panel_x + 5;
    UI_WindowDraw((y15), ((panel_y + 3)), MENU_STAT_WINDOW_WIDTH, MENU_STAT_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN,
                  base[0]);
    xb     = panel_x + 0xB;
    y8     = panel_y + 8;
    entryp = (Character*)(&g_SaveData.window_style + 22 + palette_index * PARTY_RECORD_STRIDE);
    UI_TextDraw(xb, y8, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuLabelPower);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, entryp->stats.power);
    x30 = panel_x + 0x30;
    y10 = panel_y + 0xA;
    UI_TextDrawGlyphString(x30, y10, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    y15 = panel_y + 0x15;
    UI_TextDraw(xb, y15, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuLabelDefense);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, entryp->stats.defense);
    y17 = panel_y + 0x17;
    UI_TextDrawGlyphString(x30, y17, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    x53 = panel_x + 0x53;
    UI_TextDraw(x53, y8, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuLabelIntelligence);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, entryp->stats.intelligence);
    x78 = panel_x + 0x78;
    UI_TextDrawGlyphString(x78, y10, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    UI_TextDraw(x53, y15, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_MenuLabelAgility);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, entryp->stats.agility);
    UI_TextDrawGlyphString(x78, y17, UI_TEXT_NORMAL, g_UITextFormatBuffer);
    if (entryp->master_id != GAME_NONE) {
        x30 = entryp->master_id + 0x111;
        UI_MessageSetVariable(0, 8, UI_MessageGetText(x30));
        WinDrawCueText(xb, panel_y + 34, 0x34);
    }
    UI_SpriteDrawRun(panel_x, panel_y, g_MenuStatFrameLeft, 0);
    for (i = 0; i < 16; i++) {
        UI_SpriteDrawRun(panel_x + (i * 8), panel_y, g_MenuStatFrameMiddle, 0);
    }

    UI_SpriteDrawRun(panel_x, panel_y, g_MenuStatFrameRight, 0);
}

/* func_801D177C */
MATCH void Menu_DrawMasterPartyRow(u16 x, u16 y, u8 entry, u8 icon) {
    Character* record;
    u8*        base;
    s16        text_x;
    s16        text_y;
    u32        value;
    s32        align;

    base = &g_SaveData.window_style;
    UI_WindowDraw((x + 3), (y + 3), MENU_CHARACTER_WINDOW_WIDTH, MENU_CHARACTER_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN,
                  base[0]);
    /* FAKE: the record base is formed straight from the byte symbol; folding the offset through the pointer local places the address pair too early. */
    record = (Character*)(&g_SaveData.window_style + 0x16) + entry;
    Menu_DrawPortrait((x + 86), (y + 0x2), record->character_id, ((record->status >> 6) & 2));
    UI_TextDraw((x + 20), (y + 3), UI_TEXT_NORMAL, CHARACTER_NAME_LENGTH, (u8*)record);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, record->level);
    UI_TextDrawGlyphString((x + 22), (y + 23), UI_TEXT_NORMAL, g_UITextFormatBuffer);

    /* Retail reads the status halfword and the next one as a word. */
    if ((LOWU(record->status) & (STATUS_CONFUSED | STATUS_POISONED)) == (STATUS_CONFUSED | STATUS_POISONED)) {
        if (g_FrameCount & 0x20) {
            UI_TextDrawString((x + 46), (y + 23), UI_TEXT_STATUS, MENU_LABEL_LENGTH, g_MenuLabelPoison);
        } else {
            UI_TextDrawString((x + 46), (y + 23), UI_TEXT_STATUS, MENU_LABEL_LENGTH, g_MenuLabelConfusion);
        }
    } else if (record->status & STATUS_POISONED) {
        UI_TextDrawString((x + 46), (y + 23), UI_TEXT_STATUS, MENU_LABEL_LENGTH, g_MenuLabelPoison);
    } else if (record->status & STATUS_CONFUSED) {
        UI_TextDrawString((x + 46), (y + 23), UI_TEXT_STATUS, MENU_LABEL_LENGTH, g_MenuLabelConfusion);
    }

    value = record->hp;
    align = (record->status >> 11) & 0x4;
    if (value < 2U) {
        align = 2;
    }
    TEXT_Format(g_UITextFormatBuffer, g_MenuCurrentValueFormat, value);
    text_x = (x + 22);
    text_y = (y + 31);
    UI_TextDrawGlyphString(text_x, text_y, align, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_MenuMaxValueFormat, record->stats.max_hp);
    UI_TextDrawGlyphString(text_x, text_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);

    align = ((record->stats.max_ap >> 2) >= record->ap) ? 4 : 0;
    if (record->ap == 0) {
        align = 2;
    }
    TEXT_Format(g_UITextFormatBuffer, g_MenuCurrentValueFormat, record->ap);
    text_y = (y + 39);
    UI_TextDrawGlyphString(text_x, text_y, align, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_MenuMaxValueFormat, record->stats.max_ap);
    UI_TextDrawGlyphString(text_x, text_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);

    UI_SpriteDrawRun(x, y, g_MenuCharacterFrameSprites, 0);
    Menu_DrawExperienceLine((x + 20), (y + 18), entry, record->level, record->exp);
    GFX_AddDrawMode(getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    Menu_DrawPanelIcon((x + 9), (y + 5), (u8)(icon + 3), 30, GetClut(16, STAGE_PALETTE_Y), 128);
}

s32 Char_GetExpForLevel(s32 character, s32 level);

/* Draws the experience line for character `char_id` at `level`, from the cumulative experience: the sum of the `exp` halfwords of the first `level` 8-byte LevelGrowth rows for that character in the level-growth table (0x318-byte character stride). */

/* func_801D1B28 */
MATCH void Menu_DrawExperienceLine(u16 x, u16 y, u8 char_id, u8 level, u32 exp) {
    LINE_F2* line;
    s16      x0;
    s32      level_exp;
    s32      next_exp;

    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    SetSemiTrans(line, 0);
    x0 = x;
    setXY0(line, x0, y);
    level_exp = Char_GetExpForLevel(char_id, level);
    next_exp  = Char_GetExpForLevel(char_id, (u8)(level + 1));
    if (next_exp != level_exp) {
        line->x1 = x + (exp - level_exp) * 57 / (next_exp - level_exp);
    } else {
        line->x1 = x0;
    }
    line->y1 = y;
    setRGB0(line, 128, 0, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Char_GetExpForLevel.inc.c"

/* func_801D1CC0 */
MATCH void Menu_DrawSelectionBox(s32 x, s32 y, s32 width, s32 height, u8 color, u8 mask) {
    LINE_F3* line3;
    LINE_F4* line4;
    u8       rgb[PARTY_MEMBER_RGB_COUNT];
    u32      shade;
    u8       bit;
    u8       i;
    s32      x_corner;
    s32      y_corner;
    s32      y_bottom;

    if (color != 0) {
        shade = (((g_FrameCount & 0x8) ? (g_FrameCount & 0x6) : (~g_FrameCount & 0x6)) << 5) | 0x3F;
    } else {
        shade = 0xFF;
    }
    bit = 1;
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (mask & bit) {
            rgb[i] = shade;
        } else {
            rgb[i] = 0;
        }
        bit <<= 1;
    }

    line3 = GFX_CURSOR(LINE_F3);
    SetLineF3(line3);
    x_corner = x + 4;
    y_bottom = y + height - 1;
    y_corner = y + 4;
    setXY3(line3, x_corner, y, x, y_corner, x, y_bottom);
    setRGB0(line3, rgb[2], rgb[1], rgb[0]);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F3));

    line4 = GFX_CURSOR(LINE_F4);
    SetLineF4(line4);
    /* DIAG(1): the original stores the quad corners x0,y0,x3,y3,y1,y2,x2,x1; the scheduler preserves statement order here, so spell that order. */
    setXY0(line4, x_corner, y);
    line4->x3 = x;
    line4->y3 = y_bottom;
    line4->y1 = y;
    line4->y2 = y_bottom;
    line4->x1 = (line4->x2 = x + width - 1);
    setRGB0(line4, rgb[2], rgb[1], rgb[0]);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F4));
}

/* Shared code, placed here for link order. */
#include "shared/Menu_DrawHeaderBar.inc.c"

/* g_EmiLoadedCharacterIndex, the front-end mode byte owned by the main executable: the low 7 bits select the current mode. */

/* Panel atlas records: u, v, clut x, clut y (4-byte stride). */

/* func_801D23A0 */
MATCH void Menu_DrawPortrait(u16 x, u16 y, u8 sprite_id, u8 shade) {
    SPRT*               sprt;
    MenuPortraitSprite* entry;
    s32                 shade_value;
    s32                 tpage;
    u16                 clut;

    if ((sprite_id & BYTE_MASK) == 4 && (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) != 5 &&
        (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) != 0xC) {
        sprite_id = 0xB;
    }
    entry = &g_MenuPortraitAtlas[sprite_id & BYTE_MASK];

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 896, 256);
    GFX_AddDitheredDrawMode(GFX_LAYER_UI, tpage);

    sprt = GFX_CURSOR(SPRT);
    SetSprt(sprt);

    shade_value = shade & BYTE_MASK;
    /* Retail writes b0, g0, r0 as one block in the first two arms. */
    if (shade_value == 0) {
        sprt->b0 = GFX_COLOR_NEUTRAL;
        sprt->g0 = GFX_COLOR_NEUTRAL;
        sprt->r0 = GFX_COLOR_NEUTRAL;
    } else if (shade_value == 1) {
        sprt->b0 = 48;
        sprt->g0 = 48;
        sprt->r0 = 48;
    } else {
        sprt->g0 = 64;
        sprt->r0 = 64;
        sprt->b0 = GFX_COLOR_NEUTRAL;
    }

    setXY0(sprt, x, y);
    setUV0(sprt, entry->u, entry->v);
    clut = getClut(entry->clut_x, entry->clut_y + 0x1E0);
    setWH(sprt, 40, 48);
    sprt->clut = clut;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801D2520 */
MATCH static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color) {
    UI_DrawPanelIcon(x, y, u, v, clut, color);
}
