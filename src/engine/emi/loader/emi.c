#include "engine/slus/slus.h"
#include "hooks/overlay.h"
#include "hooks/online.h"
#include "platform/emi.h"

static void EMI_ArchiveStart(void);

static void EMI_UpdateStream(void);

static void EMI_SectorCopy(void);

static DiscLba EMI_ArchiveGetSector(EMISlotId emi_id);

/* Initializes the EMI/CD bootstrap state before the first active entry is installed. */
/* func_80161F58 */
MATCH void EMI_Init(void) {
    s32           i;
    u8*           slot_state;
    u32           bootstrap_address;
    u8            empty_state;
    volatile u32* loader_state;

    while (CdInit() == 0) {
    }

    VSync(3);

    bootstrap_address = AREA_WORK;
    empty_state       = 0xFF;
    i                 = 0x17;
    loader_state      = &g_EmiStream.ring_base;
    slot_state        = (u8*)&g_EmiStream.ring_states[0x17];

    *loader_state              = bootstrap_address;
    g_EmiStreamMode            = 0;
    g_EmiStream.cd_state       = CD_STATE_IDLE;
    g_EmiStream.cd_sync_status = 0;
    g_SndXA.stream_id          = 0xFFFF;

    do {
        *slot_state = empty_state;
        i -= 1;
        slot_state -= 1;
    } while (i >= 0);
}

/* Initializes EMI streaming state, refreshes the active LBA, and installs CD callbacks. */
/* func_80161FDC */
MATCH void EMI_ArchiveLoad(u32 emi_id) {
    u32 cd_base;
    u32 active_lba;
    u32 current_lba;
    u32 max_lba;
    u32 ring_index;
    u32 new_lba;
    u8  slot;

    #ifdef BOF3_GODOT_ONLINE
    Online_BattleTrace("archive", emi_id, 0, 0);
    #endif
    if (HOOK_EMI_ARCHIVE_LOAD(emi_id) != 0) {
        return;
    }

    cd_base                 = AREA_WORK;
    ring_index              = 0;
    g_EmiRequestedSlotId    = emi_id;
    g_EmiNextSlot           = 0;
    g_EmiStream.upload_bank = 0;
    g_EmiVABUploadBusy      = 0;
    g_EmiStream.ring_index  = 1;
    g_EmiStream.ring_slot   = 0;
    g_EmiRingBase           = cd_base;

    do {
        g_EmiRingStates[ring_index] = 0xFF;
        ring_index += 1;
    } while (ring_index < EMI_CALLBACK_SLOT_COUNT);

    if (g_EmiStreamMode == 2) {
        if (CdSync(1, g_EmiStream.sync_result) != CdlNoIntr) {
            if ((g_EmiStream.sync_result[0] & (CdlStatPlay | CdlStatSeek | CdlStatRead)) != 0) {
                g_EmiStream.pause_flags = 1;
            }
        }
    }

    max_lba         = g_EmiMaxLba;
    current_lba     = g_EmiCurrentLba;
    g_EmiStreamMode = 1;
    if (max_lba < current_lba) {
        g_EmiMaxLba = current_lba;
    }

    active_lba                  = g_EmiRequestedSlotId;
    g_EmiCurrentLba             = 0;
    new_lba                     = EMI_ArchiveGetSector(active_lba);
    slot                        = g_EmiNextSlot;
    g_EmiStream.slot_sectors[0] = new_lba;
    g_EmiSectorCursor           = new_lba;
    g_EmiNextSlot               = slot + 1;
    EMI_NextEntry(slot);

    g_EmiBytesLeft    = EMI_SECTOR_SIZE;
    g_EmiStream.state = 0;
    CdReadyCallback(CD_OnReady);
    CdSyncCallback((CdlCB)CD_OnSync);
    EMI_ArchiveStart();
}

/* Returns one loader slot's disc start LBA from the file table. */
/* func_80162160 */
MATCH static DiscLba EMI_ArchiveGetSector(EMISlotId emi_id) {
    return HOOK_EMI_SLOT_LBA(emi_id, g_EmiSlotLbas[emi_id]);
}

/* Resets EMI transfer counters, converts the current LBA to CdlLOC, and arms the next loader phase. */
/* func_80162178 */
MATCH static void EMI_ArchiveStart(void) {
    volatile u8* read_progress;
    s8           state;
    u32          lba;

    read_progress           = &g_EmiStream.state;
    *read_progress          = 0;
    lba                     = g_EmiSectorCursor;
    g_EmiStream.idle_frames = 0;
    CdIntToPos(lba, &g_EmiStream.seek_target);
    g_EmiStream.seek_retries = 3;
    g_EmiReadStatus          = 0;
    state                    = g_EmiStream.pause_flags;
    g_EmiStream.cd_state     = state == 1 ? CD_STATE_PAUSE : CD_STATE_SET_SPEED;
}

#include "engine/cd/drive/cd_on_sync.c"
#include "engine/cd/drive/cd_on_ready.c"

/* Validates the active EMI header tag and builds cumulative sector offsets for its entries; invalid tags disable the active load. */
/* func_80162500 */
MATCH void EMI_ReadToc(void) {
    u8*           header;
    u8*           tag;
    s32           tag_count;
    s32           tag_index;
    u32*          entry;
    u32*          offsets;
    u32*          sector_offsets;
    s32*          entry_count;
    u32           next_offset;
    u32           header_address;
    u8*           loader_state;
    volatile u32* loader_word;
    s32           next_count;

    tag_index             = 7;
    loader_word           = &g_EmiRingBase;
    loader_state          = (u8*)loader_word + 0x30;
    header_address        = *loader_word;
    tag_count             = 7;
    header                = MEM_PTR(u8, header_address);
    g_EmiHeaderEntryCount = (u32*)header;
    g_EmiTocCursor.bytes  = header;

    do {
        tag = header + tag_index;
        if (tag[8] != g_EmiHeaderTag[tag_count]) {
            loader_state[0]     = 0;
            loader_state[-0x14] = 1;
            return;
        }
        next_count = tag_count--;
        tag_index--;
    } while (next_count != 0);

    sector_offsets    = g_EmiStream.slot_sectors;
    next_offset       = sector_offsets[0] + 1;
    sector_offsets[1] = next_offset;
    entry_count       = (s32*)g_EmiHeaderEntryCount;
    tag_index         = 2;
    if (*entry_count < 2) {
        return;
    }

    entry   = (u32*)(g_EmiTocCursor.bytes + 0x20);
    offsets = sector_offsets + 2;
    do {
        next_offset += (entry[-4] + 0x7FFu) >> 11;
        *offsets = next_offset;
        entry += 4;
        tag_index++;
        offsets++;
    } while (tag_index <= *entry_count);
}

/* Copies the current type-0 EMI payload to RAM, then advances the loader's completed-entry count. */
/* func_801625E4 */
MATCH void EMI_LoadToRam(void) {
    s32* completed_entries;

    if (HOOK_EMI_LOAD_ENTRY(g_EmiLoadArg, g_EmiStream.first_word, g_EmiBytesLeft) != 0) {
        if (g_EmiBytesLeft > EMI_SECTOR_SIZE) {
            g_EmiBytesLeft -= EMI_SECTOR_SIZE;
        } else {
            g_EmiBytesLeft = 0;
        }
        g_EmiStream.step += 1;
        return;
    }

    EMI_SectorCopy();
    HOOK_ONLINE_AREA_COPY_RECEIPT();
    completed_entries  = &g_EmiStream.step;
    *completed_entries = *completed_entries + 1;
}

/* Records the current EMI dispatch handler for the active ring slot, marks that slot active, and advances the loader step. */
/* func_80162618 */
MATCH void EMI_LoadCompressed(void) {
    s8*           flag;
    volatile u32* handlers;

    flag            = &g_EmiStream.ring_slot;
    handlers        = (u32*)((flag + 0x2F));
    handlers[*flag] = g_EmiLoadArg;
    /* FAKE: barrier reproduces slot index reload ordering. */
    FAKE_BARRIER();
    g_EmiRingStates[*flag] = 1;

    if (g_EmiStream.step == 0) {
        g_EmiRingStates[*flag] = 2;
    }

    g_EmiStream.step += 1;
}

/* On the first call resets the strip and unpacks its type, row and entry count from g_EmiLoadArg. */
/* func_80162698 */
MATCH void EMI_LoadToVRAM(void) {
    u32* loader_step;
    u32* dispatches;
    u32  packed;
    u32  dispatch;
    u8   next_index;

    loader_step = &g_EmiStream.step;
    if (*loader_step == 0) {
        g_EmiVRAMStep       = 0;
        packed              = g_EmiLoadArg;
        g_EmiVRAMType       = (packed >> 24) & 0x3F;
        g_EmiVRAMRow        = (packed >> 16) & 0x1F;
        g_EmiVRAMEntryCount = (packed >> 8) & 0x3F;
    }

    g_EmiRingStates[g_EmiStream.ring_slot] = 3;
    dispatch                               = g_EmiVRAMStep;
    next_index                             = g_EmiVRAMStep + 1;
    g_EmiVRAMStep                          = next_index;
    dispatches                             = loader_step + 19;
    dispatches[g_EmiStream.ring_slot]      = ((dispatch + g_EmiVRAMType) << 24) + (g_EmiVRAMRow << 16);

    if (next_index >= g_EmiVRAMEntryCount) {
        g_EmiVRAMStep = 0;
        g_EmiVRAMRow++;
    }

    *loader_step = *loader_step + 1;
}

/* Selects the next EMI entry, transfers its dispatch metadata into loader state, releases any prior owner, and advances the loader step. */
/* func_80162790 */
MATCH void EMI_VABLoadHeader(void) {
    /* FAKE: unused frame, 64 bytes. */
    FAKE_STACK_PADS(u8, 64);
    volatile u32* table_word;
    u32           word;
    u8            slot;
    u16           index;

    if (g_EmiStep == 0) {
        table_word   = &g_EmiLoadArg;
        slot         = g_EmiNextSlot;
        word         = *table_word;
        g_EmiVABSlot = slot;

        word           = g_EmiBankLinks[word].index;
        index          = word;
        g_EmiEntryBank = index;
        /* FAKE: barrier pins index store before entry lookup. */
        /* FAKE: barrier reproduces store then reload ordering. */
        FAKE_BARRIER();
        *table_word                     = g_EmiBankLinks[(u8)index].word;
        g_EmiBankLinks[(u8)index].state = 0;
        /* FAKE: keeps the owner-byte reload below both table stores. */
        FAKE_ORDER_FENCE();

        if (g_SelectionEffectVoices[g_EmiEntryBank] != -1) {
            SsUtAllKeyOff(0);
            SsSepClose(g_SelectionEffectVoices[g_EmiStream.upload_bank]);
            g_SelectionEffectVoices[g_EmiEntryBank] = -1;
        }
    }

    EMI_SectorCopy();
    {
        u32* loader_step;
        loader_step  = &g_EmiStep;
        *loader_step = *loader_step + 1;
    }
}

/* Starts the current EMI entry transfer and records either its active-slot state or a terminal loader error before advancing the step. */
/* func_80162898 */
MATCH void EMI_VABLoadBody(void) {
    u32 read_cursor;
    u8  entry_index;
    u8  source_index;

    if (g_EmiStream.step == 0) {
        SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
        SsVabClose(g_EmiBanks[g_EmiStream.entry_bank].vab_id);
        entry_index = g_EmiStream.entry_bank;
        if (SsVabOpenHeadSticky(MEM_PTR(u8, g_EmiBanks[entry_index].vab_header), g_EmiBanks[entry_index].vab_id,
                                g_EmiBanks[entry_index].spu_address) == -1) {
            g_EmiReadStatus   = 2;
            g_EmiStream.state = 0;
            return;
        }

        FAKE_VOLATILE(u32, g_EmiStream.ring_handlers[g_EmiStream.ring_slot]) = (u32)-1;
        g_EmiVABUploadBusy                                                   = 1;
        read_cursor                                                          = g_EmiBytesLeft;
        source_index                                                         = g_EmiNextSlot;
        g_EmiUploadCursor                                                    = read_cursor + EMI_SECTOR_SIZE;
        g_EmiSourceIndex                                                     = source_index;
    }

    g_EmiRingStates[g_EmiStream.ring_slot] = 4;
    g_EmiStream.step += 1;
}

/* Selects the current EMI entry's primary destination, advances the loader state machine, and advances the loader step. */
/* func_801629F0 */
MATCH void EMI_LoadSE(void) {
    Seam_GuardEmiLoadSE(PSX_UNPACK_ADDR(u8, g_EmiBanks[g_EmiStream.entry_bank].se_records), &g_EmiStream.step,
                        &g_EmiBytesLeft, MEM_PTR(void, g_EmiRingBase + (g_EmiStream.ring_slot << 11)), CdGetSector);
    if (g_EmiStream.step == 0) {
        Seam_EmiLoadSESetArg(g_EmiStream.load_arg, g_EmiBanks[g_EmiStream.entry_bank].se_records);
    }

    EMI_SectorCopy();
    g_EmiStream.step += 1;
}

/* Selects the current EMI entry's alternate destination, marks the entry with flag 2, advances the loader state machine, and advances the loader step. */
/* func_80162A6C */
MATCH void EMI_LoadSequence(void) {
    if (g_EmiStream.step == 0) {
        g_EmiStream.load_arg = g_EmiBanks[g_EmiStream.entry_bank].sequence_buffer;
        g_EmiBanks[g_EmiStream.entry_bank].flags |= 2;
    }

    EMI_SectorCopy();
    g_EmiStream.step += 1;
}

/* Starts the transfer of slot. */
/* func_80162B08 */
MATCH s32 EMI_NextEntry(u8 slot) {
    volatile EMITocEntry* toc_entry;
    s32                   result;
    u32                   first_sector;

#ifdef AVOID_UB
    /* Retail reads the entry count before EMI_ReadToc has set the pointer; the unsigned compare against slot 0 makes the result "continue". */
    if (g_EmiHeaderEntryCount != NULL && *g_EmiHeaderEntryCount < slot) {
        return 0;
    }
#else
    if (*g_EmiHeaderEntryCount < slot) {
        return 0;
    }
#endif
    if (((g_EmiStreamFlags & 0x20u) != 0) && (g_EmiTocCursor.slots[slot].type < EMI_ENTRY_VAB_HEADER)) {
        return 0;
    }

    if (slot == 0u) {
        first_sector   = g_EmiSlotSectors[0];
        g_EmiBytesLeft = EMI_SECTOR_SIZE;
        /* FAKE: statement boundary keeps the retail register order and schedule; the plain form without barriers is 12 bytes short. */
        do {
            g_EmiEntryType = EMI_LOADER_STATE_ARCHIVE_HEADER;
        } while (0);
        result           = 1;
        g_EmiStream.step = result;
        g_EmiStartSector = first_sector;
    } else {
        g_EmiStartSector = g_EmiSlotSectors[slot];
        toc_entry        = g_EmiTocCursor.slots - -slot;
        g_EmiBytesLeft   = toc_entry->size;
        g_EmiLoadArg     = toc_entry->load_arg;
        g_EmiFirstWord   = toc_entry->first_word;
        g_EmiStep        = 0;
        g_EmiEntryType   = toc_entry->type;
        HOOK_EMI_NEXT_ENTRY(g_EmiRequestedSlotId, slot, toc_entry->type, toc_entry->load_arg, toc_entry->first_word,
                            toc_entry->size);
        /* FAKE: barrier holds the return constant after the state store. */
        FAKE_ORDER_FENCE();
        result = 1;
    }

    return result;
}

/* Copies the next EMI transfer chunk from the CD sector buffer, wrapping into the active slot's sector when a partial sector remains. */
/* func_80162C14 */
MATCH static void EMI_SectorCopy(void) {
    u32  transfer_words;
    u32  transfer_size;
    u32  transfer_address;
    u32* transfer_size_ptr;

    transfer_size_ptr = (u32*)&g_EmiBytesLeft;
    transfer_size     = *transfer_size_ptr;
    if (transfer_size >= 0x801u) {
        *transfer_size_ptr = transfer_size - 0x800u;
        CdGetSector(MEM_PTR(void, g_EmiLoadArg), 0x200);
        g_EmiLoadArg += 0x800u;
    } else {
        transfer_address = g_EmiLoadArg;
        transfer_words   = (transfer_size + 3u) >> 2;
        CdGetSector(MEM_PTR(void, transfer_address), transfer_words);

        if (transfer_words != 0x200u) {
            CdGetSector(MEM_PTR(void, g_EmiRingBase + (g_EmiStream.ring_slot << 11)), 0x200u - transfer_words);
        }

        *transfer_size_ptr = 0;
        g_EmiLoadArg += transfer_words << 2;
    }
}

/* Selects the CD pause state and EMI phase 2, then clears its busy flag. */
/* func_80162CD8 */
MATCH void EMI_ArchiveEnd(void) {
    g_EmiStream.cd_state    = CD_STATE_PAUSE;
    g_EmiStream.state       = 0;
    g_EmiStream.pause_flags = 2;
}

/* Returns true only when the EXE-side EMI loader reached ready state 3. */
/* func_80162D00 */
MATCH bool EMI_IsReady(void) {
    return HOOK_ONLINE_BATTLE_EMI_READY(g_EmiStream.state == 3u);
}

#include "engine/cd/drive/cd_update.c"
#include "engine/cd/drive/cd_idle.c"
#include "engine/cd/drive/cd_set_speed.c"
#include "engine/cd/drive/cd_seek.c"
#include "engine/cd/drive/cd_on_seek.c"
#include "engine/cd/drive/cd_read.c"
#include "engine/cd/drive/cd_on_read.c"
#include "engine/cd/drive/cd_pause.c"
#include "engine/cd/drive/cd_on_pause.c"
/* Dispatches to the mode handler selected by the flag. */

/* func_80163010 */
MATCH void EMI_Update(void) {
    if (HOOK_EMI_UPDATE() != 0) {
        return;
    }
    if (g_EmiStreamMode == 1) {
        EMI_UpdateStream();
    } else if (g_EmiStreamMode == 2) {
        SND_XAUpdate();
    }
}

/* Once per frame while an archive streams. */
/* func_8016305C */
MATCH static void EMI_UpdateStream(void) {
    EmiRingSteps callbacks;
    volatile u8* head;
    s8*          slot;
    s8           next;
    s32          count;
    u16*         frame_counter;

    head      = &g_EmiStream.read_status;
    callbacks = g_EmiRingSteps;
    if (*head != 0) {
        g_EmiStream.state = 0;
        EMI_ArchiveStart();
    }
    /* FAKE: the scheduler sinks the zeroing past the call; hold it in the call's delay slot, where retail keeps the move. */
    do {
        count = 0;
    } while (0);
    CD_Update();
    if ((g_EmiRingStates[g_EmiRingIndex] & 0x80) == 0) {
        slot = (s8*)(head + 8);
        do {
            ((Callback)callbacks.steps[g_EmiRingStates[*slot] & 0x7F])();
            g_EmiRingStates[*slot] = 0xFF;
            next                   = *slot + 1;
            *slot                  = next;
            if (next == EMI_CALLBACK_SLOT_COUNT) {
                *slot = 1;
            }
            *(u16*)(slot + 8) = 0;
            count++;
        } while ((g_EmiRingStates[*slot] & 0x80) == 0);
    }
    if (count == 0) {
        u8* read_progress = &g_EmiStream.state;

        if (*read_progress == 2) {
            *read_progress   = 3;
            g_EmiStreamFlags = 0;
        }
    }
    frame_counter = &g_EmiStream.idle_frames;
    if ((s16)(*frame_counter)++ >= EMI_STREAM_TIMEOUT_FRAMES) {
        if (g_EmiStream.state == 1) {
            EMI_ArchiveStart();
        }
    }
    if (g_EmiReadStatus != 0) {
        g_EmiStream.state = 0;
        EMI_ArchiveStart();
    }
}

/* No-op (empty body in retail). */
/* func_80163230 */
MATCH void EMI_SectorIdle(void) {
}

/* The subtract-of-negated-offset form is load-bearing: retail's `addu v1,v1,v0` needs the pointer as the first operand after folding. */
/* func_80163238 */
MATCH void EMI_SectorDecompress(void) {
    LZ77_DecodeBegin(MEM_PTR(u8, g_EmiStream.ring_handlers[g_EmiStream.ring_index]));
    EMI_SectorCopyToScratchpad();
}

/* Copies two 0x400-byte halves of the active CD sector to scratchpad. */
/* func_8016327C */
MATCH void EMI_SectorCopyToScratchpad(void) {
    /* FAKE: retail keeps the CD-sector base in a0. */
    FAKE_REG(u32, base, "a0");
    u32 i;

    {
        s8*  slot;
        u32* scratch;

        scratch    = SP_PTR(u32, 0);
        slot       = &g_EmiStream.ring_index;
        D_8018B4B0 = 0;
        do {
            i          = D_8018B4B0;
            base       = g_EmiRingBase;
            D_8018B4B0 = i + 1;
            scratch[i] = *MEM_PTR(u32, (*slot << 11) + base + i * 4);
        } while (i + 1 < 256U);
    }
    LZ77_DecodeStep();
    {
        s8*  slot;
        s8*  guard;
        u32* scratch;

        guard = &g_EmiStream.ring_index;
        if (g_EmiStream.ring_sizes[*guard] >= 0x401U) {
            scratch    = SP_PTR(u32, 0);
            D_8018B4B0 = 0;
            slot       = guard;
            do {
                i          = D_8018B4B0;
                base       = g_EmiRingBase;
                D_8018B4B0 = i + 1;
                scratch[i] = *MEM_PTR(u32, (*slot << 11) + base + i * 4 + 0x400);
            } while (i + 1 < 256U);
            LZ77_DecodeStep();
        }
    }
}

/* Programs the sprite rectangle for the current stream slot from its record entry and uploads the slot's image when it fits the screen. */
/* func_80163378 */
MATCH void EMI_SectorUploadImage(void) {
    s8* idxp;
    s8  index;
    u8* base;
    u8* entry;
    u8  v;
    s16 h;

    setWH(&g_EmiUploadRect, 0x20, 0x20);
    idxp  = &g_EmiStream.ring_index;
    h     = *idxp;
    index = h;
    base  = (u8*)g_EmiStream.ring_handlers;
    entry = base;
    entry += index << 2;
    v                 = entry[3];
    g_EmiUploadRect.x = (v << 5);
    h                 = (*(u16*)(entry + 2) & 0x3F);
    g_EmiUploadRect.y = (h << 5);
    if (((v << 5) < 0x3E9) && ((h << 5) < 0x1F5)) {
        LoadImage(&g_EmiUploadRect, MEM_PTR(u32, g_EmiStream.ring_base + (index << 11)));
    }
}

/* Sends the next chunk of the pending sound bank body to the SPU; when the body is in, opens the bank's sequence set and plays the queued sequence. */
/* func_80163418 */
MATCH void EMI_VABUploadBody(void) {
    s32*          state;
    s32*          sizes;
    s8*           slot;
    volatile u32* ring;
    u8*           bank;
    s32           result;
    s8            voice;
    s32           index;

    slot  = &g_EmiStream.ring_index;
    index = *slot;
    state = (s32*)&g_EmiStream.ring_handlers[index];
    if (*state != -1) {
        while ((s16)SsVabTransCompleted(SS_IMMEDIATE) == 0) {
        }
    } else {
        g_EmiStream.upload_bank       = g_EmiStream.entry_bank;
        g_EmiStream.upload_bytes_left = g_EmiUploadCursor;
        *state                        = 0;
    }
    ring   = &g_EmiStream.ring_base;
    sizes  = (s32*)g_EmiStream.ring_sizes;
    result = SsVabTransBodyPartly(MEM_PTR(u8, *ring + (g_EmiStream.ring_index << 11)), sizes[g_EmiStream.ring_index],
                                  g_EmiBanks[g_EmiStream.upload_bank].vab_id);
    g_EmiStream.upload_bytes_left -= sizes[g_EmiStream.ring_index];
    if ((g_EmiStream.upload_bytes_left == 0) && (result == g_EmiBanks[g_EmiStream.upload_bank].vab_id)) {
        g_EmiVABUploadBusy = 0;
        while ((s16)SsVabTransCompleted(SS_IMMEDIATE) == 0) {
        }
    }
    if (result == -1) {
        g_EmiReadStatus = 2;
    }
    if (result < 0) {
        return;
    }
    bank = &g_EmiStream.upload_bank;
    if (g_EmiBanks[*bank].flags & 2) {
        voice = SsSepOpenJ(MEM_PTR(u32, g_EmiBanks[*bank].sequence_buffer), g_EmiBanks[*bank].vab_id, 4);
        g_SelectionEffectVoices[*bank] = voice;
        if ((s8)voice == -1) {
            g_EmiReadStatus = 2;
            return;
        }
        g_EmiBanks[*bank].flags &= ~2;
    }
    if ((g_EmiStreamFlags & 0x40) && (g_EmiStream.upload_bank == g_EmiPendingSepSlot)) {
        SND_SeqPlay(g_EmiStream.upload_bank, g_EmiPendingSequence, 100, 100);
    }
}

const Callback g_CDStateHandlers[CD_STATE_COUNT] = {
    CD_Idle, CD_SetSpeed, CD_Seek, CD_OnSeek, CD_Read, CD_OnRead, CD_Pause, CD_OnPause, CD_Idle,
};

const EmiRingSteps g_EmiRingSteps = {
    {
     (uptr)EMI_SectorIdle,
     (uptr)EMI_SectorCopyToScratchpad,
     (uptr)EMI_SectorDecompress,
     (uptr)EMI_SectorUploadImage,
     (uptr)EMI_VABUploadBody,
     (uptr)EMI_DoNothing,
     }
};
