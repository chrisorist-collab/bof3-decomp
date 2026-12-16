#include "bate_00.h"

static void Menu_BateDrawTrainingResults(s32 x, s32 y);

static void Menu_BateSetEquipability(void);
static void Menu_ApplyEquipment(void);

static void Menu_BateCalcPreviewStats(u16* base, u16* current, u16* trial, u8* change, u8* equipped, u8 swap, u8 slot);
static void Menu_BateStatsInit(void);
static void Menu_BateDrawTick(s16 x, s16 y);
s32         Char_GetExpForLevel(s32 character, s32 level);
static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color);

/* func_801D1244 */
MATCH void Menu_BateEquipChooseItem(void) {
    s32 cursor_x;
    s32 row;
    s32 first;
    s32 category;
    s32 row_offset;
    s32 buttons;
    u16 pad;
    u8  old_cursor;
    u8  first_row;
    u8  last_row;
    u8  next;
    u8* cursor;

    category                       = g_UIPanelTasks[0].v.equip.category;
    cursor_x                       = (u16)g_UIPanelTasks[0].pos.vx;
    row                            = g_UIPanelTasks[0].v.equip.cursor;
    first                          = LOBU(g_UIPanelTasks[0].v.vars[2]);
    g_UIPanelTasks[1].flags        = 0;
    g_UIPanelTasks[4].pos.vx       = cursor_x + 7;
    row_offset                     = row - first;
    g_UIPanelTasks[4].pos.vy       = (u16)(g_UIPanelTasks[0].pos.vy + (row_offset * 13 + 26));
    g_UIPanelTasks[2].u.message.id = Item_GetDescription(category, g_UIPanelTasks[0].flags);
    g_UIPanelTasks[3].u.message.id = 221;
    buttons                        = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    Menu_BateSetEquipability();
    old_cursor = g_UIPanelTasks[0].v.equip.cursor;
    if (buttons & PADLup) {
        if (old_cursor != 0) {
            g_UIPanelTasks[0].v.equip.cursor = old_cursor - 1;
        }
        if (g_UIPanelTasks[0].v.equip.cursor < g_UIPanelTasks[0].v.equip.first) {
            g_UIPanelTasks[0].u.addr.cells[0] = 240;
        }
    } else if (buttons & PADLdown) {
        if (old_cursor < 127) {
            g_UIPanelTasks[0].v.equip.cursor = old_cursor + 1;
        }
        if (g_UIPanelTasks[0].v.equip.cursor >= g_UIPanelTasks[0].v.equip.first + 9) {
            g_UIPanelTasks[0].u.addr.cells[0] = 16;
        }
    } else if (buttons & PADL1) {
        first_row = g_UIPanelTasks[0].v.equip.first;
        if (first_row == 0) {
            g_UIPanelTasks[0].v.equip.cursor = 0;
        } else if (first_row < 9) {
            g_UIPanelTasks[0].v.equip.cursor = old_cursor - first_row;
            g_UIPanelTasks[0].v.equip.first  = 0;
        } else {
            g_UIPanelTasks[0].v.equip.cursor = old_cursor - 9;
            g_UIPanelTasks[0].v.equip.first  = first_row - 9;
        }
    } else if (buttons & PADR1) {
        last_row = g_UIPanelTasks[0].v.equip.first;
        if (last_row == 119) {
            g_UIPanelTasks[0].v.equip.cursor = 127;
        } else if (old_cursor >= 111) {
            next                             = old_cursor + 119;
            g_UIPanelTasks[0].v.equip.cursor = next - last_row;
            g_UIPanelTasks[0].v.equip.first  = 119;
        } else {
            g_UIPanelTasks[0].v.equip.cursor = old_cursor + 9;
            g_UIPanelTasks[0].v.equip.first  = last_row + 9;
        }
    }
    cursor = &g_UIPanelTasks[0].v.equip.cursor;
    if (old_cursor != *cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if ((s16)g_UIPanelTasks[0].u.addr.cells[0] == 0) {
        pad = g_PadStates[0].pressed;
        if (pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
            if (g_UIPanelTasks[0].flags != 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
                Menu_ApplyEquipment();
                *cursor = GAME_NONE;
                g_MenuStep.state -= 1;
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            }
        } else if (pad & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            *cursor = GAME_NONE;
            g_MenuStep.state -= 1;
        }
    }
}

/* func_801D153C */
MATCH void Menu_RunBateStep2Sub2(void) {
    SYS_DISPATCH_BYTE(g_MenuBateStep2Sub2StepHandlers, g_MenuPhaseState);
}

/* func_801D1578 */
MATCH void Menu_BateFadeOutCountdown(void) {
    u8* timer = &g_MenuSelectValue;
    u8  count;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        UI_ModeSet(UI_MODE_FAST_FADE_OUT);
        g_MenuPhaseState += 1;
    }
}

/* func_801D15E4 */
MATCH void Menu_BateFadeOutEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuSelectValue  = 0;
        g_MenuPhaseStep    = 1;
        g_MenuPhaseSubStep = 0;
        g_MenuPhaseState   = 0;
        strncpy((char*)g_SaveData.characters[CHAR_INDEX_WHELP].name, g_BateWhelpName, 5);
        return;
    }
    Menu_DrawClutStrip(g_SaveData.window_clut);
}

/* Draws the equip menu's four stat rows, the six slot icons and the two equipped item names. */
/* func_801D165C */
MATCH static void Menu_BateDrawEquipPreview(s32 panel_x, s32 panel_y, u8 category, u8 item_id) {
    Character* character;
    u8*        name;
    u16        base[EQUIP_PREVIEW_STAT_COUNT];
    u16        current[EQUIP_PREVIEW_STAT_COUNT];
    u8         change[EQUIP_PREVIEW_STAT_COUNT];
    u8         equipped[BATE_EQUIP_PREVIEW_PAIR_COUNT];
    s16        value_y;
    s16        trial_y;
    u8         i;
    u16        left;
    u16        top;
    u16        icon_y;
    s16        row;

    character = &g_SaveData.characters[MENU_BATE_CHARACTER_RECORD];
    left      = panel_x;
    top       = panel_y;
    UI_WindowDraw(left, top, 139, 159, UI_WINDOW_OPEN_ALL, g_SaveData.window_style);
    UI_TextDraw((s16)(panel_x + 5), (s16)(panel_y + 2), UI_TEXT_NORMAL, CHARACTER_NAME_LENGTH, character->name);
    UI_WindowDrawOutline((s16)(panel_x + BATE_EQUIP_OUTLINE_INSET_X), (s16)(panel_y + 17), 136, 55,
                         UI_WINDOW_OUTLINE_OPEN_ALL | UI_WINDOW_OUTLINE_BLEND);
    base[EQUIP_PREVIEW_POWER]           = character->base.power;
    base[EQUIP_PREVIEW_DEFENSE]         = character->base.defense;
    base[EQUIP_PREVIEW_INTELLIGENCE]    = character->base.intelligence;
    base[EQUIP_PREVIEW_AGILITY]         = character->base.agility;
    current[EQUIP_PREVIEW_POWER]        = character->stats.power;
    current[EQUIP_PREVIEW_DEFENSE]      = character->stats.defense;
    current[EQUIP_PREVIEW_INTELLIGENCE] = character->stats.intelligence;
    current[EQUIP_PREVIEW_AGILITY]      = character->stats.agility;
    equipped[0]                         = character->equip.weapon;
    equipped[1]                         = character->equip.armor;
    Menu_BateCalcPreviewStats(base, current, g_BateEquipPreviewStats, change, equipped, category, item_id);
    for (i = 0; i < EQUIP_PREVIEW_STAT_COUNT; i++) {
        row     = i * 13 + 0x13;
        value_y = top + row;
        UI_TextDraw((s16)(panel_x + 5), value_y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, g_BatePreviewStatLabels[i]);
        TEXT_Format(g_UITextFormatBuffer, g_BateEquipStatFormat, current[i]);
        row     = i * 13 + 0x15;
        trial_y = top + row;
        UI_TextDrawGlyphString((s16)(left + 41), trial_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
        if ((u8)Item_CanEquip(0, (category == 1) ? EQUIP_SLOT_WEAPON : EQUIP_SLOT_ARMOR, category, item_id)) {
            TEXT_Format(g_UITextFormatBuffer, g_BateEquipStatFormat, g_BateEquipPreviewStats[i]);
            UI_TextDrawGlyphString((s16)(panel_x + 89), trial_y, change[i], g_UITextFormatBuffer);
        } else {
            TEXT_FormatLiteral(g_UITextFormatBuffer, g_BateEquipUnavailable);
            UI_TextDrawGlyphString((s16)(panel_x + 89), trial_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
        }
    }
    UI_WindowDrawOutline((s16)(left + BATE_EQUIP_OUTLINE_INSET_X), (s16)(top + 73), 136, 82,
                         UI_WINDOW_OUTLINE_OPEN_ALL | UI_WINDOW_OUTLINE_BLEND);
    TEXT_FormatLiteral(g_UITextFormatBuffer, g_BateUnequipped);
    for (i = 0, icon_y = top + 0x51; i < EQUIP_SLOT_COUNT; i++) {
        UI_IconDraw((u16)(left + 6), (u16)(icon_y + i * 13), g_BateEquipSlotIcons[i], 0);
        if (i != EQUIP_SLOT_WEAPON && i != EQUIP_SLOT_ARMOR) {
            row = i * 13 + 0x4F;
            UI_TextDrawASCII((s16)(left + 17), (s16)(top + row), UI_TEXT_NORMAL, g_UITextFormatBuffer);
        }
    }
    name = (u8*)&g_Weapons[character->equip.weapon];
    UI_TextDraw((s16)(left + 17), (s16)(top + 79), UI_TEXT_NORMAL, Game_ReadCommand(name) & BYTE_MASK, name);
    name = (u8*)&g_Armors[character->equip.armor];
    UI_TextDraw((s16)(left + 17), (s16)(top + 118), UI_TEXT_NORMAL, Game_ReadCommand(name) & BYTE_MASK, name);
}

/* Totals the equipment menu's current and trial stat rows and marks each stat up (2), down (1) or equal (0). */
/* func_801D1AB8 */
MATCH static void Menu_BateCalcPreviewStats(u16* base, u16* current, u16* trial, u8* change, u8* equipped, u8 swap,
                                            u8 slot) {
    Weapon* weapon;
    Armor*  armor;
    s32     i;

    weapon     = &g_Weapons[equipped[0]];
    armor      = &g_Armors[equipped[1]];
    current[0] = base[0] + weapon->power;
    current[1] = base[1] + armor->power;
    current[2] = base[2];
    current[3] = base[3] - (weapon->weight + armor->weight);
    if ((s16)current[3] < 0)
        current[3] = 0;
    if (swap == 1)
        weapon = &g_Weapons[slot];
    else
        weapon = &g_Weapons[equipped[0]];
    if (swap == 1)
        armor = &g_Armors[equipped[1]];
    else
        armor = &g_Armors[slot];
    trial[0] = base[0] + weapon->power;
    trial[1] = base[1] + armor->power;
    trial[2] = base[2];
    trial[3] = base[3] - (weapon->weight + armor->weight);
    if ((s16)trial[3] < 0)
        trial[3] = 0;
    for (i = 0; (u8)i < EQUIP_PREVIEW_STAT_COUNT; i++) {
        if (current[(u8)i] < trial[(u8)i])
            change[(u8)i] = 2;
        else if (trial[(u8)i] < current[(u8)i])
            change[(u8)i] = 1;
        else
            change[(u8)i] = 0;
    }
}

/* Opens panels 0 to 3 and closes panel 4; panel 0 selects the first party slot that holds 0 or 7. */
/* func_801D1C90 */
MATCH void Menu_BateInitEquipPanels(void) {
    u8  i;
    s32 terminator;
    u8* task;
    u8* selected;
    u8  value;

    i                        = 0;
    terminator               = 7;
    task                     = (u8*)&g_UIPanelTasks[0].panel;
    selected                 = task + 0xB;
    *task                    = 2;
    g_UIPanelTasks[0].mode   = 2;
    g_UIPanelTasks[0].state  = 2;
    g_UIPanelTasks[0].active = 1;
    g_UIPanelTasks[0].pos.vx = 0x140;
    g_UIPanelTasks[0].pos.vy = 0x3E;
    do {
        value = g_SaveData.party.order[PARTY_ORDER_FIELD][i];
        if (value == 0 || value == terminator) {
            *selected = i;
            break;
        }
        i++;
    } while (i < 3);
    g_UIPanelTasks[0].v.equip.slot         = 0;
    g_UIPanelTasks[0].v.equip.cursor       = 0;
    g_UIPanelTasks[0].v.equip.first        = 0;
    g_UIPanelTasks[0].v.equip.category     = ITEM_CATEGORY_ITEM;
    g_UIPanelTasks[0].flags                = 0;
    g_UIPanelTasks[0].u.addr.cells[0]      = 0;
    g_UIPanelTasks[0].item_table           = g_BateEquipState.equipped_items;
    g_UIPanelTasks[1].panel                = 2;
    g_UIPanelTasks[1].mode                 = 3;
    g_UIPanelTasks[1].state                = 2;
    g_UIPanelTasks[1].active               = 1;
    g_UIPanelTasks[1].pos.vx               = -0xAA;
    g_UIPanelTasks[1].pos.vy               = 0x3E;
    g_UIPanelTasks[1].v.selection.cursor   = 0;
    g_UIPanelTasks[1].v.selection.member   = 7;
    g_UIPanelTasks[1].v.selection.selected = GAME_NONE;
    g_UIPanelTasks[1].flags                = 1;
    g_UIPanelTasks[1].item_table           = g_BateEquipState.equipped_items;
    g_UIPanelTasks[2].panel                = 2;
    g_UIPanelTasks[2].mode                 = 4;
    g_UIPanelTasks[2].state                = 2;
    g_UIPanelTasks[2].active               = 1;
    g_UIPanelTasks[2].pos.vx               = 0x14;
    g_UIPanelTasks[2].pos.vy               = -0x14;
    g_UIPanelTasks[2].u.addr.cells[0]      = 0;
    g_UIPanelTasks[2].u.addr.cells[1]      = 0x118;
    g_UIPanelTasks[3].panel                = 2;
    g_UIPanelTasks[3].mode                 = 4;
    g_UIPanelTasks[3].state                = 3;
    g_UIPanelTasks[3].active               = 1;
    g_UIPanelTasks[3].pos.vx               = 0xA4;
    g_UIPanelTasks[3].pos.vy               = -0x14;
    g_UIPanelTasks[3].u.addr.cells[0]      = 0;
    g_UIPanelTasks[3].u.addr.cells[1]      = 0x80;
    g_UIPanelTasks[4].panel                = 2;
    g_UIPanelTasks[4].mode                 = 1;
    g_UIPanelTasks[4].active               = 0;
}

/* Applies the equipment menu's trial set to the record it edits. */
/* func_801D1E8C */
MATCH static void Menu_ApplyEquipment(void) {
    u8* slots[EQUIP_SLOT_COUNT];
    u8  item;
    u8  slot;

    slots[EQUIP_SLOT_WEAPON]      = &g_SaveData.characters[MENU_BATE_CHARACTER_RECORD].equip.weapon;
    slots[EQUIP_SLOT_SHIELD]      = &g_SaveData.characters[MENU_BATE_CHARACTER_RECORD].equip.shield;
    slots[EQUIP_SLOT_HELMET]      = &g_SaveData.characters[MENU_BATE_CHARACTER_RECORD].equip.helmet;
    slots[EQUIP_SLOT_ARMOR]       = &g_SaveData.characters[MENU_BATE_CHARACTER_RECORD].equip.armor;
    slots[EQUIP_SLOT_ACCESSORY_1] = &g_SaveData.characters[MENU_BATE_CHARACTER_RECORD].equip.accessories[0];
    slots[EQUIP_SLOT_ACCESSORY_2] = &g_SaveData.characters[MENU_BATE_CHARACTER_RECORD].equip.accessories[1];

    for (slot = 0; slot < EQUIP_SLOT_COUNT; slot++) {
        item = g_BateEquipState.equipped_items[slot];
        if (item == 0) {
            continue;
        }
        if (item == *slots[slot]) {
            continue;
        }
        Item_Remove(g_BateEquipSlotCategories[slot], item, 1, 0);
        Item_Add(g_BateEquipSlotCategories[slot], *slots[slot], 1, 0);
        *slots[slot] = g_BateEquipState.equipped_items[slot];
    }
    Char_RebuildStats(&g_SaveData.characters[MENU_BATE_CHARACTER_RECORD]);
}

/* func_801D1FA0 */
MATCH static void Menu_BateSetEquipability(void) {
    u8 slot;

    slot = g_UIPanelTasks[0].flags;
    if (Item_GetEquipability(g_UIPanelTasks[0].v.equip.category, slot) & 0x1) {
        g_UIPanelTasks[13].flags = 0;
    } else {
        g_UIPanelTasks[13].flags = 1;
    }
    g_BateEquipState.equipped_items[0] = g_SaveData.characters[7].equip.weapon;
    g_BateEquipState.equipped_items[1] = g_SaveData.characters[7].equip.shield;
    g_BateEquipState.equipped_items[2] = g_SaveData.characters[7].equip.helmet;
    g_BateEquipState.equipped_items[3] = g_SaveData.characters[7].equip.armor;
    g_BateEquipState.equipped_items[4] = g_SaveData.characters[7].equip.accessories[0];
    /* @bug The trial set stores both accessories to the first accessory slot, so the second keeps its old value. */
    g_BateEquipState.equipped_items[4] = g_SaveData.characters[7].equip.accessories[1];
    g_BateEquipState.equipped_items[g_UIPanelTasks[1].v.selection.cursor] = slot;
}

/* func_801D2070 */
MATCH void Menu_RunBateStep3(void) {
    SYS_DISPATCH_BYTE(g_MenuBateStep3StepHandlers, g_MenuPhaseSubStep);
}

/* func_801D20AC */
MATCH void Menu_RunBateStep3Sub0(void) {
    SYS_DISPATCH_BYTE(g_MenuBateStep3Sub0StepHandlers, g_MenuPhaseState);
}

/* func_801D20E8 */
MATCH void Menu_BateStartFadeIn(void) {
    u8* count;

    UI_ModeSet(UI_MODE_FAST_FADE_IN);
    count = &g_MenuPhaseState;
    *count += 1;
}

/* func_801D211C */
MATCH void Menu_BateStatsOpen(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_BateDrawTrainingResults(0x37, 0x37);
    if (WINDOW_EFFECT_IDLE()) {
        Menu_BateStatsInit();
        g_MenuStateSlot2 = 0;
        g_MenuPhaseState = 0;
        g_MenuPhaseSubStep += 1;
    }
}

/* Counts each shown stat gain up to its target in turn; a press jumps to the target, the last press leaves. */
/* func_801D2190 */
MATCH void Menu_BateStatsCount(void) {
    s8*  stat;
    s32* shown;
    s32* counter;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_BateDrawTrainingResults(55, 55);
    stat = &g_MenuStateSlot2;
    if (*stat < 6) {
        counter = &g_BateTrainingShown[*stat];
        *counter += g_BateStatCountSteps[*stat];
        shown = &g_BateTrainingShown[*stat];
        if ((u32)*shown < (u32)g_BateTrainingGains[*stat] && LOBU(g_PadStates[0].pressed) == 0) {
            return;
        }
        *shown = g_BateTrainingGains[*stat];
        (*stat)++;
    } else if (LOBU(g_PadStates[0].pressed) != 0) {
        UI_ModeSet(UI_MODE_FAST_FADE_OUT);
        g_MenuPhaseSubStep++;
    }
}

/* func_801D2298 */
MATCH void Menu_BateStatsEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuSelectValue  = 0;
        g_MenuPhaseStep    = 1;
        g_MenuPhaseSubStep = 0;
        g_MenuPhaseState   = 0;
        return;
    }
    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_BateDrawTrainingResults(0x37, 0x37);
}

/* Draws the stats panel: three rows of label, counter and record. */
/* func_801D2304 */
MATCH static void Menu_BateDrawTrainingResults(s32 x, s32 y) {
    u16 left;
    u16 top;
    u8  i;
    s16 row_id;
    s32 line;
    s32 label_y;
    s16 value_y;
    s16 value_offset;

    left = x;
    top  = y;
    UI_WindowDraw((u16)(x - 4), (u16)(y - 8), 220, 140, UI_WINDOW_OPEN_ALL, g_SaveData.window_style);
    Menu_DrawPanelFrame((s16)(x - 4), (s16)(y - 8), 26, 16);
    UI_TextDraw((s16)(x + BATE_RESULTS_TITLE_X), (s16)(y + BATE_RESULTS_TITLE_Y), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                UI_MessageGetText(MSG_SYSTEM_TRAINING_RESULTS));
    i = 0;
    do {
        row_id  = i;
        line    = i * BATE_RESULTS_ROW_HEIGHT;
        label_y = line + BATE_RESULTS_LABEL_Y;
        UI_TextDraw((s16)(left + BATE_RESULTS_COUNTER_X), (s16)(top + label_y), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    UI_MessageGetText(MSG_SYSTEM_SUCCESSFUL_BLOCKS + row_id));
        UI_TextDraw((s16)(left + BATE_RESULTS_GAIN_X), (s16)(top + label_y), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                    UI_MessageGetText(MSG_SYSTEM_DEFENSE + row_id));
        TEXT_Format(g_UITextFormatBuffer, g_BateTrainingTallyFormat, g_BateTrainingShown[i]);
        value_offset = line + BATE_RESULTS_NUMBER_Y;
        value_y      = top + value_offset;
        UI_TextDrawASCII((s16)(left + BATE_RESULTS_NUMBER_X), value_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
        TEXT_Format(g_UITextFormatBuffer, g_BateTrainingGainFormat, g_BateTrainingShown[i + BATE_RESULTS_ROW_COUNT]);
        UI_TextDrawASCII((s16)(left + BATE_RESULTS_GAIN_X), value_y, UI_TEXT_NORMAL, g_UITextFormatBuffer);
        Menu_BateDrawTick((s16)(left + BATE_RESULTS_GAIN_X), value_y);
        i += 1;
    } while (i < BATE_RESULTS_ROW_COUNT);
    UI_TextDraw((s16)(left + BATE_RESULTS_UNIT_X), (s16)(top + BATE_RESULTS_NUMBER_Y), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                UI_MessageGetText(MSG_SYSTEM_HITS));
    UI_TextDraw((s16)(left + BATE_RESULTS_UNIT_X), (s16)(top + BATE_RESULTS_NUMBER_Y + BATE_RESULTS_ROW_HEIGHT),
                UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_SYSTEM_POINTS));
    UI_TextDraw((s16)(left + BATE_RESULTS_UNIT_X), (s16)(top + BATE_RESULTS_NUMBER_Y + 2 * BATE_RESULTS_ROW_HEIGHT),
                UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(MSG_SYSTEM_POINTS));
}

/* func_801D259C */
MATCH static void Menu_BateStatsInit(void) {
    Character* character;
    u8         i;

    i = 0;
    do {
        g_BateTrainingShown[i] = 0;
        i++;
    } while (i < 6);
    g_BateTrainingGains[0] = D_801FE4EF;
    g_BateTrainingGains[1] = D_801FE4E8;
    g_BateTrainingGains[2] = D_801FE4F0;
    g_BateTrainingGains[3] = D_801FE4EF;
    g_BateTrainingGains[4] = D_801FE4E8 / 20;
    if (D_801FE4F0 < 50) {
        g_BateTrainingGains[5] = 2;
    } else if (D_801FE4F0 - 50 < 30) {
        g_BateTrainingGains[5] = 4;
    } else if (D_801FE4F0 >= 80) {
        g_BateTrainingGains[5] = 6;
    }
    character = &g_SaveData.characters[MENU_BATE_CHARACTER_RECORD];
    Char_AddStat(&character->base.defense, (s16)g_BateTrainingGains[3]);
    Char_AddStat(&character->stats.defense, (s16)g_BateTrainingGains[3]);
    Char_AddCappedStat(&character->base.max_hp, (u16)g_BateTrainingGains[4]);
    Char_AddCappedStat(&character->stats.max_hp, (u16)g_BateTrainingGains[4]);
    Char_AddStat(&character->base.power, (s16)g_BateTrainingGains[5]);
    Char_AddStat(&character->stats.power, (s16)g_BateTrainingGains[5]);
}

/* func_801D26E0 */
MATCH static void Menu_BateDrawTick(s16 x, s16 y) {
    LINE_F2* line;

    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    setXY2(line, x + 5, y, x + 5, y + 0xA);
    line->b0 = 0x80;
    line->g0 = 0x80;
    line->r0 = 0x80;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    setXY2(line, x, y + 5, x + 0xA, y + 5);
    line->b0 = 0x80;
    line->g0 = 0x80;
    line->r0 = 0x80;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));
}

/* Shared code, placed here for link order. */
#define MENU_FMT_CURRENT g_MenuCurrentValueFormat
#define MENU_FMT_MAX     g_MenuMaxValueFormat
#include "overlays/menu/shared/Menu_DrawCharacterWindow.inc.c"

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawStatPanels.inc.c"

#include "overlays/menu/shared/Menu_DrawExperienceWindow.inc.c"

/* func_801D31B0 */
MATCH static void Menu_DrawExpWindow(s16 x, s16 y, u8 index, u8 flag){
    MENU_DRAW_EXPERIENCE_WINDOW(g_MenuLabelExp, g_MenuLabelNext, g_MenuExperienceSprites)}
/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawCursorFrame.inc.c"

#include "shared/Menu_DrawPortrait.inc.c"

#include "overlays/menu/shared/Menu_DrawPortraitLine.inc.c"

#include "overlays/menu/shared/Menu_DrawEquipmentRows.inc.c"

/* func_801D4678 */
MATCH static void Menu_DrawPanelIcon(u16 x, u16 y, s32 u, s32 v, u16 clut, u8 color) {
    UI_DrawPanelIcon(x, y, u, v, clut, color);
}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawCommandWindows.inc.c"

#include "overlays/menu/shared/Char_GetExpForLevel.inc.c"

#include "overlays/menu/shared/Char_GetExpProgress.inc.c"

#include "shared/Menu_DrawHeaderBar.inc.c"

#include "overlays/menu/shared/Menu_DrawEquipCompare.inc.c"

#include "overlays/menu/shared/Menu_DrawEquipStatWindow.inc.c"

/* D_801D0D5C */
const char g_MenuInventoryCountFormat[MENU_INVENTORY_COUNT_FORMAT_SIZE] = "%3d/%3d";
const u8   D_801D0D64[MENU_FORMAT_SHORT_SIZE]                           = {0, 0, 0, 0};

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_DrawWindowFrames.inc.c"

#include "overlays/menu/shared/Menu_DrawInventoryWindow.inc.c"

/* func_801D73B4 */
#include "overlays/menu/shared/Menu_DrawAbilityList.inc.c"

#include "overlays/menu/shared/Menu_DrawPanelFrame.inc.c"

/* func_801D7AD0 */
#include "overlays/menu/shared/Menu_DrawEquipChoiceWindow.inc.c"

static void SAVE_DrawSlot(u8 index, s32 left, s32 top, SaveSlotRow* slot);
#include "overlays/menu/shared/SAVE_DrawSlot.inc.c"

#include "overlays/menu/shared/SAVE_DrawPortTabs.inc.c"

/* The format strings, the ten formation layouts of the party formation menu, and the address runs ahead of the code. */
/* D_801D0C04 */
char g_BateEquipStatFormat[BATE_EQUIP_STAT_FORMAT_SIZE]   = "  %3d";
/* D_801D0C0C */
char g_BateEquipUnavailable[BATE_EQUIP_STAT_FORMAT_SIZE]  = " ---";
/* D_801D0C14 */
char g_BateUnequipped[BATE_UNEQUIPPED_LABEL_SIZE]         = "---";
/* D_801D0C18 */
char g_BateTrainingTallyFormat[BATE_TRAINING_FORMAT_SIZE] = "%7d";
/* D_801D0C1C */
char g_BateTrainingGainFormat[BATE_TRAINING_FORMAT_SIZE]  = "%4d";
/* D_801D0C20 */
char g_MenuStatFormat[MENU_FORMAT_SHORT_SIZE]             = "%3d";
/* D_801D0C24 */
char g_MenuCurrentValueFormat[MENU_FORMAT_PAIR_SIZE]      = "%3d/   ";
/* D_801D0C2C */
char g_MenuMaxValueFormat[MENU_FORMAT_PAIR_SIZE]          = "   /%3d";
/* D_801D0C34 */
char g_MenuExperienceFormat[MENU_FORMAT_SHORT_SIZE]       = "%8d";
/* D_801D0C38 */
char g_MenuExperienceBlank[MENU_FORMAT_BLANK_SIZE]        = "--------";
/* D_801D0C44 */
char g_MenuZennyFormat[MENU_FORMAT_SHORT_SIZE]            = "%7d";
/* D_801D0C48 */
char g_MenuNextExpBlank[MENU_NEXT_EXP_BLANK_SIZE]         = "-------";

#include "overlays/menu/shared/Menu_FormationData.inc.c"
