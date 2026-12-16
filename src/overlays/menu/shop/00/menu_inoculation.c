/* The inoculation menu: member and type choice, confirm and the messages. */
#include "shop_00.h"

static void Menu_InoculationDrawPanel(s32 panel_x);
static void Menu_DrawInoculationWindow(u8 slot, s32 x, s32 y, s32 style, u8 cursor);
static u8   Menu_InoculationDrawCursor(u8* cursor_byte, s32 palette_index);

/* func_801D7344 */
MATCH void Menu_UpdateInoculation(void) {
    SYS_DISPATCH_BYTE(g_InoculationSubStepHandlers, g_MenuStep.sub_step);
}

/* func_801D7380 */
MATCH void Menu_InoculationSlideIn(void) {
    u8* timer;
    u8  count;
    u8  state;

    timer = &g_MenuSelectValue;
    if (*timer == 6) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    }
    Menu_InoculationDrawPanel(1);
    Menu_DrawInoculationWindow(g_InoculationCursor, (*timer << 5) + 0x98, 63, 0, 0xFF);
    count  = *timer - 1;
    *timer = count;
    if (count == 0) {
        g_InoculationCursor = 0;
        *timer              = 0;
        g_MenuSelectRow     = 0;
        D_8014865F          = 0;
        g_MenuStep.state    = 0;
        state               = g_MenuStep.sub_step;
        g_MenuStep.sub_step = state + 1;
    }
}

/* func_801D7444 */
MATCH void Menu_InoculationChooseMember(void) {
    u8* cursor;
    u8  count;
    u8  index;
    s32 input;

    count = Party_CountOrder(PARTY_ORDER_FIELD);
    Menu_InoculationDrawPanel(0);
    WinDrawCueText(28, 21, 0x63);
    cursor = &g_InoculationCursor;
    Menu_DrawInoculationWindow(*cursor, 152, 63, 0, 0xFF);
    Menu_DrawCursorFrame(17, ((s8)*cursor * 0x36 + 0x3E) & 0xFFFE, 128, 52, 1, 6);

    input = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        index   = *cursor + 1;
        *cursor = index;
        if ((s8)index >= (s8)count) {
            *cursor = 0;
        }
    }
    if (input & PADLup) {
        u8* prev;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        prev  = &g_InoculationCursor;
        index = *prev - 1;
        *prev = index;
        if ((s8)index < 0) {
            *prev = count - 1;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        if (g_SaveData.characters[g_Game.members[(s8)g_InoculationCursor].character_index].inoculations != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            g_MenuYesNoCursor = 1;
            D_8014865F        = 2;
            g_MenuSelectValue = 0x3C;
            g_MenuPhaseSubStep += 6;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_MenuStateSlot7 = 0;
            g_MenuPhaseSubStep += 1;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuYesNoCursor  = 0xF;
        g_MenuPhaseSubStep = 6;
        g_MenuSelectValue  = 0x3C;
    }
}

/* func_801D76B8 */
MATCH void Menu_InoculationChooseType(void) {
    s32 input;
    u8* cursor;
    u8  id;

    Menu_InoculationDrawPanel(0);
    cursor = &g_MenuStateSlot7;
    WinDrawCueText(28, 21, (u16)((s8)*cursor + 0x65));
    Menu_DrawInoculationWindow(g_InoculationCursor, 152, 63, 0, 0xFF);
    Menu_DrawCursorFrame(17, ((s8)g_InoculationCursor * 0x36 + 0x3E) & 0xFFFE, 128, 52, 0, 6);
    UI_CursorDraw(155, (s8)*cursor * 13 + 68, 0);
    input = INPUT_REPEATED(g_PadStates[0].pressed, (PADLup | PADLdown));
    if (input & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        (*cursor)++;
        if ((s8)*cursor >= 8) {
            *cursor = 0;
        }
    }
    if (input & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (--(LOB(g_MenuStateSlot7)) < 0) {
            LOB(g_MenuStateSlot7) = 7;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
        id = g_Game.members[(s8)g_InoculationCursor].character_index;
        if (g_SaveData.zenny < (g_SaveData.characters[id].level * 10)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            g_MenuYesNoCursor = 0xB;
            D_8014865F        = 0xC;
            g_MenuSelectValue = 0x3C;
            g_MenuPhaseSubStep += 5;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
            g_MenuYesNoCursor = 0;
            g_MenuPhaseSubStep += 1;
        }
    }
    if (g_PadStates[0].pressed & g_InputMasks[MENU_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        (LOB(g_MenuPhaseSubStep))--;
    }
}

/* func_801D7960 */
MATCH void Menu_InoculationConfirm(void) {
    u8*  state;
    u32* turns_left;

    Menu_InoculationDrawPanel(0);
    WinDrawCueText(28, 21, 0x6D);
    state = &g_InoculationCursor;
    Menu_DrawInoculationWindow(state[0], 152, 63, 0, g_MenuStateSlot7);
    Menu_DrawCursorFrame(17, ((s8)state[0] * 0x36 + 0x3E) & 0xFFFE, 128, 52, 0, 6);
    if ((Menu_ChooseYesNo() & BYTE_MASK) != 0) {
        if (g_MenuYesNoCursor != 0) {
            u8 turns;

            turns_left        = &g_SaveData.zenny;
            turns             = g_SaveData.characters[g_Game.members[(s8)state[0]].character_index].level;
            g_MenuYesNoCursor = 0xC;
            g_MenuSelectValue = 0x3C;
            g_MenuPhaseSubStep += 2;
            *turns_left -= turns * 0xA;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_MenuPhaseSubStep -= 2;
    }
}

/* func_801D7AE4 */
MATCH void Menu_InoculationSlideOut(void) {
    u8 count;

    Menu_InoculationDrawPanel(1);
    Menu_DrawInoculationWindow(g_InoculationCursor, g_MenuSelectValue * 0x20 + 0x98, 63, 0, 0xFF);
    count             = g_MenuSelectValue + 1;
    g_MenuSelectValue = count;
    if (count == 7) {
        g_MenuSelectValue   = 0;
        g_MenuStep.step     = 1;
        g_MenuStep.sub_step = 0;
        g_MenuStep.state    = 0;
    }
}

/* func_801D7B74 */
MATCH void Menu_InoculationDoneMessage(void) {
    u8* state;

    state = g_InoculationState;
    Menu_DrawInoculationWindow(state[0], 152, 63, 0, g_MenuStateSlot7);
    Menu_InoculationDrawPanel(0);
    Menu_DrawCursorFrame(17U, (((s8)state[0] * 0x36) + 0x3E) & 0xFFFE, 128, 52, 0U, 6);
    if (Menu_InoculationDrawCursor(state + 5, 15) & BYTE_MASK) {
        g_SaveData.characters[g_Game.members[(s8)state[0]].character_index].inoculations = 1 << (s8)g_MenuStateSlot7;
        Char_RebuildStats(&g_SaveData.characters[g_Game.members[(s8)state[0]].character_index]);
        g_MenuPhaseSubStep -= 4;
    }
}

/* func_801D7CC8 */
MATCH void Menu_InoculationQuitMessage(void) {
    volatile u8* slot;
    u8           count;

    slot = g_InoculationState;
    Menu_DrawInoculationWindow(*slot, 152, 63, 0, 0xFF);
    Menu_InoculationDrawPanel(0);
    if ((Menu_InoculationDrawCursor((u8*)(slot + 5), 16) & BYTE_MASK) != 0) {
        count              = g_MenuPhaseSubStep;
        g_MenuSelectValue  = 0;
        g_MenuPhaseSubStep = count - 2;
    }
}

/* func_801D7D48 */
MATCH void Menu_InoculationRefuseMessage(void) {
    u8* slot;

    slot = g_InoculationState;
    Menu_DrawInoculationWindow(*slot, 152, 63, 0, 0xFF);
    Menu_InoculationDrawPanel(0);
    Menu_DrawCursorFrame(17, (((s8)*slot * 0x36) + 0x3E) & 0xFFFE, 128, 52, 1, 6);
    if (Menu_InoculationDrawCursor(slot + 5, D_8014865F) & BYTE_MASK) {
        g_MenuPhaseSubStep -= 6;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/Menu_SwapBytes.inc.c"

/* The per-slot shop byte arrays (stride 0x140), the item records addressed by byte offset (stride 0xA4), the shop caption buffer and the panel helpers are declared by shop_00.h; func_8014F800 is declared by gfx/prim.h. */
/* func_801D7E1C */
MATCH static void Menu_DrawInoculationWindow(u8 slot, s32 x, s32 y, s32 style, u8 cursor) {
    u8  item;
    s32 rec;
    /* FAKE: the retail build homes the x copy in s4 and reuses x's s2 for gx; unpinned the allocator merges x and xpos into one pseudo (82.98). */
    FAKE_REG(s32, xpos, "s4");
    s32 sel;
    u32 enabled;
    u32 value;
    s16 gx;
    s16 row_y;
    s32 i;

    enabled = style & BYTE_MASK;
    UI_WindowDraw(x + 3, y + 3, 158, 112, UI_WINDOW_STYLE_PLAIN, enabled);
    Menu_DrawPanelFrame(x, y, 18, 13);
    item  = g_Game.members[slot].character_index;
    value = g_SaveData.characters[item].level * 10;
    xpos  = x;
    row_y = y + 6;
    if (g_SaveData.zenny < value || g_SaveData.characters[item].inoculations != 0) {
        sel = 7;
    } else {
        sel = -(enabled != 0) & 0x7;
    }
    i   = 0;
    /* The x - x term keeps x live across the xpos copy, so the allocator keeps the copy instruction instead of merging xpos with x. */
    rec = item * 164 + x - x;
    gx  = xpos + 8;
    do {
        if (((((u8*)&g_SaveData.characters[0].inoculations)[rec] >> (u8)i) & 0x1) || (u8)i == cursor) {
            UI_TextDraw(gx, row_y, UI_TEXT_HIGHLIGHT, TEXT_LENGTH_MAX, UI_MessageGetText((i & BYTE_MASK) + 0xDE));
        } else {
            UI_TextDraw(gx, row_y, sel & BYTE_MASK, TEXT_LENGTH_MAX, UI_MessageGetText((i & BYTE_MASK) + 0xDE));
        }
        TEXT_Format(g_UITextFormatBuffer, g_InoculationCostFormat, value & HALF_MASK);
        g_UITextFormatBuffer[3] = 0x60;
        UI_TextDrawASCII((xpos + 112), row_y, sel & BYTE_MASK, g_UITextFormatBuffer);
        i++;
        row_y += 0xD;
    } while ((u8)i < 8);
}

/* Target-local declarations; the module header is owned elsewhere. */

/* func_801D8050 */
MATCH static void Menu_InoculationDrawPanel(s32 panel_x) {
    s32 s2;
    s16 s0;
    s32 s1;
    u32 cnt;
    u8  id;
    u8  call_arg4;

    if (panel_x & BYTE_MASK) {
        s2 = g_MenuSelectValue;
    } else {
        s2 = 0;
    }
    s0        = s2 & BYTE_MASK;
    call_arg4 = g_SaveData.window_style;
    Menu_DrawHeaderBar(MENU_HEADER_X, (0x10 - (s0 * 0xA)) & 0xFFFE, MENU_HEADER_WIDTH, MENU_HEADER_HEIGHT, call_arg4);
    s1 = 0;
    s0 = s0 << 5;
    s0 = 0x11 - s0;
loop:
    cnt = Party_CountOrder(PARTY_ORDER_FIELD);
    if ((s1 & BYTE_MASK) < (cnt & BYTE_MASK)) {
        id = g_Game.members[(s1 & BYTE_MASK)].character_index;
        if (g_SaveData.characters[id].inoculations != 0) {
            Menu_DrawCharacterWindow(s0 & HALF_MASK, (((s1 & BYTE_MASK) * 0x36) + 0x3E) & 0xFFFE, id, 1, 0);
        } else {
            Menu_DrawCharacterWindow(s0 & HALF_MASK, (((s1 & BYTE_MASK) * 0x36) + 0x3E) & 0xFFFE, id, 0, 0);
        }
        s1 += 1;
        goto loop;
    }
    Menu_DrawZennyWindow((s2 << 5) + 0xB4, 0x26, 0, g_SaveData.zenny);
}

/* func_801D81B4 */
MATCH static u8 Menu_InoculationDrawCursor(u8* cursor_byte, s32 palette_index) {
    u8* counter;
    u8  count;

    ETC_DRAW_CURSOR(0x14, 0x63, 0x3C);
}
