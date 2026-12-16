/* The party and formation screens of the start menu. */
#include "start_08.h"

static void Menu_OpenFormation();
static void Menu_OpenPartyChange(u16 buttons);
static void Menu_SwapPartyBytes(u8* first, u8* second);
static u8   Menu_SwapPartyMembers(void);
static void Menu_StartCloseFormationPanels(void);

/* func_801D970C */
MATCH void Menu_UpdatePartyScreen(void) {
    SYS_DISPATCH_BYTE(g_MenuPartySubStepHandlers, g_MenuStep.sub_step);
}

/* func_801D9748 */
MATCH void Menu_OpenPartyScreen(void) {
    MenuPanelTask* record;
    u8             i;

    record               = &g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION];
    record->panel        = 6;
    record->mode         = MENU_START_MODE_MESSAGE;
    record->state        = 2;
    record->active       = 1;
    record->pos.vx       = 0x14;
    record->pos.vy       = -0x14;
    record->u.message.id = 0;
    for (i = 0; i < 2; i++) {
        record               = &g_UIPanelTasks[19] + i;
        record->panel        = 6;
        record->mode         = MENU_START_MODE_CURSOR_FRAME;
        record->active       = 0;
        record->v.frame.size = 0;
    }
    g_UIPanelTasks[18].panel                       = 6;
    g_UIPanelTasks[18].mode                        = MENU_START_MODE_COMMANDS;
    g_BattlePanelMode                              = 2;
    D_801485B8                                     = 1;
    g_BattleEquipSlot                              = 7;
    g_UIPanelTasks[18].v.commands.selected         = 0xFF;
    g_UIPanelTasks[18].pos.vx                      = 0x70;
    g_UIPanelTasks[18].pos.vy                      = -0x14;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].panel  = 6;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].mode   = MENU_START_MODE_CURSOR;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 0;
    Menu_DrawClutStrip(g_SaveData.window_clut);
    g_MenuPartyCommand = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    g_MenuSelectValue = 5;
    g_MenuStep.state  = 0;
    g_MenuStep.sub_step += 1;
}

/* func_801D98BC */
MATCH void Menu_ChoosePartyCommand(void) {
    u16* pad;
    s32  prev;
    u8*  slot;
    u8*  cursor;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = g_MenuPartyCommand + 0x1F;
    if (g_BattlePanelMode == 0) {
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 1;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vx = g_UIPanelTasks[18].pos.vx + (g_MenuPartyCommand * 0x30);
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].pos.vy = g_UIPanelTasks[18].pos.vy + 4;
    } else {
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 0;
    }
    pad                                    = &g_PadStates[0].pressed;
    g_UIPanelTasks[18].v.commands.selected = GAME_NONE;
    if (INPUT_REPEATED(*pad, (PADLright | PADLleft)) & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_MenuPartyCommand ^= 1;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (g_MenuPartyCommand == 0) {
            Menu_OpenFormation(*pad);
        } else if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
            Menu_OpenPartyChange(*pad);
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active = 0;
        g_MenuPhaseState                               = 0;
        g_MenuSelectValue                              = 5;
        g_UIPanelTasks[18].v.commands.selected         = g_MenuPartyCommand;
        slot                                           = &g_MenuPhaseSubStep;
        prev                                           = *slot;
        *slot                                          = g_MenuPartyCommand + (prev + 1);
        return;
    }
    if (*pad & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].state = 1;
        g_BattlePanelMode                                  = 1;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR].active     = 0;
        g_UIPanelTasks[19].active                          = 0;
        g_UIPanelTasks[20].active                          = 0;
        g_MenuPhaseState                                   = 0;
        g_MenuSelectValue                                  = 5;
        cursor                                             = &g_MenuPhaseSubStep;
        *cursor += 3;
    }
}

/* func_801D9AF0 */
MATCH void Menu_RunFormation(void) {
    SYS_DISPATCH_BYTE(g_MenuFormationStepHandlers, g_MenuStep.state);
}

/* func_801D9B2C */
MATCH void Menu_FormationOpen(void) {
    u8* timer;
    u8  i;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    timer = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*timer)) {
        i = 0;
        while (i < Party_CountOrder(PARTY_ORDER_FIELD)) {
            g_UIPanelTasks[i + 4].v.member.row = 1;
            i++;
        }
        timer = &g_MenuStep.state;
        (*timer)++;
    }
}

/* Moves the formation cursor over the party slots and swaps the picked pair. */
/* func_801D9BDC */
MATCH void Menu_UpdateFormation(void) {
    MenuPanelTask* frame;
    s32            index;
    s8             dx;
    s8             dy;
    s8             old_column;
    u8             old_row;
    s8             i;
    s32            input;
    s32            message;
    u16            y;
    u16*           substate;
    u8*            entry;

    dx         = 0;
    dy         = 0;
    old_column = 0;
    Menu_DrawClutStrip(g_SaveData.window_clut);
    frame         = &g_StartPanels[8];
    frame->active = 0;
    if (g_FormationPickColumn != 0x7F) {
        s32 pick;
        u16 y2;

        frame                                                       = &g_StartPanels[8];
        pick                                                        = g_FormationPickRow * 3 + g_FormationPickColumn;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].pos.vx        = g_FormationGridCells[pick].x;
        y2                                                          = g_FormationGridCells[pick].y;
        frame->active                                               = 1;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].pos.vy        = y2;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].v.frame.size  = g_FormationGridCells[pick].frame_size + 1;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].v.frame.color = 0;
    }
    index                     = g_FormationCursorRow * 3 + g_FormationCursorColumn;
    g_UIPanelTasks[20].pos.vx = g_FormationGridCells[index].x;
    y                         = g_FormationGridCells[index].y;
    frame++;
    frame->active                    = 1;
    g_UIPanelTasks[20].pos.vy        = y;
    g_UIPanelTasks[20].v.frame.size  = g_FormationGridCells[index].frame_size + 1;
    g_UIPanelTasks[20].v.frame.color = 1;
    for (i = 0; i < 6; i++) {
        g_UIPanelTasks[MENU_PANEL_CARD_FIRST + i].v.member.shaded = 0;
    }
    g_UIPanelTasks[MENU_PANEL_CARD_FIRST - 1 + g_FormationRow * 2 + g_FormationColumn].v.member.shaded =
        g_FormationCursorColumn == 0 ? 1 << g_FormationCursorRow : 7;
    if (g_FormationCursorColumn != 0) {
        message = (s16)(g_FormationCursorRow << 1) + (s16)(g_FormationCursorColumn + 0x76);
    } else {
        message = 0x3B;
    }
    D_801484CC = message;
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        D_801485DC = 0;
        if (g_FormationCursorColumn != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_FormationPickColumn = 0x7F;
            g_FormationPickRow    = 0x7F;
            g_FormationColumn     = g_FormationCursorColumn;
            g_FormationRow        = g_FormationCursorRow;
            g_FormationSwapColumn = g_FormationCursorColumn;
            g_FormationSwapRow    = g_FormationCursorRow;
        } else if (g_FormationPickColumn == 0x7F) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            g_FormationPickColumn = g_FormationCursorColumn;
            g_FormationPickRow    = g_FormationCursorRow;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            Menu_SwapPartyBytes(&g_SaveData.party.order[PARTY_ORDER_BATTLE][g_FormationCursorRow],
                                &g_SaveData.party.order[PARTY_ORDER_BATTLE][g_FormationPickRow]);
            if (g_FormationCursorRow != g_FormationPickRow) {
                g_FormationSwapColumn = g_FormationCursorRow;
                g_FormationSwapRow    = g_FormationPickRow;
            }
            g_FormationPickColumn = 0x7F;
            g_FormationPickRow    = 0x7F;
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        MenuPanelTask* closed;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        closed         = &g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME];
        closed->active = 0;
        D_80148600     = 0;
        if (g_FormationPickColumn != 0x7F) {
            g_FormationPickColumn = 0x7F;
            g_FormationPickRow    = 0x7F;
        } else if (*(entry = &g_MenuDirectFormation) != 1) {
            MenuPanelTask* cards;

            g_MenuSelectValue          = 0;
            g_SaveData.party.formation = (u8)g_FormationRow * 2 + (g_FormationColumn - 1);
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            /* The six party cards sit seven slots before the cursor frame. */
            for (i = 0, cards = closed - 7; i < 6; i++) {
                if (cards[i].active != 0 && cards[i].mode == MENU_START_MODE_FORMATION) {
                    cards[i].state = 1;
                }
            }
            g_MenuSelectValue = 5;
            g_MenuPhaseState += 1;
        } else {
            g_MenuPhaseSubStep = 6;
            g_MenuPhaseState   = 0;
            *entry             = 0;
            substate           = &g_GameEntrySubstate;
            *substate += 1;
        }
    }
    input = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLup | PADLdown));
    if (input & PADLup) {
        dy = -1;
    }
    if (input & PADLdown) {
        dy = 1;
    }
    old_row = g_FormationCursorRow;
    do {
        g_FormationCursorRow += dy;
        if (g_FormationCursorRow < 0) {
            g_FormationCursorRow = 2;
        }
        if (g_FormationCursorRow >= 3) {
            g_FormationCursorRow = 0;
        }
    } while (g_FormationCells[g_FormationCursorRow][g_FormationCursorColumn] == 0);
    if (g_FormationPickColumn != 0) {
        input = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLright | PADLleft));
        if (input & PADLleft) {
            dx = -1;
        }
        if (input & PADLright) {
            dx = 1;
        }
        old_column = g_FormationCursorColumn;
        do {
            g_FormationCursorColumn += dx;
            if (g_FormationCursorColumn < 0) {
                g_FormationCursorColumn = 2;
            }
            if (g_FormationCursorColumn >= 3) {
                g_FormationCursorColumn = 0;
            }
        } while (g_FormationCells[g_FormationCursorRow][g_FormationCursorColumn] == 0);
    }
    if (old_column != g_FormationCursorColumn || (s8)old_row != g_FormationCursorRow) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    g_SaveData.party.formation = (u8)g_FormationColumn + (u8)g_FormationRow * 2 - 1;
}

/* func_801DA27C */
MATCH void Menu_FormationClose(void) {
    u8* timer;
    u8  i;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    timer = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*timer)) {
        i = 0;
        while (i < Party_CountOrder(PARTY_ORDER_FIELD)) {
            g_UIPanelTasks[i + 4].v.member.row = 0;
            i++;
        }
        timer = &g_MenuStep.sub_step;
        (*timer)--;
    }
}

/* func_801DA320 */
MATCH void Menu_RunPartyChange(void) {
    SYS_DISPATCH_BYTE(g_MenuPartyChangeStepHandlers, g_MenuStep.state);
}

/* func_801DA35C */
MATCH void Menu_PartyChangeOpen(void) {
    u8             index;
    u8*            panel_data;
    u8             remaining;
    MenuPanelTask* panel;
    u8*            timer;
    u8*            state_counter;

    panel_data = &g_SaveData.window_clut;
    Menu_DrawClutStrip(*panel_data);
    timer     = &g_MenuSelectValue;
    remaining = *timer - 1;
    *timer    = remaining;
    if (remaining == 0) {
        index = 0;
        panel_data += 0x607;
        while (index < Party_CountOrder(PARTY_ORDER_FIELD)) {
            panel = (MenuPanelTask*)&g_UIPanelTasks[4].active + index;
            if (g_SaveData.characters[g_CharSlot[*(panel_data + (panel->v.member.row * 3) + panel->v.member.order)]]
                    .party_flags &
                0x2) {
                panel->v.member.shaded = 1;
            }
            index += 1;
        }
        /* FAKE: the counter copy keeps retail's base register; the direct store scores 94.29%. */
        /* retail back edge: a while form needs a second register (82.19%) */
        state_counter = &g_MenuStep.state;
        *state_counter += 1;
    }
}

/* func_801DA474 */
MATCH void Menu_UpdatePartyChange(void) {
    u8*            clut;
    MenuPanelTask* frame;
    u8*            side;
    s8*            row;
    s32            next;
    s32            input;
    u8             count;
    u8             old_side;
    u8             old_row;
    u8             result;
    u16            y;

    clut = &g_SaveData.window_clut;
    Menu_DrawClutStrip(*clut);
    frame                                                = &g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME];
    frame->active                                        = 0;
    frame[1].active                                      = 0;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].pos.vx = g_PartyChangeCells[g_MenuStateSlot3][g_MenuStateSlot2].x;
    y                                                    = g_PartyChangeCells[g_MenuStateSlot3][g_MenuStateSlot2].y;
    frame->active                                        = 1;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].pos.vy = y;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].v.frame.size =
        g_PartyChangeCells[g_MenuStateSlot3][g_MenuStateSlot2].value;
    g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].v.frame.color = 1;
    if ((s8)g_MenuStateSlot7 != 0x7F) {
        u16 y2;

        g_UIPanelTasks[20].pos.vx        = g_PartyChangeCells[(s8)g_MenuStateSlot7][(s8)g_MenuStateSlot4].x;
        y2                               = g_PartyChangeCells[(s8)g_MenuStateSlot7][(s8)g_MenuStateSlot4].y;
        g_UIPanelTasks[20].active        = 1;
        g_UIPanelTasks[20].pos.vy        = y2;
        g_UIPanelTasks[20].v.frame.size  = g_PartyChangeCells[(s8)g_MenuStateSlot7][(s8)g_MenuStateSlot4].value;
        g_UIPanelTasks[20].v.frame.color = 0;
    }
    if (g_PartyChangeSelectedChar == GAME_NONE) {
        D_801484CC = 0x60;
    } else {
        s32 offset;
        u8* name;

        offset = g_CharSlot[g_PartyChangeSelectedChar] * PARTY_RECORD_STRIDE;
        name   = clut + 0x15;
        UI_MessageSetVariable(0, 5, name + offset);
        D_801484CC = 0x61;
    }
    input    = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    count    = Party_CountOrder(PARTY_ORDER_FIELD);
    side     = (u8*)&g_MenuStateSlot2;
    old_side = *side;
    old_row  = g_MenuStateSlot3;
    if ((input & (PADLright | PADLleft)) && g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.row != 0) {
        *side = old_side ^ 1;
    }
    if (g_MenuStateSlot2 == 0) {
        if (count - 1 < g_MenuStateSlot3) {
            g_MenuStateSlot3 = count - 1;
        }
    } else if (g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.row - 1 < g_MenuStateSlot3) {
        g_MenuStateSlot3 = g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.row - 1;
    }
    if (input & PADLup) {
        row = &g_MenuStateSlot3;
        *row -= 1;
        if (*row < 0) {
            *row = g_MenuStateSlot2 == 0 ? count - 1 : g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.row - 1;
        }
    } else if (input & PADLdown) {
        s8* down = &g_MenuStateSlot3;

        next = ++*down;
        if ((g_MenuStateSlot2 == 0 && count - 1 < next) ||
            (g_MenuStateSlot2 != 0 && g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.row - 1 < next)) {
            g_MenuStateSlot3 = 0;
        }
    }
    if (old_side != (u8)g_MenuStateSlot2 || old_row != (u8)g_MenuStateSlot3) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        s8* pick = (s8*)&g_MenuStateSlot4;

        if (*pick == 0x7F) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            *pick            = g_MenuStateSlot2;
            g_MenuStateSlot7 = g_MenuStateSlot3;
            return;
        }
        result                    = Menu_SwapPartyMembers();
        g_PartyChangeSelectedChar = result;
        SND_SEPlay(result == GAME_NONE ? EMI_SE_ID(SND_BANK_COMMON, 3) : EMI_SE_ID(SND_BANK_COMMON, 7));
        g_MenuStateSlot4 = 0x7F;
        g_MenuStateSlot7 = 0x7F;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        s8* pick;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        pick = (s8*)&g_MenuStateSlot4;
        if (*pick != 0x7F) {
            *pick            = 0x7F;
            g_MenuStateSlot7 = 0x7F;
            return;
        }
        g_MenuSelectValue                                    = 5;
        g_UIPanelTasks[MENU_START_PANEL_CURSOR_FRAME].active = 0;
        g_UIPanelTasks[20].active                            = 0;
        g_UIPanelTasks[12].state                             = 1;
        g_MenuPhaseState += 1;
    }
}

/* func_801DA8E0 */
MATCH void Menu_PartyChangeClose(void) {
    u8* timer;
    u8  i;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    timer = &g_MenuSelectValue;
    if (TIMER_EXPIRED(*timer)) {
        i = 0;
        while (i < Party_CountOrder(PARTY_ORDER_FIELD)) {
            g_UIPanelTasks[i + 4].v.member.shaded = 0;
            i++;
        }
        timer = &g_MenuStep.sub_step;
        *timer -= 2;
    }
}

/* func_801DA984 */
MATCH void Menu_ClosePartyScreen(void) {
    u8* counter;
    u8  count;
    u8  value;
    u8  i;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    counter  = &g_MenuSelectValue;
    count    = *counter - 1;
    *counter = count;
    if (count == 0) {
        Menu_StartCloseFormationPanels();
        i     = 0;
        value = 4;
        for (; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
            g_UIPanelTasks[i + 4].state = value;
        }
        g_UIPanelTasks[7].state  = 2;
        g_UIPanelTasks[8].state  = 2;
        g_UIPanelTasks[9].state  = 2;
        g_UIPanelTasks[10].state = 2;
        g_MenuSelectValue        = 5;
        g_MenuStep.step          = MENU_START_STEP_MAIN;
        g_MenuStep.sub_step      = 0;
    }
}

/* func_801DAA68 */
MATCH void Menu_OpenFormationScreen(void) {
    u8*            record;
    MenuPanelTask* panels;
    MenuPanelTask* panel;
    u8             i;

    record = &g_UIPanelTasks[11].active;
    panels = (MenuPanelTask*)(record + 8 * sizeof(MenuPanelTask));
    i      = 0;
    FAKE(record++; record--);
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].panel        = 6;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].mode         = MENU_START_MODE_MESSAGE;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].state        = 2;
    record[0]                                                 = 1;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].pos.vx       = 20;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].pos.vy       = 16;
    g_UIPanelTasks[MENU_START_PANEL_DESCRIPTION].u.message.id = 0;
    while (i < 2) {
        /* FAKE: retail adds the panel offset and `panels` in this operand order; plain forms swap it. */
        panel = (MenuPanelTask*)(i * sizeof(MenuPanelTask) + (uptr)panels);
        i++;
        panel->panel        = 6;
        panel->mode         = MENU_START_MODE_CURSOR_FRAME;
        panel->active       = 0;
        panel->v.frame.size = 0;
    }

    i = 0;
    while (i < (u8)Party_CountOrder(PARTY_ORDER_FIELD)) {
        panel                  = &g_UIPanelTasks[i + 4];
        panel->v.member.order  = i;
        panel->panel           = 6;
        panel->mode            = 0;
        panel->state           = 0;
        panel->active          = 1;
        panel->pos.vx          = 17;
        panel->pos.vy          = i * 54 + 62;
        panel->v.member.row    = 1;
        panel->v.member.shaded = 0;
        i++;
    }

    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_OpenFormation();
    g_MenuStep.sub_step = 2;
    g_MenuStep.state    = 0;
    g_MenuSelectValue   = 5;
}

/* Menu_DrawWindowClutStrip */
/* func_801DABE0 */
MATCH static void Menu_DrawWindowClutStrip(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
}

/* func_801DAC08 */
MATCH static void Menu_SwapPartyBytes(u8* first, u8* second) {
    Menu_SwapEntries(first, second);
}

/* func_801DAC1C */
MATCH static void Menu_OpenFormation(void) {
    u8*            table;
    MenuPanelTask* panel;
    u8             count;
    s32            has_member;
    u8             row;
    u8             col;
    u8             panel_index;
    u32            bit;
    u32            limit;
    u8             group_base;

    count = Party_CountOrder(PARTY_ORDER_FIELD);
    switch (count) {
        case 1:
            group_base = 0;
            limit      = 1;
            break;
        case 2:
            group_base = 1;
            limit      = 3;
            break;
        case 3:
        default:
            group_base = 4;
            limit      = 6;
            break;
    }
    bit         = 1;
    panel_index = 0;
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            has_member = row < count;
            table      = g_FormationCells[row];
            if (col == 0 && has_member) {
                table[0] = 1;
            } else {
                table[col] = 0;
            }
            if (col != 0) {
                if ((bit & g_SaveData.party.menu_flags) != 0 && panel_index < limit) {
                    table[col]               = 1;
                    panel                    = &g_UIPanelTasks[MENU_PANEL_CARD_FIRST] + panel_index;
                    panel->panel             = 6;
                    panel->mode              = MENU_START_MODE_FORMATION;
                    panel->state             = 2;
                    panel->pos.vx            = (col - 1) * 0x4B + 0x140;
                    panel->v.formation.index = group_base + panel_index;
                    panel->active            = 1;
                    panel->pos.vy            = row * 0x36 + 0x3E;
                    panel->v.vars[3]         = panel_index;
                    panel->v.formation.blink = 0;
                    panel->u.addr.cells[0]   = 0xE00;
                } else {
                    table[col] = 0;
                }
                panel_index++;
                bit *= 2;
            }
        }
    }
    g_FormationPickColumn   = 0x7F;
    g_FormationPickRow      = 0x7F;
    g_FormationCursorColumn = 0;
    g_FormationCursorRow    = 0;
    g_FormationColumn       = (g_SaveData.party.formation & 1) + 1;
    g_FormationRow          = (u8)g_SaveData.party.formation >> 1;
}

/* Menu_OpenPartyChange: lists the joined characters outside the field party and opens the party change panel */
/* func_801DAE14 */
MATCH static void Menu_OpenPartyChange(u16 buttons) {
    s32 count;
    u8  n;
    s32 i;
    s32 j;

    count                                                    = Party_CountOrder(PARTY_ORDER_FIELD);
    n                                                        = count;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.row = 0;
    for (i = 0; i < CHAR_INDEX_COUNT; i++) {
        if (g_SaveData.characters[i].party_flags & PARTY_FLAG_JOINED) {
            for (j = 0; j < n; j++) {
                if (g_SaveData.characters[i].character_id == g_SaveData.party.order[PARTY_ORDER_FIELD][j]) {
                    break;
                }
            }
            if (j == n) {
                g_PartyChangeReserveIds[g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.row++] =
                    g_SaveData.characters[i].character_id;
            }
        }
    }

    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].active = 1;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].panel  = 6;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].mode   = 0x13;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].state  = 2;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].pos.vx = SCREEN_WIDTH;
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].pos.vy = 0x3B;
    D_80148500                                       = g_PartyChangeReserveIds;

    for (i = 0; i < n; i++) {
        g_PartyChangeSlotFlags[i].active = 1;
    }
    for (; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
        g_PartyChangeSlotFlags[i].active = 0;
    }

    for (i = 0; i < g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.row; i++) {
        g_PartyChangeSlotFlags[i].reserve = 1;
    }
    /* Retail tests the same count again, which the loop above has already reached. */
    for (; i < g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.row; i++) {
        g_PartyChangeSlotFlags[i].reserve = 0;
    }

    g_MenuStateSlot4          = 0x7F;
    g_MenuStateSlot7          = 0x7F;
    g_MenuStateSlot2          = 0;
    g_MenuStateSlot3          = 0;
    g_PartyChangeSelectedChar = 0xFF;
}

/* func_801DB04C */
MATCH static u8 Menu_SwapPartyMembers(void) {
    u8  i;
    u8  temp;
    u8  member;
    u8  reserve;
    u8  row;
    s32 from;
    s32 to;
    s8* order;

    order = &g_MenuStateSlot2;
    if (*order == order[2]) {
        if (*order == 0) {
            temp = g_UIPanelTasks[(&g_MenuStateSlot2)[1] + 4].v.member.shaded;
            g_UIPanelTasks[(&g_MenuStateSlot2)[1] + 4].v.member.shaded =
                g_UIPanelTasks[(&g_MenuStateSlot2)[5] + 4].v.member.shaded;
            g_UIPanelTasks[(&g_MenuStateSlot2)[5] + 4].v.member.shaded = temp;
            Menu_SwapPartyBytes(&g_SaveData.party.order[PARTY_ORDER_FIELD][(&g_MenuStateSlot2)[1]],
                                &g_SaveData.party.order[PARTY_ORDER_FIELD][(&g_MenuStateSlot2)[5]]);
            for (i = 0; i < 4; i++) {
                temp                                           = s_SkillOrderCursors[(&g_MenuStateSlot2)[1]][i];
                s_SkillOrderCursors[(&g_MenuStateSlot2)[1]][i] = s_SkillOrderCursors[(&g_MenuStateSlot2)[5]][i];
                s_SkillOrderCursors[(&g_MenuStateSlot2)[5]][i] = temp;
            }
            for (i = 0; i < 6; i++) {
                temp                                          = s_SkillOrderTypes[(&g_MenuStateSlot2)[1]][i];
                s_SkillOrderTypes[(&g_MenuStateSlot2)[1]][i]  = s_SkillOrderTypes[(&g_MenuStateSlot2)[5]][i];
                s_SkillOrderTypes[(&g_MenuStateSlot2)[5]][i]  = temp;
                temp                                          = s_SkillOrderGroups[(&g_MenuStateSlot2)[1]][i];
                s_SkillOrderGroups[(&g_MenuStateSlot2)[1]][i] = s_SkillOrderGroups[(&g_MenuStateSlot2)[5]][i];
                s_SkillOrderGroups[(&g_MenuStateSlot2)[5]][i] = temp;
            }
        } else {
            Menu_SwapPartyBytes(&g_PartyChangeReserveIds[(&g_MenuStateSlot2)[1]],
                                &g_PartyChangeReserveIds[(&g_MenuStateSlot2)[5]]);
        }
        return 0xFF;
    }
    if (*order == 0) {
        row     = (&g_MenuStateSlot2)[1];
        member  = g_SaveData.party.order[PARTY_ORDER_FIELD][(&g_MenuStateSlot2)[1]];
        reserve = g_PartyChangeReserveIds[(&g_MenuStateSlot2)[5]];
    } else {
        row     = (&g_MenuStateSlot2)[5];
        member  = g_SaveData.party.order[PARTY_ORDER_FIELD][(&g_MenuStateSlot2)[5]];
        reserve = g_PartyChangeReserveIds[(&g_MenuStateSlot2)[1]];
    }
    if (g_SaveData.characters[g_CharSlot[member]].party_flags & 0x2) {
        return member;
    }
    if (g_SaveData.characters[g_CharSlot[reserve]].party_flags & 0x2) {
        return reserve;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
    for (i = 0; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
        if (g_SaveData.party.order[PARTY_ORDER_FIELD][i] == member) {
            g_SaveData.party.order[PARTY_ORDER_FIELD][i] = reserve;
        }
        if (g_SaveData.party.order[PARTY_ORDER_BATTLE][i] == member) {
            g_SaveData.party.order[PARTY_ORDER_BATTLE][i] = reserve;
        }
    }
    /* FAKE: retail reads g_UIPanelTasks[MENU_START_PANEL_COMMANDS].v.commands.row as u8[]. */
    for (i = 0; i < (&g_UIPanelTasks[12].v.commands.row)[0]; i++) {
        if (g_PartyChangeReserveIds[i] == reserve) {
            g_PartyChangeReserveIds[i] = member;
        }
    }
    for (i = 0; i < 4; i++) {
        s_SkillOrderCursors[row][i] = 0;
    }
    for (i = 0; i < 6; i++) {
        s_SkillOrderTypes[row][i]  = 0;
        s_SkillOrderGroups[row][i] = 0;
    }
    return 0xFF;
}

/* func_801DB510 */
MATCH static void Menu_StartCloseFormationPanels(void) {
    g_UIPanelTasks[MENU_START_PANEL_COMMANDS].active = 0;
    D_80148504.active                                = 0;
    g_UIPanelTasks[14].active                        = 0;
    D_8014854C                                       = 0;
    g_UIPanelTasks[16].active                        = 0;
    g_UIPanelTasks[17].active                        = 0;
    D_801485B8                                       = 0;
}

/* func_801DB550 */
MATCH void Menu_StartStep8(void) {
    SYS_DISPATCH_BYTE(g_MenuStartStep8SubStepHandlers, g_MenuStep.sub_step);
}

/* func_801DB58C */
MATCH void Menu_DoNothing(void) {
}

/* func_801DB594 */
MATCH void Menu_StartStep8Idle1(void) {
}

/* func_801DB59C */
MATCH void Menu_StartStep8Idle2(void) {
}

/* func_801DB5A4 */
MATCH void Menu_StartStep8Idle3(void) {
}

/* func_801DB5AC */
MATCH void Menu_UpdateConfig(void) {
    SYS_DISPATCH_BYTE(g_MenuConfigScreenSubStepHandlers, g_MenuStep.sub_step);
}

/* func_801DB5E8 */
MATCH void Menu_ConfigScreenOpen(void) {
    u8 state;
    u8 pending;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    state                  = g_MenuPhaseSubStep;
    pending                = g_MenuSelectRow;
    g_MenuSelectValue      = 5;
    g_MenuPhaseState       = 0;
    D_80148653             = 2;
    g_MenuSelectRow        = 0;
    g_MenuPhaseSubStep     = state + 1;
    g_StartSavedCampCursor = pending;
}

/* func_801DB65C */
MATCH void Menu_ConfigScreenUpdate(void) {
    Menu_RunConfigStep();
}

/* func_801DB67C */
MATCH void Menu_ConfigScreenClose(void) {
    u8  i;
    u8  value;
    s16 offset;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    i      = 0;
    value  = 4;
    offset = -0x96;
    for (; i < Party_CountOrder(PARTY_ORDER_FIELD); i++) {
        g_UIPanelTasks[i + 4].state  = value;
        g_UIPanelTasks[i + 4].pos.vx = offset;
    }
    g_UIPanelTasks[7].state  = 2;
    g_UIPanelTasks[8].state  = 2;
    g_UIPanelTasks[9].state  = 2;
    g_UIPanelTasks[10].state = 2;
    g_MenuSelectValue        = 0;
    g_MenuStep.step          = MENU_START_STEP_MAIN;
    g_MenuStep.sub_step      = 0;
    g_MenuStep.state         = 0;
    g_MenuSelectRow          = g_StartSavedCampCursor;
}
