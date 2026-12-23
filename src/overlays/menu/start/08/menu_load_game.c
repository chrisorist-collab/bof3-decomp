/* The load game steps: card scan, slot choice, verify and restore. */
#include "start_08.h"

/* func_801E4ED4 */
MATCH void Menu_UpdateLoadGame(void) {
    SYS_DISPATCH_BYTE(g_MenuLoadGameStepHandlers, g_MenuCampStep);
}

/* func_801E4F10 */
MATCH void Menu_LoadGameFadeIn(void) {
    UI_ModeSet(UI_MODE_FADE_IN);
    g_MenuStartTimer = 3;
    g_MenuCampStep += 1;
}

/* func_801E4F50 */
MATCH void Menu_LoadGameHeaderIn(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    Menu_DrawHeaderBar(MENU_HEADER_X, (g_MenuStartTimer * 20 + 0x12) & 0xFFFE, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT,
                       g_SaveData.window_style);
    if (g_MenuStartTimer > 0) {
        g_MenuStartTimer--;
    }
    if (WINDOW_EFFECT_IDLE()) {
        g_MenuCampStep++;
    }
}

/* func_801E4FFC */
MATCH void Menu_LoadGameShowChecking(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    g_MenuStartTimer        = 2;
    g_LoadGamePromptMessage = 2;
    g_MenuStartReturnStep   = g_MenuCampStep + 1;
    g_MenuCampStep          = 0xE;
}

/* start_08.h declares the card-port cell u8; retail stores it with `sw`, and the etc/start/09 view owns the same cell as an s32. */

/* func_801E5078 */
MATCH void Menu_LoadGameScanCards(void) {
    s32 port;
    s32 first_status;
    s32 second_status;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    UI_TextDraw(28, 21, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(GAME_TEXT_CHECKING_CARD));
    g_SaveCardPort = 0;
    SAVE_AccessFile(0, 0, 0, 0, 0);
    port           = 1;
    first_status   = g_SaveCardStatus;
    g_SaveCardPort = port;
    SAVE_AccessFile(0, 0, 0, 0, 0);
    second_status = g_SaveCardStatus;
    if ((first_status == CARD_EVENT_OK) || (first_status == CARD_EVENT_NEW)) {
        if ((second_status == CARD_EVENT_OK) || (second_status == CARD_EVENT_NEW)) {
            g_LoadGameSecondPort = 1;
            g_SaveCardPort       = 0;
            g_LoadGameFirstPort  = 0;
            g_LoadGamePortMask   = 3;
        } else {
            g_SaveCardPort       = 0;
            g_LoadGameFirstPort  = 0;
            g_LoadGameSecondPort = 0;
            g_LoadGamePortMask   = 1;
        }
    } else if ((second_status == CARD_EVENT_OK) || (second_status == CARD_EVENT_NEW)) {
        g_LoadGameFirstPort  = 1;
        g_LoadGameSecondPort = 1;
        g_SaveCardPort       = port;
        g_LoadGamePortMask   = 2;
    } else {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        g_SaveCardStatus   = SAVE_LOAD_STATUS_NO_CARD;
        g_MenuCampStep     = 0xD;
        g_LoadGamePortMask = 0;
        return;
    }
    g_MenuStartTimer = 4;
    g_MenuCampStep += 1;
}

/* func_801E524C */
MATCH void Menu_LoadGameCardPanelIn(void) {
    s8 count;

    if (g_MenuStartTimer == 4) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    Menu_DrawCardPanel(0x62 - g_MenuStartTimer * 0x30, 0x4C, g_LoadGamePortMask, g_SaveCardPort, 0);
    count            = g_MenuStartTimer - 1;
    g_MenuStartTimer = count;
    if (count == 0) {
        g_MenuCampStep += 1;
    }
}

/* func_801E5320 */
MATCH void Menu_LoadGameChooseCard(void) {
    u32  prev;
    u8   prev_byte;
    u16* pad;
    u8   count;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    WinDrawCueText(28, 21, 0xAA);
    Menu_DrawCardPanel(0x62, 0x4C, g_LoadGamePortMask, g_SaveCardPort, 0);
    prev      = g_SaveCardPort;
    prev_byte = prev;
    if ((g_PadStates[0].pressed & (PADLup | PADLdown)) != 0) {
        if (prev == g_LoadGameFirstPort) {
            g_SaveCardPort = g_LoadGameSecondPort;
        } else {
            g_SaveCardPort = g_LoadGameFirstPort;
        }
        if (prev_byte != g_SaveCardPort) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        }
    }
    pad = &g_PadStates[0].pressed;
    if ((*pad & g_InputMasks[MENU_INPUT_CONFIRM]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_MenuStartTimer        = 2;
        g_LoadGamePromptMessage = 5;
        count                   = g_MenuCampStep;
        g_MenuCampStep          = 0xE;
        g_MenuStartReturnStep   = count + 1;
    } else if ((*pad & g_InputMasks[MENU_INPUT_CANCEL]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuCampStep      = 0;
        g_GameEntrySubstate = 1;
    }
}

/* func_801E54A4 */
MATCH void Menu_LoadGameReadDirectory(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    Menu_DrawCardPanel(0x62, 0x4C, g_LoadGamePortMask, g_SaveCardPort, 0);
    SAVE_AccessFile(0, 0, 0, 0, 0);
    g_SaveSlotFirst = 0;
    if (g_SaveCardStatus == CARD_EVENT_OK) {
        g_SaveSlotCount = SAVE_ScanDirectory(g_SaveFileNameFormat, 0x10);
        if (g_SaveCardDirectory[0] != 0) {
            Menu_ClearSaveSlots();
            g_SaveSlotCount  = 3;
            g_MenuStartTimer = 0;
            g_MenuCampStep += 1;
            return;
        }
        g_SaveCardStatus = SAVE_LOAD_STATUS_NO_FILE;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    g_MenuCampStep = 0xD;
}

/* func_801E55B8 */
MATCH void Menu_LoadGameCardPanelOut(void) {
    s8 count;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    Menu_DrawCardPanel(0x62 + g_MenuStartTimer * 0x30, 0x4C, g_LoadGamePortMask, g_SaveCardPort, 0);
    count            = g_MenuStartTimer + 1;
    g_MenuStartTimer = count;
    if (count == 4) {
        g_MenuCampStep += 1;
    }
}

/* func_801E5674 */
MATCH void Menu_LoadGameSlotsIn(void) {
    s8 count;

    if (g_MenuStartTimer == 4) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    SAVE_DrawSlots(SAVE_SLOTS_X - g_MenuStartTimer * 0x50, SAVE_SLOTS_Y, 1);
    count            = g_MenuStartTimer - 1;
    g_MenuStartTimer = count;
    if (count == 0) {
        g_MenuCampStep += 1;
    }
}

/* The staged shop record is a 0x1C-byte slot and the byte at +0x15 marks the slot hidden (0xFF); g_SaveSlots[0].bytes.card_index is that byte of the first slot, so the cursor's slot sits one stride per index above it. */
#define SHOP_SLOT_STRIDE 0x1C

/* func_801E5738 */
MATCH void Menu_LoadGameChooseSlot(void) {
    s32 pressed;
    u8  prev_slot;
    u8  slot;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    UI_TextDraw(28, 21, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(GAME_TEXT_LOAD_WHICH_FILE));
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 1U);
    pressed   = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    prev_slot = g_SaveSlotFirst;
    if (pressed & PADLup) {
        slot            = prev_slot - 1;
        g_SaveSlotFirst = slot;
        if ((s8)slot < 0) {
            g_SaveSlotFirst = g_SaveSlotCount - 1;
        }
    } else {
        if (pressed & PADLdown) {
            g_SaveSlotFirst = prev_slot + 1;
            if ((g_SaveSlotFirst & BYTE_MASK) >= g_SaveSlotCount) {
                g_SaveSlotFirst = 0;
            }
        }
    }
    if (prev_slot != g_SaveSlotFirst) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (*(&g_SaveSlots[0].bytes.card_index + (g_SaveSlotFirst * SHOP_SLOT_STRIDE)) != GAME_NONE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_MenuYesNoCursor = 1;
            g_MenuCampStep++;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuCampStep = 0xC;
    }
}

/* func_801E590C */
MATCH void Menu_LoadGameConfirm(void) {
    u8 count;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    WinDrawCueText(28, 21, 0xB9);
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    if ((Menu_ChooseYesNo() & BYTE_MASK) != 0) {
        if (g_MenuYesNoCursor != 0) {
            count                   = g_MenuCampStep;
            g_LoadGamePromptMessage = 0xA;
            g_MenuCampStep          = 0xE;
            g_MenuStartTimer        = 2;
            g_MenuStartReturnStep   = count + 1;
            return;
        }
        g_MenuCampStep--;
    }
}

/* func_801E5A00 */
MATCH void SAVE_RunLoadVerify(void) {
    u32* clear;
    u8*  src;
    u8*  dest;
    /* FAKE: retail keeps the byte count in a0. */
    FAKE_REG(u16, i, "a0");
    u16 stored;
    u32 sum;

    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    SAVE_AccessFile(0, 0, 0, 0, 0);
    if (g_SaveCardStatus != CARD_EVENT_OK) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    } else {
        clear = (u32*)&SAVE_IMAGE;
        for (i = 0; i < 1792; i++) {
            *clear++ = 0;
        }
        TEXT_Format(g_UITextFormatBuffer, g_SaveFileNameFormat, g_SaveSlotFirst);
        if (SAVE_AccessFile(1, g_UITextFormatBuffer, 1, SAVE_FILE_SIZE, 0) != -1) {
            stored              = SAVE_IMAGE.checksum;
            SAVE_IMAGE.checksum = 0;
            sum                 = 0;
            src                 = (u8*)&SAVE_IMAGE;
            dest                = &g_SaveBlockBytes;
            for (i = 0; i < SAVE_CHECKSUM_LENGTH; i++) {
                *dest = *src;
                sum += *src++;
                dest++;
            }
            g_Game.flags = g_SaveGameFlags;
            if ((sum & SAVE_CHECKSUM_MASK) != stored) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
                g_SaveCardStatus = SAVE_LOAD_STATUS_BAD_CHECKSUM;
            } else {
                if (g_SndMono_nv == 0) {
                    SsSetStereo();
                } else {
                    SsSetMono();
                }
                g_MenuSelectValue = 0x3C;
                g_SaveCardStatus  = SAVE_LOAD_STATUS_LOADED;
            }
        }
    }
    g_MenuCampStep = 0xD;
}

/* func_801E5BCC */
MATCH void Menu_LoadGameSlotsOut(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    SAVE_DrawSlots((g_MenuStartTimer * 0x50) + SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    g_MenuStartTimer += 1;
    if (g_MenuStartTimer == 4) {
        g_MenuCampStep = 2;
    }
}

/* func_801E5C68 */
MATCH void Menu_LoadGameReportStatus(void) {
    u8* timer;
    u16 step;

    step = 3;
    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    g_MenuStartReturnStep = 2;
    switch (g_SaveCardStatus) {
        case CARD_EVENT_TIMEOUT:
            g_LoadGamePromptMessage = 0xC;
            break;
        case CARD_EVENT_NEW:
            g_LoadGamePromptMessage = 0xD;
            break;
        case CARD_EVENT_ERROR:
            g_LoadGamePromptMessage = 0xE;
            break;
        case CARD_EVENT_CAPACITY:
            g_LoadGamePromptMessage = 0xF;
            break;
        case SAVE_LOAD_STATUS_LOADED:
            SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0U);
            g_LoadGamePromptMessage = 0xB;
            g_MenuStartReturnStep   = 0xF;
            break;
        case SAVE_LOAD_STATUS_NO_FILE:
            g_LoadGamePromptMessage = 0x11;
            break;
        case SAVE_LOAD_STATUS_BAD_CHECKSUM:
            g_LoadGamePromptMessage = 0x12;
            break;
        case SAVE_LOAD_STATUS_NO_CARD:
            g_LoadGamePromptMessage = 0xC;
            g_MenuStartReturnStep   = 0;
            step                    = 1;
            break;
        default:
            g_LoadGamePromptMessage = 0x10;
            break;
    }
    UI_TextDraw(28, 21, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                UI_MessageGetText(g_LoadGamePromptMessage + GAME_TEXT_NEW_GAME));
    /* The retail code reaches the countdown byte through its address. */
    if ((g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) != 0 ||
        (g_MenuStartReturnStep == 0xF && --*(timer = &g_MenuSelectValue) == 0)) {
        if (g_MenuStartReturnStep != 0xF) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        }
        g_GameEntrySubstate = step;
        g_MenuCampStep      = g_MenuStartReturnStep;
    }
}

/* func_801E5E30 */
MATCH void Menu_LoadGameShowMessage(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    switch (g_LoadGamePromptMessage) {
        case 0:
            break;
        case 5:
            Menu_DrawCardPanel(0x62, 0x4C, g_LoadGamePortMask, g_SaveCardPort, 0);
            break;
        case 10:
            SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0U);
            break;
    }
    UI_TextDraw(28, 21, UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                UI_MessageGetText(g_LoadGamePromptMessage + GAME_TEXT_NEW_GAME));
    g_MenuStartTimer -= 1;
    if (g_MenuStartTimer == 0) {
        g_MenuCampStep = g_MenuStartReturnStep;
    }
}

/* func_801E5F34 */
MATCH void Menu_LoadGameFadeOut(void) {
    Menu_DrawClutStrip(g_SaveData.window_clut);
    MENU_DRAW_HEADER();
    SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0);
    WinDrawCueText(28, 21, 0xB1);
    UI_ModeSet(UI_MODE_FADE_OUT);
    g_MenuStartTimer = 0x1E;
    g_MenuCampStep += 1;
}

/* func_801E5FD4 */
MATCH void SAVE_RunLoadRestore(void) {
    u8  countdown;
    s32 i;

    countdown        = g_MenuStartTimer;
    g_MenuStartTimer = countdown - 1;
    if (countdown == 0) {
        for (i = 0; (i & BYTE_MASK) < 9U; i++) {
            g_InputMasks[i & BYTE_MASK] = g_SaveInputMasks[i & BYTE_MASK];
        }
        if (g_SaveLoadResetControls != 0) {
            g_InputMasks[INPUT_SLOT_MOVE]    = PADRright;
            g_InputMasks[INPUT_SLOT_SPEAK]   = PADRdown;
            g_InputMasks[INPUT_SLOT_ACTION]  = PADRup;
            g_InputMasks[INPUT_SLOT_MENU]    = PADRleft;
            g_InputMasks[INPUT_SLOT_VIEW]    = PADR1;
            g_InputMasks[INPUT_SLOT_CHANGE]  = PADL1;
            g_InputMasks[INPUT_SLOT_CONFIRM] = PADRdown;
            g_InputMasks[INPUT_SLOT_CANCEL]  = PADRup;
            g_InputMasks[INPUT_SLOT_UNUSED]  = PADselect;
        }
        g_Game.party_size = Party_CountOrder(PARTY_ORDER_FIELD);
        EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PLP);
        while (EMI_IsReady() == 0) {
            SYS_ThreadWait(1);
        }
        EMI_ArchiveLoadFamily(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK, EMI_FAMILY_PL);
        while (EMI_IsReady() == 0) {
            SYS_ThreadWait(1);
        }
        Party_BattlersBuild(PARTY_ORDER_FIELD);
        {
            u8* src;
            s8* dest;

            src  = (u8*)&g_SaveData;
            dest = &g_ScenarioState.scenario_id;
            memcpy(dest, src, 0x10);
            g_SceneFlags = (u32*)g_SaveData.scene_flag_rows[*dest];
        }
        g_ScriptVars[0] = g_SaveData.script_vars[0];
        g_ScriptVars[1] = g_SaveData.script_vars[1];
        g_ScriptVars[2] = g_SaveData.script_vars[2];
        g_ScriptVars[3] = g_SaveData.script_vars[3];
        Scene_LoadOverlay();
        while (EMI_IsReady() == 0) {
            SYS_ThreadWait(1);
        }
        g_GameEntrySubstate = 4;
        g_MenuCampStep      = 0;
    }
    if (WINDOW_EFFECT_BUSY()) {
        if (g_PadStates[0].held & PADstart) {
            g_SaveLoadResetControls = 1;
        }
        Menu_DrawClutStrip(g_SaveData.window_clut);
        MENU_DRAW_HEADER();
        SAVE_DrawSlots(SAVE_SLOTS_X, SAVE_SLOTS_Y, 0U);
        UI_TextDraw(28, 21, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, UI_MessageGetText(GAME_TEXT_LOAD_COMPLETE));
    }
}

/* Leaving the camp. */

/* func_801E62A8 */
MATCH void Menu_ExitCamp(void) {
    u16* count;
    u8   i;

    if (WINDOW_EFFECT_IDLE()) {
        for (i = 0; i < CHAR_INDEX_COUNT; i++) {
            Menu_RollPanelIcons(i);
            Char_RebuildStats(&g_SaveData.characters[i]);
        }
        if (g_TitleChoiceCursor != 0) {
            count               = &g_GameMode;
            g_GameEntrySubstate = MENU_CAMP_STEP_INIT;
            (*count)++;
        } else {
            SYS_ThreadReplace(Game_UpdateMain);
        }
        g_MenuStep.state = 0;
        g_MenuConfigStep = 0;
        g_MenuSelectRow  = 0;
    }
}

/* g_SaveFileNameFormat: the memory card save file name, "BASLUS-00422BOF3" and the two-digit slot. */
/* D_801D0EC8 */
char g_SaveFileNameFormat[SAVE_CARD_FILENAME_FORMAT_SIZE] = "BASLUS-00422BOF3%02d";
