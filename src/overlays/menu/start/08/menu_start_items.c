/* The item screen of the start menu: the category rows, the sort and the description panel. */
#include "start_08.h"
#include "hooks/online.h"

static void Menu_UpdateStartSortStep(s32 step_index);

static void Menu_ItemsOpenPanels(void);
static void Menu_ItemsClosePanels(void);
static void Menu_UpdateStartSortStep(s32 step_index);
static void Menu_SwapBytes(u8* first, u8* second);
static void Menu_EquipOpenPanels(void);
static void Menu_PreviewStrongestEquipment(u8 character);
static void Menu_PreviewLightestEquipment(u8 character);
static void Menu_EquipApplyPreview(void);
static void Menu_EquipLoadPreview(void);
static void Menu_EquipClosePanels(void);
static bool Menu_EquipClearSelectedSlot(void);

/* func_801D2D74 */
MATCH void Menu_StatsClosePanels(void) {
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].active = 0;
    g_StartItemPanel.active                          = 0;
    g_UIPanelTasks[14].active                        = 0;
    g_StartEquipPanelActive                          = 0;
    g_UIPanelTasks[16].active                        = 0;
    g_UIPanelTasks[17].active                        = 0;
}

/* func_801D2DAC */
MATCH void Menu_UpdateItems(void) {
    SYS_DISPATCH_BYTE(g_MenuItemsSubStepHandlers, g_MenuStep.sub_step);
}

/* func_801D2DE8 */
MATCH void Menu_ItemsOpen(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_ItemsOpenPanels();
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    g_StartItemsCommandCursor = 0;
    g_MenuSelectValue         = 5;
    g_MenuPhaseSubStep += 1;
}

/* func_801D2E48 */
MATCH void Menu_ItemsOpenWait(void) {
    u8* timer;
    u8  count;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    timer = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*timer)) {
        count              = g_MenuPhaseSubStep;
        *timer             = 0;
        g_MenuPhaseSubStep = count + 1;
    }
}

/* Runs the four-row choice menu. */
/* func_801D2EAC */
MATCH void Menu_ItemsChooseCommand(void) {
    s32 pad;
    u8  cursor;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    g_StartItemPanel.type                                         = 0;
    g_StartItemPanel.group_cursor                                 = 0xFF;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active                = 1;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.selected = GAME_NONE;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id     = g_StartItemsCommandCursor + 0x13;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx =
        g_UIPanelTasks[MENU_START_PANEL_COMMANDS].pos.vx + g_StartItemsCommandCursor * 0x30;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy = g_UIPanelTasks[MENU_START_PANEL_COMMANDS].pos.vy + 4;
    pad    = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLright | PADLleft));
    cursor = g_StartItemsCommandCursor;
    if (pad & PADLleft) {
        g_StartItemsCommandCursor--;
        if (g_StartItemsCommandCursor < 0) {
            g_StartItemsCommandCursor = 3;
        }
    }
    if (pad & PADLright) {
        g_StartItemsCommandCursor++;
        if (g_StartItemsCommandCursor >= 4) {
            g_StartItemsCommandCursor = 0;
        }
    }
    if ((s8)cursor != g_StartItemsCommandCursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.selected = g_StartItemsCommandCursor;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        if (g_StartItemsCommandCursor == 1) {
            u8* step = &g_MenuPhaseSubStep;

            g_MenuPhaseState = 0;
            *step += 3;
            return;
        }
        if (g_StartItemsCommandCursor == 3) {
            u8* step = &g_MenuPhaseSubStep;

            g_StartItemPanel.group        = 4;
            g_StartItemPanel.group_first  = s_ChoiceMenuValues[4];
            g_StartItemPanel.group_cursor = s_ChoiceMenuCursors[4];
            *step += 7;
            return;
        }
        {
            u8* step  = &g_MenuPhaseSubStep;
            s32 group = g_StartItemPanel.group;
            s32 group_cursor;
            u8  next;

            next                         = *step;
            g_StartItemPanel.group_first = s_ChoiceMenuValues[group];
            group_cursor                 = s_ChoiceMenuCursors[group];
            next += 1;
            g_StartItemPanel.drawn_cursor = GAME_NONE;
            *step                         = next;
            g_StartItemPanel.group_cursor = group_cursor;
            return;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].state = 1;
        g_UIPanelTasks[MENU_START_PANEL_COMMANDS].state    = 1;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].state       = 1;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active     = 0;
        {
            u8* value = &g_MenuSelectValue;

            *value += 5;
        }
        g_MenuPhaseSubStep += 2;
    }
}

/* func_801D3174 */
MATCH void Menu_ItemsChooseItem(void) {
    u8* base;
    u8  mode;
    u8* step;
    u8* row;
    u8* pair;
    s32 trigger;
    u8  old_cursor;
    s8  step_down;
    u8  step_up;
    u8  entry;
    u8  counter;
    u8  saved;
    u8* count;
    s32 result;
    s32 offset;
    u16 pad;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    step = &g_UIPanelTasks[13].v.items.type;
    mode = 3;
    if (g_StartItemsCommandCursor == 0) {
        mode = 1;
    }
    *step = mode;
    base  = step;
    base -= 8;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = Item_GetDescription(
        g_UIPanelTasks[13].v.items.group,
        g_ItemCategoryIds[g_UIPanelTasks[13].v.items.group][g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor]);
    pad                                            = g_PadStates[0].pressed;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx = (u16)g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vx + 7;
    offset = (g_UIPanelTasks[13].v.items.cursor - g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first) * 13 + 0x1A;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy = (u16)g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vy + offset;
    trigger                                        = INPUT_REPEATED(pad, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    if (trigger & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].u.list.tabs                        = 0x32;
        s_ChoiceMenuCursors[g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group] = g_UIPanelTasks[13].v.items.cursor;
        s_ChoiceMenuValues[g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group] =
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first;
        step_down                                            = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group - 1;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = step_down;
        if (step_down < 0) {
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = ITEM_CATEGORY_ACCESSORY;
        }
        /* Both step directions converge on the shared reload block. */
        goto store_selection;
    }
    if (trigger & PADLright) {
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].u.list.tabs = 0x31;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        s_ChoiceMenuCursors[g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group] = g_UIPanelTasks[13].v.items.cursor;
        s_ChoiceMenuValues[g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group] =
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first;
        step_up                                              = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group + 1;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = step_up;
        if ((u32)(step_up & BYTE_MASK) >= 4U) {
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = ITEM_CATEGORY_ITEM;
        }
    store_selection:
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor = s_ChoiceMenuCursors[g_UIPanelTasks[13].v.items.group];
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first  = s_ChoiceMenuValues[g_UIPanelTasks[13].v.items.group];
        return;
    }
    old_cursor = g_UIPanelTasks[13].v.items.cursor;
    if (trigger & PADLup) {
        if (old_cursor != 0) {
            g_UIPanelTasks[13].v.items.cursor = old_cursor - 1;
        }
        if (g_UIPanelTasks[13].v.items.cursor < g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first) {
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].u.list.scroll = 0xF0;
        }
    } else if (trigger & PADLdown) {
        if (old_cursor < 0x7F) {
            g_UIPanelTasks[13].v.items.cursor = old_cursor + 1;
        }
        if (g_UIPanelTasks[13].v.items.cursor >= g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first + 9) {
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].u.list.scroll = 0x10;
        }
    } else if (trigger & PADL1) {
        u8 group = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first;
        if (group == 0) {
            g_UIPanelTasks[13].v.items.cursor = 0;
        } else if (group < 9) {
            g_UIPanelTasks[13].v.items.cursor                    = old_cursor - group;
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first = 0;
        } else {
            g_UIPanelTasks[13].v.items.cursor = old_cursor - 9;
            g_UIPanelTasks[13].v.items.first  = group - 9;
        }
    } else if (trigger & PADR1) {
        u8 group = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first;
        if (group == 0x77) {
            g_UIPanelTasks[13].v.items.cursor = 0x7F;
        } else if (group >= 0x6F) {
            g_UIPanelTasks[13].v.items.cursor = old_cursor + (0x77 - group);
            g_UIPanelTasks[13].v.items.first  = 0x77;
        } else {
            g_UIPanelTasks[13].v.items.cursor = old_cursor + 9;
            g_UIPanelTasks[13].v.items.first  = group + 9;
        }
    }
    s_ChoiceMenuCursors[base[0xA]] = base[0xC];
    s_ChoiceMenuValues[base[0xA]]  = base[0xB];
    if (old_cursor != base[0xC]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    row  = g_ItemCategoryIds[base[0xA]] + base[0xC];
    pair = g_ItemCategoryCounts[base[0xA]] + base[0xC];
    if (((MenuChoicePanel*)base)->confirm_timer != 0) {
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*row != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            if (g_StartItemsCommandCursor == 0) {
                if ((Item_PassesTest(base[8], CHAR_ID_RYU_YOUNG, base[0xA], *row) & BYTE_MASK) != 0) {
                    entry = *row;
                    if (g_Items[entry].flags & ITEM_STORY_ITEM) {
                        result = Menu_Item_Use(0, entry, 0) & BYTE_MASK;
                        if (result == 0 || result == 4) {
                            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
                            if (TIMER_EXPIRED(*pair)) {
                                *row = 0;
                            }
                            HOOK_ONLINE_FIELD_MUTATION();
                        } else {
                            goto fail;
                        }
                    } else {
                        saved                                          = base[0xC];
                        g_PartyCursor                                  = 0;
                        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 0;
                        counter                                        = g_MenuStep.sub_step + 4;
                        goto commit;
                    }
                } else {
                    goto fail;
                }
            } else {
                if ((Item_PassesTest(base[8], CHAR_ID_RYU_YOUNG, base[0xA], g_ItemCategoryIds[base[0xA]][base[0xC]]) &
                     BYTE_MASK) != 0) {
                    saved             = base[0xC];
                    g_MenuYesNoCursor = 0;
                    counter           = g_MenuStep.sub_step + 3;
                commit:
                    base[0xD]           = saved;
                    g_MenuStep.sub_step = counter;
                    return;
                }
                goto fail;
            }
        } else {
        fail:
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        count = &g_MenuStep.sub_step;
        *count -= 1;
    }
}

/* func_801D3768 */
MATCH void Menu_ItemsClose(void) {
    u8* counter;
    u8  count;
    u8  value;
    u8  i;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    counter  = &g_MenuSelectValue;
    count    = *counter - 1;
    *counter = count;
    if (count == 0) {
        Menu_ItemsClosePanels();
        i     = 0;
        value = 3;
        for (; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
            g_UIPanelTasks[i + 4].state = value;
        }
        Menu_StartReturnToMain(0);
    }
}

/* Steps cursor and page-scroll state for the 9-row item/key-item list panels. */
#define MENU_START_ITEM_LIST_STEP(max_index, last_page, thresh)                                                   \
    if (pressed & PADLup) {                                                                                       \
        if (cursor != 0) {                                                                                        \
            g_UIPanelTasks[13].v.items.cursor = cursor - 1;                                                       \
        }                                                                                                         \
        if ((u32)g_UIPanelTasks[13].v.items.cursor < (u32)g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first) { \
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].u.list.scroll = 0xF0;                                          \
        }                                                                                                         \
    } else if (pressed & PADLdown) {                                                                              \
        if ((u32)cursor < (max_index)) {                                                                          \
            g_UIPanelTasks[13].v.items.cursor = cursor + 1;                                                       \
        }                                                                                                         \
        if (g_UIPanelTasks[13].v.items.cursor >= g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first + 9) {      \
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].u.list.scroll = 0x10;                                          \
        }                                                                                                         \
    } else if (pressed & PADL1) {                                                                                 \
        if ((g_UIPanelTasks[13].v.items.first & BYTE_MASK) == 0) {                                                \
            g_UIPanelTasks[13].v.items.cursor = 0;                                                                \
        } else if ((u32)(g_UIPanelTasks[13].v.items.first & BYTE_MASK) < 9U) {                                    \
            g_UIPanelTasks[13].v.items.cursor                    = cursor - g_UIPanelTasks[13].v.items.first;     \
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first = 0;                                             \
        } else {                                                                                                  \
            g_UIPanelTasks[13].v.items.cursor = cursor - 9;                                                       \
            g_UIPanelTasks[13].v.items.first  = g_UIPanelTasks[13].v.items.first - 9;                             \
        }                                                                                                         \
    } else if (pressed & PADR1) {                                                                                 \
        page_start        = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first;                                 \
        page_start_masked = page_start & BYTE_MASK;                                                               \
        if (page_start_masked == (last_page)) {                                                                   \
            g_UIPanelTasks[13].v.items.cursor = (max_index);                                                      \
        } else if (page_start_masked >= (thresh)) {                                                               \
            scrolled                          = cursor + (last_page);                                             \
            g_UIPanelTasks[13].v.items.cursor = scrolled - page_start;                                            \
            g_UIPanelTasks[13].v.items.first  = (last_page);                                                      \
        } else {                                                                                                  \
            g_UIPanelTasks[13].v.items.cursor = cursor + 9;                                                       \
            g_UIPanelTasks[13].v.items.first  = page_start + 9;                                                   \
        }                                                                                                         \
    }

/* Copies a character's currently equipped slots into the equipment stat-preview buffer. */
static inline void Menu_EquipCopyPreview(s32 record) {
    g_EquipPreview[EQUIP_SLOT_WEAPON]      = g_SaveData.characters[record].equip.weapon;
    g_EquipPreview[EQUIP_SLOT_SHIELD]      = g_SaveData.characters[record].equip.shield;
    g_EquipPreview[EQUIP_SLOT_HELMET]      = g_SaveData.characters[record].equip.helmet;
    g_EquipPreview[EQUIP_SLOT_ARMOR]       = g_SaveData.characters[record].equip.armor;
    g_EquipPreview[EQUIP_SLOT_ACCESSORY_1] = g_SaveData.characters[record].equip.accessories[0];
    g_EquipPreview[EQUIP_SLOT_ACCESSORY_2] = g_SaveData.characters[record].equip.accessories[1];
}

/* func_801D3848 */
MATCH void Menu_UpdateItemsSort(void) {
    SYS_DISPATCH_BYTE(g_MenuItemsSortStepHandlers, g_MenuStep.state);
}

/* func_801D3884 */
MATCH void Menu_ItemsSortChooseCategory(void) {
    s32 trigger;
    s8  step_down;
    u8  step_up;
    u8* state;
    u8* counter;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0x17;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active            = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx = (u16)g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vx + 0x2A;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy = (u16)g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vy + 7;
    trigger = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor = 0xFF;
    if (trigger & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].u.list.tabs   = 0x32;
        step_down                                            = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group - 1;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = step_down;
        if (step_down < 0) {
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = ITEM_CATEGORY_ACCESSORY;
        }
        goto store_selection;
    }
    if (trigger & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].u.list.tabs   = 0x31;
        step_up                                              = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group + 1;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = step_up;
        if ((u32)(step_up & BYTE_MASK) >= 4U) {
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = ITEM_CATEGORY_ITEM;
        }
    store_selection:
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first =
            s_ChoiceMenuValues[g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group];
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_UIPanelTasks[14].panel          = 6;
        g_UIPanelTasks[14].mode           = 0xF;
        g_UIPanelTasks[14].active         = 1;
        g_UIPanelTasks[14].pos.vx         = 180;
        g_UIPanelTasks[14].pos.vy         = 60;
        g_UIPanelTasks[14].v.equip.cursor = 0;
        g_UIPanelTasks[14].v.equip.member = 0xFF;
        state                             = &g_MenuStep.state;
        /* FAKE: scheduler hoists the state load past the stores. */
        FAKE_BARRIER();
        g_UIPanelTasks[14].v.equip.first = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group;
        *state += 1;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        counter = &g_MenuStep.sub_step;
        *counter -= 3;
    }
}

/* func_801D3A98 */
MATCH void Menu_ItemsSortChooseMethod(void) {
    MenuPanelTask* task;
    s32            input;
    u8             entry;
    u8*            rows;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor     = 0xFF;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0x18;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active            = 1;
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor     = 0xFF;
    task                                                      = &g_UIPanelTasks[14];
    task->v.equip.member                                      = 0xFF;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx            = task->pos.vx + 5;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy            = (u16)(task->pos.vy + (task->v.equip.cursor * 16 + 26));

    input = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    if (input & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if ((s8)--task->v.equip.cursor < 0) {
            task->v.equip.cursor = g_StartItemSortRows[task->v.equip.first * 6] - 1;
        }
    } else if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        task->v.equip.cursor++;
        if (g_StartItemSortRows[task->v.equip.first * 6] - 1 < task->v.equip.cursor) {
            task->v.equip.cursor = 0;
        }
    }

    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        rows  = g_StartItemSortRows;
        entry = (rows + task->v.equip.first * 6 + task->v.equip.cursor)[1];
        if (entry != 0) {
            Menu_UpdateStartSortStep(entry);
            return;
        }
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].flags = 0xFF;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor =
            s_ChoiceMenuCursors[g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group];
        /* g_MenuStep.state through g_MenuStep.sub_step: retail keeps the symbol-relative address in a register for the read-modify-write. */
        (&g_MenuStep.sub_step)[1]++;
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        task->active = 0;
        (&g_MenuStep.sub_step)[1]--;
    }
}

/* func_801D3D00 */
MATCH void Menu_ItemsSortReorder(void) {
    MenuChoicePanel* panel;
    u8*              state_counter;
    u8               cursor;
    u8               page_start;
    u8               page_start_masked;
    u8               scrolled;
    s32              pressed;
    u32              span;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = Item_GetDescription(
        g_UIPanelTasks[13].v.items.group,
        g_ItemCategoryIds[g_UIPanelTasks[13].v.items.group][g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor]);
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 1;
    g_UIPanelTasks[14].v.equip.member              = 0;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx = (u16)g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vx + 7;
    span = (g_UIPanelTasks[13].v.items.cursor - g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first) * 0xD + 0x1A;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy = (u16)g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vy + span;
    panel                                          = &g_StartItemPanel;
    pressed = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLup | PADLdown | PADL1 | PADR1));
    cursor  = g_UIPanelTasks[13].v.items.cursor;
    MENU_START_ITEM_LIST_STEP(0x7FU, 0x77, 0x6F);
    s_ChoiceMenuCursors[panel->group] = panel->group_cursor;
    s_ChoiceMenuValues[panel->group]  = panel->group_first;
    if (cursor != panel->group_cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (panel->confirm_timer == 0) {
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
            if (panel->drawn_cursor == GAME_NONE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                if (g_ItemCategoryIds[panel->group][panel->group_cursor] != 0) {
                    panel->drawn_cursor = panel->group_cursor;
                    return;
                }
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                return;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            Menu_SwapBytes(&g_ItemCategoryIds[panel->group][panel->drawn_cursor],
                           &g_ItemCategoryIds[panel->group][panel->group_cursor]);
            Menu_SwapBytes(&g_ItemCategoryCounts[panel->group][panel->drawn_cursor],
                           &g_ItemCategoryCounts[panel->group][panel->group_cursor]);
            panel->drawn_cursor = GAME_NONE;
        } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            if (panel->drawn_cursor == GAME_NONE) {
                state_counter  = &g_MenuStep.state;
                *state_counter = *state_counter - 1;
                return;
            }
            panel->drawn_cursor = GAME_NONE;
        }
    }
}

/* func_801D40D8 */
MATCH void Menu_ItemsConfirmDiscard(void) {
    s32            sel;
    u16            pressed;
    u8*            step;
    MenuPanelTask* slot;
    u8**           records;
    u16*           pad;
    /* FAKE: retail keeps the toggle in s1; the best pure form (no pins) scores 16 rows. */
    FAKE_REG(s8*, toggle, "s1");

    Menu_DrawClutStrip(g_SaveData.window_clut);
    slot = &g_StartPanels[10];
    UI_MessageSetVariable(0, 0xC,
                          Item_GetRecord(g_StartItemGroup, g_ItemCategoryIds[g_StartItemGroup][g_StartItemCursor]));
    g_StartDescriptionMessageId                    = 0x1A;
    toggle                                         = (s8*)&g_MenuYesNoCursor;
    slot->active                                   = 1;
    sel                                            = 1 - *toggle;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx = g_StartDescriptionPanelX + (sel << 5) + 0xDE;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy = g_StartDescriptionPanelY + 5;
    records                                        = g_ItemCategoryIds;
    pad                                            = &g_PadStates[0].pressed;
    if (*pad & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        *toggle ^= 1;
    }
    slot -= 8;
    pressed = *pad;
    if (pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*toggle != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_ItemCategoryIds[g_StartItemGroup][g_StartItemCursor]    = 0;
            g_ItemCategoryCounts[g_StartItemGroup][g_StartItemCursor] = 0;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        }
        step = &g_MenuPhaseSubStep;
        *step -= 3;
        slot->flags = 0xFF;
        return;
    }
    if (pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_StartItemPanel.drawn_cursor = GAME_NONE;
        g_MenuPhaseSubStep -= 3;
    }
}

/* func_801D42F0 */
MATCH void Menu_ItemsChooseTarget(void) {
    u8* items;
    u8* counts;
    s8* sel;
    s8* current;
    s32 input;
    u8  count;
    u8  old;
    u8  result;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    items  = &g_ItemCategoryIds[g_UIPanelTasks[13].v.items.group][g_UIPanelTasks[13].v.items.cursor];
    counts = &g_ItemCategoryCounts[g_UIPanelTasks[13].v.items.group][g_UIPanelTasks[13].v.items.cursor];
    UI_MessageSetVariable(0, 0xC, (const u8*)&g_Items[*items]);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0x19;
    g_UIPanelTasks[19].active                                 = 1;
    g_UIPanelTasks[19].pos.vx                                 = 0xB6;
    sel                                                       = &g_PartyCursor;
    g_UIPanelTasks[19].pos.vy                                 = *sel * 0x36 + 0x3E;
    count                                                     = Party_CountOrder(PARTY_ORDER_FIELD);
    input = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    old   = *sel;
    if (input & PADLup) {
        *sel = old - 1;
        if (*sel < 0) {
            *sel = count - 1;
        }
    } else if (input & PADLdown) {
        *sel = old + 1;
        if ((s8)(old + 1) > ((count & BYTE_MASK) - 1)) {
            *sel = 0;
        }
    }
    current = &g_PartyCursor;
    if ((s8)old != *current) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }

    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        result = Menu_Item_Use(g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][*current]], *items, 0) & BYTE_MASK;
        if ((result == 0) || (result == 4)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            *counts -= 1;
            if (*counts != 0) {
                HOOK_ONLINE_FIELD_MUTATION();return;
            }
            *items = 0;HOOK_ONLINE_FIELD_MUTATION();
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    } else {
        return;
    }
    g_UIPanelTasks[19].active      = 0;
    LOBU(g_UIPanelTasks[13].flags) = 0xFF;
    g_MenuPhaseSubStep -= 4;
}

/* func_801D455C */
MATCH void Menu_ItemsIdle(void) {
}

/* func_801D4564 */
MATCH void Menu_ItemsBrowseVital(void) {
    MenuChoicePanel* panel;
    u8*              state_counter;
    u8               cursor;
    u8               page_start;
    u8               page_start_masked;
    u8               scrolled;
    s32              pressed;
    u32              span;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = Item_GetDescription(
        g_UIPanelTasks[13].v.items.group,
        g_ItemCategoryIds[g_UIPanelTasks[13].v.items.group][g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor]);
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx = (u16)g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vx + 7;
    span = (g_UIPanelTasks[13].v.items.cursor - g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first) * 0xD + 0x1A;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy = (u16)g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vy + span;
    panel                                          = &g_StartItemPanel;
    pressed = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLup | PADLdown | PADL1 | PADR1));
    cursor  = g_UIPanelTasks[13].v.items.cursor;
    MENU_START_ITEM_LIST_STEP(0x1FU, 0x17, 0xF);
    s_ChoiceMenuCursors[panel->group] = panel->group_cursor;
    s_ChoiceMenuValues[panel->group]  = panel->group_first;
    if (cursor != panel->group_cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (panel->confirm_timer == 0) {
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            state_counter       = &g_MenuPhaseSubStep;
            panel->group        = 0;
            panel->group_cursor = 0xFF;
            panel->drawn_cursor = GAME_NONE;
            *state_counter      = *state_counter - 7;
            panel->group_first  = s_ChoiceMenuValues[0];
        }
    }
}

/* func_801D485C */
MATCH void Menu_ItemsWaitUse(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
}

/* func_801D4884 */
MATCH static void Menu_ItemsOpenPanels(void) {
    MenuPanelTask* ptr = g_StartPanels;
    u8             value;

    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].panel        = 6;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].mode         = MENU_START_MODE_MESSAGE;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].state        = 2;
    ptr->active                                               = 1;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].pos.vx       = 20;
    g_StartDescriptionPanelY                                  = -0x14;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0;
    ptr++;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].panel          = 6;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].mode           = MENU_START_MODE_COMMANDS;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].state          = 2;
    ptr->active                                              = 1;
    g_StartCommandPanelY                                     = -0x14;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].pos.vx         = 64;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.row = 0;
    {
        /* FAKE: keep the retail byte value in $a0 across both stores. */
        FAKE_REG(u8, byte, "a0");

        byte                                                          = 0xFF;
        g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.selected = byte;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].panel                  = 6;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].mode                   = MENU_START_MODE_INVENTORY;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].state                  = 2;
        ptr++;
        ptr->active = 1;
        ptr += 6;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor = byte;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].flags          = byte;
    }
    value                                                       = *s_ChoiceMenuValues;
    g_StartItemPanelX                                           = -0xC8;
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vy               = 62;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].mode          = MENU_START_MODE_CURSOR_FRAME;
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group        = ITEM_CATEGORY_ITEM;
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.type         = 0;
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.dimmed       = 0;
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].u.list.tabs          = 0;
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].u.list.scroll        = 0;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].panel         = 6;
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first        = value;
    ptr->active                                                 = 0;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].v.frame.size  = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].v.frame.color = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].panel               = 6;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].mode                = MENU_START_MODE_CURSOR;
    g_UICursorPanelState                                        = 0;
    /* FAKE: keep the updated record pointer for the final store. */
    FAKE_OPAQUE(ptr);
    ptr[2].active = 0;
}

/* func_801D49F8 */
MATCH static void Menu_UpdateStartSortStep(s32 step_index) {
    g_MenuItemSortStepHandlers[step_index & BYTE_MASK]();
}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_SwapBytes.inc.c"

/* func_801D4A44 */
MATCH void Menu_ItemSortPack(void) {
    u8* row;
    u8* pair;
    u8  i;
    u8  j;

    for (i = 0; i < INV_SLOTS_PER_CATEGORY - 1; i++) {
        row  = g_ItemCategoryIds[g_UIPanelTasks[13].v.items.group];
        pair = g_ItemCategoryCounts[g_UIPanelTasks[13].v.items.group];
        for (j = 0; j < INV_SLOTS_PER_CATEGORY - 1 - i; j++) {
            if (row[0] == 0 && row[1] != 0) {
                Menu_SwapBytes(row, row + 1);
                Menu_SwapBytes(pair, pair + 1);
            }
            row++;
            pair++;
        }
    }
}

/* func_801D4B44 */
MATCH void Menu_ItemSortAllTargetsFirst(void) {
    s32 n;
    u8  j;
    u8  i;
    u8* row;
    u8* nxt;
    u8* mirror;
    u8  c0;
    u8  c1;

    Menu_ItemSortPack();
    i = 0;
    do {
        row    = g_SaveData.inventory_ids[0];
        mirror = row + 0x200;
        j      = 0;
        if (127 - (i & BYTE_MASK) > 0) {
            n   = INV_SLOTS_PER_CATEGORY - 1 - (i & BYTE_MASK);
            nxt = row + 1;
            do {
                c0 = *row;
                if (c0 != 0) {
                    c1 = *nxt;
                    if ((c1 != 0) && !(g_Items[c0].flags & ITEM_TARGET_BOTH) &&
                        (g_Items[c1].flags & ITEM_TARGET_BOTH)) {
                        Menu_SwapBytes(row, nxt);
                        Menu_SwapBytes(mirror, mirror + 1);
                    }
                }
                nxt++;
                row++;
                j++;
                mirror++;
            } while (j < n);
        }
        i++;
    } while (i < INV_SLOTS_PER_CATEGORY - 1);
}

/* func_801D4C68 */
MATCH void Menu_ItemSortSelectableFirst(void) {
    u8* a;
    u8* b;
    u8* c;
    u32 i;
    s32 j;
    s32 n;
    s32 lim;
    u8  x;
    u8  y;

    Menu_ItemSortPack();
    for (i = 0; (i & BYTE_MASK) < INV_SLOTS_PER_CATEGORY - 1; i++) {
        a = g_SaveData.inventory_ids[0];
        c = a + 0x200;
        n = INV_SLOTS_PER_CATEGORY - 1 - (i & BYTE_MASK);
        j = 0;
        if (n > 0) {
            lim = n;
            b   = a + 1;
            do {
                x = *a;
                if (x != 0) {
                    y = *b;
                    if (y != 0) {
                        if (!(g_Items[x].flags & ITEM_TARGET_SELECTABLE)) {
                            if (g_Items[y].flags & ITEM_TARGET_SELECTABLE) {
                                Menu_SwapBytes(a, b);
                                Menu_SwapBytes(c, c + 1);
                            }
                        }
                    }
                }
                b++;
                a++;
                j++;
                c++;
            } while ((j & BYTE_MASK) < lim);
        }
    }
}

/* func_801D4D8C */
MATCH void Menu_ItemSortWeaponsByPower(void) {
    s32 ring;
    s32 inner;
    s32 limit;
    s32 span;
    u8* left;
    u8* right;
    u8* out;
    u8  left_id;
    u8  right_id;

    Menu_ItemSortPack();
    for (ring = 0; (u32)(ring & BYTE_MASK) < INV_SLOTS_PER_CATEGORY - 1; ring += 1) {
        left  = g_SaveData.inventory_ids[1];
        out   = g_SaveData.inventory_ids[1] + 0x200;
        limit = 127 - (ring & BYTE_MASK);
        inner = 0;
        if (limit > 0) {
            span  = limit;
            right = g_SaveData.inventory_ids[1] + 1;
            do {
                left_id = *left;
                if (left_id != 0) {
                    right_id = *right;
                    if (right_id != 0) {
                        if (g_Weapons[left_id].power < g_Weapons[right_id].power) {
                            Menu_SwapBytes(left, right);
                            Menu_SwapBytes(out, out + 1);
                        }
                    }
                }
                right += 1;
                left += 1;
                inner += 1;
                out += 1;
            } while ((inner & BYTE_MASK) < span);
        }
    }
}

/* Armor id list; the quantity list g_SaveData.inventory_counts[2] (0x8014534C) sits 0x200 bytes on, and retail reaches it from this single base, so it stays an offset. */

/* func_801D4EA4 */
MATCH void Menu_ItemSortArmorsByPower(void) {
    u8* ids;
    u8* qtys;
    u8  i;
    u8  j;
    u8  current;
    u8  nxt;

    Menu_ItemSortPack();
    for (i = 0; i < INV_SLOTS_PER_CATEGORY - 1; i++) {
        ids  = g_SaveData.inventory_ids[2];
        qtys = ids + 0x200;
        for (j = 0; j < INV_SLOTS_PER_CATEGORY - 1 - i; j++) {
            current = *ids;
            if (current != 0) {
                nxt = *(ids + 1);
                if ((nxt != 0) && (g_Armors[current].power < g_Armors[nxt].power)) {
                    Menu_SwapBytes(ids, ids + 1);
                    Menu_SwapBytes(qtys, qtys + 1);
                }
            }
            ids++;
            qtys++;
        }
    }
}

/* Bubble-sorts the group's id row by rank; the mirror row swaps in step. */
/* func_801D4FCC */
MATCH void Menu_ItemSortAccessoriesByIcon(void) {
    u8* ids;
    u8* mirror;
    u8  i;
    u8  j;
    u32 group;

    Menu_ItemSortPack();
    group = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group;
    for (i = 0; i < INV_SLOTS_PER_CATEGORY - 1; i++) {
        ids    = g_ItemCategoryIds[group];
        mirror = g_ItemCategoryCounts[group];
        for (j = 0; j < INV_SLOTS_PER_CATEGORY - 1 - i; ids++, mirror++, j++) {
            if (ids[0] != 0 && ids[1] != 0) {
                if ((u8)Item_GetIcon(group, ids[0]) > (u8)Item_GetIcon(group, ids[1])) {
                    Menu_SwapBytes(ids, ids + 1);
                    Menu_SwapBytes(mirror, mirror + 1);
                }
            }
        }
    }
}

/* Bubble-sorts the panel group's entries so items usable by the acting party member come first. */
/* func_801D5114 */
MATCH void Menu_ItemSortEquippableFirst(void) {
    u8  type;
    u8  mask;
    u8  i;
    u8  j;
    u8* left;
    u8* right;

    Menu_ItemSortPack();
    type = g_StartItemPanel.group;
    mask = 1 << g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_PartyCursor]];
    for (i = 0; i < INV_SLOTS_PER_CATEGORY - 1; i++) {
        left  = g_ItemCategoryIds[type];
        right = g_ItemCategoryCounts[type];
        for (j = 0; j < INV_SLOTS_PER_CATEGORY - 1 - i; j++) {
            if (left[0] != 0 && left[1] != 0 && (mask & Item_GetEquipability(type, left[0])) == 0 &&
                (mask & Item_GetEquipability(type, left[1])) != 0) {
                Menu_SwapBytes(left, left + 1);
                Menu_SwapBytes(right, right + 1);
            }
            left++;
            right++;
        }
    }
}

/* func_801D528C */
MATCH static void Menu_ItemsClosePanels(void) {
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].active = 0;
    g_StartItemPanel.active                          = 0;
    g_UIPanelTasks[14].active                        = 0;
}

/* func_801D52AC */
MATCH void Menu_UpdateEquip(void) {
    SYS_DISPATCH_BYTE(g_MenuEquipSubStepHandlers, g_MenuStep.sub_step);
}

/* func_801D52E8 */
MATCH void Menu_EquipOpen(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_EquipOpenPanels();
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    g_StartEquipCommandCursor = 0;
    g_MenuSelectValue         = 5;
    g_MenuPhaseSubStep += 1;
}

/* func_801D5348 */
MATCH void Menu_EquipOpenWait(void) {
    u8* timer;
    u8  count;

    ETC_TICK_SCENE_TIMER();
}

/* func_801D53AC */
MATCH void Menu_EquipChooseCommand(void) {
    s32 pressed;
    u8  old;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id =
        g_StartEquipCommandMessages[(s8)g_StartEquipCommandCursor];
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx =
        (u16)g_UIPanelTasks[MENU_START_PANEL_COMMANDS].pos.vx + (s8)g_StartEquipCommandCursor * 0x30;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy = (u16)g_UIPanelTasks[MENU_START_PANEL_COMMANDS].pos.vy + 4;
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].flags   = 1;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.selected = GAME_NONE;
    pressed = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLright | PADLleft));
    old     = g_StartEquipCommandCursor;
    if (pressed & PADLleft) {
        g_StartEquipCommandCursor = old - 1;
        if ((s8)(old - 1) < 0) {
            g_StartEquipCommandCursor = 3;
        }
    }
    if (pressed & PADLright) {
        g_StartEquipCommandCursor += 1;
        if ((s8)g_StartEquipCommandCursor >= 4) {
            g_StartEquipCommandCursor = 0;
        }
    }
    if ((s8)old != (s8)g_StartEquipCommandCursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active                = 0;
        g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.selected = g_StartEquipCommandCursor;
        g_MenuStep.sub_step++;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        u8* step;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        step                                               = &g_MenuStep.sub_step;
        g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].state = 1;
        g_UIPanelTasks[MENU_START_PANEL_COMMANDS].state    = 1;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].state       = 1;
        g_UIPanelTasks[19].active                          = 0;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active     = 0;
        g_MenuSelectValue                                  = 0;
        *step += 5;
    }
}

/* Moves the start menu's party-member cursor and opens the chosen command for that member. */
/* func_801D55B0 */
MATCH void Menu_StartChooseMember(void) {
    MenuPanelTask* task;
    u8*            sel;
    MenuPanelTask* frame;
    s32            pressed;
    u8             count;
    u8             old;
    u8             i;

    task = &g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME];
    Menu_DrawClutStrip(g_SaveData.window_clut);
    task->active                                         = 1;
    sel                                                  = &g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].pos.vx = g_UIPanelTasks[4].pos.vx;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].pos.vy = *sel * 0x36 + 0x3E;
    pressed                                              = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    task                                                 = &g_UIPanelTasks[MENU_START_PANEL_ITEMS];
    old                                                  = *sel;
    count                                                = Party_CountOrder(PARTY_ORDER_FIELD);
    if (pressed & PADLup) {
        *sel -= 1;
        if ((s8)*sel < 0) {
            *sel = count - 1;
        }
    } else if (pressed & PADLdown) {
        *sel += 1;
        if (*sel > count - 1) {
            *sel = 0;
        }
    }
    if ((s8)old != task->v.items.cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if ((s8)g_StartEquipCommandCursor == 1) {
        Menu_PreviewStrongestEquipment(task->v.items.cursor);
    }
    if ((s8)g_StartEquipCommandCursor == 2) {
        Menu_PreviewLightestEquipment(task->v.items.cursor);
    }
    UI_MessageSetVariable(
        0, 5,
        g_SaveData
            .characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD]
                                                         [g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor]]]
            .name);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id =
        g_StartEquipTargetMessages[(s8)g_StartEquipCommandCursor];
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].flags = (u8)g_StartEquipCommandPanelFlags[(s8)g_StartEquipCommandCursor];
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        if (LOB(g_StartEquipCommandCursor) == 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            for (i = 0; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
                g_UIPanelTasks[i + 4].state = 7;
            }
            frame                                                = &g_StartPanels[8];
            frame->active                                        = 0;
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = ITEM_CATEGORY_ITEM;
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].state         = 3;
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first = 0xFF;
            g_UIPanelTasks[14].panel                             = 6;
            g_UIPanelTasks[14].mode                              = 0x12;
            g_UIPanelTasks[14].state                             = 4;
            frame -= 5;
            frame->active                     = 1;
            g_UIPanelTasks[14].pos.vx         = SCREEN_WIDTH;
            g_UIPanelTasks[14].pos.vy         = 62;
            g_UIPanelTasks[14].v.equip.cursor = 0xFF;
            g_UIPanelTasks[14].v.equip.member = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor;
            g_UIPanelTasks[14].v.equip.first =
                s_SkillOrderGroups[g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor][0];
            g_UIPanelTasks[14].v.equip.category = ITEM_CATEGORY_ITEM;
            g_UIPanelTasks[14].flags            = 0;
            g_UIPanelTasks[14].v.equip.slot     = 0;
            g_UIPanelTasks[14].u.addr.cells[0]  = 0;
            g_PartyCursor                       = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor;
            g_MenuSelectValue                   = 5;
            g_MenuPhaseSubStep++;
        } else if (LOB(g_StartEquipCommandCursor) == 3) {
            g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].v.frame.color = 0;
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group        = ITEM_CATEGORY_WEAPON;
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.first        = 0xFF;
            g_MenuStep.sub_step += 5;
        } else {
            Menu_EquipApplyPreview();
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].active = 0;
        g_MenuSelectValue                                    = 0;
        D_80148663                                           = g_PartyCursor;
        g_MenuPhaseSubStep -= 1;
    }
}

/* func_801D59C4 */
MATCH void Menu_EquipWaitSlide(void) {
    u8* timer;
    u8  count;

    ETC_TICK_SCENE_TIMER();
}

/* func_801D5A28 */
MATCH void Menu_EquipChooseSlot(void) {
    s32            buttons;
    u8             count;
    u8             group_index;
    u8             i;
    u8*            choice;
    Character*     record;
    MenuPanelTask* task;
    u8*            group;

    task  = &g_UIPanelTasks[MENU_START_PANEL_CURSOR];
    group = &g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group;
    Menu_DrawClutStrip(g_SaveData.window_clut);
    task->active        = 1;
    task->pos.vx        = g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vx + 6;
    task->pos.vy        = (u16)(g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vy + (*group * 0xD + 0x57));
    buttons             = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    task                = &g_UIPanelTasks[MENU_START_PANEL_ITEMS];
    task->flags         = 1;
    task->v.items.first = 0xFF;
    if (buttons & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        *group += 1;
        if (*group >= EQUIP_SLOT_COUNT) {
            *group = 0;
        }
    } else if (buttons & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        *group -= 1;
        if ((s8)*group < 0) {
            *group = 5;
        }
    }
    count = Party_CountOrder(PARTY_ORDER_FIELD);
    if (buttons & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        task->v.items.cursor -= 1;
        if ((s8)task->v.items.cursor < 0) {
            task->v.items.cursor = count - 1;
        }
    } else if (buttons & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        task->v.items.cursor += 1;
        if ((s8)count - 1 < task->v.items.cursor) {
            task->v.items.cursor = 0;
        }
    }
    g_UIPanelTasks[14].v.equip.slot   = task->v.items.group;
    g_UIPanelTasks[14].v.equip.member = task->v.items.cursor;
    g_UIPanelTasks[14].v.equip.first =
        s_SkillOrderGroups[g_UIPanelTasks[13].v.items.cursor][g_UIPanelTasks[13].v.items.group];
    record = &g_SaveData.characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][task->v.items.cursor]]];
    switch (task->v.items.group) {
        case EQUIP_SLOT_WEAPON:
        default:
            group_index = ITEM_CATEGORY_WEAPON;
            choice      = &record->equip.weapon;
            break;
        case EQUIP_SLOT_SHIELD:
            group_index = ITEM_CATEGORY_ARMOR;
            choice      = &record->equip.shield;
            break;
        case EQUIP_SLOT_HELMET:
            group_index = ITEM_CATEGORY_ARMOR;
            choice      = &record->equip.helmet;
            break;
        case EQUIP_SLOT_ARMOR:
            group_index = ITEM_CATEGORY_ARMOR;
            choice      = &record->equip.armor;
            break;
        case EQUIP_SLOT_ACCESSORY_1:
            group_index = ITEM_CATEGORY_ACCESSORY;
            choice      = &record->equip.accessories[0];
            break;
        case EQUIP_SLOT_ACCESSORY_2:
            group_index = ITEM_CATEGORY_ACCESSORY;
            choice      = &record->equip.accessories[1];
            break;
    }
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = Item_GetDescription(group_index, *choice);
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        u8* step;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_UIPanelTasks[14].v.equip.cursor =
            s_SkillOrderTypes[g_UIPanelTasks[13].v.items.cursor][g_UIPanelTasks[13].v.items.group];
        step                             = &g_MenuPhaseSubStep;
        g_UIPanelTasks[13].v.items.first = g_UIPanelTasks[13].v.items.group;
        (*step)++;
        return;
    }
    if (g_PadStates[0].pressed & PADRleft) {
        if (task->v.items.group != ITEM_CATEGORY_ITEM && *choice != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            Item_Add(group_index, *choice, 1, 0);
            *choice = 0;
            Char_RebuildStats(record);HOOK_ONLINE_FIELD_MUTATION();
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        }
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        g_UIPanelTasks[14].state = 3;
        /* Byte constraint: the three stores below use the absolute cells. */
        task                     = &g_UIPanelTasks[MENU_START_PANEL_ITEMS];
        task->state              = 4;
        task->v.items.first      = 0xFF;
        task->v.items.group      = ITEM_CATEGORY_EMPTY;
        i                        = 0;
        while (i < Party_CountOrder(PARTY_ORDER_FIELD)) {
            g_UIPanelTasks[i + 4].state = 8;
            i++;
        }
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 0;
        g_MenuSelectValue                              = 0;
        g_MenuPhaseSubStep -= 2;
    }
}

/* Runs the skill-order type list: scrolls panel 14 by the pad, stores the pick in the order tables, and confirms or cancels. */
/* func_801D5E90 */
MATCH void Menu_EquipChooseGear(void) {
    MenuPanelTask* panel;
    MenuPanelTask* frame;
    s32            buttons;
    u16            pad;
    u8             old;
    u8             first_row;
    u8             last_row;
    u8             next;
    u8             clut;
    clut  = g_SaveData.window_clut;
    panel = &g_UIPanelTasks[14];
    Menu_DrawClutStrip(clut);
    frame            = panel + 7;
    frame->active    = 1;
    g_UICursorPanelX = g_UIPanelTasks[14].pos.vx + 7;
    g_UICursorPanelY = g_UIPanelTasks[14].pos.vy +
                       ((g_UIPanelTasks[14].v.equip.cursor - g_UIPanelTasks[14].v.equip.first) * 13 + 0x1A);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id =
        Item_GetDescription(g_UIPanelTasks[14].v.equip.category, g_UIPanelTasks[14].flags);
    panel = frame;
    panel -= 7;
    buttons = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    Menu_EquipLoadPreview();
    old = g_StartEquipListCursor;
    if (buttons & PADLup) {
        if (old != 0) {
            g_StartEquipListCursor = old - 1;
        }
        if (g_StartEquipListCursor < g_StartEquipListFirst) {
            g_UIPanelTasks[14].u.addr.cells[0] = 240;
        }
    } else if (buttons & PADLdown) {
        if (old < 127) {
            g_StartEquipListCursor = old + 1;
        }
        if (g_StartEquipListCursor >= g_StartEquipListFirst + 9) {
            g_UIPanelTasks[14].u.addr.cells[0] = 16;
        }
    } else if (buttons & PADL1) {
        first_row = g_StartEquipListFirst;
        if (first_row == 0) {
            g_StartEquipListCursor = 0;
        } else if (first_row < 9) {
            g_StartEquipListCursor = old - first_row;
            g_StartEquipListFirst  = 0;
        } else {
            g_StartEquipListCursor = old - 9;
            g_StartEquipListFirst  = first_row - 9;
        }
    } else if (buttons & PADR1) {
        last_row = g_StartEquipListFirst;
        if (last_row == 119) {
            g_StartEquipListCursor = 127;
        } else if (old >= 111) {
            next                   = old + 119;
            g_StartEquipListCursor = next - last_row;
            g_StartEquipListFirst  = 119;
        } else {
            g_StartEquipListCursor = old + 9;
            g_StartEquipListFirst  = last_row + 9;
        }
    }
    if (g_UIPanelTasks[13].v.items.group < 4) {
        s_SkillOrderGroups[g_UIPanelTasks[13].v.items.cursor][g_UIPanelTasks[13].v.items.group] = g_StartEquipListFirst;
        s_SkillOrderTypes[g_UIPanelTasks[13].v.items.cursor][g_UIPanelTasks[13].v.items.group] = g_StartEquipListCursor;
    } else {
        s_SkillOrderGroups[g_UIPanelTasks[13].v.items.cursor][4] =
            s_SkillOrderGroups[g_UIPanelTasks[13].v.items.cursor][5] = g_StartEquipListFirst;
        s_SkillOrderTypes[g_UIPanelTasks[13].v.items.cursor][4] =
            s_SkillOrderTypes[g_UIPanelTasks[13].v.items.cursor][5] = g_StartEquipListCursor;
    }
    if (old != (*panel).v.equip.cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if ((s16)(*panel).u.addr.cells[0] == 0) {
        pad = g_PadStates[0].pressed;
        if (pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
            if ((*panel).flags != 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
                Menu_EquipApplyPreview();
                g_UIPanelTasks[14].v.equip.cursor = GAME_NONE;
                g_MenuStep.sub_step -= 1;
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            }
        } else if (pad & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            g_UIPanelTasks[14].v.equip.cursor                    = GAME_NONE;
            g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].active = 0;
            g_MenuStep.sub_step -= 1;
        }
    }
}

/* func_801D62AC */
MATCH void Menu_EquipClose(void) {
    s32 i;
    s32 off;
    s32 cell_value;
    u8* cell;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    cell       = &g_MenuSelectValue;
    cell_value = *cell + 1;
    *cell      = cell_value;
    if ((cell_value & BYTE_MASK) == 4) {
        Menu_EquipClosePanels();
        i   = 0;
        off = 4 * sizeof(MenuPanelTask);
        while (i < (Party_CountOrder(PARTY_ORDER_FIELD) & BYTE_MASK)) {
            i++;
            cell_value                             = off;
            (&g_UIPanelTasks[0].state)[cell_value] = 4;
            off += sizeof(MenuPanelTask);
        }
        Menu_StartReturnToMain(0);
        D_80148663 = g_PartyCursor;
    }
}

/* func_801D639C */
MATCH void Menu_EquipCycleSlot(void) {
    s32 input;
    s32 slot_flag;
    s32 group_index;
    s32 one;
    u8* choice;
    u8* record;
    u8  next_slot;
    u8  prev_slot;

    choice = &g_SaveData.window_clut;
    Menu_DrawClutStrip(*choice);
    choice += 0x15;
    record =
        (g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor]] *
         PARTY_RECORD_STRIDE) +
        choice;
    switch (g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group) {
        case EQUIP_SLOT_WEAPON:
        default:
            group_index = ITEM_CATEGORY_WEAPON;
            choice      = record + 0xE;
            break;
        case EQUIP_SLOT_SHIELD:
            group_index = ITEM_CATEGORY_ARMOR;
            choice      = record + 0xF;
            break;
        case EQUIP_SLOT_HELMET:
            group_index = ITEM_CATEGORY_ARMOR;
            choice      = record + 0x10;
            break;
        case EQUIP_SLOT_ARMOR:
            group_index = ITEM_CATEGORY_ARMOR;
            choice      = record + 0x11;
            break;
        case EQUIP_SLOT_ACCESSORY_1:
            group_index = ITEM_CATEGORY_ACCESSORY;
            choice      = record + 0x12;
            break;
        case EQUIP_SLOT_ACCESSORY_2:
            group_index = ITEM_CATEGORY_ACCESSORY;
            choice      = record + 0x13;
            break;
    }
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = Item_GetDescription(group_index, *choice);
    one                                                       = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active            = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx            = (u16)g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vx + 6;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy =
        (u16)(g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vy +
              (g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group * 0xD + 0x57));
    input = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        next_slot                                            = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group + 1;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = next_slot;
        if ((u32)(next_slot & BYTE_MASK) >= 6U) {
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = ITEM_CATEGORY_WEAPON;
        }
    } else if (input & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        prev_slot                                            = g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group - 1;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = prev_slot;
        if (!(prev_slot & BYTE_MASK)) {
            g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group = 5;
        }
    }
    slot_flag = Menu_EquipClearSelectedSlot() & BYTE_MASK;
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (slot_flag != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            Item_Add(group_index, *choice, 1, 0);
            *choice = 0;
            Char_RebuildStats((Character*)record);
            Menu_EquipApplyPreview();
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].v.frame.color = 1;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active              = 0;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group        = ITEM_CATEGORY_EMPTY;
        g_MenuSelectValue                                           = 0;
        g_MenuPhaseSubStep -= 5;
    }
}

/* func_801D6668 */
MATCH static void Menu_SwapItemBytes(u8* first, u8* second) {
    Menu_SwapEntries(first, second);
}

/* func_801D667C */
MATCH static void Menu_EquipOpenPanels(void) {
    MenuPanelTask* panel;

    panel = &g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION];
    Menu_StartInitDescriptionPanel(panel);
    panel++;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].pos.vx       = 20;
    g_StartDescriptionPanelY                                  = -0x14;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0;
    panel->panel                                              = 6;
    panel->mode                                               = MENU_START_MODE_COMMANDS;
    panel->state                                              = 2;
    panel->active                                             = 1;
    panel++;
    g_StartCommandPanelY   = -0x14;
    g_StartCommandPanelX   = 0x40;
    g_StartCommandRow      = 1;
    g_StartCommandSelected = 0xFF;
    panel->panel           = 6;
    panel->mode            = MENU_START_MODE_EQUIP_COMPARE;
    panel->state           = 2;
    panel->active          = 1;
    panel += 6;
    g_StartItemPanel.pos.vx       = SCREEN_WIDTH;
    g_StartItemPanel.pos.vy       = 62;
    g_StartEquipCompareItems      = g_EquipPreview;
    panel->mode                   = MENU_START_MODE_CURSOR_FRAME;
    g_StartItemPanel.group_cursor = 0;
    g_StartItemPanel.group        = 0xFF;
    g_StartItemPanel.group_first  = 0xFF;
    g_StartItemPanel.drawn_cursor = 1;
    panel->panel                  = 6;
    panel->active                 = 0;
    panel->v.frame.size           = 1;
    panel->v.frame.color          = 1;
    g_UICursorPanelId             = 6;
    g_UICursorPanelMode           = 0xE;
    g_UICursorPanelState          = 0;
    panel += 2;
    panel->active = 0;
}

/* func_801D67D8 */
MATCH static void Menu_PreviewStrongestEquipment(u8 character) {
    Character* record;
    u8*        slots[EQUIP_SLOT_ARMOR + 1];
    Armor*     armor;
    u8         item;
    u16        power;
    u16        best;
    u8         i;
    u8         j;

    character = g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][character]];
    record    = &g_SaveData.characters[character];

    slots[EQUIP_SLOT_WEAPON] = &record->equip.weapon;
    slots[EQUIP_SLOT_SHIELD] = &record->equip.shield;
    slots[EQUIP_SLOT_HELMET] = &record->equip.helmet;
    slots[EQUIP_SLOT_ARMOR]  = &record->equip.armor;

    g_EquipPreview[EQUIP_SLOT_WEAPON] = *slots[EQUIP_SLOT_WEAPON];
    best                              = g_Weapons[g_EquipPreview[EQUIP_SLOT_WEAPON]].power;
    for (i = 0; i < INV_SLOTS_PER_CATEGORY; i++) {
        item  = g_ItemCategoryIds[ITEM_CATEGORY_WEAPON][i];
        power = g_Weapons[item].power;
        if (((Item_GetEquipability(ITEM_CATEGORY_WEAPON, item) >> character) & 0x1) &&
            (best < power || (best == power && item < g_EquipPreview[EQUIP_SLOT_WEAPON]))) {
            g_EquipPreview[EQUIP_SLOT_WEAPON] = item;
            best                              = g_Weapons[item].power;
        }
    }

    for (i = EQUIP_SLOT_SHIELD; i <= EQUIP_SLOT_ARMOR; i++) {
        g_EquipPreview[i] = *slots[i];
        best              = g_Armors[g_EquipPreview[i]].power;
        for (j = 0; j < INV_SLOTS_PER_CATEGORY; j++) {
            item  = g_ItemCategoryIds[ITEM_CATEGORY_ARMOR][j];
            armor = &g_Armors[item];
            power = armor->power;
            if (armor->type == ITEM_TYPE_OF_SLOT(i) &&
                ((Item_GetEquipability(ITEM_CATEGORY_ARMOR, item) >> character) & 0x1) &&
                (best < power || (best == power && item < g_EquipPreview[i]))) {
                g_EquipPreview[i] = item;
                best              = g_Armors[item].power;
            }
        }
    }

    g_EquipPreview[EQUIP_SLOT_ACCESSORY_1] = record->equip.accessories[0];
    g_EquipPreview[EQUIP_SLOT_ACCESSORY_2] = record->equip.accessories[1];
}

/* Picks the lightest item of each equipment slot, breaking ties by the higher power and then the lower id. */
/* func_801D6AC4 */
MATCH static void Menu_PreviewLightestEquipment(u8 character) {
    Character* record;
    u8*        slots[EQUIP_SLOT_ARMOR + 1];
    Armor*     armor;
    u8         item;
    u8         weight;
    u16        power;
    u8         best_weight;
    u16        best;
    u8         i;
    u8         j;

    character = g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][character]];
    record    = &g_SaveData.characters[character];

    slots[EQUIP_SLOT_WEAPON] = &record->equip.weapon;
    slots[EQUIP_SLOT_SHIELD] = &record->equip.shield;
    slots[EQUIP_SLOT_HELMET] = &record->equip.helmet;
    slots[EQUIP_SLOT_ARMOR]  = &record->equip.armor;

    g_EquipPreview[EQUIP_SLOT_WEAPON] = *slots[EQUIP_SLOT_WEAPON];
    best                              = g_Weapons[g_EquipPreview[EQUIP_SLOT_WEAPON]].power;
    best_weight                       = g_Weapons[g_EquipPreview[EQUIP_SLOT_WEAPON]].weight;
    for (i = 0; i < INV_SLOTS_PER_CATEGORY; i++) {
        item   = D_801C8940[i];
        power  = g_Weapons[item].power;
        weight = g_Weapons[item].weight;
        if (((Item_GetEquipability(ITEM_CATEGORY_WEAPON, item) >> character) & 0x1) &&
            (g_EquipPreview[EQUIP_SLOT_WEAPON] == 0 || best_weight > weight ||
             (best_weight == weight &&
              (best < power || (best == power && item < g_EquipPreview[EQUIP_SLOT_WEAPON]))))) {
            g_EquipPreview[EQUIP_SLOT_WEAPON] = item;
            best                              = g_Weapons[item].power;
            best_weight                       = g_Weapons[item].weight;
        }
    }

    for (i = EQUIP_SLOT_SHIELD; i <= EQUIP_SLOT_ARMOR; i++) {
        g_EquipPreview[i] = *slots[i];
        best              = g_Armors[g_EquipPreview[i]].power;
        best_weight       = g_Armors[g_EquipPreview[i]].weight;
        for (j = 0; j < INV_SLOTS_PER_CATEGORY; j++) {
            item   = D_801C8944[j];
            armor  = &g_Armors[item];
            power  = armor->power;
            weight = armor->weight;
            if (armor->type - ITEM_TYPE_SHIELD == i - EQUIP_SLOT_SHIELD &&
                ((Item_GetEquipability(ITEM_CATEGORY_ARMOR, item) >> character) & 0x1) &&
                (g_EquipPreview[i] == 0 || best_weight > weight ||
                 (best_weight == weight &&
                  (best < power || (best == power && item < g_EquipPreview[EQUIP_SLOT_WEAPON]))))) {
                g_EquipPreview[i] = item;
                /* Retail reloads the weight into the power value here. */
                best              = g_Armors[item].weight;
                best_weight       = g_Armors[item].weight;
            }
        }
    }

    g_EquipPreview[EQUIP_SLOT_ACCESSORY_1] = record->equip.accessories[0];
    g_EquipPreview[EQUIP_SLOT_ACCESSORY_2] = record->equip.accessories[1];
}

/* func_801D6E6C */
MATCH static void Menu_EquipApplyPreview(void) {
    u8*        ptrs[EQUIP_SLOT_COUNT];
    Character* record;
    s32        i;
    u8         want;

    i = 0;
    record =
        &g_SaveData
             .characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD]
                                                          [g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor]]];
    ptrs[0] = &record->equip.weapon;
    ptrs[1] = &record->equip.shield;
    ptrs[2] = &record->equip.helmet;
    ptrs[3] = &record->equip.armor;
    ptrs[4] = &record->equip.accessories[0];
    ptrs[5] = &record->equip.accessories[1];
    do {
        want = g_EquipPreview[i & BYTE_MASK];
        if (want != 0) {
            if (want != *ptrs[i & BYTE_MASK]) {
                Item_Remove(s_EquipSlotCategories[i & BYTE_MASK], want, 1, 0);
                Item_Add(s_EquipSlotCategories[i & BYTE_MASK], *ptrs[i & BYTE_MASK], 1, 0);
                *ptrs[i & BYTE_MASK] = g_EquipPreview[i & BYTE_MASK];
            }
        }
        i++;
    } while ((u8)i < 6);
    Char_RebuildStats(record);HOOK_ONLINE_FIELD_MUTATION();
}

/* func_801D6FBC */
MATCH static void Menu_EquipLoadPreview(void) {
    s32 record;
    s32 record_index;
    u8  index;
    s32 bit_index;

    index = g_UIPanelTasks[14].flags;
    bit_index =
        g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor]];
    if (((s32)(Item_GetEquipability(g_UIPanelTasks[14].v.equip.category, index) & BYTE_MASK) >> bit_index) & 0x1) {
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].flags = 0;
        record_index                                 = bit_index & BYTE_MASK;
    } else {
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].flags = 1;
        record_index                                 = bit_index & BYTE_MASK;
    }
    record = record_index;
    Menu_EquipCopyPreview(record);
    g_EquipPreview[g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.group] = index;
}

/* func_801D70EC */
MATCH static bool Menu_EquipClearSelectedSlot(void) {
    s32 record;

    record =
        g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIPanelTasks[MENU_START_PANEL_ITEMS].v.items.cursor]];
    Menu_EquipCopyPreview(record);
    if (g_EquipPreview[g_UIPanelTasks[13].v.items.group] != 0) {
        g_EquipPreview[g_UIPanelTasks[13].v.items.group] = 0;
        g_UIPanelTasks[MENU_START_PANEL_ITEMS].flags     = 0;
        return 1;
    }
    g_UIPanelTasks[MENU_START_PANEL_ITEMS].flags = 1;
    return 0;
}

/* func_801D71EC */
MATCH static void Menu_EquipClosePanels(void) {
    g_StartItemPanel.active   = 0;
    g_UIPanelTasks[14].active = 0;
}

/* func_801D7204 */
MATCH void Menu_UpdateSkills(void) {
    SYS_DISPATCH_BYTE(g_MenuSkillsStepHandlers, g_MenuStep.sub_step);
}
