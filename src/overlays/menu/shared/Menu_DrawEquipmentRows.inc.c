/* Draw one party row: the stat values, the icons and the experience to the next level. */
/* func_801D37AC (bate), func_801D4754 (shisu), func_801D9254 (shop), func_801DC74C (start) */
MATCH static void Menu_DrawItemRow(s32 x0, s32 y0, s32 item, s32 selection) {
    Stats* stats;
    s32    row_off;
    u8     count;
    u8     mode;
    u8     palette;
    u8     item_index;
    s16    stat_x;
    s16    stat_y;
    s32    icon_x;
    /* FAKE: use y0 directly for the final count coordinate; pure-C score 88.79%. */
    s32    count_y;

    mode       = selection & BYTE_MASK;
    palette    = (u8)((0u - (u32)(mode != 0)) & 7);
    item_index = item & BYTE_MASK;
    UI_WindowDrawOutline((s16)(x0 + 2), (s16)(y0 + 2), 134, 42, UI_WINDOW_OUTLINE_OPEN_ALL | UI_WINDOW_OUTLINE_BLEND);
    row_off = item_index * PARTY_RECORD_STRIDE;
    stats   = (Stats*)((u8*)&g_SaveData.characters[0].stats + row_off);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, stats->power);
    stat_x = (s16)(x0 + 0x29);
    stat_y = (s16)(y0 + 5);
    UI_TextDrawGlyphString(stat_x, stat_y, (u32)palette, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, stats->defense);
    UI_TextDrawGlyphString(stat_x, (s16)(y0 + 18), (u32)palette, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, stats->intelligence);
    UI_TextDrawGlyphString((s16)(x0 + 111), stat_y, (u32)palette, g_UITextFormatBuffer);
    TEXT_Format(g_UITextFormatBuffer, g_MenuStatFormat, stats->agility);
    UI_TextDrawGlyphString((s16)(x0 + 111), (s16)(y0 + 18), (u32)palette, g_UITextFormatBuffer);
    UI_TextDraw((s16)(x0 + 5), (s16)(y0 + 3), (s32)palette, 4U, g_MenuStatLabels);
    UI_TextDraw((s16)(x0 + 5), (s16)(y0 + 16), (s32)palette, 4U, &g_MenuStatLabels[6]);
    UI_TextDraw((s16)(x0 + 75), (s16)(y0 + 3), (s32)palette, 4U, &g_MenuStatLabels[12]);
    UI_TextDraw((s16)(x0 + 75), (s16)(y0 + 16), (s32)palette, 4U, &g_MenuStatLabels[18]);
    UI_WindowDrawOutline((s16)(x0 + 51), (s16)(y0 + 46), 86, 20, UI_WINDOW_OUTLINE_OPEN_ALL | UI_WINDOW_OUTLINE_BLEND);
    icon_x = (x0 + 0x36) & HALF_MASK;
    Menu_DrawIcon(icon_x, (y0 + 0x30) & HALF_MASK, 4U, mode);
    TEXT_Format(g_UITextFormatBuffer, g_MenuZennyFormat, (s32)g_SaveData.characters[item_index].exp);
    UI_TextDrawGlyphString((s16)(x0 + 78), (s16)(y0 + 48), (u32)palette, g_UITextFormatBuffer);
    Menu_DrawIcon(icon_x, (y0 + 0x39) & HALF_MASK, 5U, mode);
    count = g_SaveData.characters[item_index].level;
    if (count < 0x63U) {
        count_y = y0;
        TEXT_Format(g_UITextFormatBuffer, g_MenuZennyFormat, Char_GetExpForLevel(item_index, (count + 1) & BYTE_MASK));
    } else {
        count_y = y0;
        TEXT_FormatLiteral(g_UITextFormatBuffer, g_MenuNextExpBlank);
    }
    UI_TextDrawGlyphString((s16)(x0 + 78), (s16)(count_y + 57), (u32)palette, g_UITextFormatBuffer);
}

/* The most glyphs one equipment row draws; the record's name field is ITEM_NAME_LENGTH. */
#define MENU_EQUIPMENT_NAME_LENGTH 8

/* Draws a party member's weapon, shield, helmet, armor and two accessories in the equipment slots. */
/* func_801D3B4C (bate), func_801D4AF4 (shisu), func_801D95F4 (shop), func_801DCAEC (start) */
MATCH static void Menu_DrawEquipment(s32 origin_x, s32 origin_y, s32 index, s32 selection) {
    Character* record;
    s32        x;
    s32        y;
    s16        icon_x;
    u8         record_index;
    u8         selected;
    u8         palette;

    x            = origin_x;
    y            = origin_y;
    selected     = selection & BYTE_MASK;
    palette      = selected ? UI_TEXT_DIM : UI_TEXT_NORMAL;
    record_index = index;
    UI_WindowDrawOutline((s16)(x + 2), (s16)(y + 68), 135, 88, UI_WINDOW_OUTLINE_OPEN_ALL | UI_WINDOW_OUTLINE_BLEND);
    icon_x = (s16)(x + 0xF);
    record = &g_SaveData.characters[record_index];
    UI_TextDraw(icon_x, (s16)(y + 70), palette, MENU_EQUIPMENT_NAME_LENGTH, (u8*)(&g_Weapons[record->equip.weapon]));
    UI_TextDraw(icon_x, (s16)(y + 83), palette, MENU_EQUIPMENT_NAME_LENGTH, (u8*)(&g_Armors[record->equip.shield]));
    UI_TextDraw(icon_x, (s16)(y + 96), palette, MENU_EQUIPMENT_NAME_LENGTH, (u8*)(&g_Armors[record->equip.helmet]));
    UI_TextDraw(icon_x, (s16)(y + 109), palette, MENU_EQUIPMENT_NAME_LENGTH, (u8*)(&g_Armors[record->equip.armor]));
    UI_TextDraw(icon_x, (s16)(y + 129), palette, MENU_EQUIPMENT_NAME_LENGTH,
                (u8*)(&g_Accessories[record->equip.accessories[0]]));
    UI_TextDraw(icon_x, (s16)(y + 142), palette, MENU_EQUIPMENT_NAME_LENGTH,
                (u8*)(&g_Accessories[record->equip.accessories[1]]));
    x = (x + 5) & HALF_MASK;
    UI_IconDraw(x, (y + 0x49) & HALF_MASK, 8, selected);
    UI_IconDraw(x, (y + 0x56) & HALF_MASK, 0xA, selected);
    UI_IconDraw(x, (y + 0x63) & HALF_MASK, 9, selected);
    UI_IconDraw(x, (y + 0x70) & HALF_MASK, 0xB, selected);
    UI_IconDraw(x, (y + 0x84) & HALF_MASK, 0xC, selected);
    y += 0x91;
    UI_IconDraw(x, y & HALF_MASK, 0xC, selected);
}

/* The formation preview of the party formation menu. */

/* The formation table as one block, so the preview copies all of it to the stack. */
typedef struct Formations {
    FormationLayout layouts[FORMATION_COUNT];
} Formations;

ASSERT_SIZE(Formations, 0xc8);

/* Centre of the preview inside its frame; the ground arrow sits one pixel left of it. */
#define FORMATION_PREVIEW_CENTER_X 39
#define FORMATION_PREVIEW_CENTER_Y 23
#define FORMATION_PREVIEW_NAME_Y   40

/* Shade of a member that does not blink, and the base of a blinking member's pulse. */
#define FORMATION_SHADE_IDLE       0x70
#define FORMATION_SHADE_PULSE      0x3F

/* The frame's top and bottom edges: one 8-pixel column, six times. */
#define FORMATION_FRAME_COLUMNS    6

/* func_801DCDB8 (start), func_801D98C0 (shop), func_801D3E18 (bate), func_801D4DC0 (shisu) */
MATCH void Menu_DrawFormationPreview(u16 x, u16 y, u8 index, u8 blink, s32 angle) {
    Formations       table;
    FormationOrder   order;
    u8               shade[PARTY_SLOT_COUNT];
    FormationLayout* layout;
    u8               members;
    u8               i;
    u8               j;
    POLY_G3*         poly;
    s8               swap;

    table = *(Formations*)g_MenuFormations;
    order = g_MenuFormationOrder;
    UI_WindowDraw(x + 3, y + 3, MENU_FORMATION_WINDOW_WIDTH, MENU_FORMATION_WINDOW_HEIGHT, UI_WINDOW_STYLE_PLAIN,
                  g_SaveData.window_style);

    layout = &table.layouts[index];
    UI_TextDrawString(x + FORMATION_PREVIEW_CENTER_X - layout->name_length * 4, y + FORMATION_PREVIEW_NAME_Y,
                      UI_TEXT_NORMAL, layout->name_length, layout->name);

    switch (index) {
        case 0:
            members = 1;
            break;
        case 1:
        case 2:
        case 3:
            members = 2;
            break;
        default:
            members = 3;
            break;
    }

    /* Turn the arrow and the members by angle, x at twice the scale of y. */
    for (i = 0; i < ARRAY_COUNT(g_MenuFormationArrow); i++) {
        g_MenuFormationArrowTurned[i].x =
            (g_MenuFormationArrow[i].x * rcos(angle) - g_MenuFormationArrow[i].y * rsin(angle)) >> 11;
        g_MenuFormationArrowTurned[i].y =
            (g_MenuFormationArrow[i].x * rsin(angle) + g_MenuFormationArrow[i].y * rcos(angle)) >> 12;
    }

    poly = (POLY_G3*)g_GfxPrimCursor;
    SetPolyG3(poly);
    setXY3(poly, x + FORMATION_PREVIEW_CENTER_X - 1 + g_MenuFormationArrowTurned[0].x,
           y + FORMATION_PREVIEW_CENTER_Y + g_MenuFormationArrowTurned[0].y,
           x + FORMATION_PREVIEW_CENTER_X - 1 + g_MenuFormationArrowTurned[1].x,
           y + FORMATION_PREVIEW_CENTER_Y + g_MenuFormationArrowTurned[1].y,
           x + FORMATION_PREVIEW_CENTER_X - 1 + g_MenuFormationArrowTurned[2].x,
           y + FORMATION_PREVIEW_CENTER_Y + g_MenuFormationArrowTurned[2].y);
    poly->r0 = poly->g0 = g_MenuFormationArrowTurned[0].y * 8 - 97;
    poly->b0            = 0;
    poly->r1 = poly->g1 = g_MenuFormationArrowTurned[1].y * 8 - 97;
    poly->b1            = 0;
    poly->r2 = poly->g2 = g_MenuFormationArrowTurned[2].y * 8 - 97;
    poly->b2            = 0;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));

    j = 1;
    for (i = 0; i < members; i++) {
        if (blink & j) {
            if (g_FrameCount & 8) {
                shade[i] = ((g_FrameCount & 6) << 5) + FORMATION_SHADE_PULSE;
            } else {
                shade[i] = ((~g_FrameCount & 6) << 5) + FORMATION_SHADE_PULSE;
            }
        } else {
            shade[i] = FORMATION_SHADE_IDLE;
        }

        g_MenuFormationSpots[i].x = (layout->offsets[i].vx * rcos(angle) - layout->offsets[i].vy * rsin(angle)) >> 11;
        g_MenuFormationSpots[i].y = (layout->offsets[i].vx * rsin(angle) + layout->offsets[i].vy * rcos(angle)) >> 12;
        j <<= 1;
    }

    /* Sort the members back to front, so the nearer icons draw over the farther ones. */
    for (i = 0; i < members - 1; i++) {
        for (j = 0; j < members - 1 - i; j++) {
            if (g_MenuFormationSpots[j].y > g_MenuFormationSpots[j + 1].y) {
                swap                          = g_MenuFormationSpots[j].x;
                g_MenuFormationSpots[j].x     = g_MenuFormationSpots[j + 1].x;
                g_MenuFormationSpots[j + 1].x = swap;

                swap                          = g_MenuFormationSpots[j].y;
                g_MenuFormationSpots[j].y     = g_MenuFormationSpots[j + 1].y;
                g_MenuFormationSpots[j + 1].y = swap;

                swap                 = order.members[j];
                order.members[j]     = order.members[j + 1];
                order.members[j + 1] = swap;

                swap         = shade[j];
                shade[j]     = shade[j + 1];
                shade[j + 1] = swap;
            }
        }
    }

    /* Each icon stands on its spot: the spot is the middle of the icon's bottom edge. */
    for (i = 0; i < members; i++) {
        Menu_DrawPanelIcon(x + FORMATION_PREVIEW_CENTER_X + g_MenuFormationSpots[i].x - 4,
                           y + FORMATION_PREVIEW_CENTER_Y + g_MenuFormationSpots[i].y - 8, (u8)(order.members[i] + 3),
                           0x1E, GetClut(16, STAGE_PALETTE_Y), shade[i]);
    }

    UI_SpriteDrawRun(x, y, g_MenuFormationFrameLeft, 0);
    for (i = 0; i < FORMATION_FRAME_COLUMNS; i++) {
        UI_SpriteDrawRun(x + i * 8, y, g_MenuFormationFrameMiddle, 0);
    }
    UI_SpriteDrawRun(x, y, g_MenuFormationFrameRight, 0);
}

/* Draw one 16x8 icon cell from the fixed D8 atlas row. */
/* func_801D2520 (sisyou), func_801D4564 (bate), func_801D550C (shisu), func_801DA00C (shop), func_801DD504 (start) */
MATCH void Menu_DrawIcon(u16 sprite_x, u16 sprite_y, u8 icon_column, u8 shade_mode) {
    SPRT* sprt;
    s32   tpage;
    s32   u;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
    GFX_AddDrawMode(tpage);
    sprt = (SPRT*)g_GfxPrimCursor;
    setWH(sprt, 16, 8);
    sprt->clut = STAGE_PALETTE_CLUT;
    if ((shade_mode & BYTE_MASK) == 0) {
        sprt->r0 = sprt->g0 = sprt->b0 = GFX_COLOR_NEUTRAL;
    } else {
        sprt->r0 = sprt->g0 = sprt->b0 = 16;
    }
    sprt->v0 = 216;
    u        = (icon_column & BYTE_MASK) << 4;
    sprt->u0 = u;
    setXY0(sprt, sprite_x, sprite_y);
    SetSprt(sprt);
    PSX_SET_SEMI_TRANSPARENT(sprt);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}
