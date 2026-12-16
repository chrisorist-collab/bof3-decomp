/* The master's stock list: the panel reset, the stock rows and the pick of an entry. */
#include "sisyou_00.h"

/* func_801D0C18 */
MATCH static void Menu_ResetMasterPanel(void) {
    g_MenuMasterStep         = MASTER_STEP_START;
    g_MenuMasterSubStep      = 0;
    g_MenuMasterPanelLock    = 0;
    D_801D4288               = 0;
    g_MenuMasterScrollOffset = 0;
}

/* func_801D0C48 */
MATCH void Master_PartyListOpen(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    g_MenuMasterScrollOffset = 4;
    g_MenuMasterSubStep++;
}

/* Stock list (stride 0x140 per entry) and item count. */

/* func_801D0C88 */
MATCH void Master_PartyListSlideIn(void) {
    s32 count;
    s32 row;
    u8* entryp;
    u16 y;
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);

    g_MenuMasterScrollOffset -= 1;
    row   = 0;
    count = g_PartySize;
    if (count > 0) {
        entryp = &g_Game.members[0].character_index;
        y      = MASTER_MENU_ROW_TOP;
        do {
            Menu_DrawMasterPartyRow((MASTER_MENU_ROW_X - (g_MenuMasterScrollOffset * 36)) & HALF_MASK, y, *entryp, row);
            Menu_DrawStatPanel((g_MenuMasterScrollOffset * 40) + MASTER_MENU_STAT_PANEL_X, y, *entryp);
            entryp += sizeof(PartyMember);
            y += MASTER_MENU_ROW_PITCH;
            row++;
        } while (row < g_Game.party_size);
    }
    Menu_DrawHeaderBar(MASTER_MENU_FRAME_X, (MASTER_MENU_FRAME_Y - (g_MenuMasterScrollOffset * 10)) & 0xFFFE,
                       MASTER_MENU_FRAME_WIDTH, MASTER_MENU_FRAME_HEIGHT, g_SaveData.window_style);
    if (g_MenuMasterScrollOffset == 0) {
        g_MenuMasterCursor = 0;
        g_MenuMasterSubStep += 1;
    }
}

/* Stock list (stride 0x140 per entry) and the character records' master id byte at +0x1B (stride 0xA4). */

/* func_801D0DD4 */
MATCH void Menu_MasterSelectMember(s32 message_id, s32 confirm) {
    u16* padp;
    s32  trig;
    u16  pad;
    /* FAKE: unused frame, 16 bytes. */
    FAKE_STACK_PADS(u8, 16);
    s32  count;
    u8   item;
    s32  sel;
    sptr i;
    u8*  entryp;
    u16  y;

    padp = &g_PadStates[0].pressed;
    trig = INPUT_REPEATED(*padp, (PADLup | PADLdown));
    pad  = *padp;

    if (pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        item = g_Game.members[g_MenuMasterCursor].character_index;
        if (g_SaveData.characters[item].master_id == g_SaveData.scene_event.selection) {
            if ((confirm & BYTE_MASK) == 0) {
                goto play_stop;
            }
        } else {
            if ((confirm & BYTE_MASK) != 0) {
                goto play_stop;
            }
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_MenuMasterSubStep += 1;
        g_MenuMasterBannerLock = 0;
        goto after_input;
    play_stop:
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    } else if (pad & g_InputMasks[MENU_INPUT_CANCEL]) {
        g_MenuMasterBannerLock = 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuMasterSubStep = 4;
    } else {
        if (trig & PADLup) {
            sel = g_MenuMasterCursor;
            if (sel == 0) {
                sel = g_Game.party_size;
            }
            g_MenuMasterCursor = sel - 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        } else if (trig & PADLdown) {
            if ((g_MenuMasterCursor & BYTE_MASK) == g_Game.party_size - 1) {
                g_MenuMasterCursor = 0;
            } else {
                g_MenuMasterCursor = g_MenuMasterCursor + 1;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        }
    }
after_input:
    count = g_PartySize;
    i     = 0;
    if (count > 0) {
        entryp = &g_Game.members[0].character_index;
        y      = MASTER_MENU_ROW_TOP;
        do {
            Menu_DrawMasterPartyRow(MASTER_MENU_ROW_X, y, *entryp, i);
            Menu_DrawStatPanel(MASTER_MENU_STAT_PANEL_X, y, *entryp);
            entryp += sizeof(PartyMember);
            y += MASTER_MENU_ROW_PITCH;
            i++;
        } while (i < g_Game.party_size);
    }

    Menu_DrawSelectionBox(MASTER_MENU_ROW_X,
                          (g_MenuMasterCursor * MASTER_MENU_ROW_PITCH + MASTER_MENU_ROW_TOP) & 0xFFFE,
                          MASTER_MENU_SELECT_WIDTH, MASTER_MENU_SELECT_HEIGHT, 1, 6);
    Menu_DrawHeaderBar(MASTER_MENU_FRAME_X, MASTER_MENU_FRAME_Y, MASTER_MENU_FRAME_WIDTH, MASTER_MENU_FRAME_HEIGHT,
                       g_SaveData.window_style);
    /* MESSAGE_TABLE_TEXT here changes the stock-row loop's register allocation. */
    i = (sptr)&AREA_MESSAGE_TABLE->offsets[message_id & HALF_MASK];
    UI_TextDraw(MASTER_MENU_TEXT_X, MASTER_MENU_TEXT_Y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, MASTER_MESSAGE_AT(i));
}

/* Stock list (stride 0x140 per entry). */

/* func_801D10AC */
MATCH void Menu_MasterConfirmChoice(u32 message_id) {
    u16* padp;
    s32  trig;
    u16  pad;
    /* FAKE: unused frame, 16 bytes. */
    FAKE_STACK_PADS(u8, 16);
    s32  count;
    u8   handler;
    sptr i;
    u8*  entryp;
    u16  y;

    padp = &g_PadStates[0].pressed;
    trig = INPUT_REPEATED(*padp, (PADLright | PADLleft));
    pad  = *padp;

    if (pad & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (g_MenuMasterBannerLock != 0) {
            handler = g_MenuMasterSubStep - 1;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
            handler = g_MenuMasterSubStep + 1;
        }
        g_MenuMasterSubStep = handler;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    } else if (pad & g_InputMasks[MENU_INPUT_CANCEL]) {
        g_MenuMasterBannerLock = 1;
        g_MenuMasterSubStep    = g_MenuMasterSubStep - 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    } else if (trig & HALF_MASK) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_MenuMasterBannerLock ^= 1;
    }

    count = g_PartySize;
    i     = 0;
    if (count > 0) {
        entryp = &g_Game.members[0].character_index;
        y      = MASTER_MENU_ROW_TOP;
        do {
            Menu_DrawMasterPartyRow(MASTER_MENU_ROW_X, y, *entryp, i);
            Menu_DrawStatPanel(MASTER_MENU_STAT_PANEL_X, y, *entryp);
            entryp += sizeof(PartyMember);
            y += MASTER_MENU_ROW_PITCH;
            i++;
        } while (i < g_Game.party_size);
    }

    Menu_DrawSelectionBox(MASTER_MENU_ROW_X,
                          (g_MenuMasterCursor * MASTER_MENU_ROW_PITCH + MASTER_MENU_ROW_TOP) & 0xFFFE,
                          MASTER_MENU_SELECT_WIDTH, MASTER_MENU_SELECT_HEIGHT, 0, 6);
    Menu_DrawHeaderBar(MASTER_MENU_FRAME_X, MASTER_MENU_FRAME_Y, MASTER_MENU_FRAME_WIDTH, MASTER_MENU_FRAME_HEIGHT,
                       g_SaveData.window_style);
    /* MESSAGE_TABLE_TEXT here changes the stock-row loop's register allocation. */
    i = (sptr)&AREA_MESSAGE_TABLE->offsets[message_id & HALF_MASK];
    UI_TextDraw(MASTER_MENU_TEXT_X, MASTER_MENU_TEXT_Y, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, MASTER_MESSAGE_AT(i));
    UI_CursorDraw((g_MenuMasterBannerLock << 5) + 243, 21, 0);
}

/* Stock list (stride 0x140 per entry) and item count. */

/* func_801D12FC */
MATCH void Menu_MasterSlideOut(void) {
    s32 count;
    s32 row;
    u8* entryp;
    u16 y;
    /* FAKE: unused frame, 8 bytes. */
    FAKE_STACK_PADS(u8, 8);

    g_MenuMasterScrollOffset += 1;
    row   = 0;
    count = g_PartySize;
    if (count > 0) {
        entryp = &g_Game.members[0].character_index;
        y      = MASTER_MENU_ROW_TOP;
        do {
            Menu_DrawMasterPartyRow((MASTER_MENU_ROW_X - (g_MenuMasterScrollOffset * 36)) & HALF_MASK, y, *entryp, row);
            Menu_DrawStatPanel((g_MenuMasterScrollOffset * 40) + MASTER_MENU_STAT_PANEL_X, y, *entryp);
            entryp += sizeof(PartyMember);
            y += MASTER_MENU_ROW_PITCH;
            row++;
        } while (row < g_Game.party_size);
    }
    Menu_DrawHeaderBar(MASTER_MENU_FRAME_X, (MASTER_MENU_FRAME_Y - (g_MenuMasterScrollOffset * 10)) & 0xFFFE,
                       MASTER_MENU_FRAME_WIDTH, MASTER_MENU_FRAME_HEIGHT, g_SaveData.window_style);
    if (g_MenuMasterScrollOffset == 4) {
        g_MenuMasterSubStep += 1;
    }
}

/* D_801D0C00 */
static const OverlayHeader s_MasterMenuOverlayHeader                         = {0x1F};
/* g_MenuStatFormat */
/* D_801D0C04 */
const u8                   g_MenuStatFormat[MASTER_MENU_FMT_A_SIZE]          = "%3d";
/* D_801D0C08 */
const u8                   g_MenuCurrentValueFormat[MASTER_MENU_FMT_BC_SIZE] = "%3d/   ";
/* D_801D0C10 */
const u8                   g_MenuMaxValueFormat[MASTER_MENU_FMT_BC_SIZE]     = "   /%3d";
