/* The shop step 9 screens. */
#include "shop_00.h"

static void Shop_InitStep9MainPanels(void);
static void Shop_InitStep9DetailPanels(void);

/* func_801E200C */
MATCH void Shop_UpdateStep9(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9SubStepHandlers, g_MenuStep.sub_step);
}

/* func_801E2048 */
MATCH void Shop_UpdateStep9Sub0(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9Sub0StepHandlers, g_MenuStep.state);
}

/* func_801E2084 */
MATCH void Shop_Step9Sub0Step0(void) {
    u8 count;

    Shop_InitStep9MainPanels();
    count             = g_MenuPhaseState;
    g_MenuSelectValue = 6;
    g_MenuPhaseState  = count + 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
}

/* func_801E20CC */
MATCH void Shop_Step9Sub0Step1(void) {
    volatile u8* timer;
    u8           temp;
    u8           count;

    timer  = &g_MenuSelectValue;
    temp   = *timer - 1;
    *timer = temp;
    if (temp == 0) {
        count              = g_MenuPhaseSubStep;
        g_MenuPhaseState   = 0;
        g_MenuPhaseSubStep = count + 1;
    }
}

/* func_801E2114 */
MATCH void Shop_UpdateStep9Sub1(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9Sub1StepHandlers, g_MenuStep.state);
}

/* func_801E2150 */
MATCH void Shop_Step9Sub1Step0(void) {
    s32 buttons;
    u16 pad;
    u8  next;
    u8  row;

    g_ShopHeaderMessageId            = 0x32;
    g_UIPanelTasks[21].active        = 1;
    g_UIPanelTasks[8].v.stock.dimmed = 0;
    g_UIPanelTasks[21].pos.vx        = g_UIPanelTasks[1].pos.vx + 4;
    g_UIPanelTasks[21].pos.vy =
        g_UIPanelTasks[1].pos.vy + (g_UIPanelTasks[1].v.rows.cursor - g_UIPanelTasks[1].v.rows.first) * 0xD + 0x1A;
    buttons = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    row     = g_UIPanelTasks[1].v.rows.cursor;
    if (buttons & PADLup) {
        if (row != 0) {
            g_UIPanelTasks[1].v.rows.cursor = row - 1;
        }
        if (g_UIPanelTasks[1].v.rows.cursor < g_UIPanelTasks[1].v.rows.first) {
            g_UIPanelTasks[1].v.rows.scroll = 0xF0;
        }
    } else if (buttons & PADLdown) {
        if (row < 16) {
            g_UIPanelTasks[1].v.rows.cursor = row + 1;
        }
        if (g_UIPanelTasks[1].v.rows.cursor >= g_UIPanelTasks[1].v.rows.first + 9) {
            g_UIPanelTasks[1].v.rows.scroll = 0x10;
        }
    } else if (buttons & PADL1) {
        if (g_UIPanelTasks[1].v.rows.first == 0) {
            g_UIPanelTasks[1].v.rows.cursor = 0;
        } else if (g_UIPanelTasks[1].v.rows.first < 9) {
            g_UIPanelTasks[1].v.rows.cursor -= g_UIPanelTasks[1].v.rows.first;
            g_UIPanelTasks[1].v.rows.first = 0;
        } else {
            g_UIPanelTasks[1].v.rows.cursor -= 9;
            g_UIPanelTasks[1].v.rows.first -= 9;
        }
    } else if (buttons & PADR1) {
        if (g_UIPanelTasks[1].v.rows.first == 8) {
            g_UIPanelTasks[1].v.rows.cursor = 0x10;
        } else {
            next                            = row + 8;
            g_UIPanelTasks[1].v.rows.cursor = next - g_UIPanelTasks[1].v.rows.first;
            g_UIPanelTasks[1].v.rows.first  = 8;
        }
    }
    if (row != g_UIPanelTasks[1].v.rows.cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    if (g_UIPanelTasks[1].v.rows.scroll == 0) {
        pad = g_PadStates[0].pressed;
        if (pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
            if (g_UIPanelTasks[1].flags != GAME_NONE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
                Shop_InitStep9DetailPanels();
                g_UIPanelTasks[1].state   = 3;
                g_UIPanelTasks[21].active = 0;
                g_MenuSelectValue         = 8;
                g_MenuPhaseState += 1;
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            }
        } else if (pad & g_InputMasks[MENU_INPUT_CANCEL]) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            g_UIPanelTasks[0].state   = 1;
            g_UIPanelTasks[1].state   = 1;
            g_UIPanelTasks[21].active = 0;
            g_MenuSelectValue         = 0xA;
            g_MenuPhaseState          = 0;
            g_MenuPhaseSubStep += 1;
        }
    }
}

/* func_801E2474 */
MATCH void Shop_Step9Sub1Step1(void) {
    u8* counter;
    u8  count;

    g_ShopHeaderMessageId         = g_UIPanelTasks[1].flags + 0x122;
    g_UIPanelTasks[1].v.rows.mark = g_UIPanelTasks[1].v.rows.cursor;

    counter = &g_MenuSelectValue;
    count   = *counter;
    if (count != 0) {
        *counter = count - 1;
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        g_UIPanelTasks[1].state       = 2;
        g_UIPanelTasks[2].state       = 1;
        g_UIPanelTasks[3].state       = 1;
        g_UIPanelTasks[1].v.rows.mark = 0x7F;
        *counter                      = 8;
        g_MenuPhaseState++;
    }
}

/* func_801E254C */
MATCH void Shop_Step9Sub1Step2(void) {
    volatile u8* timer;
    u8           temp;

    timer  = &g_MenuSelectValue;
    temp   = *timer - 1;
    *timer = temp;
    if (temp == 0) {
        g_MenuPhaseState -= 2;
    }
}

/* func_801E2590 */
MATCH void Shop_UpdateStep9Sub2(void) {
    SYS_DISPATCH_BYTE(g_ShopStep9Sub2StepHandlers, g_MenuStep.state);
}

/* func_801E25CC */
MATCH void Shop_Step9Sub2Step0(void) {
    volatile u8* p;
    u8           val;

    SHOP_TICK_COUNTDOWN_AND_STEP();
}

/* func_801E2610 */
MATCH void Shop_Step9Sub2Step1(void) {
    u8* counter = &g_MenuStep.state;

    *counter += 1;
}

/* func_801E262C */
MATCH void Shop_Step9Sub2Step2(void) {
    g_MenuStep.step     = 1;
    g_MenuStep.sub_step = 0;
    g_MenuStep.state    = 0;
}

/* func_801E2650 */
MATCH static void Shop_InitStep9MainPanels(void) {
    u8* panel;
    s32 offset;

    panel                     = (u8*)g_UIPanelTasks;
    g_UIPanelTasks[0].panel   = 7;
    g_UIPanelTasks[0].mode    = 0;
    g_UIPanelTasks[0].state   = 2;
    panel[0]                  = 1;
    g_MenuHeaderPanelX        = 0x14;
    /* FAKE: retail reads D_80148336 as s16. */
    (LOH(g_MenuHeaderPanelY)) = -0x14;
    g_UICursorPanelMode       = 3;
    g_ShopHeaderMessageId     = 0;
    g_UICursorPanelId         = 7;
    offset                    = 20 * sizeof(MenuPanelTask);
    panel                     = panel + 21 * sizeof(MenuPanelTask);
    panel[0]                  = 0;
    g_ShopSubPanelMode        = 0xF;
    g_ShopMasterListMark      = 0x7F;
    g_MenuSubPanelX           = -0x64;
    g_ShopSubPanelId          = 7;
    g_ShopSubPanelState       = 2;
    g_ShopMasterListCursor    = 0;
    g_ShopMasterListFirst     = 0;
    g_ShopMasterListSelected  = 0;
    g_ShopMasterListScroll    = 0;
    g_MenuSubPanelY           = 0x3E;
    panel[-offset]            = 1;
}

/* File-local declarations: shop panel slot flags, type/count/source bytes and frame halfwords are not declared by this target's shop_00.h. */

/* func_801E2724 */
MATCH static void Shop_InitStep9DetailPanels(void) {
    u8* flags = g_UIPanelTailBytes;

    g_UIPanelTasks[2].panel     = 7;
    g_UIPanelTasks[2].mode      = 0x10;
    g_UIPanelTasks[2].state     = 2;
    g_MenuCommandPanelX         = SCREEN_WIDTH;
    g_MenuCommandPanelY         = 0x3F;
    g_UIPanelTasks[2].v.vars[2] = g_UIPanelTasks[1].flags;
    *flags                      = 1;
    g_UIPanelTasks[3].mode      = 0x11;
    g_UIPanelTasks[3].pos.vx    = 0xB4;
    g_UIPanelTasks[3].panel     = 7;
    g_UIPanelTasks[3].state     = 2;
    g_UIPanelTasks[3].pos.vy    = 0xF0;
    flags += sizeof(MenuPanelTask);
    *flags = 1;
}

/* File-local declaration: the panel dispatch table selected by panel-task byte 2 is owned by this translation unit. */

/* func_801E27BC */
MATCH void Shop_UpdatePanelMode(void) {
    g_ShopPanelModeHandlers[g_UIPanelCurrent->mode]();
}
