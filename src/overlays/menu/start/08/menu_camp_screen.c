/* The camp title screen: the random icons, the card scan, the backdrop and the save slot clear. */
#include "hooks/viewport.h"
#include "platform/seams.h"
#include "start_08.h"

/* func_801E715C */
MATCH static u8 Menu_RollSum(s32 range_low, s32 range_high, s32 draw_count) {
    s32 range;
    s32 sum;
    u8  count;
    u8  i;

    sum   = 0;
    i     = 0;
    count = draw_count & BYTE_MASK;
    if (count != 0) {
        range = ((range_high & BYTE_MASK) - (range_low & BYTE_MASK)) + 1;
        do {
            i++;
            sum += range_low + SEAM_EXPR(RANDOM_MOD(range), Seam_SafeMod(rand(), range));
        } while ((i & BYTE_MASK) < count);
    }
    return sum;
}

/* func_801E7210 */
MATCH void Menu_RollPanelIcons(u32 panel_index) {
    u8* src;
    u8* dest;
    u8  a;
    u8  b;
    u8  c;

    panel_index &= BYTE_MASK;
    src     = &s_PanelIconSelectors[panel_index * 3];
    dest    = &g_CharStatBonuses[panel_index * 5];
    a       = src[0];
    b       = src[1];
    c       = src[2];
    dest[0] = s_PanelIconValues[Menu_RollSum(a, b, c) & BYTE_MASK];
    dest[1] = s_PanelIconValues[Menu_RollSum(a, b, c) & BYTE_MASK];
    dest[2] = s_PanelIconValues[Menu_RollSum(a, b, c) & BYTE_MASK];
    dest[3] = s_PanelIconValues[Menu_RollSum(a, b, c) & BYTE_MASK];
    dest[4] = s_PanelIconValues[Menu_RollSum(a, b, c) & BYTE_MASK];
    dest[0] = 0;
    dest[1] = 0;
    dest[2] = 0;
    dest[3] = 0;
    dest[4] = 0;
}

/* func_801E7348 */
MATCH s32 Menu_ScanSaveCards(void) {
    u8   buffer[PARTY_CHANGE_SIDE_COUNT];
    u8   count;
    u8   matched;
    u8   total;
    u8   i;
    u32  value;
    u32  shift;
    s32  masked;
    s32  bumped;
    u32* count_word;

    buffer[1] = 0;
    buffer[0] = 0;
    for (g_SaveCardPort = 0; g_SaveCardPort < 2; g_SaveCardPort++) {
        SAVE_AccessFile(0, 0, 0, 0, 0);
        if (g_SaveCardStatus == CARD_EVENT_OK || g_SaveCardStatus == CARD_EVENT_NEW) {
            count   = SAVE_ScanDirectory(g_SaveScanPattern, 0x10);
            matched = 0;
            total   = 0;
            /* Each 0x18-byte save row holds a name and its packed count word at 0x14. */
            for (i = 0; i < count; i++) {
                if (TEXT_CompareN(g_SaveCardDirectory + i * 0x18, g_SaveFileNameFormat, 0x10) == 0) {
                    matched += 1;
                }
                count_word = (u32*)((u8*)&g_SaveCardFileSize + i * 0x18);
                value      = *count_word;
                shift      = value >> 13;
                masked     = total & BYTE_MASK;
                if ((value & 0x1FFF) != 0) {
                    bumped = masked + 1;
                    total  = bumped + shift;
                } else {
                    total = masked + shift;
                }
            }
            if (matched == 0) {
                if (total == 15) {
                    buffer[g_SaveCardPort] = 3;
                } else {
                    buffer[g_SaveCardPort] = 1;
                }
            }
        } else {
            buffer[g_SaveCardPort] = 2;
        }
    }
    return buffer[1] | (buffer[0] << 8);
}

/* Icon geometry: five u16 fields per icon, a 10-byte stride. */
/* func_801E7514 */
MATCH static void Menu_DrawIconSprite(s32 x, s32 y, s32 icon, s32 palette) {
    SPRT* sprite;
    u8    index;

    sprite = GFX_CURSOR(SPRT);
    SetSprt(sprite);
    setRGB0(sprite, 32, 32, 32);
    index = icon;
    setXY0(sprite, x, y);
    setUV0(sprite, g_MenuBackdropSprites[index].u, g_MenuBackdropSprites[index].v);
    setWH(sprite, g_MenuBackdropSprites[index].w, g_MenuBackdropSprites[index].h);
    sprite->clut = getClut(0, g_MenuBackdropSprites[index].clut);
    GFX_AddPrim((u8)palette, sizeof(SPRT));
}

void Menu_DrawIconSprite(s32 x, s32 y, s32 icon, s32 palette); /* extern */

/* func_801E7608 */
MATCH void Menu_DrawBackdrop(void) {
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 704, 256));
    Menu_DrawIconSprite(0x1A, 0x18, 0, 2);
    Menu_DrawIconSprite(0x10A, 0x88, 1, 2);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 576, 256));
    Menu_DrawIconSprite(-6, 0x1C, 2, 2);
    Menu_DrawIconSprite(0xDA, 0x1C, 3, 2);
}

/* func_801E7720 */
MATCH void Menu_DrawShadowBand(s16 tile_x, u8 tile_type) {
    TILE* tile;
    s32   tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_SUB, 704, 256);
    GFX_AddDrawMode(tpage);
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, HOOK_VIEWPORT_LEFT(), tile_x);
    setWH(tile, HOOK_VIEWPORT_WIDTH(), 13);
    tile->b0 = tile_type;
    tile->g0 = tile_type;
    tile->r0 = tile_type;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801E77F0 */
MATCH void Menu_ClearSaveSlots(void) {
    SaveSlotRow* slot;
    u8*          first;
    u8           i;
    u8           j;
    s32          offset;

    first                           = &g_SaveSlots[0].bytes.card_index;
    g_SaveSlots[2].bytes.card_index = GAME_NONE;
    g_SaveSlots[1].bytes.card_index = GAME_NONE;
    *first                          = 0xFF;
    slot                            = (SaveSlotRow*)((u8*)&g_SaveSlots[0].bytes.card_index - 0x15);
    for (j = 0; j < BATTLE_PARTY_CHARACTERS_COUNT; j++) {
        i = 0;
        if (g_SaveSlotCount != 0) {
            do {
                offset = i * 24;
                if ((&g_SaveCardSlotDigit)[offset] - '0' == j) {
                    SAVE_AccessFile(1, &g_SaveCardDirectory[offset], 1, 0x1C, 0xEA0);
                    *slot                  = MEM(SaveSlotRow, PSX_ARENA_SAVE_SLOT_ROW);
                    slot->bytes.card_index = i;
                }
                i++;
            } while (i < g_SaveSlotCount);
        }
        slot++;
    }
}

/* func_801E792C */
MATCH s32 Menu_Ability_CannotUse(s32 unused_caster_index, s32 unused_target_index, s32 unused_use_battle_record) {
    return 3;
}
