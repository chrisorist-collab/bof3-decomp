/* The level-up panel and the result window of the victory screen. */
#include "batl_end_00.h"
#include "hooks/online.h"

static void Battle_DrawLevelUpRows(void);
static void Battle_DrawResultWindow(s16 x, s16 y, s16 width, s16 height);
static void Battle_DrawResultDropRow(s16 x, s16 y, u8 clut, u8 category, u8 item, u8 amount, u8 shade);
static void Battle_ResultPanelAdvance(void);
static void Battle_DrawResultText(void);
static u32  Char_GetExpToNextLevel(s32 slot);
static void Battle_DrawVictoryZenny(void);
/* func_801F09D4 */
static void Battle_AdvanceVictoryZenny(void);
static void Battle_UpdateLevelUpRowsState(void);
static void Battle_DrawResultDrops(void);
static void Battle_UpdateResultPanelState(void);
/* func_801F097C */
static void Battle_DispatchVictoryZenny(void);

/* The level-ups the party member gains: the stat rows the flag selects, or the level count
 * for flag 0; each gain adds its level-up modifier and a negative total reports no gain. */
/* func_801EF928 */
MATCH u16 Battle_GetLevelUpGain(s32 id, s32 flag) {
    s32 level;
    s32 new_level;
    s32 i;
    s32 exp;
    s32 work;
    s16 delta;

    delta = 0;
    work  = 0;
    i     = 1;
    level = g_SaveData.characters[(u8)id].level;
    exp   = g_SaveData.characters[(u8)id].exp;
    while ((u8)i < LEVEL_GROWTH_LEVEL_COUNT) {
        work += g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT((u8)id)][(u8)i].exp;
        if (exp < work) {
            break;
        }
        i++;
    }
    new_level = i;

    switch ((u8)flag) {
        case 0:
            if ((u8)new_level - level <= 0) {
                return 0;
            }
            return (u8)new_level - level;
        case 1:
            for (i = level; (u8)i < (u8)new_level; i++) {
                delta = delta + g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT((u8)id)][(u8)i].hp + g_SaveData.characters[(u8)id].level_up_modifiers[0];
            }
            if (delta < 0) {
                return 0;
            }
            return delta;
        case 2:
            for (i = level; (u8)i < (u8)new_level; i++) {
                delta = delta + g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT((u8)id)][(u8)i].ap + g_SaveData.characters[(u8)id].level_up_modifiers[1];
            }
            if (delta < 0) {
                return 0;
            }
            return delta;
        case 3:
            for (i = level; (u8)i < (u8)new_level; i++) {
                delta = delta + (g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT((u8)id)][(u8)i].power_defense >> 4) +
                        g_SaveData.characters[(u8)id].level_up_modifiers[2];
            }
            if (delta < 0) {
                return 0;
            }
            return delta;
        case 4:
            for (i = level; (u8)i < (u8)new_level; i++) {
                delta = delta + (g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT((u8)id)][(u8)i].power_defense & 0xF) +
                        g_SaveData.characters[(u8)id].level_up_modifiers[3];
            }
            if (delta < 0) {
                return 0;
            }
            return delta;
        case 5:
            for (i = level; (u8)i < (u8)new_level; i++) {
                delta = delta + (g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT((u8)id)][(u8)i].agility_intelligence >> 4) +
                        g_SaveData.characters[(u8)id].level_up_modifiers[4];
            }
            if (delta < 0) {
                return 0;
            }
            return delta;
        case 6:
            for (i = level; (u8)i < (u8)new_level; i++) {
                delta = delta + (g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT((u8)id)][(u8)i].agility_intelligence & 0xF) +
                        g_SaveData.characters[(u8)id].level_up_modifiers[5];
            }
            if (delta < 0) {
                return 0;
            }
            return delta;
    }
    return delta;
}

/* func_801EFD98 */
MATCH void Battle_UpdateLevelUpPanelMode(void) {
    Callback handlers[BATTLE_RESULT_PANEL_MODE_COUNT] = {
        Battle_UpdateLevelUpRowsState, Battle_DrawResultDrops,     NULL, NULL,
        Battle_UpdateResultPanelState, Battle_DispatchVictoryZenny};

    /* Native builds skip the reserved panel modes instead of calling through NULL. */
    PORT(if (handlers[g_UIPanelCurrent->mode] == NULL) return;)
    handlers[g_UIPanelCurrent->mode]();
}

/* func_801EFE10 */
MATCH static void Battle_UpdateLevelUpRowsState(void) {
    Callback handlers[BATTLE_RESULT_SUB_HANDLER_COUNT];

    handlers[0] = Battle_DrawLevelUpRows;
    handlers[BATTLE_PANEL_TASK->state]();
}

/* Draws the level-up result rows: one per stat gain, then the ability rows the next level teaches. */
/* func_801EFE5C */
MATCH static void Battle_DrawLevelUpRows(void) {
    s32 y;

    y = 0x2C;
    Battle_DrawResultWindow(0x14, 0x28, 0x118, g_UIPanelCurrent->v.result.height);
    if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 1) != 0) {
        TEXT_Format(g_TextVariables[2], g_BattleGainFormat,
                    Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 1));
        if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 1) == 1) {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_ONE_HP));
        } else {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_HP));
        }
        y += 0x10;
    }
    if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 2) != 0) {
        TEXT_Format(g_TextVariables[3], g_BattleGainFormat,
                    Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 2));
        if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 2) == 1) {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_ONE_AP));
        } else {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_AP));
        }
        y += 0x10;
    }
    if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 3) != 0) {
        TEXT_Format(g_TextVariables[4], g_BattleGainFormat,
                    Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 3));
        if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 3) == 1) {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_ONE_POWER));
        } else {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_POWER));
        }
        y += 0x10;
    }
    if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 4) != 0) {
        TEXT_Format(g_TextVariables[5], g_BattleGainFormat,
                    Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 4));
        if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 4) == 1) {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_ONE_DEF));
        } else {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_DEFENSE));
        }
        y += 0x10;
    }
    if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 5) != 0) {
        TEXT_Format(g_TextVariables[6], g_BattleGainFormat,
                    Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 5));
        if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 5) == 1) {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_ONE_AGL));
        } else {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_AGILITY));
        }
        y += 0x10;
    }
    if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 6) != 0) {
        TEXT_Format(g_TextVariables[7], g_BattleGainFormat,
                    Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 6));
        if (Battle_GetLevelUpGain(g_UIPanelCurrent->v.result.column, 6) == 1) {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_ONE_INT));
        } else {
            UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_STAT_RISE_INT));
        }
        y += 0x10;
    }
    if (g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT(g_UIPanelCurrent->v.result.column)][g_UIPanelCurrent->v.result.level].ability != 0) {
        SYS_CopyString(
            g_TextVariables[8],
            (u8*)g_Abilities[g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT(g_UIPanelCurrent->v.result.column)][g_UIPanelCurrent->v.result.level].ability]
                .name,
            ABILITY_NAME_LENGTH);
        UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_LEVEL_UP_HEADER));
        y += 0x10;
    }
    if (g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT(g_UIPanelCurrent->v.result.column)][g_UIPanelCurrent->v.result.level].extra_ability != 0) {
        SYS_CopyString(
            g_TextVariables[9],
            (u8*)g_Abilities[g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT(g_UIPanelCurrent->v.result.column)][g_UIPanelCurrent->v.result.level]
                                 .extra_ability]
                .name,
            ABILITY_NAME_LENGTH);
        UI_TextDraw(30, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_LEVEL_UP_SKILL));
    }
}

/* The window colour of the current window style: one 15-bit colour word in the panel colour bank. */
#define WINDOW_STYLE_COLOR (*(u16*)((u8*)&g_AreaPaletteArena[1][4] + (((*(s8*)&g_SaveData.window_style) << 6) | 0x20)))

/* Draws a victory result window's frame: a half-transparent tile in the window colour, the top and bottom edge
 * shapes and the four border lines. */
/* func_801F039C */
MATCH static void Battle_DrawResultWindow(s16 x, s16 y, s16 width, s16 height) {
    TILE* tile;
    u16   color;
    s32   r;
    s32   g;
    s32   b;

    GFX_ADD_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    setXY0(tile, x, y + 2);
    setWH(tile, width, height);
    setRGB0(tile, PSX_COLOR_R(WINDOW_STYLE_COLOR) * 8, (WINDOW_STYLE_COLOR >> 2) & 0xF8,
            (WINDOW_STYLE_COLOR >> 7) & 0xF8);
    PSX_SET_SEMI_TRANSPARENT(tile);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
    color = WINDOW_STYLE_COLOR;
    r     = (color & 0x1F) << 3;
    g     = (color >> 2) & 0xF8;
    b     = (color >> 7) & 0xF8;
    Battle_DrawFrameBevel(x, y, BATTLE_BEVEL_MESSAGE_TOP, 1);
    Battle_DrawFrameBevel(x, y + height + 2, BATTLE_BEVEL_MESSAGE_BOTTOM, 1);
    Battle_DrawPanelLine(x + 2, y + 2, x + width - 3, y + 2, r, g, b);
    height++;
    Battle_DrawPanelLine(x + 2, y + 3, x + 2, y + height, r, g, b);
    Battle_DrawBlendedLine(x + width - 3, y + 2, x + width - 3, y + height, r, g, b);
    Battle_DrawBlendedLine(x + 2, y + height, x + width - 3, y + height, r, g, b);
}

/* func_801F0650 */
MATCH static void Battle_DrawResultDrops(void) {
    u8  slot;
    u16 item;
    u16 x_offset;
    u16 y_offset;

    Battle_DrawResultWindow(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, 280, g_UIPanelCurrent->v.result.height);
    for (slot = 0; slot < g_Battle.outcome.drop_count; slot++) {
        item = g_Battle.outcome.drops.items[slot];
        if (item != 0) {
            x_offset = (slot & 0x1) * 138 + 5;
            y_offset = (slot >> 1) * 13 + 4;
            Battle_DrawResultDropRow(g_UIPanelCurrent->pos.vx + x_offset, g_UIPanelCurrent->pos.vy + y_offset, 0,
                                     item >> 8, item & BYTE_MASK, g_Battle.outcome.drops.item_counts[slot], 0);
        }
    }
}

/* func_801F0768 */
MATCH static void Battle_UpdateResultPanelState(void) {
    Callback table[BATTLE_RESULT_SUB_HANDLER_COUNT] = {Battle_ResultPanelAdvance, Battle_DrawResultText};

    table[BATTLE_PANEL_TASK->state]();
}

/* func_801F07C0 */
MATCH static void Battle_ResultPanelAdvance(void) {
    g_UIPanelCurrent->state += 1;
}

/* func_801F07E0 */
MATCH static void Battle_DrawResultText(void) {
    u8  i;
    u8  y;
    u8* buffer;
    u8* text;

    y = 0x2C;
    Battle_DrawResultWindow(0x14, 0x28, 0x118, g_UIPanelCurrent->v.result.height);
    /* FAKE: a block boundary keeps the row coordinate live across the panel call. */
    FAKE_ORDER_FENCE();
    if (g_Battle.party_count != 0) {
        i      = 0;
        buffer = (u8*)g_TextVariables[2];
        do {
            text = g_Game.members[i].chr.name;
            UI_TextDraw(25, y, UI_TEXT_NORMAL, 5, text);
            if (g_Game.members[i].chr.level != 0x63) {
                TEXT_Format(buffer, g_BattleExpFormat, Char_GetExpToNextLevel(i));
                UI_TextDrawASCII(80, y, UI_TEXT_NORMAL, buffer);
                UI_TextDraw(133, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_EXP_TO_NEXT_LEVEL));
                TEXT_Format(buffer, g_BattleLevelFormat, g_Game.members[i].chr.level + 1);
                UI_TextDrawASCII(280, y, UI_TEXT_NORMAL, buffer);
            } else {
                UI_TextDraw(85, y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(BATTLE_TEXT_MAX_LEVEL));
            }
            i++;
            y += 0x10;
        } while (i < g_Battle.party_count);
    }
}

/* func_801F097C */
MATCH static void Battle_DispatchVictoryZenny(void) {
    Callback table[BATTLE_RESULT_SUB_HANDLER_COUNT] = {Battle_AdvanceVictoryZenny, Battle_DrawVictoryZenny};

    table[BATTLE_PANEL_TASK->state]();
}

/* func_801F09D4 */
MATCH static void Battle_AdvanceVictoryZenny(void) {
    g_UIPanelCurrent->state += 1;
}

/* func_801F09F4 */
MATCH static void Battle_DrawVictoryZenny(void) {
    Battle_DrawEventPanelFrame(0x6E, 0x28);
    TEXT_Format((char*)g_TextVariables[2], g_BattleZennyFormat, g_SaveData.zenny);
    UI_TextDrawASCII(126, 42, UI_TEXT_NORMAL, (char*)g_TextVariables[2]);
    UI_TextDraw(182, 42, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_BattleZennyUnitText);
}

/* func_801F0A74 */
MATCH static void Battle_DrawResultDropRow(s16 x, s16 y, u8 clut, u8 category, u8 item, u8 amount, u8 shade) {
    u8* record;

    if (item == 0) {
        return;
    }
    if (amount == 0) {
        return;
    }
    UI_IconDraw((u16)x, (u16)(y + 2), g_BattleItemIconTextures[Item_GetIcon(category, item) & BYTE_MASK], shade);
    record = Item_GetRecord(category, item);
    UI_TextDraw(x + 10, y, clut, Game_ReadCommand(record) & BYTE_MASK, record);
    if (amount < 2) {
        return;
    }
    TEXT_Format(g_UITextFormatBuffer, g_BattleDropFormat, amount);
    UI_TextDrawGlyphString(x + 109, y + 2, clut, g_UITextFormatBuffer);
}

/* The exp a party member still needs for the next level; 0 once its exp covers the growth row. */
/* func_801F0BB0 */
MATCH static u32 Char_GetExpToNextLevel(s32 slot) {
    u8  index;
    u8  i;
    u32 total;

    total = 0;
    index = HOOK_ONLINE_RECORD_SLOT(slot & BYTE_MASK, Battle_GetCharacterSlot(g_Game.members[slot & BYTE_MASK].chr.character_id));
    i     = 0;
    while (i <= g_SaveData.characters[index].level) {
        total += g_LevelGrowth[HOOK_ONLINE_GROWTH_SLOT(index)][i].exp;
        i++;
    }
    if (total < g_SaveData.characters[index].exp) {
        return 0;
    }
    return total - g_SaveData.characters[index].exp;
}

/* D_801EEC40 */
const char g_BattleGainFormat[BATTLE_GAIN_FORMAT_SIZE]  = "%d";
/* D_801EEC44 */
const char g_BattleExpFormat[BATTLE_GAIN_FORMAT_SIZE]   = "%6d";
/* D_801EEC48 */
const char g_BattleLevelFormat[BATTLE_GAIN_FORMAT_SIZE] = "%2d";
/* D_801EEC4C */
const char g_BattleZennyFormat[BATTLE_GAIN_FORMAT_SIZE] = "%7d";
/* D_801EEC50 */
const char g_BattleDropFormat[BATTLE_DROP_FORMAT_SIZE]  = "*%2d\0\x1D";
