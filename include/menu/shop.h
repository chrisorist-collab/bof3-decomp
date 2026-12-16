#ifndef MENU_SHOP_H
#define MENU_SHOP_H

#include "game/records.h"
#include "types.h"

#define SAVE_SLOT_ROW_WORDS        (0x1C / sizeof(s32))

/* One save slot row: 0x1C bytes. The copy paths move it as seven words; the
 * drawers read the byte fields. Byte 0x15 holds the source-list index the row
 * was copied from, or 0xFF when the row is empty. */
#define SAVE_SLOT_ROW_PAD_16_BYTES 2
#define SAVE_SLOT_ROW_UNK_18_BYTES 4

typedef union SaveSlotRow {
    struct {
        u8  name[CHARACTER_NAME_LENGTH];        /* 0x00 */
        u8  party_order[PARTY_SLOT_COUNT];      /* 0x05 */
        u8  level;                              /* 0x08 */
        u8  window_style;                       /* 0x09 */
        u8  window_clut;                        /* 0x0A */
        u8  pad_0B;                             /* 0x0B */
        u8  play_hours;                         /* 0x0C */
        u8  play_minutes;                       /* 0x0D */
        u8  play_seconds;                       /* 0x0E */
        u8  play_frames;                        /* 0x0F */
        u32 exp;                                /* 0x10 */
        u8  event_flag;                         /* 0x14 */
        u8  card_index;                         /* 0x15 - source-list index, 0xFF when empty */
        u8  pad_16[SAVE_SLOT_ROW_PAD_16_BYTES]; /* 0x16 */
        u8  unk_18[SAVE_SLOT_ROW_UNK_18_BYTES]; /* 0x18 */
    } bytes;

    s32 words[SAVE_SLOT_ROW_WORDS];
} SaveSlotRow;

DECOMP_STATIC_ASSERT(SaveSlotRow_bytes_card_index, DECOMP_OFFSETOF(SaveSlotRow, bytes.card_index) == 0x15);
DECOMP_STATIC_ASSERT(SaveSlotRow_bytes_size, sizeof(((SaveSlotRow*)0)->bytes) == 0x1C);
ASSERT_SIZE(SaveSlotRow, 0x1C);

#endif
