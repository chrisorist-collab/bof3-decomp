/* The config screen steps: header, options and buttons. */
#include "start_08.h"
#include "hooks/online.h"

/* func_801E1680 */
MATCH void Menu_RunConfigStep(void) {
#ifdef BOF3_GODOT_ONLINE
    Online_SetupInput();
#endif
    SYS_DISPATCH_BYTE(g_MenuConfigStepHandlers, g_MenuStep.state);
}

/* func_801E16BC */
MATCH void Menu_ConfigOpen(void) {
    SYS_DISPATCH_BYTE(g_MenuConfigOpenStepHandlers, g_MenuConfigStep);
}

/* func_801E16F8 */
MATCH void Menu_ConfigFadeIn(void) {
    UI_ModeSet(UI_MODE_FADE_IN);
    g_MenuSelectRow = 0;
    g_MenuConfigStep += 1;
}

/* func_801E1734 */
MATCH void Menu_ConfigShow(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_SaveData.window_style);
    Menu_DrawConfigWindow(0x1C, 0x40);
    Menu_DrawConfigCommandRow(0xFF, 0x70, 0x26);
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuSelectValue = 0;
        g_MenuConfigStep  = 0;
        g_MenuPhaseState += 1;
    }
}

/* func_801E17D0 */
MATCH void Menu_ConfigSlideIn(void) {
    u8 next;

    g_MenuSelectRow = 0;
    if (g_MenuSelectValue == 5) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x10 - g_MenuSelectValue * 0x10) & 0xFFF0, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT,
                       g_SaveData.window_style);
    Menu_DrawConfigWindow((g_MenuSelectValue << 6) | 0x1C, 0x40);
    Menu_DrawConfigCommandRow(0xFF, 0x70, 0x26 - g_MenuSelectValue * 0x10);
    next              = g_MenuSelectValue - 1;
    g_MenuSelectValue = next;
    if (next == 0) {
        g_MenuSelectValue = 0;
        g_MenuConfigStep  = 0;
        g_MenuPhaseState += 1;
    }
}

/* func_801E18D0 */
MATCH void Menu_ConfigChooseHeader(void) {
    s32 pressed;

    g_MenuSelectValue = 0;
    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_SaveData.window_style);
    WinDrawCueText(28, 19, (u16)((s8)g_MenuSelectRow + 0xBC));
    Menu_DrawConfigWindow(0x1C, 0x40);
    Menu_DrawConfigCommandRow(0xFF, 0x70, 0x26);
    UI_CursorDraw((((s8)g_MenuSelectRow * 0x30) + 0x76) & 0xFFFE, 42, 0);
    pressed = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & INPUT_DIRECTIONAL);
    if (pressed & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        /* Retail reads this byte signed for the toggle test. */
        if (LOB(g_MenuSelectRow) == 0) {
            g_MenuSelectRow = 1;
        } else {
            g_MenuSelectRow = 0;
        }
    }
    if (pressed & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_MenuSelectRow = 7;
        g_MenuPhaseState += 1;
        return;
    }
    if (pressed & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_MenuSelectRow = 2;
        g_MenuPhaseState += 1;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CONFIRM]) {
        s8* mode = (s8*)&g_MenuSelectRow;

        if (*mode == 0) {
            if (g_GameMode != GAME_MODE_FIELD) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            }
            g_MenuConfigStep  = 0;
            g_MenuSelectValue = 0;
            g_MenuPhaseState += 3;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        Menu_DrawConfigCommandRow((u8)*mode, 0x70, 0x26);
        UI_CursorDraw(((*mode * 0x30) + 0x76) & 0xFFFE, 42, 0);
        g_SaveData.message_speed        = 1;
        g_InputMasks[INPUT_SLOT_SPEAK]  = PADRdown | PADL2 | PADR2;
        g_InputMasks[INPUT_SLOT_MOVE]   = PADRright;
        g_InputMasks[INPUT_SLOT_ACTION] = PADRup;
        g_InputMasks[INPUT_SLOT_MENU]   = PADRleft;
        g_InputMasks[INPUT_SLOT_VIEW]   = PADR1;
        g_SaveData.window_style         = 0;
        g_SaveData.window_clut          = 0;
        g_SndMono                       = 0;
        g_SndBGMMuted                   = 0;
        g_BattlePanelOff                = 0;
        g_SaveData.auto_run             = 0;
        g_InputMasks[INPUT_SLOT_CHANGE] = PADL1;
        return;
    }
    if (g_GameMode == GAME_MODE_FIELD) {
        if (g_PadStates[0].pressed & PADstart) {
            goto advance;
        }
    } else if (g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CANCEL]) {
        goto advance; /* Shared advance block, as in retail. */
    }
    return;
advance:
    if (g_GameMode != GAME_MODE_FIELD) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    g_MenuSelectValue = 0;
    g_MenuConfigStep  = 0;
    g_MenuPhaseState += 3;
}

typedef enum MenuConfigRow {
    MENU_CONFIG_ROW_MESSAGE_SPEED = 0,
    MENU_CONFIG_ROW_WINDOW_STYLE  = 1,
    MENU_CONFIG_ROW_WINDOW_COLOR  = 2,
    MENU_CONFIG_ROW_SOUND_MODE    = 3,
    MENU_CONFIG_ROW_AUTO_RUN      = 4,
    MENU_CONFIG_ROW_BUTTONS       = 5,
} MenuConfigRow;

/* Settings list: draws the selected row, applies the row's toggle, then moves the selection. */
/* func_801E1C20 */
MATCH void Menu_ConfigChooseOption(void) {
    u8*  selection;
    u8*  option;
    u8*  timer;
    u8*  step;
    u16* pad;
    u8   next;
    s32  input;

    selection = &g_MenuSelectRow;
    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_SaveData.window_style);
    WinDrawCueText(28, 19, (u16)((s8)*selection + 0xBC));
    Menu_DrawConfigWindow(0x1C, 0x40);
    Menu_DrawConfigCommandRow(*selection, 0x70, 0x26);
    switch ((s8)*selection - 2) {
        case MENU_CONFIG_ROW_MESSAGE_SPEED:
            if (g_PadStates[0].pressed & PADLright) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_SaveData.message_speed;
                next    = *option + 1;
                *option = next;
                if ((s8)next >= 3) {
                    *option = 0;
                }
            } else if (g_PadStates[0].pressed & PADLleft) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_SaveData.message_speed;
                next    = *option - 1;
                *option = next;
                if ((s8)next < 0) {
                    *option = 2;
                }
            }
            break;
        case MENU_CONFIG_ROW_WINDOW_STYLE:
            if (g_PadStates[0].pressed & PADLright) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_SaveData.window_style;
                next    = *option + 1;
                *option = next;
                if ((s8)next >= 4) {
                    *option = 0;
                }
            } else if (g_PadStates[0].pressed & PADLleft) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_SaveData.window_style;
                next    = *option - 1;
                *option = next;
                if ((s8)next < 0) {
                    *option = 3;
                }
            }
            break;
        case MENU_CONFIG_ROW_WINDOW_COLOR:
            if (g_PadStates[0].pressed & PADLleft) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_SaveData.window_clut;
                next    = *option - 1;
                *option = next;
                if ((s8)next < 0) {
                    *option = 3;
                }
            } else if (g_PadStates[0].pressed & PADLright) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_SaveData.window_clut;
                next    = *option + 1;
                *option = next;
                if ((s8)next >= 4) {
                    *option = 0;
                }
            }
            break;
        case MENU_CONFIG_ROW_SOUND_MODE:
            if (g_PadStates[0].pressed & (PADLright | PADLleft)) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_SndMono_nv;
                next    = *option ^ 1;
                *option = next;
                if (next == 0) {
                    SsSetStereo();
                } else {
                    SsSetMono();
                }
            }
            break;
        case MENU_CONFIG_ROW_AUTO_RUN:
            if (g_PadStates[0].pressed & (PADLright | PADLleft)) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                option  = &g_SaveData.auto_run;
                next    = *option ^ 1;
                *option = next;
            }
            break;
        case MENU_CONFIG_ROW_BUTTONS:
            if (g_PadStates[0].pressed & (g_InputMasks[MENU_INPUT_CONFIRM] | PADLright | PADLleft)) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                g_MenuSelectRow = 8;
                g_MenuPhaseState++;
                return;
            }
            break;
    }
    pad   = &g_PadStates[0].pressed;
    input = INPUT_REPEATED(*pad, INPUT_DIRECTIONAL);
    if (input & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_MenuSelectValue = 0;
        g_MenuSelectRow--;
        if ((s8)g_MenuSelectRow < 2) {
            g_MenuSelectRow = 0;
            g_MenuPhaseState--;
        }
    } else if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_MenuSelectValue = 0;
        g_MenuSelectRow++;
        if ((s8)g_MenuSelectRow >= 8) {
            g_MenuSelectRow = 0;
            g_MenuPhaseState--;
        }
    } else if (*pad & (g_InputMasks[MENU_INPUT_CANCEL] | PADstart)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        step            = &g_MenuPhaseState;
        g_MenuSelectRow = 0;
        (*step)--;
    }
    timer = &g_MenuSelectValue;
    if (*timer < 3) {
        (*timer)++;
    }
}

/* Settings screen: draws the option rows and rebinds a pressed button to its input slot. */
/* func_801E206C */
MATCH void Menu_ConfigChooseButtons(void) {
    u8* cursor;
    u8* row;
    s32 cue;
    s32 buttons; /* the pressed actions, reduced to the first one; then the repeated directions */
    s32 pressed; /* the pressed actions before the reduction */
    u16 scan;    /* the pressed actions, scanned for the first one */
    s32 i;
    u8* step;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_SaveData.window_style);
    Menu_DrawConfigWindow(0x1C, 0x40);
    cursor = &g_MenuSelectRow;
    Menu_DrawConfigCommandRow(*cursor, 0x70, 0x26);
    cue = (s8)*cursor;
    if (cue != 9) {
        cue += 0xBC;
        cue = (u16)cue;
        WinDrawCueText(28, 19, cue);
    } else {
        WinDrawCueText(28, 19, (g_SaveData.auto_run == 0) ? 0xC5 : 0xCA);
    }
    Menu_DrawButtonConfigWindow(0xA8, 0x62);
    UI_CursorDraw(176, (((s8)g_MenuSelectRow - 8) * 0x12 + 0x6A) & 0xFFFE, 0);
    buttons = g_PadStates[0].pressed & (PADRup | PADRdown | PADRleft | PADRright | PADL1 | PADR1);
    pressed = (u16)buttons;
    if (pressed != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_InputMasks[INPUT_SLOT_SPEAK] &= ~(PADL2 | PADR2);
        g_InputMasks[INPUT_SLOT_CONFIRM] &= ~(PADL2 | PADR2);
        scan = pressed;
        for (i = 0; i < 16; i++) {
            if ((scan >> i) & 1) {
                i += 1;
                break;
            }
        }
        for (; i < 16; i++) {
            buttons &= ~(1 << i);
        }
        for (i = 0; i < 6; i++) {
            if (g_InputMasks[g_MenuConfigInputSlots[i]] & buttons) {
                break;
            }
        }
        if (i != 6) {
            g_InputMasks[g_MenuConfigInputSlots[i]] = g_InputMasks[g_MenuConfigInputSlots[(s8)g_MenuSelectRow - 8]];
        }
        g_InputMasks[g_MenuConfigInputSlots[(s8)g_MenuSelectRow - 8]] = buttons;
        g_InputMasks[INPUT_SLOT_SPEAK] |= PADL2 | PADR2;
        g_InputMasks[INPUT_SLOT_CONFIRM] |= PADL2 | PADR2;
    }
    buttons = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (buttons & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        row  = &g_MenuSelectRow;
        *row = *row - 1;
        if ((s8)*row < 8) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
            *row = 0xD;
        }
    } else if (buttons & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        row  = &g_MenuSelectRow;
        *row = *row + 1;
        if ((s8)*row >= 0xE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
            *row = 8;
        }
    } else if (g_PadStates[0].pressed & (PADLright | PADLleft)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_MenuSelectRow  = 7;
        g_MenuPhaseState = g_MenuPhaseState - 1;
    } else if (g_PadStates[0].pressed & PADstart) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        step            = &g_MenuPhaseState;
        g_MenuSelectRow = 0;
        *step           = *step - 2;
    }
}

/* func_801E2408 */
MATCH void Menu_ConfigClose(void) {
    SYS_DISPATCH_BYTE(g_MenuConfigCloseStepHandlers, g_MenuConfigStep);
}

/* func_801E2444 */
MATCH void Menu_ConfigSlideOut(void) {
    u8* level;
    u8  value;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    if (g_GameMode == GAME_MODE_FIELD) {
        Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_SaveData.window_style);
        Menu_DrawConfigWindow(0x1C, 0x40);
        Menu_DrawConfigCommandRow(0, 0x70, 0x26);
        UI_ModeSet(UI_MODE_FADE_OUT);
        D_8014865F = 0x1E;
        g_MenuConfigStep += 1;
        return;
    }
    level = &g_MenuSelectValue;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x10 - *level * 0x10) & 0xFFF0, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT,
                       g_SaveData.window_style);
    Menu_DrawConfigWindow((*level << 6) | 0x1C, 0x40);
    Menu_DrawConfigCommandRow(0, 0x70, 0x26 - *level * 0x10);
    value  = *level + 1;
    *level = value;
    if (value == 5) {
        g_MenuPhaseSubStep += 1;
    }
}

/* The new game start: the countdown, then the first scene. */

/* func_801E2584 */
MATCH void Menu_StartNewGame(void) {
    u32* p;
    u8*  counter;
    u8   count;
    s32  i;

#ifdef BOF3_GODOT_ONLINE
    if (Online_ConfigComplete()) {
        Menu_DrawClutStrip(g_SaveData.window_clut);
        Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_SaveData.window_style);
        Menu_DrawConfigWindow(0x1C, 0x40);
        Menu_DrawConfigCommandRow(0, 0x70, 0x26);
        if (Online_SetupStage() == SETUP_RETRY) {
            static u8 retry[] = "Confirm" T_SP "to" T_SP "retry" T_SP "ONLINE";
            UI_TextDraw(28, 21, UI_TEXT_NORMAL, sizeof(retry) - 1, retry);
        }
        return;
    }
#endif
    counter  = &D_8014865F;
    count    = *counter;
    *counter = count - 1;
    if (count == 0) {
        g_SceneStep[0]     = 0;
        g_GameArea.area_id = 0xFFFF;
        Scene_Start(SCENARIO_NEW_GAME);
        i = 0x13;
        p = (u32*)(g_SceneStep + 0x636);
        for (; i >= 0; i--) {
            *p = 0;
            p -= 2;
        }
        SYS_ThreadReplace(Game_UpdateMain);
    }
    if (WINDOW_EFFECT_BUSY()) {
        Menu_DrawClutStrip(g_SaveData.window_clut);
        Menu_DrawHeaderBar(MENU_HEADER_X, 16, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, g_SaveData.window_style);
        Menu_DrawConfigWindow(0x1C, 0x40);
        Menu_DrawConfigCommandRow(0, 0x70, 0x26);
    }
}
