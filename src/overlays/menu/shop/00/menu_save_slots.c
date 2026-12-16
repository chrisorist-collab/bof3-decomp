/* The save slots: the slot list, the slot image and the slot format. */
#include "shop_00.h"

/* func_801D66F8 */
MATCH static s32 SAVE_DrawSlotCursor(u8* cursor_byte, s32 palette_index) {
    u8* counter;
    u8  count;

    ETC_DRAW_CURSOR(0x16, 0x85, 0xA);
}

/* Shared code, placed here for link order. */
#include "overlays/menu/shared/SAVE_DrawSlots.inc.c"

static void SAVE_FormatSlot(void);

/* func_801D68D0 */
MATCH void Shop_RestoreParty(s32 reset_slots) {
    s32        index;
    s32        id;
    Character* slot;
    u16        max_hp;
    u16        max_ap;

    index = 0;
    do {
        id   = index & BYTE_MASK;
        slot = &g_SaveData.characters[id];
        if (reset_slots & BYTE_MASK) {
            slot->fatigue = 0;
            Char_ClearStatus(id, STATUS_CONFUSED | STATUS_POISONED, 0);
            slot->willpower = slot->stats.willpower;
        }
        slot->inoculations = 0;
        Char_RebuildStats(slot);
        max_hp             = slot->stats.max_hp;
        max_ap             = slot->stats.max_ap;
        slot->inoculations = 0;
        slot->hp           = max_hp;
        slot->ap           = max_ap;
        Char_ClearStatus(id, STATUS_LOW_HP, 0);
        index += 1;
    } while ((index & BYTE_MASK) < 8U);
    if ((SYS_TestFlag(g_SaveData.masters_met, 4) != 0) && (SYS_TestFlag(g_SaveData.masters_apprenticed, 4) == 0) &&
        (g_SaveData.master_battle_streak < 0x1EU)) {
        g_SaveData.master_battle_streak = 0;
    }
}

/* Fills the save summary and the saved party position, then copies the save data into the save image and sums it. */
/* func_801D69E0 */
MATCH void SAVE_BuildSlotImage(void) {
    u16              i;
    s32              mode;
    s32              sum;
    u8*              dest;
    u8*              src;
    SaveData*        work;
    SaveSlotSummary* summary;
    Character*       leader;

    SAVE_FormatSlot();
    SAVE_BuildFileHeader(1, 0x13, (char*)g_UITextFormatBuffer);
    g_SaveData.scene_state    = g_ScenarioState;
    g_SaveData.checksum       = 0;
    g_SaveData.script_vars[0] = g_ScriptVars[0];
    g_SaveData.script_vars[1] = g_ScriptVars[1];
    g_SaveData.script_vars[2] = g_ScriptVars[2];
    g_SaveData.script_vars[3] = g_ScriptVars[3];
    g_SaveData.entry_x        = (u32)g_Game.members[0].pos.x.fixed;
    g_SaveData.entry_y        = (u32)g_Game.members[0].pos.y.fixed;
    g_SaveData.area_id        = g_GameArea.area_id;
    g_SaveData.entry_facing   = g_Game.members[0].facing;
    for (i = 0; i < ARRAY_COUNT(g_SaveData.input_masks); i++) {
        g_SaveData.input_masks[i] = g_InputMasks[i];
    }
    work    = &g_SaveData;
    summary = &work->summary;
    leader  = &work->characters[0];
    strncpy((s8*)summary->name, (s8*)leader->name, CHARACTER_NAME_LENGTH);
    for (i = 0; i < PARTY_SLOT_COUNT; i++) {
        if (g_SaveData.party.order[0][i] == 4) {
            mode = g_SaveData.emi_loaded_character_index & 0x7F;
            if (mode != 5 && mode != 0xC) {
                summary->party_order[i] = 0xB;
                continue;
            }
        }
        summary->party_order[i] = g_SaveData.party.order[0][i];
    }
    summary->level        = leader->level;
    summary->play_clock   = work->play_clock;
    summary->window_style = work->window_style;
    summary->window_clut  = work->window_clut;
    summary->exp          = leader->exp;
    summary->event_flag   = SYS_TestFlag(g_SaveData.scene_event_flags, 0x92U);
    sum                   = 0;
    dest                  = (u8*)&SAVE_IMAGE;
    src                   = (u8*)&g_SaveData;
    g_SaveGameFlags       = (u8)g_Game.flags;
    for (i = 0; i < SAVE_BLOCK_SIZE; i++) {
        *dest++ = *src;
        sum += *src++;
    }
    for (; i < SAVE_IMAGE_SIZE; i++) {
        *dest++ = 0;
    }
    SAVE_IMAGE.checksum = sum;
    if (g_SaveSlotFirst == g_SaveSlotCount) {
        g_SaveSlotCount += 1;
    }
    Menu_SaveCopySlotRow(g_SaveSlotFirst, (u8*)&g_SaveData);
}

/* func_801D6CE4 */
MATCH void Menu_SaveCopySlotRow(u8 slot_index, u8* source_record) {
    g_SaveSlots[slot_index] = *(SaveSlotRow*)(source_record + 0xCA0);
}

/* func_801D6D6C */
MATCH void Menu_InnDrawChoiceWindow(s32 strip_x, s32 strip_y) {
    u16 x;
    u16 y;
    s32 i;

    x = strip_x;
    y = strip_y;
    UI_WindowDraw((x + 4), (y + 4), 82, 72, UI_WINDOW_STYLE_PLAIN, g_SaveData.window_style);
    Menu_DrawPanelFrame(x, y, 9, 8);
    for (i = 0; (i & BYTE_MASK) < 3U; i++) {
        /* The inner u16 cast keeps the sum grouped as the retail code does. */
        WinDrawCueText(x + 28, (u16)((u8)i * 20 + 11 + y), (i & BYTE_MASK) + 0xD2);
    }
    UI_CursorDraw((x + 0x1C) & HALF_MASK, (y + 0xD + g_SaveSlotCursor * 0x14) & HALF_MASK, 0);
}

/* func_801D6E94 */
MATCH void Shop_ClearScreenTile(void) {
    Menu_ClearScreenTile();
}

#define SHOP_FILTER_NAME_WORDS 5

/* One 0x18-byte save-card directory record viewed as 32-bit words for aligned copy. */
typedef struct ShopFilter {
    u32 name_words[SHOP_FILTER_NAME_WORDS];
    u32 count;
} ShopFilter;

/* func_801D6F00 */
MATCH void SAVE_ScanCardSlots(void) {
    ShopFilter* record;
    s32         count;
    u8          i;
    u32         value;
    s32         masked;
    u32         shift;
    s32         bumped;
    s32         offset;
    u32*        count_word;

    g_SaveSlotFirst = SAVE_ScanDirectory((char*)g_SaveScanWildcard, 0x10);
    g_SaveFileCount = 0;
    count           = 0;
    i               = 0;
    if (g_SaveSlotFirst != 0) {
        do {
            offset     = i * 0x18;
            count_word = (u32*)((u8*)&g_SaveCardFileSize + offset);
            value      = *count_word;
            shift      = value >> 13;
            masked     = count & BYTE_MASK;
            if ((value & 0x1FFF) != 0) {
                bumped = masked + 1;
                count  = bumped + shift;
            } else {
                count = masked + shift;
            }
            record = (ShopFilter*)g_SaveCardDirectory + i;
            if (TEXT_CompareN(record, g_SaveCardFileNameFormat, 0x10) == 0) {
                ((ShopFilter*)g_SaveCardDirectory)[g_SaveFileCount] = *record;
                g_SaveFileCount += 1;
            }
            i += 1;
        } while (i < g_SaveSlotFirst);
    }
    g_SaveCardFreeBlocks = 0xF - count;
    g_SaveSlotCount      = g_SaveFileCount;
}

/* func_801D7080 */
MATCH static void SAVE_FormatSlot(void) {
    u8 i;

    for (i = 0; i < 64; i++) {
        g_UITextFormatBuffer[i] = STRING_END;
    }
    TEXT_Format(g_UITextFormatBuffer, g_SaveCardIconTitleFormat, g_SaveCardFullWidthDigits[g_SaveSlotDisplayNumber],
                g_SaveCardFullWidthDigits[g_SaveData.play_clock.hours / 10],
                g_SaveCardFullWidthDigits[g_SaveData.play_clock.hours % 10],
                g_SaveCardFullWidthDigits[g_SaveData.play_clock.minutes / 10],
                g_SaveCardFullWidthDigits[g_SaveData.play_clock.minutes % 10],
                g_SaveCardFullWidthDigits[g_SaveData.characters[CHAR_INDEX_RYU].level / 10],
                g_SaveCardFullWidthDigits[g_SaveData.characters[CHAR_INDEX_RYU].level % 10]);
}

/* Source record block of the slot copy. */

/* func_801D7208 */
MATCH void Menu_ClearSaveSlots(void) {
    SaveSlotRow* slot;
    u8*          first;
    u8           i;
    u8           j;
    s32          offset;

    first                           = &g_SaveSlots[0].bytes.card_index;
    g_SaveSlots[2].bytes.card_index = GAME_NONE;
    g_SaveSlots[1].bytes.card_index = GAME_NONE;
    *first                          = 0xFF;
    slot                            = g_SaveSlots;
    for (j = 0; j < BATTLE_PARTY_CHARACTERS_COUNT; j++) {
        i = 0;
        if (g_SaveSlotCount != 0) {
            do {
                offset = i * 24;
                if ((&g_SaveCardSlotDigit)[offset] - '0' == j) {
                    SAVE_AccessFile(1, &g_SaveCardDirectory[offset], 1, 0x1C, 0xEA0);
                    *slot                  = MEM(SaveSlotRow, PSX_ARENA_SAVE_SLOT_ROW);
                    slot->bytes.card_index = i;
                }
                i++;
            } while (i < g_SaveSlotCount);
        }
        slot++;
    }
}

/* D_801D0C68 */
char g_SaveSlotTitleFormat[SAVE_SLOT_TITLE_FORMAT_SIZE] = "BOF3-%02d/%02d/%02d";
