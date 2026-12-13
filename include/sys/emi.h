#ifndef SYS_EMI_H
#define SYS_EMI_H

#include "platform/types.h"

/* The EMI container: a sector-aligned archive with a header, a 16-byte TOC row
 * per entry, and one payload per entry. A TOC row's type says what the payload
 * is (a RAM copy, a packed payload, a graphics upload, a VAB header or body, an SE
 * table, a sequence package) and its load argument is a destination or a
 * selector for that type. The main executable's loader copies or maps each
 * payload. Measured over all 880 US archives: @source: wiki:formats/emi. */

/* Container layout, measured over all 880 US Breath of Fire III (USA) archives (@source: wiki:formats/emi#padding). */
#define EMI_SECTOR_SIZE           0x800 /* payload alignment; also the first payload offset */
#define EMI_STREAM_TIMEOUT_FRAMES 301   /* frames without progress before a read restarts */
#define EMI_MAGIC_SIZE            8     /* archive header magic size; see EMI_MAGIC_STR */
#define EMI_ARCHIVE_HEADER_SIZE   0x10
#define EMI_TOC_ENTRY_SIZE        0x10 /* TOC row size; the header is 0x10 + entry_count * 0x10 bytes */

/* Entry slots inside one archive (disc names; @source: wiki:formats/emi). */
typedef enum EMISoundSlot {
    EMI_SOUND_SLOT_VAB_HEADER = 0,
    EMI_SOUND_SLOT_SE         = 1, /* BENEMY, BPLCHAR and PLCHAR: the SE table */
    EMI_SOUND_SLOT_SEQUENCE   = 1, /* BGM */
    EMI_SOUND_SLOT_VAB_BODY   = 2, /* BGM: 3 when the archive also carries an SE table at 2 */
} EMISoundSlot;

/* Entry type ids (@source: wiki:formats/emi#entry-types): what the loader does with a payload. */
typedef enum EMIEntryType {
    EMI_ENTRY_COPY          = 0,  /* RAM payload copied to load_arg; may hold code or data */
    EMI_ENTRY_PACKED        = 1,  /* LZ77 payload (include/sys/lz77.h) decoded to load_arg */
    EMI_ENTRY_QUEUED        = 2,  /* queued for the streaming ring with type 1 (EMI_LoadCompressed) */
    EMI_ENTRY_GRAPHICS      = 3,  /* raw graphics upload; load_arg is the upload descriptor */
    EMI_ENTRY_VAB_HEADER    = 6,  /* VAB header; load_arg is the bank selector */
    EMI_ENTRY_VAB_BODY      = 7,  /* VAB body of the same bank */
    EMI_ENTRY_SE            = 8,  /* one VAB bank's SE table
                                   * (@source: wiki:formats/audio#emi-type-8-cue-records) */
    EMI_ENTRY_SEQUENCE_COPY = 9,  /* sequence-side copy with type 10 (EMI_LoadSequence) */
    EMI_ENTRY_SEQUENCE      = 10, /* SEP sequence package (include/audio/sep.h) */
} EMIEntryType;

/* The leading word of every loaded module payload: the id the type-0 loader
 * compares with the archive TOC's cached first word (@source: wiki:formats/emi). The
 * ids are unique per body and line up with the archive families: etc
 * 0x12-0x20 plus 0x141, scenario 0x105-0x11D, boss 0x11E-0x140, battle-effect
 * 0x142-0x143, battle-effect module (bmagic) 0x144-0x1BF. A copy payload keeps
 * its source's id. */
typedef u32 EMIModuleId;

/* The prologue every module payload starts with; an overlay whose prologue carries more data nests this as its first member. */
typedef struct OverlayHeader {
    EMIModuleId id; /* 0x00 the TOC's cached first payload word */
} OverlayHeader;

ASSERT_SIZE(OverlayHeader, 0x4);

/* The ETC overlays load at 0x801D0C00 and share one payload prologue: a word
 * equal to the archive TOC's cached first word (@source: wiki:formats/emi). */
typedef enum OverlayId {
    ETC_OVERLAY_START   = 18, /* START.EMI#8, start menu */
    ETC_OVERLAY_SHOP    = 19, /* SHOP.EMI#0, shop program */
    ETC_OVERLAY_BATE    = 20, /* BATE.EMI#0, draws an ability list (screen unconfirmed) */
    ETC_OVERLAY_SHISU   = 21, /* SHISU.EMI#0, the scena11 shisu screen */
    ETC_OVERLAY_COMMU00 = 24, /* COMMU00.EMI#0, fairy communication minigame */
    ETC_OVERLAY_COMMU01 = 25, /* COMMU01.EMI#7 */
    ETC_OVERLAY_COMMU02 = 26, /* COMMU02.EMI#8 */
    ETC_OVERLAY_COMMU03 = 27, /* COMMU03.EMI#6 */
    ETC_OVERLAY_COMMU04 = 28, /* COMMU04.EMI#6 */
    ETC_OVERLAY_COMMU05 = 29, /* COMMU05.EMI#7 */
    ETC_OVERLAY_GAME00  = 30, /* GAME.EMI#0, game frontend */
    ETC_OVERLAY_SISYOU  = 31, /* SISYOU.EMI#0, master and skill menu */
    ETC_OVERLAY_GAME01  = 32, /* GAME.EMI#1, title */
} OverlayId;

/* States the loader keeps in the type cell besides the entry types. */
typedef enum EMILoaderState {
    EMI_LOADER_STATE_ARCHIVE_HEADER = 5,
} EMILoaderState;

/* Never executable: EMI is a sector-aligned data container, so an entry is classified by type alone (@source: wiki:formats/emi#entry-types). */
typedef struct EMIArchiveHeader {
    u32 entry_count;           /* 0x00 */
    u32 version;               /* 0x04; 1 in all 880 US Breath of Fire III (USA) archives */
    u8  magic[EMI_MAGIC_SIZE]; /* 0x08; EMI_MAGIC_STR */
} EMIArchiveHeader;

ASSERT_SIZE(EMIArchiveHeader, EMI_ARCHIVE_HEADER_SIZE);

/* TOC rows start at 0x10, one per entry, and each payload starts on an EMI_SECTOR_SIZE
 * boundary: `next = current + ((size + 0x7ff) & ~0x7ff)`. `load_arg` is not always a CPU
 * pointer - it is a destination or a selector per type (@source: wiki:formats/emi#load-argument). */
typedef struct EMITocEntry {
    u32 size;       /* 0x00 payload byte size */
    u32 load_arg;   /* 0x04 type-dependent load argument */
    u32 first_word; /* 0x08 cached first payload word */
    u16 type;       /* 0x0c EMIEntryType id */
    u16 padding;    /* 0x0e EMI_TOC_ENTRY_PAD */
} EMITocEntry;

ASSERT_OFFSET(EMITocEntry, size, 0x00);
ASSERT_OFFSET(EMITocEntry, load_arg, 0x04);
ASSERT_OFFSET(EMITocEntry, first_word, 0x08);
ASSERT_OFFSET(EMITocEntry, type, 0x0C);
ASSERT_OFFSET(EMITocEntry, padding, 0x0E);
ASSERT_SIZE(EMITocEntry, EMI_TOC_ENTRY_SIZE);

#endif
