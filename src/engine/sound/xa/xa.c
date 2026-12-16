/* The XA stream. */
#include "engine/slus/slus.h"
#include "hooks/overlay.h"

#define SND_XA_RESOLVE_PAD_BYTES 8

static void SND_XASetSyncResult(CDSyncStatus intr, u8* result);

static void SND_XAResolveStream(s32 stream_id);

static bool SND_XAIsShellOpen(void);

static void SND_FadeCDVolume(s32 level);

/* Resets the loader request block for the given position. */
/* func_801636A0 */
MATCH void SND_XAStartStream(s32 key, s32 unused) {
    s16* req;

    req                       = &g_SndXAStreamStatus;
    *req                      = 0;
    g_SndXA.emi_service_state = SND_XA_STATE_SEEK;
    g_SndXA.stream_id         = key;
    g_SndXAPlayStatus         = 0;
    g_SndXA.stop_requested    = 0;
    g_SndXASeekDone           = 0;
    g_SndXA.retry_count       = 0;
    g_SndXA.wait_frames       = 0;
    g_EmiStreamMode           = 2;
    g_EmiStream.state         = 0;
    SND_XAResolveStream(key);
    CdIntToPos(g_SndXA.start_sector, (CdlLOC*)((u8*)req + 0x20));
    CdSyncCallback((CdlCB)SND_XASetSyncResult);
}

/* Resolves XA stream stream_id (cue table in bits 12 and up, cue index in the low 12) into its start and end sectors and sets the file and channel of the CdlFILTER the drive filters on. */
/* func_80163744 */
MATCH static void SND_XAResolveStream(s32 stream_id) {
    s32  scale;
    u8*  filter_channel;
    u16* entry;
    s32  count;
    s32  limit;
    s32  index;
    s32  base;
    s32  bound;
    s32  second_offset;
    /* FAKE: address-taken 8-byte local reserves retail's unused frame slot; the pointer itself is never dereferenced. */
    u8   buffer[SND_XA_RESOLVE_PAD_BYTES];
    u8*  buffer_ptr;
    /* FAKE: extra stays in a1. */
    FAKE_REG(s32, extra, "a1");
    /* FAKE: filter_file base pointer stays in a2. */
    FAKE_REG(volatile u8*, filter_file, "a2");

    buffer_ptr      = buffer;
    scale           = ((stream_id >> 12) != 0) ? 0x10 : 8;
    filter_channel  = &g_SndXA.filter_channel;
    *filter_channel = 0;
    entry           = g_SndXACues[stream_id >> 12];
    count           = stream_id & 0xFFF;
    index           = 0;
    if (count > 0) {
        limit = count;
        do {
            if (*entry & 0x8000) {
                entry += 1;
                *filter_channel += 1;
            }
            index += 1;
            entry += 1;
        } while (index < limit);
    }
    filter_file  = (u8*)&g_SndXA + DECOMP_OFFSETOF(SndXAState, filter_file);
    *filter_file = 1;
    /* FAKE: force the filter_file base back into a2. */
    FAKE_CLOBBER("a2");
    base = HOOK_EMI_SLOT_LBA(g_SndXAStreamSlots[stream_id >> 12], g_EmiSlotLbas[g_SndXAStreamSlots[stream_id >> 12]]);
    g_SndXAEndSector                                                                      = base;
    ((SndXAState*)(filter_file - DECOMP_OFFSETOF(SndXAState, filter_file)))->start_sector = base;
    extra = ((volatile SndXAState*)(filter_file - DECOMP_OFFSETOF(SndXAState, filter_file)))->filter_channel;
    bound = base + (((*entry & 0x7FFF) * scale) + extra);
    FAKE_USE(bound); /* FAKE: preserves the retail register allocation. */
    ((SndXAState*)(filter_file - DECOMP_OFFSETOF(SndXAState, filter_file)))->start_sector = bound;
    second_offset = (((entry[1] & 0x7FFF) * scale) + extra);
    base -= 0x96;
    ((SndXAState*)(filter_file - DECOMP_OFFSETOF(SndXAState, filter_file)))->current_sector = bound;
    g_SndXAEndSector                                                                        = base + second_offset;
}

/* CD sync callback: keeps the drive result bytes and flags the command complete, else failed. */
/* func_80163858 */
MATCH static void SND_XASetSyncResult(CDSyncStatus intr, u8* result) {
    s32 i;

    if (intr == CdlComplete) {
        g_SndXA.sync_result = 0x1;
        result += (i = 0x7);
        do {
            /* The folded pair preserves the original GCC setup scheduling. */
            FAKE(i++; i--);
            g_SndXA.cd_result[i] = *result--;
        } while (i-- != 0x0);
        return;
    }
    g_SndXA.sync_result = -0x1;
}

/* Runs the active state handler, then advances the timer and steps the state machine forward on expiry. */
/* func_801638B0 */
MATCH void SND_XAUpdate(void) {
    s32 temp;
    s8* mode;

    mode = &g_SndXA.emi_service_state;
    g_SndXAStateHandlers[*mode]();
    g_SndXA.wait_frames++;

    if (g_SndXA.stop_requested != 0 && *mode < SND_XA_STATE_PAUSE) {
        g_SndXA.wait_frames = 0;
        *mode               = SND_XA_STATE_WAIT_SYNC;
    }

    if (g_SndXA.wait_frames >= 181 &&
        ((g_SndXA.emi_service_state = SND_XA_STATE_SEEK, temp = (s16)g_SndXA.retry_count++ < 6, temp == 0) ||
         SND_XAIsShellOpen() != 0) &&
        g_SndXA.emi_service_state < SND_XA_STATE_PAUSE) {
        g_SndXA.emi_service_state = SND_XA_STATE_WAIT_SYNC;
    }
}

/* XA state: idle; clears the wait frames and the sync result. */
/* func_801639B8 */
MATCH void SND_XAStateIdle(void) {
    g_SndXA.wait_frames = 0;
    g_SndXA.sync_result = 0;
}

/* Syncs the CD reader, sets the read mode, then seeks while idle. */
/* func_801639D0 */
MATCH void SND_XAStateSeek(void) {
    u8 mode;

    mode = CdlModeSpeed | CdlModeRT | CdlModeSF;
    if ((CdSync(1, NULL) != CdlNoIntr) && (CdControl(CdlSetmode, &mode, g_SndXA.cd_result) != 0)) {
        g_SndXA.sync_result = 0;
        if (CdSeekP(&g_SndXA.seek_pos) != 0) {
            g_SndXA.emi_service_state = SND_XA_STATE_SEEK_RESULT;
            g_SndXASeekDone           = 0;
        }
    }
}

/* Steps the pending dispatch timer, else arms the next mode. */

/* func_80163A54 */
MATCH void SND_XAStateSeekResult(void) {
    if (g_SndXA.sync_result < 0) {
        g_SndXA.emi_service_state = SND_XA_STATE_SEEK;
        if ((((s16)g_SndXA.retry_count++ < 6) == 0) || (SND_XAIsShellOpen() != 0)) {
            g_SndXA.emi_service_state = SND_XA_STATE_WAIT_SYNC;
        }
    } else if (g_SndXA.sync_result != 0) {
        g_SndXA.emi_service_state = SND_XA_STATE_READ;
        g_SndXASeekDone           = 1;
        g_SndXA.wait_frames       = 0;
    }
}

/* Polls CD sync, then issues the filter/read commands. */
/* func_80163AF0 */
MATCH void SND_XAStateRead(void) {
    if ((CdSync(1, NULL) != CdlNoIntr) && (CdControl(CdlSetfilter, &g_SndXA.filter_file, NULL) != 0)) {
        g_SndXA.sync_result = 0;
        /* Param is the word at 0x80146838 (sibling reaches it as g_SndXACDResult[0x14]); aggregate layout unrecovered. */
        if (CdControl(CdlReadS, &g_SndXA.filter_file + 4, NULL) != 0) {
            g_SndXA.emi_service_state = SND_XA_STATE_READ_PROGRESS;
            g_SndXA.state_frame       = 0;
        }
    }
    g_SndXA.wait_frames = 0;
}

/* Polls the pending dispatch timer, else advances the retry counter. */
/* Polls the status flag and issues the pending CD command. */
/* func_80163B74 */
MATCH void SND_XAStateReadProgress(void) {
    s32 wrap;
    s8* flag;

    flag = &g_SndXA.sync_result;
    if (*flag < 0) {
        g_SndXA.emi_service_state = SND_XA_STATE_READ;
        if ((((s16)g_SndXA.retry_count++ < 6) == 0) || (SND_XAIsShellOpen() != 0)) {
            g_SndXA.emi_service_state = SND_XA_STATE_WAIT_SYNC;
        }
    } else if (*flag != 0) {
        SND_FadeCDVolume(0x80);
        wrap = g_SndXA.state_frame < 6U;
        g_SndXA.state_frame += 1;
        if (wrap == 0) {
            g_SndXA.emi_service_state = SND_XA_STATE_READ_RESULT;
            g_SndXA.state_frame       = 0;
            g_SndXA.wait_frames       = 0;
            *flag                     = 0;
            g_SndXAPlayStatus         = 1;
        }
    }
}

/* Retries the pending read, then converts the stored position. */
/* func_80163C58 */
MATCH void SND_XAStateReadResult(void) {
    s32  value;
    u16  count;
    u16* counter;

    counter  = &g_SndXA.state_frame;
    count    = *counter + 1;
    *counter = count;
    if (count & 0x1) {
        if (g_SndXA.sync_result <= 0) {
            g_SndXA.sync_result = 0;
            CdControlF(CdlGetlocL, 0);
            return;
        }
        g_SndXA.sync_result = 0;
        g_SndXA.wait_frames = 0;
        if (CdLastCom() == CdlGetlocL) {
            value                = CdPosToInt((CdlLOC*)((u8*)counter + 6));
            g_SndXACurrentSector = value;
            if (value >= g_SndXAEndSector) {
                g_SndXA.emi_service_state = SND_XA_STATE_PAUSE;
                g_SndXA.sync_result       = 0;
            }
        }
    }
}

/* Pauses the CD reader once synced, then clears the dispatch timer. */
/* Pauses the CD reader when the status counter expires. */
/* func_80163D20 */
MATCH void SND_XAStatePause(void) {
    g_SndXA.sync_result = 0;
    SND_FadeCDVolume(0);
    if ((CdSync(1, NULL) != CdlNoIntr) && (CdPause() != 0)) {
        g_SndXA.emi_service_state = SND_XA_STATE_PAUSE_RESULT;
        g_SndXA.wait_frames       = 0;
    }
}

/* Steps the status counter and issues the pending CD command. */
/* func_80163D80 */
MATCH void SND_XAStatePauseResult(void) {
    s8* flag;

    flag = &g_SndXA.sync_result;
    if (*flag < 0) {
        g_SndXA.emi_service_state = SND_XA_STATE_PAUSE;
        if ((((s16)g_SndXA.retry_count++ < 6) == 0) || (SND_XAIsShellOpen() != 0)) {
            g_SndXA.emi_service_state = SND_XA_STATE_WAIT_SYNC;
        }
    } else if (*flag != 0) {
        g_SndXAPlayStatus         = 2;
        g_SndXA.emi_service_state = SND_XA_STATE_IDLE;
        g_SndXA.wait_frames       = 0;
        *flag                     = 0;
        g_EmiStream.state         = 3;
        CdSyncCallback(0);
    }
}

/* Syncs the CD reader and stores the pending result word. */
/* func_80163E3C */
MATCH void SND_XAStateWaitSync(void) {
    s16* base;

    base  = &g_SndXA.wait_frames;
    *base = 0;
    /* Result buffer is g_SndXACDResult; aggregate layout unrecovered. */
    if (CdSync(1, (u8*)base + 8) != CdlNoIntr) {
        g_SndXA.emi_service_state = SND_XA_STATE_PAUSE;
        *base                     = 0;
    }
}

/* true when the drive status of the last command has the shell-open bit. */

/* func_80163E88 */
MATCH static bool SND_XAIsShellOpen(void) {
    if ((g_SndXA.cd_result[0] & CdlStatShellOpen) == 0)
        return false;
    return true;
}

/* true when the XA state machine is idle. */
/* func_80163EA0 */
MATCH u8 SND_XAIsIdle(void) {
    return g_SndXA.emi_service_state == SND_XA_STATE_IDLE;
}

/* Latch the CD level and write the CD attenuator. */
/* func_80163EB0 */
MATCH static void SND_SetCDVolume(u8 volume) {
    /* FAKE: volatile pointee keeps one materialized level address. */
    volatile u8* level = &g_SndXA.cd_volume;
    u8           current;
    u8           half;

    *level = volume;
    if (g_SndMono == 0) {
        g_SndXA.cd_mix.val1 = 0;
        g_SndXA.cd_mix.val3 = 0;
        current             = *level;
        g_SndXA.cd_mix.val0 = current;
        g_SndXA.cd_mix.val2 = current;
    } else {
        half                = *level >> 1;
        g_SndXA.cd_mix.val0 = half;
        g_SndXA.cd_mix.val1 = half;
        g_SndXA.cd_mix.val2 = half;
        g_SndXA.cd_mix.val3 = half;
    }
    CdMix(&g_SndXA.cd_mix);
}

/* The address flows through two pointer locals before the loop pointer; the allocator only keeps retail's second live copy (a2) in that shape. */
/* func_80163F50 */
MATCH static void SND_FadeCDVolume(s32 level) {
    u8  target;
    u8* base;
    u8* alias;
    u8* p;
    s32 i;

    target = level;
    base   = &g_SndXA.cd_volume;
    alias  = base;
    p      = alias;
    i      = 0;
    if (p[i] < target) {
        do {
            SND_SetCDVolume(p[i]);
            p[i] = (p[i] + 1);
        } while (p[i] < target);
    } else if (target < p[i]) {
        do {
            SND_SetCDVolume(p[i]);
            p[i] = (p[i] - 1);
        } while (target < p[i]);
    }
    SND_SetCDVolume(g_SndXA.cd_volume);
}

/* Empty stub (retail `jr ra; nop`); callers pass two arguments. */
/* func_80164020 */
MATCH void SND_XAStreamNoop(s32 stream_id, s32 mode) {
}
