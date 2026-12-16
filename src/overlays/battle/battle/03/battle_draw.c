/* The battle drawing primitives: numbers, tiles, gauges and lines. */
#include "battle_03.h"
#include "hooks/viewport.h"

/* func_801D94D4 */
MATCH void Battle_DrawSmallNumber(s32 x, u32 y, s32 clut_index, s32 text_value) {
    u8    index;
    u8    glyph;
    u8    digit;
    SPRT* packet;
    u16   clut;
    u16   value = text_value;

    index = 0;
    if (value == 0xFFFFu) {
        TEXT_FormatLiteral(g_UITextFormatBuffer, g_BattleColonFormat);
    } else {
        TEXT_Format(g_UITextFormatBuffer, g_BattleFormat4d, value);
    }
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));

    do {
        glyph = g_UITextFormatBuffer[index];
        if (glyph != ' ') {
            g_UITextFormatBuffer[index] = glyph - '0';
            packet                      = GFX_CURSOR(SPRT);
            clut                        = GetClut((clut_index & BYTE_MASK) << 4, STAGE_PALETTE_Y);
            packet->clut                = clut;
            PSX_SET_NEUTRAL_RGB(packet);
            setXY0(packet, x, y);
            digit      = g_UITextFormatBuffer[index];
            packet->v0 = 216;
            setWH(packet, 6, 5);
            packet->u0 = digit * 6u - 80u;
            SetSprt(packet);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
        }

        x += 5;
    } while (g_UITextFormatBuffer[++index] != STRING_END);
}

/* renders the formatted capture count as a row of digit sprites,
 * advancing eight pixels per glyph and skipping blanks.
 */
/* func_801D9684 */
MATCH void Battle_DrawNumber(s16 x, s16 y, u8 palette, u16 value) {
    u8    i;
    SPRT* prim;

    i = 0;
    TEXT_Format(g_UITextFormatBuffer, g_BattleFormat3d, value);
    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK);
    do {
        if (g_UITextFormatBuffer[i] != ' ') {
            g_UITextFormatBuffer[i] -= '0';
            prim = GFX_CURSOR(SPRT);
            setClut(prim, palette * 16, STAGE_PALETTE_Y);
            PSX_SET_NEUTRAL_RGB(prim);
            setXY0(prim, x, y);
            setUV0(prim, (g_UITextFormatBuffer[i] * 8) - 80, 208);
            setWH(prim, 8, 8);
            SetSprt(prim);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
        }
        x += 8;
    } while (g_UITextFormatBuffer[++i] != STRING_END);
}

/* func_801D9804 */
MATCH void Battle_DrawDamageLabel(s32 x, s32 y, s32 palette, s32 label) {
    SPRT* packet;
    u16   clut;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));

    packet       = GFX_CURSOR(SPRT);
    clut         = GetClut((palette & BYTE_MASK) << 4, STAGE_PALETTE_Y);
    packet->clut = clut;
    PSX_SET_NEUTRAL_RGB(packet);
    setUV0(packet, ((label & BYTE_MASK) * 24 + 104), 208);
    setXY0(packet, x, y);
    setWH(packet, 24, 8);
    SetSprt(packet);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801D9900 */
MATCH void Battle_DrawDimOverlay(void) {
    TILE* tile;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setWH(tile, 960, SCREEN_HEIGHT);
    setXY0(tile, HOOK_VIEWPORT_LEFT(), 0);
    setRGB0(tile, 40, 40, 40);
    PSX_SET_SEMI_TRANSPARENT(tile);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801D99AC */
MATCH void Battle_DrawFadeTile(s16 x, s16 y, u8 size_index) {
    TILE* tile;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setXY0(tile, x, y);
    tile->w = g_BattleWindowSizes[size_index * 2];
    DECOMP_WS_EXPAND_TILE(tile);
    tile->h = g_BattleWindowHeights[size_index * 2];
    setRGB0(tile, g_ScratchPad.cells.bytes[0], g_ScratchPad.cells.bytes[1], g_ScratchPad.cells.bytes[2]);
    PSX_SET_SEMI_TRANSPARENT(tile);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* FAKE: three word indices grow both frames from 40 to 56 bytes. A single
 * color load changes the bevel at +0x04 and the window tile at +0x6C. */
#define BATTLE_SET_WINDOW_COLOR(packet, row)                                                            \
    setRGB0(packet, PSX_COLOR_R(*FAKE_VOLATILE_PTR(u16, BATTLE_GLOBAL_BYTES_3A08 + ((row) << 5))) << 3, \
            PSX_COLOR_G(BATTLE_WINDOW_COLORS[(row) * 16]) << 3,                                         \
            PSX_COLOR_B(*(u16*)(BATTLE_GLOBAL_BYTES_3A08 + ((row) << 5))) << 3)

/* Indexing the two-dimensional table changes the first register save at +0x04 from s1 to s2. */
#define BATTLE_BEVEL_AT(offset) ((BattleFrameBevel*)((u8*)&g_BattleFrameBevels + (offset)))

/* func_801D9AB4 */
MATCH void Battle_DrawFrameBevel(s16 x, s16 y, s32 bevel_index, s32 shade) {
    POLY_F4* prim;

    prim = GFX_CURSOR(POLY_F4);
    SetPolyF4(prim);
    bevel_index = (bevel_index & BYTE_MASK) * sizeof(BattleFrameBevel);
    setXY4(prim, x + BATTLE_BEVEL_AT(bevel_index)->top_left.vx, y + BATTLE_BEVEL_AT(bevel_index)->top_left.vy,
           x + BATTLE_BEVEL_AT(bevel_index)->top_right.vx, y + BATTLE_BEVEL_AT(bevel_index)->top_right.vy,
           x + BATTLE_BEVEL_AT(bevel_index)->bottom_left.vx, y + BATTLE_BEVEL_AT(bevel_index)->bottom_left.vy,
           x + BATTLE_BEVEL_AT(bevel_index)->bottom_right.vx, y + BATTLE_BEVEL_AT(bevel_index)->bottom_right.vy);
    shade &= BYTE_MASK;
    BATTLE_SET_WINDOW_COLOR(prim, LOB(g_SaveData.window_style) * 2 + shade);
    SetSemiTrans(prim, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F4));
}

/* func_801D9C80 */
MATCH void Battle_DrawWindowTile(s16 x, s16 y, u8 template_index, u8 shade) {
    TILE* tile;

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setXY0(tile, x, y);
    setWH(tile, g_BattleWindowSizes[template_index * 2], g_BattleWindowHeights[template_index * 2]);
    BATTLE_SET_WINDOW_COLOR(tile, LOB(g_SaveData.window_style) * 2 + shade);
    SetSemiTrans(tile, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801D9DBC */
MATCH void Battle_DrawTile(s16 x, s16 y, u8 template_index, u16 packed_color, u8 semi_trans) {
    TILE* tile;
    u16   color;
    u16   height;

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setXY0(tile, x, y);
    tile->w = g_BattleWindowSizes[template_index * 2];
    DECOMP_WS_EXPAND_TILE(tile);
    color  = packed_color;
    height = g_BattleWindowHeights[template_index * 2];
    setRGB0(tile, (color >> 7) & 0xF8, (color >> 2) & 0xF8, PSX_COLOR_R(packed_color) * 8);
    tile->h = height;
    SetSemiTrans(tile, semi_trans);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* Draws a battle gauge bar 7 high: the body stretched over its width, lit or dim by the flag, then its end cap. */
/* func_801D9E9C */
MATCH void Battle_DrawGaugeBar(s32 x, s32 y, s32 width, s32 cap_width, u8 variant) {
    POLY_FT4* poly;
    s32       flag;

    poly = GFX_CURSOR(POLY_FT4);
    flag = variant;
    SetPolyFT4(poly);
    poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    if (flag == 0) {
        poly->clut = GetClut(0xE0, STAGE_PALETTE_Y);
    } else {
        poly->clut = GetClut(0xB0, STAGE_PALETTE_Y);
    }
    PSX_SET_NEUTRAL_RGB(poly);
    setXYWH(poly, x, y, width & BYTE_MASK, 7);
    if (flag == 0) {
        setUVWH(poly, 0x90, 0xD8, 7, 7);
    } else {
        setUVWH(poly, 0x80, 0xD8, 7, 7);
    }
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));

    poly = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(poly);
    poly->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    poly->clut  = GetClut(0xB0, STAGE_PALETTE_Y);
    PSX_SET_NEUTRAL_RGB(poly);
    setXYWH(poly, x + (width & BYTE_MASK), y, (u8)cap_width, 7);
    setUVWH(poly, 0x98, 0xD8, 7, 7);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801DA078 */
MATCH void Battle_DrawStatLabel(s32 x, s32 y, s32 label) {
    SPRT* sprite;
    s32   texture_u;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));

    texture_u = (label & BYTE_MASK) << 4;
    sprite    = GFX_CURSOR(SPRT);
    setWH(sprite, 16, 8);
    sprite->clut = STAGE_PALETTE_CLUT;
    PSX_SET_NEUTRAL_RGB(sprite);
    sprite->v0 = 216;
    sprite->u0 = texture_u;
    setXY0(sprite, x, y);
    SetSprt(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* Queues a 4x4 tile sprite at the origin, textured from the tile table and tinted by the palette row. */
/* func_801DA14C */
MATCH static void Battle_DrawTileSprite(s32 origin_x, s32 origin_y, s32 tile_offset, s32 clut_index) {
    s32       x;
    s32       y;
    s16       start_y;
    s16       start_x;
    s32       v_delta;
    s32       palette_offset;
    s32       palette_index;
    POLY_FT4* prim;

    prim           = GFX_CURSOR(POLY_FT4);
    x              = origin_x;
    y              = origin_y;
    palette_offset = tile_offset;
    palette_index  = clut_index;
    SetPolyFT4(prim);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    palette_index &= BYTE_MASK;
    setClut(prim, ((s8)g_SaveData.window_style * 2 + palette_index) * 16, STAGE_PALETTE_Y + 1);
    start_x = x;
    PSX_SET_NEUTRAL_RGB(prim);
    start_y = y;
    x += 4;
    y += 4;
    palette_offset &= BYTE_MASK;
    palette_offset *= 4;
    setXY4(prim, start_x, start_y, x, start_y, start_x, y, x, y);
    v_delta = palette_index * 8;
    setUV0(prim, g_BattleCornerTileUVs[palette_offset], (g_BattleCornerTileVs[palette_offset] - v_delta));
    prim->u1 = (g_BattleCornerTileUVs[palette_offset] + g_BattleCornerTileDUs[palette_offset]);
    prim->v1 = (g_BattleCornerTileVs[palette_offset] - v_delta);
    prim->u2 = g_BattleCornerTileUVs[palette_offset];
    prim->v2 = (g_BattleCornerTileDVs[palette_offset] + (g_BattleCornerTileVs[palette_offset] - v_delta));
    prim->u3 = (g_BattleCornerTileUVs[palette_offset] + g_BattleCornerTileDUs[palette_offset]);
    prim->v3 = (g_BattleCornerTileDVs[palette_offset] + (g_BattleCornerTileVs[palette_offset] - v_delta));
    SetSemiTrans(prim, palette_index);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801DA328 */
MATCH static void Battle_DrawGlyph(s16 x, s16 y, u8 u, u8 v, u8 clut_x) {
    SPRT* sprite;
    u16   clut;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));

    clut = clut_x;
    clut &= 0x3F;
    sprite = GFX_CURSOR(SPRT);
    setWH(sprite, 8, 8);
    sprite->clut = STAGE_PALETTE_CLUT | clut;
    PSX_SET_NEUTRAL_RGB(sprite);
    sprite->v0 = v;
    sprite->u0 = u;
    setXY0(sprite, x, y);
    SetSprt(sprite);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(SPRT));
}

/* func_801DA408 */
MATCH void Battle_DrawLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b) {
    LINE_F2* prim;

    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    setRGB0(prim, r, g, b);
    setXY2(prim, x0, y0, x1, y1);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* func_801DA4B4 */
MATCH void Battle_DrawBlendedLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b) {
    LINE_F2* prim;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    setRGB0(prim, r, g, b);
    setXY0(prim, x0, y0);
    prim->x1 = x1;
    prim->y1 = y1;
    PSX_SET_SEMI_TRANSPARENT(prim);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* func_801DA5A8 */
MATCH void Battle_DrawPanelLine(s16 x0, s16 y0, s16 x1, s16 y1, u8 r, u8 g, u8 b) {
    LINE_F2* prim;

    GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    setRGB0(prim, r, g, b);
    setXY0(prim, x0, y0);
    prim->x1 = x1;
    prim->y1 = y1;
    PSX_SET_SEMI_TRANSPARENT(prim);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* func_801DA69C */
MATCH u8 Battle_IsFirstEnemyName(u32 enemy_index) {
    s8 owner_index;
    s8 scan_index;
    u8 slot_type;

    enemy_index &= BYTE_MASK;
    slot_type   = g_BattleEnemyBattlers[enemy_index].enemy_id.byte.type;
    owner_index = 7;
    while (owner_index >= 0) {
        if (g_BattleOwners[owner_index + 5].type == enemy_index + 3u) {
            break;
        }
        owner_index -= 1;
    }

    for (scan_index = 7; scan_index > owner_index; scan_index--) {
        u8 ui_mode;
        u8 ui_type;

        ui_mode = g_UIPanelTasks[scan_index + 5].state;
        if (ui_mode == 2u) {
            continue;
        }
        if (ui_mode == 3u) {
            continue;
        }
        ui_type = g_BattleOwners[scan_index + 5].type;
        if (ENEMY_COMBATANT(ui_type).enemy_id.byte.type == slot_type) {
            return false;
        }
    }

    return true;
}

/* Orders the live party members by agility and rebuilds the command row list
 * from the surviving ones, after sizing the enemy side. */
/* func_801DA7D4 */
MATCH void Battle_BuildCommandOrder(void) {
    BattleRank entries[BATTLE_PARTY_CHARACTERS_COUNT];
    BattleRank held;
    u8         n;
    u16        total;
    u8         i;
    u8         count;
    u16        agility;
    u16        maximum;

    total   = 0;
    maximum = 0;
    for (i = BATTLE_PARTY_CHARACTERS_COUNT; i < COMBATANT_COUNT; i++) {
        if (g_Battle.preemptive_turn_active == 0 ||
            (ENEMY_COMBATANT(i).turn.action_flags.value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerAct(i)) {
                agility = ENEMY_COMBATANT(i).stats.agility;
                total += agility;
                if (maximum < agility) {
                    maximum = agility;
                }
            }
        }
    }
    for (n = (u8)total >> 8, i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        if (g_Battle.preemptive_turn_active == 0 ||
            (g_Game.members[i].u.turn.action_flags.value & BATTLER_ACTION_PREEMPTIVE_TURN)) {
            if (Battle_CanBattlerCommand(i)) {
                entries[n].value = g_Game.members[i].chr.stats.agility;
                entries[n].index = i;
                n++;
            }
        }
    }
    count = n;
    if (count >= 2) {
        for (n = 0; n < count - 1; n++) {
            for (i = n + 1; i < count; i++) {
                if (entries[n].value < entries[i].value) {
                    held       = entries[n];
                    entries[n] = entries[i];
                    entries[i] = held;
                }
            }
        }
    }
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        g_Battle.command_order[i] = GAME_NONE;
    }
    g_Battle.command_count = 0;
    for (i = 0; i < count; i++) {
        if (Battle_CanBattlerCommand((u8)entries[i].index)) {
            g_Battle.command_order[(s8)g_Battle.command_count] = entries[i].index;
            g_Battle.command_count++;
        }
    }
}
