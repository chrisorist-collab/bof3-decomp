/* The party and enemy panels the battle draws. */
#include "battle_03.h"
#include "hooks/online.h"

#define BATTLE_PANEL_FRAME_COLOR BATTLE_WINDOW_COLORS[((s8)g_SaveData.window_style * 32) | 16]

/* Draws the four bevel border rails around a battle panel. */
static inline void Battle_DrawBevelBorder(s16 x, s16 y, s16 width, s16 height, u8 r, u8 g, u8 b) {
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 2), (s16)(x + width), (s16)(y + 2), r, g, b);
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 3), (s16)(x + 2), (s16)(y + height), r, g, b);
    Battle_DrawBlendedLine((s16)(x + width), (s16)(y + 2), (s16)(x + width), (s16)(y + height), r, g, b);
    Battle_DrawBlendedLine((s16)(x + 2), (s16)(y + height), (s16)(x + width), (s16)(y + height), r, g, b);
}

/* Draw the battle panel frame, its two glyphs and the horizontal rails. */
static inline void Battle_DrawBevelFrame(s32 x, s32 y, s32 type, s32 bevel, s32 width) {
    u16 color;
    u8  r;
    u8  g;
    u8  b;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    color = BATTLE_PANEL_FRAME_COLOR;
    r     = PSX_COLOR_R(color) << 3;
    g     = PSX_COLOR_G(color) << 3;
    b     = PSX_COLOR_B(color) << 3;
    Battle_DrawWindowTile((s16)x, (s16)(y + 2), type, 1);
    Battle_DrawFrameBevel((s16)x, (s16)y, bevel, 1);
    Battle_DrawFrameBevel((s16)x, (s16)(y + 0x11), bevel + 1, 1);
    Battle_DrawBevelBorder((s16)x, (s16)y, (s16)width, 0x10, r, g, b);
}

static void Battle_DrawIcon(u8 clut_index, u16 x, u16 y, u16 width, u8 height, u8 shade);

/* Draws one battle panel per party member: the frame, the member's name and
 * status glyph, the HP and AP values and the rails around the row. */
/* func_801D750C */
MATCH void Battle_DrawPartyPanel(s16 x, s16 y) {
#ifdef BOF3_GODOT_ONLINE
    if (OnlineRt_HideNativeHud()) return;
#endif
    s16 column_x;
    s8  clut;
    u16 color;
    u8  i;
    u8  r;
    u8  g;
    u8  b;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    Battle_DrawFrameBevel(x, y, ((g_Battle.party_count * 2) + BATTLE_BEVEL_PARTY_1_TOP - 2) & 0xFE, 1);
    Battle_DrawFrameBevel(x, (s16)(y + 0x18),
                          ((g_Battle.party_count * 2) + BATTLE_BEVEL_PARTY_1_BOTTOM - 2) & BYTE_MASK, 1);
    Battle_DrawWindowTile(x, (s16)(y + 2), (g_Battle.party_count + 0xD) & BYTE_MASK, 1);
    color = BATTLE_PANEL_FRAME_COLOR;
    r     = PSX_COLOR_R(color) << 3;
    g     = PSX_COLOR_G(color) << 3;
    b     = PSX_COLOR_B(color) << 3;
    for (i = 0; i < g_Battle.party_count; i++) {
        column_x = x + 0x14;
        Battle_DrawTile(column_x, (s16)(y + 0xE), 9, 0, 0);
        Battle_DrawGaugeBar(column_x, (s16)(y + 0xE), g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].v.gauge.hp_bar,
                            g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].flags, 0);
        if (g_Game.members[i].chr.stats.max_ap != 0) {
            Battle_DrawPanelLine(column_x, (s16)(y + 0xE),
                                 (s16)(x + (g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].v.gauge.ap_bar + 0x14)),
                                 (s16)(y + 0xE), 100, 0, 200);
            if (g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].ap_extra_bar != 0) {
                Battle_DrawPanelLine((s16)(x + (g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].v.gauge.ap_bar + 0x14)),
                                     (s16)(y + 0xE),
                                     (s16)(g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].ap_extra_bar +
                                           (g_UIPanelTasks[i + MENU_PANEL_BATTLER_FIRST].v.gauge.ap_bar + column_x)),
                                     (s16)(y + 0xE), 200, 0, 0);
            }
        }
        if (g_Game.members[i].chr.status & STATUS_KO) {
            clut = 2;
        } else {
            clut = (g_Game.members[i].chr.status & STATUS_AILMENT_MASK) != 0;
        }
        UI_TextDrawString((s16)(x + 6), (s16)(y + 5), clut, CHARACTER_NAME_LENGTH, g_Game.members[i].chr.name);
        Battle_DrawStatLabel((u16)(x + 0x3A), (u16)(y + 6), 1);
        Battle_DrawStatLabel((u16)(x + 4), (u16)(y + 0xE), 0);
        if (g_Game.members[i].chr.status & STATUS_KO) {
            clut = 2;
        } else {
            clut = (g_Game.members[i].chr.status >> 0xB) & 4;
        }
        Battle_DrawSmallNumber((s16)(x + 0x48), (s16)(y + 0xF), clut, g_Game.members[i].chr.hp);
        if (g_Game.members[i].chr.ap == 0 || (g_Game.members[i].chr.status & STATUS_KO)) {
            clut = 2;
        } else {
            clut = (g_Game.members[i].chr.ap < (g_Game.members[i].chr.stats.max_ap >> 2)) << 2;
        }
        Battle_DrawSmallNumber((s16)(x + 0x48), (s16)(y + 8), clut, g_Game.members[i].chr.ap);
        Battle_DrawBevelBorder(x, y, 0x5D, 0x17, r, g, b);
        x += 0x5E;
    }
}

/* FAKE: the panel calls pass full coordinates and sizes. Narrowing here changes the frame from 56 to 48 bytes. */
#define DRAW_PANEL_CELL FAKE_NO_PROTO(UI_IconDrawCell)

/* The battle panels. Each panel has an (x, y) offset pair in D_801EAE94 and a
 * width in g_Battle.panel_widths; panels 0-4 are the queued battle panels and panels 5-6
 * the two entrance origins. g_Battle.panel_slot names the selected panel slot. */

/* draws the queued battle panels and the two entrance origins around (x, y), each quad sized by the
 * width of its own panel.
 */
/* func_801D7A40 */
MATCH void Battle_DrawPanels(s16 x, s16 y) {
    u8  panel_index;
    u8  panel_width;
    u8  shade;
    u8* entrance_widths;

#ifdef BOF3_GODOT_ONLINE
    if (OnlineRt_HideNativeHud()) return;
#endif
    shade = 0;
    for (panel_index = 0; panel_index < BATTLE_PANEL_SLOT_COUNT; panel_index++) {
        if (panel_index != g_Battle.panel_slot) {
            shade = 0x80;
            /* Panels 2 and 3 use shade 0x40 instead of 0x80 while the battle
             * message slot's word at +0x128 has 0x2 set. */
            if ((panel_index == 0x2 || panel_index == 3) &&
                (g_BattleMessageSlot->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
                shade = 0x40;
            }
            panel_width = g_Battle.panel_widths[panel_index];
            DRAW_PANEL_CELL(panel_index, x + s_BattlePanelOffsets[panel_index].x - (panel_width >> 1),
                            y + s_BattlePanelOffsets[panel_index].y - (panel_width >> 1),
                            panel_width + BATTLE_PANEL_SIZE, panel_width + BATTLE_PANEL_SIZE, shade);
        }
    }
    if (g_Battle.panel_slot < BATTLE_PANEL_SLOT_COUNT) {
        shade = 0x80;
        if ((g_Battle.panel_slot == 0x2 || g_Battle.panel_slot == 3) &&
            (g_BattleMessageSlot->u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
            shade = 0x40;
        }
    }
    panel_width = g_Battle.panel_widths[g_Battle.panel_slot];
    if (panel_width == 0) {
        DRAW_PANEL_CELL(g_Battle.panel_slot, x + s_BattlePanelOffsets[g_Battle.panel_slot].x,
                        y + s_BattlePanelOffsets[g_Battle.panel_slot].y, BATTLE_PANEL_SIZE, BATTLE_PANEL_SIZE, shade);
    } else {
        Battle_DrawIcon(g_Battle.panel_slot, (x + s_BattlePanelOffsets[g_Battle.panel_slot].x - (panel_width >> 1)),
                        (y + s_BattlePanelOffsets[g_Battle.panel_slot].y - (panel_width >> 1)),
                        (u8)(panel_width + BATTLE_PANEL_SIZE), (panel_width + BATTLE_PANEL_SIZE), shade);
    }
    /* The entrance origins are the panels after the queued ones, with their
     * offsets and widths in the same two tables; a battle quad's palette row
     * follows the panel index. */
    entrance_widths = g_Battle.panel_widths + BATTLE_PANEL_SLOT_COUNT;
    panel_width     = entrance_widths[0];
    if (panel_width != 0) {
        Battle_DrawIcon(BATTLE_PANEL_SLOT_COUNT,
                        (x + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT].x - (panel_width >> 1)),
                        (y + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT].y - (panel_width >> 1)),
                        (u8)(panel_width + BATTLE_PANEL_SIZE), (panel_width + BATTLE_PANEL_SIZE), 0x80);
    }
    entrance_widths++;
    panel_width = entrance_widths[0];
    if (panel_width != 0) {
        Battle_DrawIcon(BATTLE_PANEL_SLOT_COUNT + 1,
                        (x + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT + 1].x - (panel_width >> 1)),
                        (y + s_BattlePanelOffsets[BATTLE_PANEL_SLOT_COUNT + 1].y - (panel_width >> 1)),
                        (u8)(panel_width + BATTLE_PANEL_SIZE), (panel_width + BATTLE_PANEL_SIZE), 0x80);
    }
}

/* func_801D7D10 */
MATCH static void Battle_DrawIcon(u8 clut_index, u16 x, u16 y, u16 width, u8 height, u8 shade) {
    BattleIconPalette clut_table;
    POLY_FT4*         prim;
    s32               u0;

    clut_table = g_BattleIconPalette;
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 256, 256));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    setRGB0(prim, shade, shade, shade);
    setXY4(prim, x, y, x + (u8)width, y, x, y + height, x + (u8)width, y + height);
    u0 = clut_index * 0x18;
    setUV4(prim, u0, 224, u0 + 24, 224, u0, 248, u0 + 24, 248);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 256, 256);
    prim->clut  = (clut_table.bytes[clut_index] & 0x3F) | STAGE_PALETTE_CLUT;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801D7EB0 */
MATCH void Battle_DrawMessagePanelFrame(s32 x, s32 y) {
    Battle_DrawBevelFrame(x, y, 3, BATTLE_BEVEL_MESSAGE_TOP, 0x115);
}

/* func_801D8090 */
MATCH static void Battle_DrawSmallPanelFrame(s32 x, s32 y) {
    Battle_DrawBevelFrame(x, y, 6, BATTLE_BEVEL_SMALL_TOP, 0x45);
}

/* func_801D8270 */
MATCH void Battle_DrawEventPanelFrame(s32 x, s32 y) {
    Battle_DrawBevelFrame(x, y, 0xA, BATTLE_BEVEL_EVENT_TOP, 0x65);
}

/* func_801D8450 */
MATCH void Battle_DrawCommandLabel(u32 panel_index) {
    u8  index;
    s16 x;
    u16 y;
    u16 color;
    u8  r;
    u8  g;
    u8  b;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    index = panel_index;
    x     = g_BattleCommandFrames[index].x;
    y     = g_BattleCommandFrames[index].y;
    color = BATTLE_PANEL_FRAME_COLOR;
    r     = PSX_COLOR_R(color) << 3;
    g     = PSX_COLOR_G(color) << 3;
    b     = PSX_COLOR_B(color) << 3;
    Battle_DrawWindowTile(x, (y + 2), 5, 1);
    Battle_DrawFrameBevel(x, y, BATTLE_BEVEL_LABEL_TOP, 1);
    Battle_DrawFrameBevel(x, (y + 0x11), BATTLE_BEVEL_LABEL_BOTTOM, 1);
    Battle_DrawBevelBorder(x, y, 0x25, 0x10, r, g, b);
    UI_TextDraw((x + 8), (y + 3), UI_TEXT_NORMAL, 8, (u8*)(g_BattleCommandLabels + index * 2u));
}

/* Draws an enemy's name panel: the two-pass frame around the name and the dimmer lower band. */
/* func_801D8690 */
MATCH void Battle_DrawEnemyPanel(s16 x, s16 y, s32 slot) {
#ifdef BOF3_GODOT_ONLINE
    if (OnlineRt_HideNativeHud()) return;
#endif
    s16 color_r;
    s16 color_g;
    s16 color_b;
    u16 packed_color;
    u8  index;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    index        = slot - BATTLE_PARTY_CHARACTERS_COUNT;
    packed_color = BATTLE_PANEL_FRAME_COLOR;
    color_r      = PSX_COLOR_R(packed_color) * 8;
    color_g      = (packed_color >> 2) & 0xF8;
    color_b      = (packed_color >> 7) & 0xF8;
    Battle_DrawWindowTile((s16)(x + 4), (s16)(y + 8), 8, 1);
    Battle_DrawFrameBevel((s16)(x + 4), (s16)(y + 6), BATTLE_BEVEL_ENEMY_TOP, 1);
    Battle_DrawFrameBevel((s16)(x + 4), (s16)(y + 0x19), BATTLE_BEVEL_ENEMY_BOTTOM, 1);
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Battle_DrawWindowTile(x, (s16)(y + 2), 8, 0);
    Battle_DrawTile((s16)(x + 6), (s16)(y + 0xB), 9, 0, 0);
    Battle_DrawFrameBevel(x, y, BATTLE_BEVEL_ENEMY_TOP, 0);
    Battle_DrawFrameBevel(x, (s16)(y + 0x13), BATTLE_BEVEL_ENEMY_BOTTOM, 0);
    if (g_BattleEnemyBattlers[index].identified == 1) {
        Battle_DrawGaugeBar((s16)(x + 6), (s16)(y + 0xA), g_UIPanelCurrent->v.gauge.hp_bar, g_UIPanelCurrent->flags, 1);
    } else {
        Battle_DrawSmallNumber((s16)(x + 0x24), (s16)(y + 0xC), 0, 0xFFFF);
    }
    UI_TextDrawString((s16)(x + 4), (s16)(y + 3), UI_TEXT_NORMAL, ENEMY_NAME_LENGTH, g_BattleEnemyBattlers[index].name);
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 2), (s16)(x + 0x49), (s16)(y + 2), color_r, color_g, color_b);
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 3), (s16)(x + 2), (s16)(y + 0x12), color_r, color_g, color_b);
    color_r -= 0x10;
    color_g -= 0x10;
    color_b -= 0x10;
    color_r = (color_r < 0) ? 0 : ((color_r < 0x100) ? color_r : 0xFF);
    color_g = (color_g < 0) ? 0 : ((color_g < 0x100) ? color_g : 0xFF);
    color_b = (color_b < 0) ? 0 : ((color_b < 0x100) ? color_b : 0xFF);
    Battle_DrawLine((s16)(x + 0x49), (s16)(y + 2), (s16)(x + 0x49), (s16)(y + 0x12), color_r, color_g, color_b);
    Battle_DrawLine((s16)(x + 2), (s16)(y + 0x12), (s16)(x + 0x49), (s16)(y + 0x12), color_r, color_g, color_b);
}

/* func_801D8AE4 */
MATCH void Battle_DrawEnemyNamePanel(s32 x, s32 y, s32 slot) {
#ifdef BOF3_GODOT_ONLINE
    if (OnlineRt_HideNativeHud()) return;
#endif
    u8  index;
    u16 color;
    u8  r;
    u8  g;
    u8  b;
    /* FAKE: without the pin the first save at +0x04 changes from s3 to s1. */
    FAKE_REG(s32, panel_x, "s2");
    s32 panel_y;
    /* Inlining the tile coordinates changes the y base at +0x170 from s1 to s7. */
    s32 tile_y;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile_y = (s16)(y + 2);
    index  = slot - BATTLE_PARTY_CHARACTERS_COUNT;
    color  = BATTLE_PANEL_FRAME_COLOR;
    r      = PSX_COLOR_R(color) << 3;
    g      = PSX_COLOR_G(color) << 3;
    b      = PSX_COLOR_B(color) << 3;
    Battle_DrawWindowTile(x, tile_y, 8, 1);
    tile_y = y;
    Battle_DrawTile(x + 6, tile_y + 0xB, 9, 0, 0);
    Battle_DrawFrameBevel(x, y, BATTLE_BEVEL_ENEMY_TOP, 1);
    Battle_DrawFrameBevel(x, (y + 0x13), BATTLE_BEVEL_ENEMY_BOTTOM, 1);
    panel_x = x;
    panel_y = y;
    if (g_BattleEnemyBattlers[index].identified == 1) {
        Battle_DrawGaugeBar((s16)(x + 6), (s16)(y + 0xA), (u16)g_UIPanelCurrent->v.gauge.hp_bar,
                            (u16)g_UIPanelCurrent->flags, 1);
    } else {
        Battle_DrawSmallNumber((s16)(x + 0x24), (s16)(y + 0xC), 0, 0xFFFF);
    }
    if (Battle_IsFirstEnemyName(index) != 0) {
        UI_TextDrawString((panel_x + 4), (panel_y + 3), UI_TEXT_NORMAL, ENEMY_NAME_LENGTH,
                          (const u8*)g_BattleEnemyBattlers[index].name);
    }
    Battle_DrawPanelLine((panel_x + 2), (panel_y + 2), (panel_x + 0x49), (panel_y + 2), r, g, b);
    Battle_DrawPanelLine((panel_x + 2), (panel_y + 3), (panel_x + 2), (panel_y + 0x12), r, g, b);
    tile_y = panel_y + 2;
    Battle_DrawBlendedLine((panel_x + 0x49), tile_y, (panel_x + 0x49), (panel_y + 0x12), r, g, b);
    Battle_DrawBlendedLine((panel_x + 2), (panel_y + 0x12), (panel_x + 0x49), (panel_y + 0x12), r, g, b);
}

/* Draws a party member's battle panel: its frame, name, status glyph, HP gauges and the two rails. */
/* func_801D8DF8 */
MATCH void Battle_DrawMemberPanel(s16 x, s16 y, u8 index) {
#ifdef BOF3_GODOT_ONLINE
    if (OnlineRt_HideNativeHud()) return;
#endif
    u16 color;
    s16 r;
    s16 g;
    s16 b;
    u8  mode;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    color = BATTLE_PANEL_FRAME_COLOR;
    r     = (color & 0x1F) * 8;
    g     = (color >> 2) & 0xF8;
    b     = (color >> 7) & 0xF8;
    Battle_DrawWindowTile((s16)(x + 4), (s16)(y + 8), 8, 1);
    Battle_DrawFrameBevel((s16)(x + 4), (s16)(y + 6), BATTLE_BEVEL_ENEMY_TOP, 1);
    Battle_DrawFrameBevel((s16)(x + 4), (s16)(y + 0x19), BATTLE_BEVEL_ENEMY_BOTTOM, 1);
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Battle_DrawWindowTile(x, (s16)(y + 2), 8, 0);
    Battle_DrawFrameBevel(x, y, BATTLE_BEVEL_ENEMY_TOP, 0);
    Battle_DrawFrameBevel(x, (s16)(y + 0x13), BATTLE_BEVEL_ENEMY_BOTTOM, 0);
    if (g_Game.members[index].chr.status & STATUS_KO) {
        mode = 2;
    } else {
        mode = (g_Game.members[index].chr.status & STATUS_AILMENT_MASK) != 0;
    }
    UI_TextDrawString((s16)(x + 4), (s16)(y + 2), mode, CHARACTER_NAME_LENGTH, g_Game.members[index].chr.name);
    if (g_Game.members[index].chr.status & STATUS_KO) {
        mode = 2;
    } else {
        mode = (g_Game.members[index].chr.status >> 0xB) & 4;
    }
    Battle_DrawStatLabel((u16)(x + 2), (u16)(y + 0xA), 0);
    Battle_DrawSmallNumber((s16)(x + 0x14), (s16)(y + 0xC), mode, g_Game.members[index].chr.hp);
    mode = (g_Game.members[index].chr.status >> 0xD) & 2;
    TEXT_FormatLiteral(g_UITextFormatBuffer, g_BattleSlashFormat);
    UI_TextDrawGlyphString((s16)(x + 40), (s16)(y + 10), mode, g_UITextFormatBuffer);
    Battle_DrawSmallNumber((s16)(x + 0x30), (s16)(y + 0xC), mode, g_Game.members[index].chr.stats.max_hp);
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 2), (s16)(x + 0x49), (s16)(y + 2), r, g, b);
    Battle_DrawPanelLine((s16)(x + 2), (s16)(y + 3), (s16)(x + 2), (s16)(y + 0x12), r, g, b);
    r -= 0x10;
    g -= 0x10;
    b -= 0x10;
    r = (r < 0) ? 0 : ((r < 0x100) ? r : 0xFF);
    g = (g < 0) ? 0 : ((g < 0x100) ? g : 0xFF);
    b = (b < 0) ? 0 : ((b < 0x100) ? b : 0xFF);
    Battle_DrawLine((s16)(x + 0x49), (s16)(y + 2), (s16)(x + 0x49), (s16)(y + 0x12), r, g, b);
    Battle_DrawLine((s16)(x + 2), (s16)(y + 0x12), (s16)(x + 0x49), (s16)(y + 0x12), r, g, b);
}

/* func_801D9304 */
MATCH void Battle_OpenPartyPanel(u8 index) {
    u8 count;

    UI_PanelOpenTask(1, 3);
    count                          = g_Battle.party_count;
    g_UIPanelTasks[1].mode         = 0;
    g_UIPanelTasks[1].state        = index;
    g_UIPanelTasks[1].v.gauge.slot = count;
    g_UIPanelTasks[1].pos.vx       = g_BattlePartyPanelX[count & BYTE_MASK];
    g_UIPanelTasks[1].pos.vy       = 0xF0;
    g_UIPanelTasks[1].v.gauge.w    = 0;
    g_UIPanelTasks[1].v.gauge.h    = 0;
}

/* func_801D9388 */
MATCH void Battle_OpenMenuPanel(u8 index) {
    UI_PanelOpenTask(2u, 3u);
    g_UIPanelTasks[2].mode   = 1u;
    g_UIPanelTasks[2].pos.vx = 0x0088u;
    g_UIPanelTasks[2].state  = index;
    g_UIPanelTasks[2].pos.vy = 0x0058u;
}

/* func_801D93E4 */
MATCH void Battle_OpenCommandLabelPanel(u8 mode) {
    UI_PanelOpenTask(3u, 3u);
    g_UIPanelTasks[3].mode  = 2u;
    g_UIPanelTasks[3].state = mode;
}

/* func_801D9428 */
MATCH void Battle_OpenEventMessagePanel(u8 index) {
    UI_PanelOpenTask(4, 3);
    g_UIPanelTasks[4].mode   = 3;
    g_UIPanelTasks[4].pos.vx = 0x7C;
    g_UIPanelTasks[4].state  = index;
    g_UIPanelTasks[4].pos.vy = 0x2A;
}

/* func_801D9484 */
MATCH void Battle_OpenPanel(void) {
    UI_PanelOpenTask(0u, 3u);
    g_UIPanelTasks[0].mode   = 6;
    g_UIPanelTasks[0].pos.vx = 0x14;
    g_UIPanelTasks[0].state  = 0;
    g_UIPanelTasks[0].pos.vy = -0x16;
}
