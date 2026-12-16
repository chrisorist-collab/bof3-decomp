/* The inn menu and its rest steps, and the save menu steps that follow. */
#include "shop_00.h"

/* Mode table for the shop's current menu state, indexed by the shared shop-state byte g_MenuStep.sub_step. */

/* func_801D39BC */
MATCH void Menu_UpdateInn(void) {
    SYS_DISPATCH_BYTE(g_InnSubStepHandlers, g_MenuStep.sub_step);
}

/* func_801D39F8 */
MATCH void Menu_InnOpen(void) {
    u8 count;
    u8 selection;

    /* The state byte is read before the delay counter is stored: the original schedule interleaves the two accesses in that order. */
    count              = g_MenuPhaseSubStep;
    g_MenuSelectValue  = 4;
    g_MenuPhaseSubStep = count + 1;
    g_SaveSlotCursor   = 0;
    g_MenuPhaseState   = 0;
    if (g_GameArea.request_flags == AREA_LOAD_FLAG_SHOP || g_GameArea.area_id == AREA_ID_BLACK_SHIP ||
        g_GameArea.area_id == AREA_ID_BOAT_AFTER_BLACK_SHIP || g_GameArea.area_id == AREA_ID_DESERT_ENTRANCE_CAMP) {
        selection       = g_MenuFontParam;
        g_MenuFontParam = -2;
        D_8014865F      = selection;
    }
    if (g_MenuFontParam == -2) {
        g_MenuPhaseSubStep = 3;
        g_MenuPhaseState   = 0;
    }
}

/* Step table dispatched by the shop state counter. */

/* func_801D3AA8 */
MATCH void Menu_UpdateInnMenu(void) {
    SYS_DISPATCH_BYTE(g_InnMenuStepHandlers, g_MenuStep.state);
}

/* func_801D3AE4 */
MATCH void Menu_InnMenuHeaderIn(void) {
    u8* counter;
    u8  cursor;
    u8  count;
    u8  next;

    counter = &g_MenuSelectValue;
    cursor  = *counter;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x12 - cursor * 20) & 0xFFFE, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT,
                       g_SaveData.window_style);
    count = *counter;
    count--;
    *counter = count;
    if (count == 0) {
        next              = g_MenuPhaseState;
        g_MenuYesNoCursor = 1;
        g_MenuPhaseState  = next + 1;
        if (g_MenuFontParam != -1) {
            UI_MessageRequest(MSG_SYSTEM_ASK_WHAT_TO_DO_ALT);
        }
    }
}

/* func_801D3B98 */
MATCH void Menu_InnMenuAskStay(void) {
    u8 count;

    MENU_DRAW_HEADER();
    if (g_MenuFontParam != -1) {
        TEXT_Format(g_UITextFormatBuffer, g_InnCostFormat, g_ShopStockParam * 10);
        UI_MessageSetVariable(0, 8, g_UITextFormatBuffer);
        WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0xA1);
        Menu_DrawZennyWindow(MENU_ZENNY_WINDOW_X, MENU_ZENNY_WINDOW_Y, 0, g_SaveData.zenny);
    }
    if (g_UIMessageState.flags & FRONTEND_FLAG_CONFIRM) {
        count             = g_MenuPhaseState;
        g_MenuSelectValue = 6;
        g_MenuPhaseState  = count + 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
}

/* func_801D3C9C */
MATCH void Menu_InnMenuChoiceIn(void) {
    u8* counter;
    u8  count;

    counter = &g_MenuSelectValue;
    Menu_InnDrawChoiceWindow(0x6E - *counter * 48, 0x4C);
    MENU_DRAW_HEADER();
    if (g_MenuFontParam != -1) {
        WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0xA1);
        Menu_DrawZennyWindow(MENU_ZENNY_WINDOW_X, MENU_ZENNY_WINDOW_Y, 0, g_SaveData.zenny);
    }
    count = *counter;
    count--;
    *counter = count;
    if (count == 0) {
        g_MenuPhaseState += 1;
    }
}

/* func_801D3D84 */
MATCH void Menu_InnMenuChooseStay(void) {
    u8   mode;
    u8   prev;
    u8*  rate;
    u32* gold;

    Menu_InnDrawChoiceWindow(0x6E, 0x4C);
    MENU_DRAW_HEADER();
    if (g_MenuFontParam != -1) {
        WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0xA1);
        Menu_DrawZennyWindow(MENU_ZENNY_WINDOW_X, MENU_ZENNY_WINDOW_Y, 0, g_SaveData.zenny);
    }
    prev = g_SaveSlotCursor;
    if (g_PadStates[0].pressed & PADLup) {
        mode             = prev - 1;
        g_SaveSlotCursor = mode;
        if ((s8)mode < 0) {
            g_SaveSlotCursor = 2;
        }
    } else if (g_PadStates[0].pressed & PADLdown) {
        mode             = prev + 1;
        g_SaveSlotCursor = mode;
        if (mode >= 3) {
            g_SaveSlotCursor = 0;
        }
    }
    if (prev != g_SaveSlotCursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        mode              = g_SaveSlotCursor;
        g_MenuSelectValue = 0;
        g_InnCancelled    = 0;
        if (mode == 0) {
            rate = &g_ShopStockParam;
            gold = &g_SaveData.zenny;
            if (*gold >= *rate * 10) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
                *gold -= *rate * 10;
                g_MenuPhaseState += 2;
                return;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            g_MenuPhaseState += 1;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_MenuPhaseState += 2;
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) == 0) {
        return;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    g_MenuSelectValue = 0;
    g_InnCancelled    = 1;
    g_MenuPhaseState += 2;
}

/* func_801D3FD4 */
MATCH void Menu_InnMenuNoMoney(void) {
    Menu_InnDrawChoiceWindow(0x6E, 0x4C);
    MENU_DRAW_HEADER();
    if (g_MenuFontParam != -1) {
        Menu_DrawZennyWindow(MENU_ZENNY_WINDOW_X, MENU_ZENNY_WINDOW_Y, 0, g_SaveData.zenny);
    }
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0xA2);
    if (g_PadStates[0].pressed != 0) {
        g_MenuPhaseState -= 1;
    }
}

/* func_801D408C */
MATCH void Menu_InnMenuChoiceOut(void) {
    u8* counter;
    u8* state;
    s8  count;
    s16 incr;

    counter = &g_MenuSelectValue;
    Menu_InnDrawChoiceWindow(*counter * 48 + 0x6E, 0x4C);
    MENU_DRAW_HEADER();
    if (g_MenuFontParam != -1) {
        Menu_DrawZennyWindow(MENU_ZENNY_WINDOW_X, MENU_ZENNY_WINDOW_Y, 0, g_SaveData.zenny);
    }
    count    = *counter;
    count    = count + 1;
    *counter = count;
    if ((count & BYTE_MASK) == 6) {
        if (g_InnCancelled != 0) {
            count              = g_MenuPhaseSubStep;
            *counter           = 0;
            g_MenuPhaseSubStep = count + 3;
        } else {
            if (g_SaveSlotCursor == 0) {
                *counter = 0x2D;
            } else {
                *counter = 0;
            }
            state            = &g_MenuPhaseSubStep;
            g_MenuPhaseState = 0;
            incr             = *state + 1;
            *state           = g_SaveSlotCursor + incr;
        }
    }
}

/* Step table dispatched by the shop state counter. */

/* func_801D41B0 */
MATCH void Menu_UpdateInnRest(void) {
    SYS_DISPATCH_BYTE(g_InnRestStepHandlers, g_MenuStep.state);
}

/* File-local declarations: shared fill-style byte, shop selection byte, the 4-entry result table and helpers owned by this target or the executable overlay. */

/* func_801D41EC */
MATCH void Menu_InnRestFadeOut(void) {
    s16 i;
    s16 index;
    s16 value;
    u8  count;

    MENU_DRAW_HEADER();
    if (g_MenuFontParam != -1) {
        WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0xA4);
    }
    count             = g_MenuSelectValue - 1;
    g_MenuSelectValue = count;
    if ((count & BYTE_MASK) == 0) {
        g_MenuPhaseState += 1;
        UI_ModeSet(UI_MODE_FADE_OUT);
        for (i = 0; i < 4; i++) {
            index                        = i;
            value                        = SsIsEos(0, index);
            g_CampPausedSeqTracks[index] = value;
            if (value != 0) {
                SsSepPause(0, index);
            }
        }
    }
}

/* func_801D430C */
MATCH void Menu_InnRestWaitFade(void) {
    u8* counter;

    if (WINDOW_EFFECT_IDLE()) {
        Shop_ClearScreenTile();
        counter = &g_MenuStep.state;
        *counter += 1;
    } else if (g_MenuFontParam != -1) {
        MENU_DRAW_HEADER();
        WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0xA4);
    }
}

/* func_801D43A4 */
MATCH void Menu_InnRestPlayJingle(void) {
    u8 count;

    Shop_ClearScreenTile();
    SND_XAStartStream(0, 1);
    count             = g_MenuPhaseState;
    g_MenuSelectValue = 0x96;
    g_MenuPhaseState  = count + 1;
}

/* func_801D43F0 */
MATCH void Menu_InnRestWaitJingle(void) {
    ETC_ADVANCE_CUE_AFTER_COUNTDOWN(g_MenuPhaseState);
}

/* func_801D446C */
MATCH void Menu_InnRestAskSave(void) {
    s16 i;

    MENU_DRAW_HEADER();
    if (WINDOW_EFFECT_IDLE()) {
        Shop_RestoreParty(1);
        g_MenuYesNoCursor    = 1;
        g_MenuPhaseState     = g_MenuPhaseState + 1;
        g_InputRepeatButtons = 0;
        g_InputRepeatDelay   = 0;
        if (g_MenuFontParam != -1) {
            UI_MessageRequest(MSG_SYSTEM_ASK_SAVE_MORNING);
        }
        for (i = 0; i < 4; i++) {
            if (g_CampPausedSeqTracks[i] != 0) {
                SsSepReplay(0, i);
            }
        }
    }
}

/* func_801D456C */
MATCH void Menu_InnRestWaitSaveAnswer(void) {
    s32 confirm;

    MENU_DRAW_HEADER();
    if (g_MenuFontParam != -1) {
        confirm = g_UIMessageState.flags & FRONTEND_FLAG_CONFIRM;
    } else {
        WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x1D);
        confirm = Menu_ChooseYesNo() & BYTE_MASK;
    }
    if (confirm != 0) {
        g_MenuPhaseState += 1;
    }
}

/* func_801D4614 */
MATCH void Menu_InnRestEnd(void) {
    u8 count;

    MENU_DRAW_HEADER();
    if (g_MenuYesNoCursor == 0) {
        count              = g_MenuPhaseSubStep;
        g_MenuSelectValue  = 0;
        g_MenuPhaseState   = 0;
        g_MenuPhaseSubStep = count + 2;
    } else {
        count              = g_MenuPhaseSubStep;
        g_MenuSelectValue  = 0;
        g_MenuPhaseState   = 0;
        g_MenuPhaseSubStep = count + 1;
    }
}

/* Mode table for the shop's active mode, indexed by the shared shop-state byte g_MenuStep.state. */

/* func_801D46A4 */
MATCH void SAVE_DispatchState(void) {
    SYS_DISPATCH_BYTE(g_SaveStepHandlers, g_MenuStep.state);
}

/* func_801D46E0 */
MATCH void Menu_SaveBegin(void) {
    u8* counter;
    u8  count;

    MENU_DRAW_HEADER();
    counter  = &g_MenuStep.state;
    count    = *counter;
    *counter = count + 1;
}

/* func_801D472C */
MATCH void Menu_SaveWaitCardCheck(void) {
    u8* state;
    u8  count;

    g_SaveCompleted     = 0;
    g_SavePromptMessage = SAVE_WAIT_CARD_CHECK;
    MENU_DRAW_HEADER();
    g_SaveSlotsExitFlag = 0;
    /* Pointer form: retail keeps one base register across the counter read and the store, which symbol accesses would re-materialize. */
    state               = &g_MenuStep.state;
    count               = *state;
    *state              = 0x13;
    g_MenuSelectValue   = 2;
    g_SaveNextState     = count + 1;
}

/* func_801D47AC */
MATCH void Menu_SaveCheckCards(void) {
    s32 first_status;
    s32 second_status;
    u8  count;

    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, g_SavePromptMessage + 0x85);
    g_SaveCardPort = 0;
    SAVE_AccessFile(0, 0, 0, 0, 0);
    first_status   = g_SaveCardStatus;
    g_SaveCardPort = 1;
    SAVE_AccessFile(0, 0, 0, 0, 0);
    second_status = g_SaveCardStatus;
    if (first_status == CARD_EVENT_OK || first_status == CARD_EVENT_NEW) {
        if (second_status == CARD_EVENT_OK || second_status == CARD_EVENT_NEW) {
            g_SaveCardSecondPort = 1;
            g_SaveCardPort       = 0;
            g_SaveCardFirstPort  = 0;
            g_SaveCardPortMask   = 3;
        } else {
            g_SaveCardPort       = 0;
            g_SaveCardFirstPort  = 0;
            g_SaveCardSecondPort = 0;
            g_SaveCardPortMask   = 1;
        }
    } else if (second_status == CARD_EVENT_OK || second_status == CARD_EVENT_NEW) {
        g_SaveCardFirstPort  = 1;
        g_SaveCardSecondPort = 1;
        g_SaveCardPort       = 1;
        g_SaveCardPortMask   = 2;
    } else {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        g_MenuPhaseState   = 0xC;
        g_SaveCardPortMask = 0;
        return;
    }
    count             = g_MenuPhaseState;
    g_MenuSelectValue = 4;
    g_MenuPhaseState  = count + 1;
}

/* func_801D4970 */
MATCH void Menu_SavePortTabsIn(void) {
    u8* counter;
    u8  count;

    counter = &g_MenuSelectValue;
    count   = *counter;
    if (count == 4) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    MENU_DRAW_HEADER();
    SAVE_DrawPortTabs(98 - *counter * 48, 76, g_SaveCardPortMask, g_SaveCardPort, 1);
    count = *counter;
    count--;
    *counter = count;
    if (count == 0) {
        g_MenuPhaseState = g_MenuPhaseState + 1;
    }
}

/* func_801D4A3C */
MATCH void Menu_SaveChoosePort(void) {
    u32  prev;
    u8   prev_byte;
    u16* pad;
    u8*  mode;
    u8   count;

    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x98);
    SAVE_DrawPortTabs(98, 76, g_SaveCardPortMask, g_SaveCardPort, 1);
    prev      = g_SaveCardPort;
    prev_byte = prev;
    if ((g_PadStates[0].pressed & (PADLup | PADLdown)) != 0) {
        if (prev == g_SaveCardFirstPort) {
            g_SaveCardPort = g_SaveCardSecondPort;
        } else {
            g_SaveCardPort = g_SaveCardFirstPort;
        }
        if (prev_byte != g_SaveCardPort) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        }
    }
    pad = &g_PadStates[0].pressed;
    if ((*pad & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        g_SavePromptMessage = SAVE_WAIT_SCAN;
        mode                = &g_MenuStep.state;
        count               = *mode;
        *mode               = 0x13;
        g_MenuSelectValue   = 2;
        g_SaveNextState     = count + 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    }
    if ((*pad & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_SaveSlotsExitFlag = 1;
        g_MenuStep.state    = 6;
    }
}

/* func_801D4BBC */
MATCH void Menu_SaveScanPort(void) {
    u8* mode;
    u8  count;
    u8  flag;

    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, g_SavePromptMessage + 0x85);
    SAVE_DrawPortTabs(98, 76, g_SaveCardPortMask, g_SaveCardPort, 1);
    SAVE_AccessFile(0, 0, 0, 0, 0);
    if (g_SaveCardStatus == CARD_EVENT_OK) {
        SAVE_ScanCardSlots();
        if (g_SaveSlotCount != 0) {
            Menu_ClearSaveSlots();
            mode            = &g_MenuStep.state;
            count           = *mode;
            g_SaveSlotCount = 3;
            g_SaveSlotFirst = 0;
            *mode           = count + 1;
            return;
        }
        flag             = g_SaveCardFreeBlocks;
        g_SaveCardStatus = flag ? SAVE_WRITE_STATUS_NO_FILE : CARD_EVENT_CAPACITY;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    g_MenuStep.state = 0xC;
}

/* func_801D4CF0 */
MATCH void Menu_SavePortTabsOut(void) {
    u8* counter;
    u8  count;

    counter = &g_MenuSelectValue;
    SAVE_DrawPortTabs(98 + *counter * 48, 76, g_SaveCardPortMask, g_SaveCardPort, 1);
    MENU_DRAW_HEADER();
    count    = *counter + 1;
    *counter = count;
    if (count == 4) {
        if (g_SaveSlotsExitFlag != 0) {
            g_MenuPhaseState = 0x12;
        } else {
            g_MenuPhaseState = g_MenuPhaseState + 1;
        }
    }
}

/* func_801D4DB4 */
MATCH void Menu_SaveSlotsIn(void) {
    u8* counter;
    u8  count;

    counter = &g_MenuSelectValue;
    count   = *counter;
    if (count == 4) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    MENU_DRAW_HEADER();
    SAVE_DrawSlots((SAVE_SLOTS_X - *counter * 80), SAVE_SLOTS_Y, 1);
    count = *counter;
    count--;
    *counter = count;
    if (count == 0) {
        g_MenuPhaseState = g_MenuPhaseState + 1;
    }
}

/* File-local declarations: shared fill-style byte, shop panel/selection bytes, the panel flag byte, the pad state halfwords and helpers owned by this target or the executable overlay. */

/* func_801D4E74 */
MATCH void Menu_SaveChooseSlot(void) {
    s32 buttons;
    u8  prev;
    u8  index;

    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x9D);
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 1);
    buttons = INPUT_GetRepeatedButtons(g_PadStates[0].pressed & (PADLup | PADLdown));
    prev    = g_SaveSlotFirst;
    if ((buttons & PADLup) != 0) {
        index           = prev - 1;
        g_SaveSlotFirst = index;
        if ((s8)index < 0) {
            g_SaveSlotFirst = g_SaveSlotCount + (g_SaveCardFreeBlocks != 0 && g_SaveSlotCount != 3) - 1;
        }
    } else if ((buttons & PADLdown) != 0) {
        index           = prev + 1;
        g_SaveSlotFirst = index;
        if (index > g_SaveSlotCount + (g_SaveCardFreeBlocks != 0 && g_SaveSlotCount != 3) - 1) {
            g_SaveSlotFirst = 0;
        }
    }
    if (prev != g_SaveSlotFirst) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        if (g_SaveSlots[g_SaveSlotFirst].bytes.card_index == GAME_NONE) {
            if (g_SaveCardFreeBlocks != 0) {
                g_MenuYesNoCursor = 0;
                g_MenuPhaseState  = 0xD;
            } else {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                g_MenuPhaseState = 0xC;
                g_SaveCardStatus = CARD_EVENT_CAPACITY;
            }
        } else {
            g_MenuYesNoCursor = 0;
            g_MenuPhaseState  = g_MenuPhaseState + 1;
        }
    } else if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuPhaseState = 0xB;
    }
}

/* func_801D50C0 */
MATCH void Menu_SaveConfirmOverwrite(void) {
    u8 count;

    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x9F);
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    if ((Menu_ChooseYesNo() & BYTE_MASK) != 0) {
        if (g_MenuYesNoCursor != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            count               = g_MenuPhaseState;
            g_SavePromptMessage = SAVE_WAIT_OVERWRITE;
            g_MenuPhaseState    = 0x13;
            g_MenuSelectValue   = 2;
            g_SaveNextState     = ++count;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            g_MenuPhaseState--;
        }
    }
}

/* shop_00.h declares SAVE_AccessFile void; this unit reads its s8 result. */

/* func_801D51B8 */
MATCH void Menu_SaveOverwriteSlot(void) {
    u8* name;

    name = &g_SaveData.window_style;
    Menu_DrawHeaderBar(MENU_HEADER_X, MENU_HEADER_Y, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, *name);
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, g_SavePromptMessage + 0x85);
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    SAVE_AccessFile(0, 0, 0, 0, 0);
    if (g_SaveCardStatus == CARD_EVENT_OK) {
        TEXT_Format(g_UITextFormatBuffer, g_SaveCardFileNameFormat, g_SaveSlotFirst);
        if (SAVE_AccessFile(1, g_UITextFormatBuffer, 1, 1, 0) != -1) {
            TEXT_Format(g_UITextFormatBuffer, g_SaveCardFileNameFormat, g_SaveSlotFirst);
            g_SaveSlotDisplayNumber = D_80145AE5 + 0xD1;
            SAVE_BuildSlotImage();
            TEXT_Format(g_UITextFormatBuffer, g_SaveCardFileNameFormat, g_SaveSlotFirst);
            if (SAVE_AccessFile(1, g_UITextFormatBuffer, 2, SAVE_FILE_SIZE, 0) != -1) {
                Menu_SaveCopySlotRow(g_SaveSlotFirst, name - 0x7A);
                g_SaveCardStatus  = SAVE_WRITE_STATUS_SAVED;
                g_MenuStep.state  = 0xC;
                g_MenuSelectValue = 0x3C;
                g_SaveSlotCursor  = 2;
                return;
            }
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    }
    g_MenuStep.state = 0xC;
}

/* func_801D5390 */
MATCH void Menu_SaveSlotsOut(void) {
    u8* cursor;
    u8  step;

    MENU_DRAW_HEADER();
    cursor = &g_MenuSelectValue;
    SAVE_DrawSlots((*cursor * 0x50 + SAVE_SLOTS_X), SAVE_SLOTS_Y, 0);
    step    = *cursor + 1;
    *cursor = step;
    if (step == 4) {
        if (g_SaveSlotsExitFlag == 0) {
            g_MenuStep.state = 1;
        } else {
            g_MenuStep.state = 0x12;
        }
    }
}

/* func_801D543C */
MATCH void Menu_SaveReportResult(void) {
    s32 resource;
    u8* timer_p;
    u8  next;
    u8  panel_timer;

    resource    = 0;
    panel_timer = 18;
    switch (g_SaveCardStatus) {
        case CARD_EVENT_TIMEOUT:
            resource = 3;
            break;
        case CARD_EVENT_NEW:
            resource          = 4;
            D_801E607C        = 0;
            g_MenuYesNoCursor = 0;
            panel_timer       = 15;
            break;
        case CARD_EVENT_ERROR:
            resource = 5;
            break;
        case CARD_EVENT_CAPACITY:
            resource = 6;
            break;
        case SAVE_WRITE_STATUS_NO_FILE:
            MENU_DRAW_HEADER();
            panel_timer = 8;
            UI_TextDraw(28, 22, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(GAME_TEXT_NO_SAVE_FILE));
            SAVE_DrawPortTabs(98, 76, g_SaveCardPortMask, g_SaveCardPort, 1);
            g_SaveSlotCount                 = 3;
            g_SaveCardFreeBlocks            = 0xF;
            g_MenuYesNoCursor               = 0;
            g_SaveSlotFirst                 = 0;
            g_SaveSlots[2].bytes.card_index = GAME_NONE;
            g_SaveSlots[1].bytes.card_index = GAME_NONE;
            g_SaveSlots[0].bytes.card_index = GAME_NONE;
            break;
        case SAVE_WRITE_STATUS_WRITE_FAILED:
            resource = 7;
            break;
        case SAVE_WRITE_STATUS_FORMAT_FAILED:
            resource = 8;
            break;
        case SAVE_WRITE_STATUS_SAVED:
            MENU_DRAW_HEADER();
            panel_timer = 11;
            UI_TextDraw(28, 22, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(GAME_TEXT_SAVE_COMPLETE));
            SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0U);
            g_SaveSlotsExitFlag = 1;
            g_SaveCompleted     = 1;
            break;
        case SAVE_WRITE_STATUS_FORMATTED:
            MENU_DRAW_HEADER();
            panel_timer = 8;
            UI_TextDraw(28, 22, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(GAME_TEXT_INIT_COMPLETE));
            SAVE_DrawPortTabs(98, 76, g_SaveCardPortMask, g_SaveCardPort, 1);
            g_SaveSlotCount                 = 3;
            g_SaveCardFreeBlocks            = 0xF;
            g_MenuYesNoCursor               = 0;
            g_SaveSlotFirst                 = 0;
            g_SaveSlots[2].bytes.card_index = GAME_NONE;
            g_SaveSlots[1].bytes.card_index = GAME_NONE;
            g_SaveSlots[0].bytes.card_index = GAME_NONE;
            break;
        case SAVE_WRITE_STATUS_CREATED:
            MENU_DRAW_HEADER();
            panel_timer = 11;
            UI_TextDraw(28, 22, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(GAME_TEXT_FILE_CREATED));
            SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0U);
            g_SaveSlotsExitFlag = 1;
            g_SaveCompleted     = 1;
            break;
        case 11:
            MENU_DRAW_HEADER();
            panel_timer = 8;
            UI_TextDraw(28, 22, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(GAME_TEXT_CARD_FULL));
            SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0U);
            break;
        default:
            resource = 9;
            break;
    }
    if (resource != 0) {
        MENU_DRAW_HEADER();
        UI_TextDraw(28, 22, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(resource + GAME_TEXT_MEMORY_CARD));
    }
    if ((g_PadStates[0].pressed != 0) ||
        (((g_SaveCardStatus == SAVE_WRITE_STATUS_CREATED) || (g_SaveCardStatus == SAVE_WRITE_STATUS_SAVED)) &&
         (timer_p = &g_MenuSelectValue, next = *timer_p - 1, *timer_p = next, ((next & BYTE_MASK) == 0)))) {
        g_MenuSelectValue = 0;
        if ((g_SaveCardStatus != SAVE_WRITE_STATUS_SAVED) && (g_SaveCardStatus != SAVE_WRITE_STATUS_CREATED)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        }
        g_MenuStep.state = panel_timer;
    }
}

/* func_801D5790 */
MATCH void Menu_SaveConfirmCreate(void) {
    u8 prev;

    g_SaveSlotCount = 3;
    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x90);
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    if (Menu_ChooseYesNo() & BYTE_MASK) {
        if (g_MenuYesNoCursor != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            prev                = g_MenuPhaseState;
            g_SavePromptMessage = SAVE_WAIT_CREATE;
            g_MenuPhaseState    = 0x13;
            g_MenuSelectValue   = 2;
            g_SaveNextState     = prev + 1;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuPhaseState -= 5;
    }
}

/* shop_00.h declares SAVE_AccessFile void; this unit reads its s8 result. */

/* func_801D5894 */
MATCH void Menu_SaveCreateSlot(void) {
    char date_label[24];
    char save_name[64];

    g_SaveSlotCount = 3;
    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, g_SavePromptMessage + 0x85);
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    SAVE_AccessFile(0, 0, 0, 0, 0);
    if (g_SaveCardStatus == CARD_EVENT_OK) {
        TEXT_Format(g_UITextFormatBuffer, g_SaveCardFileNameFormat, g_SaveSlotFirst);
        TEXT_Format(g_UITextFormatBuffer, g_SaveSlotTitleFormat, g_SaveData.play_clock.hours,
                    g_SaveData.play_clock.minutes, g_SaveData.play_clock.seconds);
        strcpy(save_name, (char*)g_UITextFormatBuffer);
        TEXT_Format(g_UITextFormatBuffer, g_SaveCardFileNameFormat, g_SaveSlotFirst);
        strcpy(date_label, (char*)g_UITextFormatBuffer);
        if (SAVE_AccessFile(1, date_label, 0x200, 0, 0) != -1) {
            g_SaveSlotDisplayNumber = g_SaveSlotFirst + 1;
            SAVE_BuildSlotImage();
            if (g_SaveCardFreeBlocks != 0) {
                g_SaveCardFreeBlocks -= 1;
                g_SaveFileCount += 1;
            }
            if (SAVE_AccessFile(1, date_label, 2, SAVE_FILE_SIZE, 0) != -1) {
                g_SaveCardStatus  = SAVE_WRITE_STATUS_CREATED;
                g_MenuStep.state  = 0xC;
                g_MenuSelectValue = 0x3C;
                g_SaveSlotCursor  = 2;
                return;
            }
        }
        if (g_SaveCardStatus == CARD_EVENT_ERROR) {
            g_SaveCardStatus = SAVE_WRITE_STATUS_WRITE_FAILED;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    }
    g_MenuStep.state = 0xC;
}

/* func_801D5AD0 */
MATCH void Menu_SaveAskFormat(void) {
    u8  count;
    s8* flag;

    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x91);
    SAVE_DrawPortTabs(98, 76, g_SaveCardPortMask, g_SaveCardPort, 1);
    if ((Menu_ChooseYesNo() & BYTE_MASK) != 0) {
        flag = &g_MenuYesNoCursor;
        if (*flag != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            count = g_MenuStep.state;
            *flag = 0;
            count++;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            count = 4;
        }
        g_MenuStep.state = count;
    }
}

/* func_801D5BB0 */
MATCH void Menu_SaveConfirmFormat(void) {
    u8 prev;

    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, 0x92);
    SAVE_DrawPortTabs(98, 76, g_SaveCardPortMask, g_SaveCardPort, 1);
    if (Menu_ChooseYesNo() & BYTE_MASK) {
        if (g_MenuYesNoCursor != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            prev                = g_MenuPhaseState;
            g_SavePromptMessage = SAVE_WAIT_FORMAT;
            g_MenuPhaseState    = 0x13;
            g_MenuSelectValue   = 2;
            g_SaveNextState     = prev + 1;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
            g_MenuPhaseState = 4;
        }
    }
}

/* func_801D5CB0 */
MATCH void Menu_SaveFormatCard(void) {
    MENU_DRAW_HEADER();
    WinDrawCueText(MENU_PROMPT_X, MENU_PROMPT_Y, g_SavePromptMessage + 0x85);
    SAVE_DrawPortTabs(98, 76, g_SaveCardPortMask, g_SaveCardPort, 1);
    SAVE_AccessFile(0, 0, 0, 0, 0);
    if (g_SaveCardStatus == CARD_EVENT_OK || g_SaveCardStatus == CARD_EVENT_NEW) {
        if (SAVE_FormatCard() != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            g_SaveCardStatus = SAVE_WRITE_STATUS_FORMAT_FAILED;
        } else {
            g_SaveCardStatus = SAVE_WRITE_STATUS_FORMATTED;
        }
    }
    g_MenuStep.state = 0xC;
}

/* File-local declarations: shared fill-style byte, shop panel/state bytes, the panel mode/flag bytes and helpers owned by this target or the executable overlay. */

/* func_801D5D98 */
MATCH void Menu_SaveAskNext(void) {
    u8  count;
    u8* panel_state;

    MENU_DRAW_HEADER();
    panel_state  = &g_MenuPhaseState;
    *panel_state = 0;
    if (g_SaveSlotCursor == 2 || g_MenuFontParam == -2) {
        if (g_SysThreads[0].tail.game_entry.pad_29[3] != 0 && g_SaveCompleted == 0) {
            g_InputRepeatButtons = 0;
            g_InputRepeatDelay   = 0;
            g_MenuYesNoCursor    = 0;
            *panel_state         = 0x14;
            UI_MessageRequest(MSG_SYSTEM_ASK_WHAT_TO_DO);
        } else {
            count              = g_MenuPhaseSubStep;
            g_MenuSelectValue  = 0;
            g_MenuPhaseSubStep = count + 1;
        }
    } else {
        g_MenuPhaseSubStep = 1;
        *panel_state       = 1;
    }
}

/* D_801D0C1C */
char g_InnCostFormat[4]             = "%d";
/* D_801D0C20 */
char g_SaveCardFileNameFormat[0x18] = "BASLUS-00422BOF3%02d";
char D_801D0C38[4]                  = "";
