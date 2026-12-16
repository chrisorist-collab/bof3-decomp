/* The skill screen of the start menu: the order list, the pack and the sort by cost. */
#include "start_08.h"

/* The start menu's skill order screen, which runs in the battle selection work area at 0x80148570: Menu_ReorderSkills moves the cursor and swaps two skills, Menu_PackSkills packs the empty slots to the end. func_80166AE4 resolves the character's ability list by party slot and ability group. */
#define START_SKILL_ORDER_PAD_00_BYTES 0x0A
#define START_SKILL_ORDER_PAD_0E_BYTES 0x46

typedef struct SkillOrder {
    u8 pad_00[START_SKILL_ORDER_PAD_00_BYTES];
    u8 party_slot;    /* 0x0A; character whose ability list is shown */
    u8 ability_group; /* 0x0B; healing, assist, attack or skill list */
    u8 cursor;        /* 0x0C; index in the list */
    u8 swap_cursor;   /* 0x0D; first picked skill, 0xFF until picked */
    u8 pad_0E[START_SKILL_ORDER_PAD_0E_BYTES];
    u8 sort_cursor; /* 0x54; g_UIPanelTasks[18].v.sort.cursor */
} SkillOrder;

ASSERT_OFFSET(SkillOrder, party_slot, 0x0A);
ASSERT_OFFSET(SkillOrder, ability_group, 0x0B);
ASSERT_OFFSET(SkillOrder, cursor, 0x0C);
ASSERT_OFFSET(SkillOrder, swap_cursor, 0x0D);
ASSERT_OFFSET(SkillOrder, sort_cursor, 0x54);
ASSERT_SIZE(SkillOrder, 0x55);

static void Menu_SkillsRunSort(s32 step_index);
static void Menu_SwapSkillBytes(u8* first, u8* second);
static void Menu_SkillsClosePanels(void);
static void Menu_SkillsListOpenPanel(void);

/* func_801D72B0 */
MATCH void Menu_SkillsOpenWait(void) {
    u8* timer;
    u8  count;

    ETC_TICK_SCENE_TIMER();
}

/* Runs the command-row cursor of the start menu. */
/* func_801D7314 */
MATCH void Menu_SkillsChooseCommand(void) {
    s32 buttons;
    u8  old;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    g_UIPanelTasks[16].v.abilities.type = 0;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id =
        g_StartSkillCommandMessages[(s8)g_StartSkillsCommandCursor];
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx =
        g_UIPanelTasks[MENU_START_PANEL_COMMANDS].pos.vx + (s8)g_StartSkillsCommandCursor * 0x30;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy = g_UIPanelTasks[MENU_START_PANEL_COMMANDS].pos.vy + 4;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.selected = GAME_NONE;
    buttons = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLright | PADLleft));
    old     = g_StartSkillsCommandCursor;
    if (buttons & PADLleft) {
        g_StartSkillsCommandCursor = old - 1;
        if ((s8)(old - 1) < 0) {
            g_StartSkillsCommandCursor = 3;
        }
    }
    if (buttons & PADLright) {
        g_StartSkillsCommandCursor += 1;
        if ((s8)g_StartSkillsCommandCursor >= 4) {
            g_StartSkillsCommandCursor = 0;
        }
    }
    if ((s8)old != (s8)g_StartSkillsCommandCursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.selected = g_StartSkillsCommandCursor;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        if (g_StartSkillsCommandCursor == 1) {
            u8* step = &g_MenuPhaseSubStep;

            g_MenuPhaseState = 0;
            *step            = *step + 5;
            return;
        }
        if (g_StartSkillsCommandCursor == 3) {
            g_BattleChoicePhase = 1;
            g_MenuSelectValue   = 7;
            g_MenuPhaseState    = 0;
            g_MenuPhaseSubStep += 7;
            return;
        }
        if (g_StartSkillsCommandCursor == 2) {
            g_UIPanelTasks[16].v.abilities.ability_type = 3;
        }
        {
            u8* last = &g_MenuPhaseSubStep;

            *last = *last + 1;
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        u8* step = &g_MenuPhaseSubStep;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].state = 1;
        g_UIPanelTasks[MENU_START_PANEL_COMMANDS].state    = 1;
        g_BattleChoicePhase                                = 1;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active     = 0;
        g_MenuSelectValue                                  = 5;
        *step                                              = *step + 6;
    }
}

/* Updates the party and ability group cursors in the skill order menu. */
/* func_801D759C */
MATCH void Menu_SkillOrderPickMember(void) {
    MenuPanelTask* task;
    u8*            window;
    s8*            chosen;
    s32            input;
    u8             count;
    s8             slot;
    s8             previous;
    s32            limit;
    u8             style;
    u8             message_state;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    window = g_StartSkillWindow;
    style  = 3;
    if (g_StartSkillsCommandCursor == 0) {
        style         = 1;
        message_state = g_BattleMessageState;
    } else {
        message_state = g_BattleMessageState;
    }
    window[0]             = style;
    g_UICursorPanelActive = 0;
    if (message_state == 0) {
        window[3 * sizeof(MenuPanelTask) - DECOMP_OFFSETOF(MenuPanelTask, v)] = 1;
        g_UICursorFrameColor                                                  = 1;
        g_UIPanelTasks[19].pos.vx                                             = g_MenuListPanelX;
        g_UIPanelTasks[19].pos.vy = g_MenuListPanelY + g_UIChoicePanelGroup * 0x36;
    } else {
        window[3 * sizeof(MenuPanelTask) - DECOMP_OFFSETOF(MenuPanelTask, v)] = 0;
    }
    UI_MessageSetVariable(
        0, 5, (u8*)&g_SaveData.characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIChoicePanelGroup]]]);
    g_StartDescriptionMessageId = 0x2F;
    input                       = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & INPUT_DIRECTIONAL);
    g_StartAbilityCursor        = 0xFF;
    g_StartAbilityMark          = 0xFF;
    task                        = &g_UIPanelTasks[16];
    count                       = Party_CountOrder(PARTY_ORDER_FIELD);
    previous                    = g_UIChoicePanelGroup;
    if ((input & PADLup) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        slot                 = g_UIChoicePanelGroup - 1;
        g_UIChoicePanelGroup = slot;
        if (slot < 0) {
            g_UIChoicePanelGroup = count - 1;
        }
    } else if ((input & PADLdown) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        limit = (u8)count;
        limit--;
        slot                 = g_UIChoicePanelGroup + 1;
        g_UIChoicePanelGroup = slot;
        if (limit < (u8)slot) {
            g_UIChoicePanelGroup = 0;
        }
    }
    if (g_StartSkillsCommandCursor != 2) {
        task->u.addr.cells[0] = 0;
        if ((input & PADLleft) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            task->v.abilities.tabs = 0x32;
            if ((s8)--task->v.abilities.ability_type < 0) {
                task->v.abilities.ability_type = 3;
            }
        } else if ((input & PADLright) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            task->v.abilities.tabs = 0x31;
            if (++task->v.abilities.ability_type >= 4) {
                task->v.abilities.ability_type = 0;
            }
        }
    } else {
        task->u.addr.cells[0] = 1;
    }
    if (task->v.abilities.member != previous) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    chosen  = &g_PartyCursor;
    *chosen = task->v.abilities.member;
    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_StartAbilityCursor = s_SkillOrderCursors[*chosen][g_StartAbilityType];
        g_MenuPhaseSubStep++;
    } else if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[19].active = 0;
        g_MenuPhaseSubStep--;
    }
}

/* Updates the start menu's ability order list: the group and entry cursors. */
/* func_801D78FC */
MATCH void Menu_SkillsChooseAbility(void) {
    MenuPanelTask* panel;
    u8*            abilities;
    s32            buttons;
    u8             ability_id;
    u8             old_cursor;
    u8             i;
    s8             result;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    panel = &g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME];
    if (g_BattleMessageState == 0) {
        panel->active             = 1;
        g_UICursorFrameColor      = 0;
        g_UIPanelTasks[19].pos.vx = g_MenuListPanelX;
        g_UIPanelTasks[19].pos.vy = g_MenuListPanelY + g_UIChoicePanelGroup * 54;
    } else {
        panel->active = 0;
    }
    abilities                   = Party_GetAbilities(g_UIChoicePanelGroup, g_StartAbilityType, 0);
    ability_id                  = abilities[g_StartAbilityCursor];
    panel                       = &g_UIPanelTasks[16];
    g_StartDescriptionMessageId = g_Abilities[ability_id].description;
    if (g_BattleChoicePhase == 0) {
        g_UICursorPanelActive = 1;
        g_UICursorPanelX      = g_StartAbilityPanelX + 7;
        g_UICursorPanelY      = g_StartAbilityPanelY + (g_StartAbilityCursor * 13 + 26);
    } else {
        g_UICursorPanelActive = 0;
    }
    buttons = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (g_StartSkillsCommandCursor != 2) {
        if (buttons & PADLleft) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            panel->v.abilities.tabs = 0x32;
            if ((s8)--panel->v.abilities.ability_type < 0) {
                panel->v.abilities.ability_type = 3;
            }
            g_StartAbilityCursor = s_SkillOrderCursors[g_PartyCursor][g_StartAbilityType];
        } else if (buttons & PADLright) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            panel->v.abilities.tabs = 0x31;
            if (++panel->v.abilities.ability_type >= 4) {
                panel->v.abilities.ability_type = 0;
            }
            g_StartAbilityCursor = s_SkillOrderCursors[g_PartyCursor][g_StartAbilityType];
        }
    }
    old_cursor = panel->v.abilities.cursor;
    if (buttons & PADLup) {
        if (old_cursor != 0) {
            panel->v.abilities.cursor = old_cursor - 1;
        }
    } else if ((buttons & PADLdown) && old_cursor < 9) {
        panel->v.abilities.cursor = old_cursor + 1;
    }
    if (old_cursor != panel->v.abilities.cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    s_SkillOrderCursors[g_PartyCursor][g_StartAbilityType] = g_StartAbilityCursor;
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        ability_id = Party_GetAbilities(panel->v.abilities.member, panel->v.abilities.ability_type,
                                        0)[panel->v.abilities.cursor];
        if (ability_id == 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        if (g_StartSkillsCommandCursor == 0) {
            if (Char_CanUseAbility(panel->v.abilities.type, panel->v.abilities.member, ability_id) == 0) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                return;
            }
            if (g_Abilities[ability_id].targeting_flags & ABILITY_TARGET_FLAG_ALL) {
                result = Menu_Ability_Use(
                    g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][panel->v.abilities.member]], 0,
                    Party_GetAbilities(panel->v.abilities.member, panel->v.abilities.ability_type,
                                       0)[panel->v.abilities.cursor],
                    0);
                g_StartSkillsMember = result;
                if (result == 1 || result == 5) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 9));
                    return;
                }
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                return;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            for (i = 0; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
                panel                       = &g_UIPanelTasks[MENU_START_PANEL_ITEMS + i];
                panel->v.member.order       = i;
                panel->panel                = 6;
                panel->active               = 1;
                panel->state                = 10;
                panel->pos.vx               = SCREEN_WIDTH;
                panel->mode                 = 0;
                panel->v.member.row         = 0;
                panel->v.member.shaded      = 0;
                panel->pos.vy               = i * 54 + 62;
                g_UIPanelTasks[i + 4].state = 7;
            }
            g_BattleChoicePhase       = 4;
            g_UICursorPanelActive     = 1;
            g_UIPanelTasks[19].active = 0;
            g_MenuStateSlot2          = 0;
            g_StartAbilityMark        = g_StartAbilityCursor;
            g_MenuPhaseSubStep++;
        } else if (Char_CanUseAbility(panel->v.abilities.type, panel->v.abilities.member, ability_id) != 0) {
            g_MenuYesNoCursor  = 0;
            g_StartAbilityMark = g_StartAbilityCursor;
            g_MenuPhaseSubStep += 2;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_StartAbilityCursor = 0xFF;
        g_StartAbilityMark   = 0xFF;
        g_MenuPhaseSubStep--;
    } else {
        return;
    }
}

/* func_801D7E4C */
MATCH void Menu_SkillsChooseTarget(void) {
    s32 buttons;
    u8  count;
    u8  old;
    u8  i;
    u8  state;
    u8* latch;
    u16 x;
    u16 y;
    u8* cursor;
    s8* sel;
    s8  result;

    u8* flag;
    Menu_DrawClutStrip(g_SaveData.window_clut);
    state = g_UIPanelTasks[MENU_START_PANEL_ITEMS].state;
    flag  = &g_StartSkillLatch[2 * sizeof(MenuPanelTask)];
    latch = flag - 2 * sizeof(MenuPanelTask);
    *flag = 0;
    if (state == 0) {
        x                                                           = g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vx;
        y                                                           = g_MenuStateSlot2 * 0x36;
        *latch                                                      = 1;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].v.frame.color = 1;
        g_UIPanelTasks[19].pos.vx                                   = x;
        g_UIPanelTasks[19].pos.vy                                   = g_UIPanelTasks[MENU_START_PANEL_ITEMS].pos.vy + y;
    } else {
        *latch = 0;
    }
    buttons = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    count   = Party_CountOrder(PARTY_ORDER_FIELD);
    cursor  = &g_MenuStateSlot2;
    old     = *cursor;
    if (buttons & PADLup) {
        *cursor -= 1;
        if ((s8)*cursor < 0) {
            *cursor = count - 1;
        }
    } else if (buttons & PADLdown) {
        *cursor += 1;
        if ((s8)*cursor > count - 1) {
            *cursor = 0;
        }
    }
    sel = &g_MenuStateSlot2;
    if ((s8)old != *sel) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    UI_MessageSetVariable(0, 0xC,
                          (const u8*)&g_Abilities[Party_GetAbilities(g_UIPanelTasks[16].v.abilities.member,
                                                                     g_UIPanelTasks[16].v.abilities.ability_type,
                                                                     0)[g_UIPanelTasks[16].v.abilities.cursor]]);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0x30;
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        /* g_UIChoicePanelGroup stays its own symbol: a g_UIPanelTasks[16] view shifts the base registers */
        result = Menu_Ability_Use(g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][g_UIChoicePanelGroup]],
                                  g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][*sel]],
                                  Party_GetAbilities(g_UIChoicePanelGroup, g_UIPanelTasks[16].v.abilities.ability_type,
                                                     0)[g_UIPanelTasks[16].v.abilities.cursor],
                                  0);
        g_StartSkillsMember = result;
        if (result == 1 || result == 5) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 9));
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        g_UIPanelTasks[19].active = 0;
        for (i = 0; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
            g_UIPanelTasks[i + MENU_PANEL_MEMBER_ROW_FIRST].state = 9;
            g_UIPanelTasks[i + 4].state                           = 8;
        }
        g_BattleChoicePhase      = 3;
        g_UIPanelTasks[16].flags = 0xFF;
        latch                    = &g_MenuStep.sub_step;
        (*latch)--;
    }
}

/* func_801D8188 */
MATCH void Menu_SkillsConfirmAction(void) {
    u8* slot = &g_UIPanelTasks[21].active;
    /* FAKE: branch-select byte pinned to s0; gcc swaps s0/s1 without it (94.78%). */
    FAKE_REG(s8*, toggle, "s0");
    u16* key;
    u8*  count;
    s16  bar;
    s32  sel;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    /* FAKE: hides slot's constant so the bar read stays s1-relative; pure form 87.93%. */
    FAKE_OPAQUE(slot);
    bar   = *(u16*)(slot - (10 * sizeof(MenuPanelTask) - DECOMP_OFFSETOF(MenuPanelTask, pos.vx)));
    *slot = 1;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0x31;
    toggle                                                    = &g_MenuYesNoCursor;
    sel                                                       = 1 - *toggle;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx            = bar + (sel << 5) + 0xDE;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy            = g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].pos.vy + 5;
    key                                                       = &g_PadStates[0].pressed;
    slot -= 5 * sizeof(MenuPanelTask);
    if (*key & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        *toggle ^= 1;
    }
    if (*key & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*toggle != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            Char_AbilityAdd(*(Party_GetAbilities(g_UIPanelTasks[16].v.abilities.member,
                                                 g_UIPanelTasks[16].v.abilities.ability_type, CHAR_INDEX_RYU) +
                              g_UIPanelTasks[16].v.abilities.cursor),
                            CHAR_INDEX_RYU, 1, 0);
            *(Party_GetAbilities(g_UIPanelTasks[16].v.abilities.member, g_UIPanelTasks[16].v.abilities.ability_type,
                                 0) +
              g_UIPanelTasks[16].v.abilities.cursor) = 0;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        }
        count = &g_MenuPhaseSubStep;
        *count -= 2;
        slot[0xD] = 0xFF;
        return;
    }
    if (*key & g_InputMasks[MENU_INPUT_CANCEL]) {
        g_UIPanelTasks[16].flags = 0xFF;
        g_MenuPhaseSubStep -= 2;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    }
}

/* func_801D8354 */
MATCH void Menu_UpdateSkillsSubStep(void) {
    SYS_DISPATCH_BYTE(g_MenuSkillsSubStepHandlers, g_MenuStep.state);
}

/* func_801D8390 */
MATCH void Menu_SkillsSortChooseCategory(void) {
    u16*           message;
    MenuPanelTask* list;
    MenuPanelTask* frame;
    s32            pad;
    u8             count;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    message       = &g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id;
    frame         = &g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME];
    *message      = 0x17;
    frame->active = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].v.frame.color = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active              = 1;
    frame->pos.vx                                               = g_UIPanelTasks[4].pos.vx;
    frame->pos.vy            = g_UIPanelTasks[4].pos.vy + g_UIPanelTasks[16].v.abilities.member * 0x36;
    g_UICursorPanelX         = g_StartAbilityPanelX + 0x2A;
    g_UICursorPanelY         = g_StartAbilityPanelY + 7;
    list                     = &g_UIPanelTasks[16];
    pad                      = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & INPUT_DIRECTIONAL);
    g_UIPanelTasks[16].flags = 0xFF;
    count                    = Party_CountOrder(PARTY_ORDER_FIELD);
    if (pad & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_UIPanelTasks[16].v.abilities.member--;
        if ((s8)g_UIPanelTasks[16].v.abilities.member < 0) {
            g_UIPanelTasks[16].v.abilities.member = count - 1;
        }
    } else if (pad & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_UIPanelTasks[16].v.abilities.member++;
        if (count - 1 < g_UIPanelTasks[16].v.abilities.member) {
            g_UIPanelTasks[16].v.abilities.member = 0;
        }
    }
    if (pad & PADLleft) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        list->v.abilities.tabs = 0x32;
        list->v.abilities.ability_type--;
        if ((s8)list->v.abilities.ability_type < 0) {
            list->v.abilities.ability_type = 3;
        }
    } else if (pad & PADLright) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        list->v.abilities.tabs = 0x31;
        list->v.abilities.ability_type++;
        if ((u8)list->v.abilities.ability_type >= 4) {
            list->v.abilities.ability_type = 0;
        }
    }
    g_PartyCursor = list->v.abilities.member;
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        frame                = &g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME];
        frame->active        = 0;
        g_StartSortPanelId   = 6;
        g_StartSortPanelMode = 0xF;
        /* Stepping the pointer keeps panel 18 relative to panel 19 (sb -36). */
        frame -= 1;
        frame->active                          = 1;
        g_UIPanelTasks[18].pos.vx              = 0x28;
        g_UIPanelTasks[18].pos.vy              = 0x3C;
        g_BattleEquipSlot                      = (g_UIPanelTasks[16].v.abilities.ability_type == 3) ? 6 : 5;
        g_UIPanelTasks[18].v.commands.selected = 0;
        g_MenuPhaseState++;
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].active = 0;
        g_MenuPhaseSubStep -= 5;
    }
}

/* Handles the start menu command list. */
/* func_801D8680 */
MATCH void Menu_SkillsSortChooseMethod(void) {
    s16*           panel;
    MenuPanelTask* task;
    u8*            rows;
    s32            buttons;
    u8             at_end;
    u8             entry;
    u8             flag_value;
    u8             next_count;
    s32            row_index;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    /* FAKE: pure C reaches 92.0% after the panel, table, mask, and counter rewrites. */
    flag_value = 0xFF;
    panel      = &g_StartPanels[0].u.message.id;
    *panel     = 0x18;
    FAKE_BARRIER();
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 1;
    task                                           = &g_StartPanels[7];
    g_UIPanelTasks[18].v.vars[4]                   = flag_value;
    g_UIPanelTasks[16].v.abilities.cursor          = flag_value;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx = g_UIPanelTasks[18].pos.vx + 5;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy =
        (u16)(g_UIPanelTasks[18].pos.vy + (g_UIPanelTasks[18].v.commands.selected * 16 + 26));
    buttons = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLup | PADLdown));
    at_end  = g_UIPanelTasks[16].v.abilities.ability_type == 3;
    if (buttons & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_UIPanelTasks[18].v.commands.selected -= 1;
        if ((s8)g_UIPanelTasks[18].v.commands.selected < 0) {
            g_UIPanelTasks[18].v.commands.selected = g_StartSkillSortRows[at_end * 6] - 1;
        }
    } else if (buttons & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_UIPanelTasks[18].v.commands.selected += 1;
        if ((g_StartSkillSortRows[at_end * 6] - 1) < g_UIPanelTasks[18].v.commands.selected) {
            g_UIPanelTasks[18].v.commands.selected = 0;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        row_index = (u8)at_end;
        rows      = g_StartSkillSortRows;
        entry     = (rows + row_index * 6 + task->v.vars[3])[1];
        if (entry != 0) {
            Menu_SkillsRunSort(entry);
            return;
        }
        next_count               = g_MenuPhaseState + 1;
        entry                    = s_SkillOrderCursors[g_PartyCursor][g_UIPanelTasks[16].v.abilities.ability_type];
        g_UIPanelTasks[16].flags = 0xFF;
        g_MenuPhaseState         = next_count;
        g_UIPanelTasks[16].v.abilities.cursor = entry;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        task->active = 0;
        g_MenuStep.state -= 1;
    }
}

/* func_801D8908 */
MATCH void Menu_ReorderSkills(void) {
    SkillOrder* rec;
    u8*         table;
    u8*         entry;
    u8*         cursor;
    u8*         pick;
    u8          value;
    u8          next;
    u8          type;
    u32         buttons;
    u8*         index;
    u8*         flag;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    flag                                           = &g_UIPanelTasks[18].v.vars[4];
    *flag                                          = 0;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx = g_UIPanelTasks[16].pos.vx + 7;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy =
        (u16)(g_UIPanelTasks[16].pos.vy + ((g_UIPanelTasks[16].v.abilities.cursor * 0xD) + 0x1A));
    rec   = (SkillOrder*)((u8*)flag - DECOMP_OFFSETOF(SkillOrder, sort_cursor));
    index = Party_GetAbilities(g_UIPanelTasks[16].v.abilities.member, g_UIPanelTasks[16].v.abilities.ability_type, 0);
    pick  = index + g_UIPanelTasks[16].v.abilities.cursor;
    type  = *pick;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = g_Abilities[type].description;
    buttons = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLup | PADLdown | PADL1 | PADR1));
    value   = g_UIPanelTasks[16].v.abilities.cursor;
    if (buttons & PADLup) {
        if (value != 0) {
            next                                  = value - 1;
            g_UIPanelTasks[16].v.abilities.cursor = next;
        }
    } else if ((buttons & PADLdown) && value < 9) {
        next                                  = value + 1;
        g_UIPanelTasks[16].v.abilities.cursor = next;
    }
    table  = s_SkillOrderCursors[g_PartyCursor];
    entry  = table + g_UIPanelTasks[16].v.abilities.ability_type;
    *entry = g_UIPanelTasks[16].v.abilities.cursor;
    if (value != rec->cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (rec->swap_cursor == GAME_NONE) {
            if (*(Party_GetAbilities(rec->party_slot, rec->ability_group, 0) + rec->cursor)) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                rec->swap_cursor = rec->cursor;
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            }
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            cursor = Party_GetAbilities(rec->party_slot, rec->ability_group, 0) + rec->swap_cursor;
            Menu_SwapSkillBytes(cursor, Party_GetAbilities(rec->party_slot, rec->ability_group, 0) + rec->cursor);
            rec->swap_cursor = GAME_NONE;
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        if (rec->swap_cursor == GAME_NONE) {
            g_MenuPhaseState -= 1;
        } else {
            rec->swap_cursor = GAME_NONE;
        }
    }
}

/* func_801D8BA0 */
MATCH void Menu_SkillsClose(void) {
    s32 i;
    s32 off;
    s32 cell_value;
    u8* cell;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    cell       = &g_MenuSelectValue;
    cell_value = *cell - 1;
    *cell      = cell_value;
    if (!(cell_value & BYTE_MASK)) {
        Menu_SkillsClosePanels();
        i   = 0;
        off = 4 * sizeof(MenuPanelTask);
        while (i < (Party_CountOrder(PARTY_ORDER_FIELD) & BYTE_MASK)) {
            i++;
            cell_value                             = off;
            (&g_UIPanelTasks[0].state)[cell_value] = 4;
            off += sizeof(MenuPanelTask);
        }
        Menu_StartReturnToMain(0);
        g_MenuSkillsPartyCursor = g_PartyCursor;
    }
}

/* func_801D8C8C */
MATCH void Menu_UpdateStartSkillsListStep(void) {
    SYS_DISPATCH_BYTE(g_MenuSkillsListStepHandlers, g_MenuStep.state);
}

/* func_801D8CC8 */
MATCH void Menu_SkillsListOpen(void) {
    u8* counter;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    counter = &g_MenuSelectValue;
    *counter -= 1;
    if (*counter == 0) {
        Menu_SkillsListOpenPanel();
        g_BattleListCursor              = g_StartGeneListCursor;
        g_UIPanelTasks[17].v.rows.first = g_StartGeneListFirst;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        *counter = 7;
        g_MenuPhaseState += 1;
    }
}

/* func_801D8D64 */
MATCH void Menu_SkillsListSlideIn(void) {
    /* Pointer form: retail keeps one base register across the count load and the store, which a symbol access would re-materialize. */
    u8* timer = &g_MenuSelectValue;
    u8  count;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        g_MenuPhaseState += 1;
    }
}

/* The scrolling list: eighteen entries, nine rows on screen. */
#define START_LIST_LAST_ENTRY     17
#define START_LIST_VISIBLE_ROWS   9
#define START_LIST_ROW_HEIGHT     13
#define START_LIST_FIRST_ROW_Y    26
#define START_LIST_CURSOR_X       7
#define START_LIST_SCROLL_UP      0xF0
#define START_LIST_SCROLL_DOWN    0x10

/* The base of the message ids of the marked entry's description (panel 11 unk_10). */
#define START_LIST_DESCRIPTION_ID 0x4183

/* func_801D8DC8 */
MATCH void Menu_SkillsListChoose(void) {
    MenuPanelTask* panel;
    s32            buttons;
    u8             old;
    u8             column;
    s32            next;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    panel = &g_UIPanelTasks[17];
    if (g_UIPanelTasks[17].v.rows.mark != 0) {
        g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id =
            g_UIPanelTasks[17].v.rows.mark + START_LIST_DESCRIPTION_ID;
    } else {
        g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0;
    }
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx = panel->pos.vx + START_LIST_CURSOR_X;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy =
        (u16)(panel->pos.vy +
              ((panel->v.rows.cursor - panel->v.rows.first) * START_LIST_ROW_HEIGHT + START_LIST_FIRST_ROW_Y));
    buttons = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown | PADL1 | PADR1));
    old     = panel->v.rows.cursor;
    if (buttons & PADLup) {
        if (old != 0) {
            panel->v.rows.cursor = old - 1;
        }
        if (panel->v.rows.cursor < panel->v.rows.first) {
            panel->v.rows.scroll = START_LIST_SCROLL_UP;
        }
    } else if (buttons & PADLdown) {
        if (old < START_LIST_LAST_ENTRY) {
            panel->v.rows.cursor = old + 1;
        }
        if (panel->v.rows.cursor >= panel->v.rows.first + START_LIST_VISIBLE_ROWS) {
            panel->v.rows.scroll = START_LIST_SCROLL_DOWN;
        }
    } else if (buttons & PADL1) {
        column = panel->v.rows.first;
        if (column == 0) {
            panel->v.rows.cursor = 0;
        } else if (column < START_LIST_VISIBLE_ROWS) {
            panel->v.rows.cursor = old - column;
            panel->v.rows.first  = 0;
        } else {
            panel->v.rows.cursor = old - START_LIST_VISIBLE_ROWS;
            panel->v.rows.first  = panel->v.rows.first - START_LIST_VISIBLE_ROWS;
        }
    } else if (buttons & PADR1) {
        if (panel->v.rows.first == START_LIST_VISIBLE_ROWS) {
            panel->v.rows.cursor = START_LIST_LAST_ENTRY;
        } else if (panel->v.rows.first != 0) {
            next                 = old + START_LIST_VISIBLE_ROWS;
            panel->v.rows.cursor = next - panel->v.rows.first;
            panel->v.rows.first  = START_LIST_VISIBLE_ROWS;
        } else {
            panel->v.rows.cursor = old + START_LIST_VISIBLE_ROWS;
            panel->v.rows.first  = panel->v.rows.first + START_LIST_VISIBLE_ROWS;
        }
    }
    g_StartGeneListCursor = g_BattleListCursor;
    g_StartGeneListFirst  = g_UIPanelTasks[17].v.rows.first;
    if (old != panel->v.rows.cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[17].state                       = 1;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 0;
        g_MenuSelectValue                              = 7;
        g_MenuPhaseState += 1;
    }
}

/* func_801D902C */
MATCH void Menu_SkillsListSlideOut(void) {
    u8* timer;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    timer = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*timer)) {
        g_BattleChoicePhase = 2;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        *timer = 7;
        g_MenuPhaseState++;
    }
}

/* func_801D90A8 */
MATCH void Menu_SkillsListClose(void) {
    /* Pointer form: retail keeps one base register across the count load and the store, which a symbol access would re-materialize. */
    u8* timer = &g_MenuSelectValue;
    u8  count;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        g_MenuStep.state = 0;
        g_MenuStep.sub_step -= 7;
    }
}

/* func_801D9110 */
MATCH void Menu_SkillsOpenPanels(void) {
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
    panel += 4;
    g_StartCommandPanelY   = -0x14;
    g_StartCommandPanelX   = 0x40;
    g_StartCommandRow      = 2;
    g_StartCommandSelected = 0xFF;
    panel->panel           = 6;
    panel->mode            = MENU_START_MODE_ABILITIES;
    g_BattleChoicePhase    = 2;
    panel->active          = 1;
    panel += 3;
    /* the slide x and the skill-order cells keep their own symbols: retail schedules each store separately */
    g_StartAbilityPanelX   = 0x140;
    g_StartAbilityPanelY   = 0x3E;
    panel->mode            = MENU_START_MODE_CURSOR_FRAME;
    g_StartAbilityType     = 0;
    g_UIChoicePanelGroup   = 0;
    g_StartAbilityCursor   = 0xFF;
    g_StartAbilityMark     = 0xFF;
    g_StartAbilityMode     = 0;
    g_StartAbilityTabs     = 0;
    g_StartAbilityListTabs = 0;
    panel->panel           = 6;
    panel->active          = 0;
    panel->v.frame.size    = 1;
    panel->v.frame.color   = 1;
    g_UICursorPanelId      = 6;
    g_UICursorPanelMode    = 0xE;
    g_UICursorPanelState   = 0;
    panel += 2;
    panel->active = 0;
}

/* func_801D9274 */
MATCH static u8* Menu_SkillsFormatMessage(const u8* name, u8 mode) {
    s32 resource;

    if (mode != 0) {
        UI_MessageSetVariable(0, 0xC, name);
    }
    switch (mode) {
        case 0:
            resource = 0x35;
            break;
        case 1:
            resource = 0x36;
            break;
        case 3:
            resource = 0x37;
            break;
        case 2:
            resource = 0x38;
            break;
        case 4:
            resource = 0x39;
            break;
        case 5:
        default:
            resource = 0x3A;
            break;
    }
    return UI_MessageGetText(resource);
}

/* func_801D9304 */
MATCH static void Menu_SkillsRunSort(s32 step_index) {
    g_MenuSkillsSortHandlers[step_index & BYTE_MASK]();
}

/* func_801D933C */
MATCH static void Menu_SwapSkillBytes(u8* first, u8* second) {
    Menu_SwapEntries(first, second);
}

/* func_801D9350 */
MATCH void Menu_PackSkills(void) {
    SkillOrder* work;
    u8*         abilities;
    u8*         next;
    u8          i;
    u8          j;
    s32         limit;

    work = (SkillOrder*)&g_BattleChoicePanel;
    for (i = 0; i < 9; i++) {
        j         = 0;
        abilities = Party_GetAbilities(work->party_slot, work->ability_group, 0);
        if (9 - i > 0) {
            limit = 9 - i;
            next  = abilities + 1;
            do {
                if (*abilities == 0 && *next != 0) {
                    Menu_SwapSkillBytes(abilities, next);
                }
                next++;
                j++;
                abilities++;
            } while (j < limit);
        }
    }
}

/* Indexed at each use so the symbol address rematerializes per access (no held base pointer); the record type is what keeps the 0x14 scale in the index. */

/* Bubble-sorts the ten-entry party id list of the selection work record into descending order of the item table's sort key, skipping zero entries. */
/* func_801D942C */
MATCH void Menu_SortSkillsDescending(void) {
    u8* list;
    u8* next;
    u8* work;
    u8  i;
    u8  j;
    u8  current;
    u8  nxt;
    s32 n;

    Menu_PackSkills();
    work = START_SKILL_PANEL_BYTES;
    i    = 0;
    j    = 0;
    do {
        list = Party_GetAbilities(work[0xA], work[0xB], 0);
        /* The pass length is written out twice on purpose: the test's temporary is the value the body stores into the loop limit. */
        if (9 - i > 0) {
            n    = 9 - i;
            next = list + 1;
            do {
                current = list[0];
                if (current != 0) {
                    nxt = next[0];
                    if ((nxt != 0) && (g_Abilities[current].cost < g_Abilities[nxt].cost)) {
                        Menu_SwapSkillBytes(list, next);
                    }
                }
                next++;
                j++;
                list++;
            } while (j < n);
        }
        i++;
        j = 0;
    } while (i < 9);
}

/* Bubble-sorts the nine-entry item-id list the battle selection resolves by ability cost, after Menu_PackSkills has moved the empty entries to the end. */
/* func_801D9548 */
MATCH void Menu_SortSkillsAscending(void) {
    u8* work;
    u8* abilities;
    u8  i;
    u8  j;
    u8  current;
    u8  nxt;

    Menu_PackSkills();
    work = START_SKILL_PANEL_BYTES;
    for (i = 0; i < 9; i++) {
        abilities = Party_GetAbilities(work[0xA], work[0xB], 0);
        for (j = 0; j < 9 - i; j++) {
            current = *abilities;
            if (current != 0) {
                nxt = *(abilities + 1);
                if ((nxt != 0) && (g_Abilities[current].cost > g_Abilities[nxt].cost)) {
                    Menu_SwapSkillBytes(abilities, abilities + 1);
                }
            }
            abilities++;
        }
    }
}

/* func_801D9664 */
MATCH static void Menu_SkillsListOpenPanel(void) {
    g_UIPanelTasks[17].panel         = 6;
    g_UIPanelTasks[17].mode          = 0x14;
    g_UIPanelTasks[17].state         = 2;
    g_UIPanelTasks[17].active        = 1;
    g_UIPanelTasks[17].pos.vx        = SCREEN_WIDTH;
    g_UIPanelTasks[17].pos.vy        = 62;
    g_BattleListCursor               = 0;
    g_UIPanelTasks[17].v.rows.first  = 0;
    g_UIPanelTasks[17].v.rows.mark   = 0;
    g_UIPanelTasks[17].v.rows.scroll = 0;
}

/* func_801D96D4 */
MATCH static void Menu_SkillsClosePanels(void) {
    g_StartItemPanel.active   = 0;
    g_UIPanelTasks[14].active = 0;
    g_StartEquipPanelActive   = 0;
    g_UIPanelTasks[16].active = 0;
    g_UIPanelTasks[17].active = 0;
    g_StartSubPanelActive     = 0;
}
