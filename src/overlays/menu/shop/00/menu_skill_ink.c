/* The skill ink steps and their sub steps. */
#include "shop_00.h"

static void Menu_SkillInkInitPanels(void);

/* func_801DF978 */
MATCH void Menu_UpdateSkillInk(void) {
    SYS_DISPATCH_BYTE(g_SkillInkSubStepHandlers, g_MenuStep.sub_step);
}

/* File-local declarations: D_801E6260 and Menu_SkillInkInitPanels are not shared with other targets yet, so they stay owned by this translation unit. */

/* func_801DF9B4 */
MATCH void Menu_SkillInkOpen(void) {
    u8* counter;
    u8  count;

    Menu_SkillInkInitPanels();
    counter                 = &g_MenuStep.sub_step;
    count                   = *counter;
    g_SkillInkCommandCursor = 0;
    *counter                = count + 1;
}

/* func_801DF9EC */
MATCH void Menu_SkillInkChooseCommand(void) {
    s32  input;
    s8   selected;
    u8   has_item;
    u16  item_count;
    u16* pressed;
    /* FAKE: reuse a1 for the panel number and member byte instead of a3. */
    FAKE_REG(u8, panel_value, "a1");

    selected                               = g_SkillInkCommandCursor;
    g_UIPanelTasks[1].v.selection.selected = 0xFF;
    g_UIPanelTasks[0].u.addr.cells[0]      = selected + 0x73;
    if (g_UIPanelTasks[1].state == 0) {
        g_UIPanelTasks[21].active = 1;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[1].pos.vx + selected * 0x30;
        g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[1].pos.vy + 4;
    } else {
        g_UIPanelTasks[21].active = 0;
    }

    pressed = &g_PadStates[0].pressed;
    input   = INPUT_GetRepeatedButtons(*pressed & (PADLleft | PADLright));
    if (input & (PADLleft | PADLright)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_SkillInkCommandCursor ^= 1;
    }
    if (*pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*(s8*)&g_SkillInkCommandCursor != 0) {
            has_item = Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN);
            if (has_item == 0) {
                item_count = Item_Count(ITEM_CATEGORY_ITEM, ITEM_SKILL_INK, 0);
                if (item_count == 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                    return;
                }
            }
            has_item = Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN);
            if (has_item == 0) {
                g_MenuPhaseSubStep++;
                g_MenuYesNoCursor = 1;
            } else {
                /* FAKE: hold the confirm sound argument in a0 during panel setup. */
                FAKE_REG(u32, confirm_sound, "a0");

                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                confirm_sound = EMI_SE_ID(SND_BANK_COMMON, 3);
                /* FAKE: load the sound argument before the panel number. */
                FAKE_BARRIER();
                g_SkillInkMemberIndex             = 0;
                g_UIPanelTasks[2].mode            = 13;
                g_UIPanelTasks[2].state           = 2;
                panel_value                       = 7;
                g_UIPanelTasks[2].active          = 1;
                g_UIPanelTasks[2].pos.vx          = -150;
                g_UIPanelTasks[3].state           = 2;
                g_UIPanelTasks[2].pos.vy          = 116;
                g_UIPanelTasks[3].active          = 1;
                g_UIPanelTasks[3].v.skills.cursor = 0;
                g_UIPanelTasks[2].panel           = panel_value;
                g_UIPanelTasks[3].mode            = 12;
                g_UIPanelTasks[3].v.skills.mark   = 0xFF;
                g_UIPanelTasks[3].panel           = panel_value;
                panel_value                       = g_SkillInkMemberIds[0];
                g_UIPanelTasks[2].v.skills.member = panel_value;
                g_UIPanelTasks[3].flags           = 0;
                g_UIPanelTasks[3].v.skills.member = panel_value;
                g_UIPanelTasks[3].pos.vx          = 320;
                g_UIPanelTasks[3].pos.vy          = 62;
                g_MenuPhaseState                  = 1;
                g_MenuStep.sub_step++;
                SND_SEPlay(confirm_sound);
                g_UIPanelTasks[1].v.selection.selected = g_SkillInkCommandCursor;
                g_MenuSelectValue                      = 5;
                return;
            }
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            g_UIPanelTasks[4].panel           = 7;
            g_UIPanelTasks[4].mode            = 11;
            g_BattleMessageState              = 3;
            g_UIPanelTasks[4].active          = 1;
            g_UIPanelTasks[4].v.skills.mark   = 0xFF;
            g_UIPanelTasks[4].v.skills.member = 0;
            g_UIPanelTasks[4].v.skills.cursor = 0;
            g_UIPanelTasks[4].flags           = 0;
            g_UIPanelTasks[4].pos.vx          = -170;
            g_UIPanelTasks[4].pos.vy          = 62;
            g_MenuStep.sub_step += 2;
        }
        g_UIPanelTasks[1].v.selection.selected = g_SkillInkCommandCursor;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_MenuSelectValue = 5;
        g_MenuPhaseState  = 0;
    } else if (*pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[0].state   = 1;
        g_UIPanelTasks[1].state   = 1;
        g_UIPanelTasks[21].active = 0;
        has_item                  = Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN);
        if (has_item == 0) {
            g_UIPanelTasks[6].state = 1;
        }
        g_MenuSelectValue  = 5;
        g_MenuPhaseSubStep = 4;
    }
}

/* func_801DFDB8 */
MATCH void Menu_UpdateSkillInkSub2(void) {
    SYS_DISPATCH_BYTE(g_SkillInkSub2StepHandlers, g_MenuStep.state);
}

/* func_801DFDF4 */
MATCH void Menu_SkillInkSub2Step0(void) {
    s8*  toggle;
    u16* pad;
    s32  side;
    u8   ff;
    u8   count;
    u8   tbl;
    u8   tbl2;
    /* FAKE: pin keeps the shared constant 2 in the retail v1 home. */
    FAKE_REG(u8, two, "v1");

    toggle                = &g_MenuYesNoCursor;
    pad                   = &g_PadStates[0].pressed;
    g_ShopHeaderMessageId = 0x36;
    g_UICursorPanelActive = 1;
    side                  = 1 - *toggle;
    g_UICursorPanelX      = g_MenuHeaderPanelX + (side << 5) + 0xDE;
    g_UICursorPanelY      = g_MenuHeaderPanelY + 5;
    if (*pad & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        *toggle ^= 1;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*toggle != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            g_SkillInkMemberIndex = 0;
            Item_Remove(ITEM_CATEGORY_ITEM, ITEM_SKILL_INK, 1, 0);
            two                     = 2;
            g_MenuCommandPanelId    = 7;
            g_MenuCommandPanelMode  = 0xD;
            g_MenuCommandPanelState = two;
            *g_UIPanelTailBytes     = 1;
            tbl                     = g_SkillInkMemberIds[g_SkillInkMemberIndex];
            g_ShopSkillPanelState   = two;
            /* FAKE: the block steers regalloc */
            do {
                count               = g_MenuPhaseState;
                g_MenuCommandPanelX = -0x96;
            } while (0);
            /* FAKE: the block steers regalloc */
            do {
                g_MenuCommandPanelY     = 0x74;
                g_ShopSkillPanelMode    = 0xC;
                ff                      = 0xFF;
                g_ShopSkillPanelId      = 7;
                g_ShopSkillPanelActive  = 1;
                g_MenuCommandPanelParam = tbl;
            } while (0);
            tbl2 = g_SkillInkMemberIds[g_SkillInkMemberIndex];
            /* FAKE: the block steers the tail block's scheduling. */
            do {
                count++;
                g_ShopSkillPanelMark   = ff;
                g_ShopSkillPanelX      = SCREEN_WIDTH;
                g_ShopSkillPanelCursor = 0;
                g_ShopSkillPanelFlags  = 0;
                g_ShopSkillPanelY      = 0x3E;
                g_MenuPhaseState       = count;
                g_ShopSkillPanelMember = tbl2;
            } while (0);
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuPhaseSubStep -= 1;
        return;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuPhaseSubStep -= 1;
    }
}

/* func_801E0028 */
MATCH void Menu_SkillInkSub2Step1(void) {
    volatile u8* p;
    u8           val;

    SHOP_TICK_COUNTDOWN_AND_STEP();
}

/* func_801E006C */
MATCH void Menu_SkillInkSub2Step2(void) {
    s32 input;
    /* FAKE: pin keeps the shared 0xFF constant in a0, so its load schedules before the other constants. */
    FAKE_REG(s32, ff, "a0");

    UI_MessageSetVariable(0, 5, g_SaveData.characters[g_SkillInkMemberIds[g_SkillInkMemberIndex]].name);
    g_ShopHeaderMessageId = 0x75;
    if (g_UIPanelTasks[3].state == 0) {
        g_UIPanelTasks[21].active = 1;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[3].pos.vx;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[21].pos.vx + 0x2A;
        g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[3].pos.vy + 7;
    } else {
        g_UIPanelTasks[21].active = 0;
    }
    input = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (input & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[3].flags = 0x32;
        g_SkillInkMemberIndex   = g_SkillInkMemberIndex - 1;
        if (((s8)g_SkillInkMemberIndex) < 0) {
            g_SkillInkMemberIndex = g_SkillInkMemberCount - 1;
        }
    } else if (input & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[3].flags = 0x31;
        g_SkillInkMemberIndex += 1;
        if ((g_SkillInkMemberIndex) > (g_SkillInkMemberCount - 1)) {
            g_SkillInkMemberIndex = 0;
        }
    }
    g_UIPanelTasks[2].v.skills.member = g_SkillInkMemberIds[g_SkillInkMemberIndex];
    g_UIPanelTasks[3].v.skills.member = g_SkillInkMemberIds[g_SkillInkMemberIndex];
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        input                             = 1;
        g_UIPanelTasks[3].state           = 3;
        g_UIPanelTasks[4].panel           = 7;
        g_UIPanelTasks[4].mode            = 0xB;
        g_BattleMessageState              = 2;
        ff                                = 0xFF;
        g_UIPanelTasks[3].v.skills.mark   = ff;
        g_UIPanelTasks[4].v.skills.mark   = ff;
        g_UIPanelTasks[2].state           = input;
        g_UIPanelTasks[4].active          = input;
        g_UIPanelTasks[4].v.skills.member = 0;
        g_UIPanelTasks[4].v.skills.cursor = 0;
        g_UIPanelTasks[4].pos.vx          = SCREEN_WIDTH;
        g_UIPanelTasks[4].pos.vy          = 0x3E;
        g_UIPanelTasks[4].flags           = 0;
        (*((s8*)(&g_MenuStep.state)))++;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[2].state = 1;
        g_UIPanelTasks[3].state = 1;
        (*((s8*)(&g_MenuStep.sub_step)))--;
    }
}

/* func_801E032C */
MATCH void Menu_SkillInkSub2Step3(void) {
    s32 input;
    s32 row;
    u8* cell;
    u8* entry;
    u8* cursor;
    u8* index;
    u8  previous;
    s8  next;

    entry                 = (u8*)&g_SaveData.characters[g_UIPanelTasks[3].v.skills.member] +
                            DECOMP_OFFSETOF(Character, abilities.skill) + g_UIPanelTasks[3].v.skills.cursor;
    g_ShopHeaderMessageId = g_Abilities[*entry].description;
    if (g_UIPanelTasks[3].state == 0) {
        g_UIPanelTasks[21].active = 1;
        g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[3].pos.vx + 7;
        row                       = g_UIPanelTasks[3].v.skills.cursor * 0xD + 0x1A;
        g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[3].pos.vy + row;
    } else {
        g_UIPanelTasks[21].active = 0;
    }
    input    = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    cursor   = &g_UIPanelTasks[3].v.skills.cursor;
    previous = *cursor;
    if (input & PADLup) {
        next    = previous - 1;
        *cursor = next;
        if (next < 0) {
            *cursor = 0;
        }
    } else if (input & PADLdown) {
        next    = previous + 1;
        *cursor = next;
        if ((u8)next >= 0xA) {
            *cursor = 9;
        }
    }
    index = &g_UIPanelTasks[3].v.skills.cursor;
    if (previous != *index) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    g_UIPanelTasks[3].v.skills.mark = GAME_NONE;
    cell                            = (u8*)&g_SaveData.characters[g_UIPanelTasks[3].v.skills.member] +
                                      DECOMP_OFFSETOF(Character, abilities.skill) + *index;
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        u8* step;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_UIPanelTasks[3].v.skills.mark = *index;
        step                            = &g_MenuPhaseState;
        (*step)++;
        return;
    }
    if (g_PadStates[0].pressed & PADRleft) {
        if (*cell != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            Char_AbilityAdd(*cell, 0, 1, 0);
            *cell = 0;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        u8* step;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[2].state         = 2;
        g_UIPanelTasks[3].state         = 4;
        g_UIPanelTasks[3].v.skills.mark = GAME_NONE;
        g_BattleMessageState            = 1;
        step                            = &g_MenuPhaseState;
        (*step)--;
    }
}

/* func_801E05E0 */
MATCH void Menu_SkillInkSub2Step4(void) {
    s32 pad;
    s32 cursor_y;
    u16 cue;
    u32 scroll;
    u32 scroll_hi;
    u8* item_ptr;
    u8* cursor_ptr;
    u8  slot;
    u8  swapped;
    u8  new_scroll;
    u8  old;

    g_ShopHeaderMessageId = *(s16*)&g_Abilities[g_SaveData.ability_stock[g_ShopSkillListCursor]].description;
    g_UICursorPanelActive = 1;
    g_UICursorPanelX      = g_MenuListPanelX + 7;
    cursor_y              = ((g_ShopSkillListCursor - g_ShopSkillListFirst) * 0xD) + 0x1A;
    g_UICursorPanelY      = cursor_y + g_MenuListPanelY;
    pad                   = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown | PADL1 | PADR1));
    old                   = g_ShopSkillListCursor;
/* Steps cursor and page-scroll state for the 128-entry Skill Ink note list. */
#define MENU_SKILL_INK_LIST_SCROLL()                                    \
    if (pad & PADLup) {                                                 \
        if (old != 0) {                                                 \
            g_ShopSkillListCursor -= 1;                                 \
        }                                                               \
        if ((u8)g_ShopSkillListCursor < (u8)g_ShopSkillListFirst) {     \
            g_ShopSkillListScroll = 0xF0;                               \
        }                                                               \
    } else if (pad & PADLdown) {                                        \
        if (old < 0x7FU) {                                              \
            g_ShopSkillListCursor += 1;                                 \
        }                                                               \
        if ((s32)g_ShopSkillListCursor >= (g_ShopSkillListFirst + 9)) { \
            g_ShopSkillListScroll = 0x10;                               \
        }                                                               \
    } else if (pad & PADL1) {                                           \
        scroll = g_ShopSkillListFirst & BYTE_MASK;                      \
        if (scroll == 0) {                                              \
            g_ShopSkillListCursor = 0;                                  \
        } else if (scroll < 9U) {                                       \
            g_ShopSkillListCursor -= g_ShopSkillListFirst;              \
            g_ShopSkillListFirst = 0;                                   \
        } else {                                                        \
            g_ShopSkillListCursor -= 9;                                 \
            new_scroll = g_ShopSkillListFirst - 9;                      \
            goto next_step;                                             \
        }                                                               \
    } else if (pad & PADR1) {                                           \
        scroll_hi = g_ShopSkillListFirst & BYTE_MASK;                   \
        if (scroll_hi == 0x77) {                                        \
            g_ShopSkillListCursor = 0x7F;                               \
        } else {                                                        \
            if (scroll_hi >= 0x6FU) {                                   \
                scroll                = g_ShopSkillListCursor + 0x77;   \
                g_ShopSkillListCursor = scroll - g_ShopSkillListFirst;  \
                new_scroll            = 0x77;                           \
            } else {                                                    \
                g_ShopSkillListCursor += 9;                             \
                new_scroll = g_ShopSkillListFirst + 9;                  \
            }                                                           \
        next_step:                                                      \
            g_ShopSkillListFirst = new_scroll;                          \
        }                                                               \
    }

    MENU_SKILL_INK_LIST_SCROLL();
    cursor_ptr = &g_ShopSkillListCursor;
    if (old != *cursor_ptr) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_ShopSkillListScroll == 0) {
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
            item_ptr = (u8*)&g_SaveData.characters[g_ShopSkillPanelMember] +
                       DECOMP_OFFSETOF(Character, abilities.skill) + g_ShopSkillPanelCursor;
            slot     = g_SaveData.ability_stock[*cursor_ptr];
            if ((slot != 0) || (*item_ptr != 0)) {
                swapped                               = *item_ptr;
                *item_ptr                             = slot;
                g_SaveData.ability_stock[*cursor_ptr] = swapped;
                cue                                   = 0x103;
                goto after_check;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        cue = 0x106;
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        after_check:
            SND_SEPlay(cue);
            g_MenuStep.state -= 1;
        }
    }
}

/* func_801E092C */
MATCH void Menu_UpdateSkillInkSub3(void) {
    SYS_DISPATCH_BYTE(g_SkillInkSub3StepHandlers, g_MenuStep.state);
}

/* func_801E0968 */
MATCH void Menu_SkillInkSub3Step0(void) {
    u8* delay_ptr;
    u8  count;

    delay_ptr = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*delay_ptr)) {
        g_UIPanelTasks[5].panel                = 7;
        g_UIPanelTasks[5].mode                 = 0xE;
        g_UIPanelTasks[5].active               = 1;
        g_UIPanelTasks[5].v.selection.selected = GAME_NONE;
        g_UIPanelTasks[5].pos.vx               = 0xC8;
        g_UIPanelTasks[5].v.selection.cursor   = 0;
        g_UIPanelTasks[5].pos.vy               = 0x3F;
        count                                  = g_MenuPhaseState;
        g_MenuPhaseState                       = count + 1;
    }
}

/* func_801E09F4 */
MATCH void Menu_SkillInkSub3Step1(void) {
    s32 raw;
    s32 buttons;
    u16 sum;
    u8  count;
    u8* flag;
    u8  count2;
    u8* flag2;

    g_ShopHeaderMessageId     = 0x18;
    g_UIPanelTasks[21].pos.vx = g_UIPanelTasks[5].pos.vx + 5;
    sum                       = (g_UIPanelTasks[5].v.selection.cursor << 4) + 0x1A;
    g_UIPanelTasks[21].pos.vy = g_UIPanelTasks[5].pos.vy + sum;
    buttons                   = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    if (buttons & PADLup) {
        u8 next;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        next                                 = g_UIPanelTasks[5].v.selection.cursor - 1;
        g_UIPanelTasks[5].v.selection.cursor = next;
        if ((s8)next < 0) {
            g_UIPanelTasks[5].v.selection.cursor = 2;
        }
    } else if (buttons & PADLdown) {
        u8 next;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        next                                 = g_UIPanelTasks[5].v.selection.cursor + 1;
        g_UIPanelTasks[5].v.selection.cursor = next;
        if ((next & BYTE_MASK) >= 3U) {
            g_UIPanelTasks[5].v.selection.cursor = 0;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        raw = g_UIPanelTasks[5].v.selection.cursor & BYTE_MASK;
        if (raw == 0) {
            flag                                   = &g_MenuStep.state;
            count                                  = *flag;
            g_UIPanelTasks[5].v.selection.selected = g_UIPanelTasks[5].v.selection.cursor;
            *flag                                  = count + 1;
            return;
        }
        Menu_UpdateAbilityStockSort(raw);
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        flag2                    = &g_MenuStep.sub_step;
        g_UIPanelTasks[5].active = 0;
        count2                   = *flag2;
        g_BattleMessageState     = 4;
        *flag2                   = count2 - 2;
    }
}

/* Moves the ability-stock cursor and swaps two stock entries on confirm. */
/* func_801E0BAC */
MATCH void Menu_SkillInkSub3Step2(void) {
    s32  pad;
    s32  cursor_y;
    u32  scroll;
    u32  scroll_hi;
    u16* desc;
    u8   slot;
    u8   swapped;
    u8   new_scroll;
    u8   old;

    desc                  = (u16*)&g_Abilities[g_SaveData.ability_stock[g_ShopSkillListCursor]].description;
    g_ShopHeaderMessageId = *desc;
    g_UICursorPanelActive = 1;
    g_UICursorPanelX      = g_MenuListPanelX;
    cursor_y              = ((g_ShopSkillListCursor - g_ShopSkillListFirst) * 0xD) + 0x1A;
    g_UICursorPanelY      = cursor_y + g_MenuListPanelY;
    pad                   = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown | PADL1 | PADR1));
    old                   = g_ShopSkillListCursor;
    MENU_SKILL_INK_LIST_SCROLL();
    if (old != g_UIPanelTasks[4].v.skills.cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_ShopSkillListScroll == 0) {
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
            if (g_UIPanelTasks[4].v.skills.mark == GAME_NONE) {
                if (g_SaveData.ability_stock[g_UIPanelTasks[4].v.skills.cursor] != 0) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                    g_UIPanelTasks[4].v.skills.mark = g_UIPanelTasks[4].v.skills.cursor;
                    return;
                }
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                return;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            slot    = g_SaveData.ability_stock[g_UIPanelTasks[4].v.skills.cursor];
            swapped = g_SaveData.ability_stock[g_UIPanelTasks[4].v.skills.mark];
            g_SaveData.ability_stock[g_UIPanelTasks[4].v.skills.mark]   = slot;
            g_SaveData.ability_stock[g_UIPanelTasks[4].v.skills.cursor] = swapped;
            g_UIPanelTasks[4].v.skills.mark                             = GAME_NONE;
            return;
        }
        if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            if (g_UIPanelTasks[4].v.skills.mark == GAME_NONE) {
                g_ShopSortSelected = GAME_NONE;
                g_MenuStep.state -= 1;
                return;
            }
            g_UIPanelTasks[4].v.skills.mark = GAME_NONE;
        }
    }
}

/* func_801E0F28 */
MATCH void Menu_SkillInkWaitClose(void) {
    Menu_TickCountdown();
}

/* func_801E0F78 */
MATCH static void Menu_SkillInkInitPanels(void) {
    u8 count;

    g_SkillInkMemberCount = 0;
    for (count = 0; count < CHAR_INDEX_COUNT; count++) {
        if (g_SaveData.characters[count].party_flags & PARTY_FLAG_JOINED) {
            g_SkillInkMemberIds[g_SkillInkMemberCount++] = count;
        }
    }

    g_UIPanelTasks[0].panel                = 7;
    g_UIPanelTasks[0].mode                 = 0;
    g_UIPanelTasks[0].state                = 2;
    g_UIPanelTasks[0].active               = 1;
    g_UIPanelTasks[0].v.vars[2]            = 0;
    g_UIPanelTasks[0].pos.vx               = 0x14;
    g_UIPanelTasks[0].pos.vy               = -0x14;
    g_UIPanelTasks[1].panel                = 7;
    g_UIPanelTasks[1].mode                 = 2;
    g_UIPanelTasks[1].state                = 2;
    g_UIPanelTasks[1].active               = 1;
    g_UIPanelTasks[1].v.selection.cursor   = 4;
    g_UIPanelTasks[1].v.selection.selected = GAME_NONE;
    g_UIPanelTasks[1].pos.vx               = 0x70;
    g_UIPanelTasks[1].pos.vy               = -0x14;
    g_UIPanelTasks[21].panel               = 7;
    g_UIPanelTasks[21].mode                = 3;
    g_UIPanelTasks[21].v.vars[2]           = 4;
    g_UIPanelTasks[21].active              = 0;
    if (!(Item_VitalHas(VITAL_ITEM_FOUNTAIN_PEN) & BYTE_MASK)) {
        g_UIPanelTasks[6].panel  = 7;
        g_UIPanelTasks[6].mode   = 0x12;
        g_UIPanelTasks[6].state  = 2;
        g_UIPanelTasks[6].active = 1;
        g_UIPanelTasks[6].pos.vx = SCREEN_WIDTH;
        g_UIPanelTasks[6].pos.vy = 0x26;
    }
}
