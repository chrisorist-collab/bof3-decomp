#ifndef OVERLAY_ETC_START_09_H
#define OVERLAY_ETC_START_09_H

/* The etc/start/09 save overlay's local declarations. */

#include "shared/etc.h"

/* Save-directory entries and the address of the save file buffer (g_SaveHeader, then the save data). */
#define SAVE_DIR_NAME_MAX    20
#define SAVE_DIR_SIZE        0x18
#define SAVE_FILE_ADDR       0x800C1800u

/* Card-name table dimensions. */
#define CARD_NAME_MAX        8
#define CARD_NAME_SIZE       0x30
#define CARD_WILDCARD_MAX    4

#define TIM_HEADER_SIZE      0x08
#define TIM_CLUT_BLOCK_SIZE  0x2C
#define TIM_IMAGE_BLOCK_SIZE 0x8C
#define TIM_ICON_SIZE        0xC0
#define TIM_CLUT_COLORS      16
#define TIM_IMAGE_WORDS      64

/* Memory card file header layout (the PsyQ sample's _CARD). */
#define SAVE_MAGIC_SIZE      2
#define SAVE_TITLE_SIZE      64
#define SAVE_RESERVE_SIZE    28
#define SAVE_ICON_COUNT      3
#define SAVE_HEADER_SIZE     0x200

typedef enum TimFlags {
    TIM_FLAG_CLUT = 1 << 3,
} TimFlags;

typedef struct SaveFile {
    char name[SAVE_DIR_NAME_MAX];
    s32  size;
} SaveFile;

ASSERT_OFFSET(SaveFile, name, 0x00);
ASSERT_OFFSET(SaveFile, size, 0x14);
ASSERT_SIZE(SaveFile, SAVE_DIR_SIZE);

typedef struct {
    OverlayHeader overlay;                      /* 0x00 0x141 module header word */
    char          port0_prefix[CARD_NAME_MAX];  /* 0x04 "bu00:" */
    char          port1_prefix[CARD_NAME_MAX];  /* 0x0C "bu10:" */
    char          game_id[CARD_NAME_MAX];       /* 0x14 "BASLUS" */
    char          port0_pattern[CARD_NAME_MAX]; /* 0x1C "bu00:*" */
    char          port1_pattern[CARD_NAME_MAX]; /* 0x24 "bu10:*" */
    char          wildcard[CARD_WILDCARD_MAX];  /* 0x2C "*" */
} CardNames;

ASSERT_OFFSET(CardNames, overlay, 0x00);
ASSERT_OFFSET(CardNames, port0_prefix, 0x04);
ASSERT_OFFSET(CardNames, port1_prefix, 0x0C);
ASSERT_OFFSET(CardNames, game_id, 0x14);
ASSERT_OFFSET(CardNames, port0_pattern, 0x1C);
ASSERT_OFFSET(CardNames, port1_pattern, 0x24);
ASSERT_OFFSET(CardNames, wildcard, 0x2C);
ASSERT_SIZE(CardNames, CARD_NAME_SIZE);

typedef struct {
    u32 magic; /* 0x00 0x10 = TIM magic */
    u32 flags; /* 0x04 TimFlags; bits 0-2 0 = 4bpp */
} TimHeader;

ASSERT_OFFSET(TimHeader, magic, 0x00);
ASSERT_OFFSET(TimHeader, flags, 0x04);
ASSERT_SIZE(TimHeader, TIM_HEADER_SIZE);

/* Shared 12-byte TIM block header: total block byte length plus VRAM target rectangle. */
typedef struct TimBlockHeader {
    u32 length; /* 0x00 block bytes incl. header */
    u16 x;      /* 0x04 VRAM x */
    u16 y;      /* 0x06 VRAM y */
    u16 width;  /* 0x08 16-bit words per row */
    u16 height; /* 0x0A rows */
} TimBlockHeader;

ASSERT_OFFSET(TimBlockHeader, length, 0x00);
ASSERT_OFFSET(TimBlockHeader, x, 0x04);
ASSERT_OFFSET(TimBlockHeader, y, 0x06);
ASSERT_OFFSET(TimBlockHeader, width, 0x08);
ASSERT_OFFSET(TimBlockHeader, height, 0x0A);
ASSERT_SIZE(TimBlockHeader, 0x0C);

typedef struct TimClutBlock {
    TimBlockHeader header; /* 0x00 block bytes incl. header: 0x2C */

    union {
        u16          color[TIM_CLUT_COLORS];
        SaveIconClut save_clut;
    } data; /* 0x0C CLUT words */
} TimClutBlock;

ASSERT_OFFSET(TimClutBlock, header, 0x00);
ASSERT_OFFSET(TimClutBlock, data, 0x0C);
ASSERT_SIZE(TimClutBlock, TIM_CLUT_BLOCK_SIZE);

typedef struct TimImageBlock {
    TimBlockHeader header; /* 0x00 block bytes incl. header: 0x8C */

    union {
        u16      word[TIM_IMAGE_WORDS];
        SaveIcon save_icon;
    } data; /* 0x0C 16x16 4bpp pixels, 64 VRAM words */
} TimImageBlock;

ASSERT_OFFSET(TimImageBlock, header, 0x00);
ASSERT_OFFSET(TimImageBlock, data, 0x0C);
ASSERT_SIZE(TimImageBlock, TIM_IMAGE_BLOCK_SIZE);

typedef struct {
    TimHeader     header; /* 0x00 */
    TimClutBlock  clut;   /* 0x08 */
    TimImageBlock image;  /* 0x34 */
} TimIcon;

ASSERT_OFFSET(TimIcon, header, 0x00);
ASSERT_OFFSET(TimIcon, clut, 0x08);
ASSERT_OFFSET(TimIcon, image, 0x34);
ASSERT_SIZE(TimIcon, TIM_ICON_SIZE);

/* The memory card file header block: the PsyQ sample's _CARD. */
typedef struct {
    char         magic[SAVE_MAGIC_SIZE];     /* 0x00 "SC" */
    u8           type;                       /* 0x02 0x11-0x13: icon frames 1-3 */
    u8           block_entry;                /* 0x03 card blocks the file uses */
    char         title[SAVE_TITLE_SIZE];     /* 0x04 */
    u8           reserve[SAVE_RESERVE_SIZE]; /* 0x44 */
    SaveIconClut clut;                       /* 0x60 */
    SaveIcon     icons[SAVE_ICON_COUNT];     /* 0x80 */
} SaveHeader;

ASSERT_OFFSET(SaveHeader, magic, 0x00);
ASSERT_OFFSET(SaveHeader, type, 0x02);
ASSERT_OFFSET(SaveHeader, block_entry, 0x03);
ASSERT_OFFSET(SaveHeader, title, 0x04);
ASSERT_OFFSET(SaveHeader, reserve, 0x44);
ASSERT_OFFSET(SaveHeader, clut, 0x60);
ASSERT_OFFSET(SaveHeader, icons, 0x80);
ASSERT_SIZE(SaveHeader, SAVE_HEADER_SIZE);

/* The card file header at the start of the save file buffer; the code addresses it as a literal (lui/ori), so it is a fixed-address view, not a linked symbol. */
#define g_SaveHeader               (*MEM_PTR(SaveHeader, SAVE_FILE_ADDR))

#define SAVE_CARD_DIR_SLOTS        15
#define SAVE_CARD_DEVICE_NAME_SIZE 16
#define SAVE_CARD_PATH_SIZE        32
#define SAVE_CARD_PATTERN_SIZE     128

/* Retail-address data symbols, in address order. */
/* D_8018E990 */
extern SaveFile g_SaveCardDirectory[SAVE_CARD_DIR_SLOTS];
/* D_801EFE54: three 16x16 4bpp TIM save icons. */
extern TimIcon  asset_save_icons[SAVE_ICON_COUNT];

/* SDK and cross-unit functions used by this image. */

#endif
