#ifndef SYS_CD_H
#define SYS_CD_H

#include "platform/platform.h"
#include "match/match.h"
#include "sys/emi.h"
#include "types.h"

/* The main executable's CD and EMI loader runtime: the per-entry loader
 * records, the transfer state, and the step counter that advances one entry.
 * The disc file list layout it reads (DiscLba, the slot ids and the family
 * bases) is the format header cd_format.h. */

/* The status byte of a CdSyncCallback handler. Retail compares the full register;
 * GCC 2.7.2 adds a mask for the SDK's byte parameter. */
typedef FAKE(s32) PORT(u8) CDSyncStatus;

/* retail addresses */

/* Both callback initialization and cursor wrap use 24 slots (EMI_ArchiveLoad, EMI_UpdateStream). */
#define EMI_CALLBACK_SLOT_COUNT 24

/* The CD loader state CD_Update dispatches on; g_CDStateHandlers holds the handler of each state. */
typedef enum CDState {
    CD_STATE_IDLE       = 0, /* CD_Idle */
    CD_STATE_SET_SPEED  = 1, /* CD_SetSpeed */
    CD_STATE_SEEK       = 2, /* CD_Seek */
    CD_STATE_SEEK_WAIT  = 3, /* CD_OnSeek */
    CD_STATE_READ       = 4, /* CD_Read */
    CD_STATE_READ_WAIT  = 5, /* CD_OnRead */
    CD_STATE_PAUSE      = 6, /* CD_Pause */
    CD_STATE_PAUSE_WAIT = 7, /* CD_OnPause */
    CD_STATE_IDLE_END   = 8, /* CD_Idle, the stream's last state */
} CDState;

#define CD_STATE_COUNT 9

/* The load in flight: the disc sector it reads from, then its TOC row with `size` counting down. */
typedef struct EMIActiveLoad {
    u32         active_lba;
    EMITocEntry entry;
} EMIActiveLoad;

ASSERT_OFFSET(EMIActiveLoad, entry, 0x04);
ASSERT_SIZE(EMIActiveLoad, 0x14);

/* The 16-byte CD-ROM Mode 2 sector header slot CD_OnReady reads via CdGetSector(..., 3):
 * 4-byte CdlLOC, 8-byte XA subheader, and 4 bytes of trailing COMMON alignment padding. */
typedef struct EmiSectorHeader {
    CdlLOC loc;          /* 0x00 */
    u32    subheader[2]; /* 0x04 */
    u32    pad_0C;       /* 0x0C */
} EmiSectorHeader;

ASSERT_OFFSET(EmiSectorHeader, loc, 0x00);
ASSERT_OFFSET(EmiSectorHeader, subheader, 0x04);
ASSERT_SIZE(EmiSectorHeader, 0x10);

/* The CD/EMI stream: the entry being transferred, its ring cursor, the CD callback state and the last sync result. */
typedef struct EMIStream {
    /* 0x00 */ volatile u32 start_sector;
    /* 0x04 */ volatile u32 bytes_left;
    /* 0x08 */ volatile u32 load_arg;
    /* 0x0C */ volatile u32 first_word;
    /* 0x10 */ volatile u16 entry_type;
    /* 0x12 */ u16          pad_12;
    /* 0x14 */ volatile u32 ring_base;
    /* 0x18 */ volatile u32 requested_slot;
    /* 0x1C */ u32          step;
    /* 0x20 */ u8           pad_20[0x04];
    /* 0x24 */ s32          upload_bytes_left; /* g_EmiUploadBytesLeft */
    /* 0x28 */ volatile u32 upload_cursor;     /* D_80146478 */
    /* 0x2C */ u8           pad_2C[0x04];
    /* 0x30 */ volatile u8  read_status;
    /* 0x31 */ volatile u8  next_slot;
    /* 0x32 */ u8           upload_bank;
    /* 0x33 */ u8           entry_bank;
    /* 0x34 */ volatile u8  vab_slot;        /* D_80146484 */
    /* 0x35 */ volatile u8  source_index;    /* D_80146485 */
    /* 0x36 */ volatile u8  vab_upload_busy; /* D_80146486 */
    /* 0x37 */ u8           pad_37;
    /* 0x38 */ s8           ring_index; /* g_EmiRingIndex */
    /* 0x39 */ s8           ring_slot;
    /* 0x3A */ s8           cd_state;    /* CDState */
    /* 0x3B */ s8           pause_flags; /* D_8014648B: bit flags and the pre-start state */
    /* 0x3C */ s32          cd_sync_status;
    /* 0x40 */ u16          idle_frames;
    /* 0x42 */ u16          seek_retries;
    /* 0x44 */ u8           state;
    /* 0x45 */ u8           pad_45[0x03];
    /* 0x48 */ u8           sync_result[8];    /* g_EmiSyncResult */
    /* 0x50 */ volatile u8  ring_states[24];   /* g_EmiRingStates */
    /* 0x68 */ u32          ring_handlers[24]; /* g_EmiRingHandlers */
    /* 0xC8 */ u32          ring_sizes[24];    /* g_EmiRingSizes */
    /* 0x128 */ u8          pad_128[0x100];
    /* 0x228 */ u32         slot_sectors[64]; /* g_EmiSlotSectors */
    /* 0x328 */ CdlLOC      seek_target;      /* g_EmiSeekTarget */
} EMIStream;

ASSERT_OFFSET(EMIStream, start_sector, 0x00);
ASSERT_OFFSET(EMIStream, bytes_left, 0x04);
ASSERT_OFFSET(EMIStream, load_arg, 0x08);
ASSERT_OFFSET(EMIStream, first_word, 0x0C);
ASSERT_OFFSET(EMIStream, entry_type, 0x10);
ASSERT_OFFSET(EMIStream, ring_base, 0x14);
ASSERT_OFFSET(EMIStream, requested_slot, 0x18);
ASSERT_OFFSET(EMIStream, step, 0x1C);
ASSERT_OFFSET(EMIStream, upload_bytes_left, 0x24);
ASSERT_OFFSET(EMIStream, upload_cursor, 0x28);
ASSERT_OFFSET(EMIStream, read_status, 0x30);
ASSERT_OFFSET(EMIStream, next_slot, 0x31);
ASSERT_OFFSET(EMIStream, upload_bank, 0x32);
ASSERT_OFFSET(EMIStream, entry_bank, 0x33);
ASSERT_OFFSET(EMIStream, vab_slot, 0x34);
ASSERT_OFFSET(EMIStream, source_index, 0x35);
ASSERT_OFFSET(EMIStream, ring_index, 0x38);
ASSERT_OFFSET(EMIStream, ring_slot, 0x39);
ASSERT_OFFSET(EMIStream, cd_state, 0x3A);
ASSERT_OFFSET(EMIStream, cd_sync_status, 0x3C);
ASSERT_OFFSET(EMIStream, idle_frames, 0x40);
ASSERT_OFFSET(EMIStream, seek_retries, 0x42);
ASSERT_OFFSET(EMIStream, state, 0x44);
ASSERT_OFFSET(EMIStream, sync_result, 0x48);
ASSERT_OFFSET(EMIStream, ring_states, 0x50);
ASSERT_OFFSET(EMIStream, ring_handlers, 0x68);
ASSERT_OFFSET(EMIStream, ring_sizes, 0xC8);
ASSERT_OFFSET(EMIStream, slot_sectors, 0x228);
ASSERT_OFFSET(EMIStream, seek_target, 0x328);
ASSERT_SIZE(EMIStream, 0x32C);

/* D_80146450 */
extern EMIStream g_EmiStream;

/* The EMI loader control block, immediately after g_SndXA. */
typedef struct EMILoaderControl {
    u8           stream_mode;        /* 0x00 - g_EmiStreamMode */
    u8           pad_01[3];          /* 0x01 */
    void*        slot_cursor;        /* 0x04 - D_80146844 */
    u32*         header_entry_count; /* 0x08 - g_EmiHeaderEntryCount */
    RECT         upload_rect;        /* 0x0C - g_EmiUploadRect */
    u8           stream_flags;       /* 0x14 - g_EmiStreamFlags */
    volatile u8  busy_15;            /* 0x15 - D_80146855 */
    volatile u8  busy_16;            /* 0x16 - D_80146856 */
    u8           pad_17;             /* 0x17 */
    volatile u32 sector_18;          /* 0x18 - D_80146858 */
    volatile u32 sector_1C;          /* 0x1C - D_8014685C */
} EMILoaderControl;

ASSERT_PSX_OFFSET(EMILoaderControl, header_entry_count, 0x08);
ASSERT_PSX_OFFSET(EMILoaderControl, upload_rect, 0x0C);
ASSERT_PSX_OFFSET(EMILoaderControl, stream_flags, 0x14);
ASSERT_PSX_SIZE(EMILoaderControl, 0x20);

/* The EMI VRAM transfer state. */
typedef struct EMIVRAMLoader {
    u32 vram_type;        /* 0x00 - g_EmiVRAMType */
    u32 vram_row;         /* 0x04 - g_EmiVRAMRow */
    u32 vram_entry_count; /* 0x08 - g_EmiVRAMEntryCount */
    u32 vram_step;        /* 0x0C - g_EmiVRAMStep */
    u32 reserved_10;      /* 0x10 - D_8018B4B0 */
} EMIVRAMLoader;

ASSERT_OFFSET(EMIVRAMLoader, vram_row, 0x04);
ASSERT_OFFSET(EMIVRAMLoader, vram_entry_count, 0x08);
ASSERT_OFFSET(EMIVRAMLoader, vram_step, 0x0C);
ASSERT_SIZE(EMIVRAMLoader, 0x14);

/* The EXE-side stream entry points are registry rows (EMI_Ldr*). */

/* D_80146468 */
FAKE_ALIAS_DECL(volatile u32 g_EmiRequestedSlotId);

/* Disc/read-side helpers. */
/* Loads the archive of the requested BGM selection when it differs from the active one, then starts its cue. */
/* EXE-side stream entry points. */
/* Starts the key-based CD request for one XA stream file; the key is the file type in bits 12 and up and an
 * entry count below. Every caller also passes a second word that the loader never reads. */
/* Arms the loader for a character's family key (three party bytes plus the form flag) and waits for the stream. */

#endif
