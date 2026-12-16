#ifndef AUDIO_AUDIO_H
#define AUDIO_AUDIO_H

#include "match/match.h"
#include "audio/bank.h"
#include "audio/bgm.h"
#include "audio/se.h"
#include "audio/sep.h"
#include "audio/vab.h"
#include "platform/platform.h"

/* The sound system: the sequence formats, the SE programs and the sound engine's resident state. */

/* SND_Init sets the volume of channels 16 through 23 as a group. */
enum {
    SND_RESERVED_VOICE_FIRST = 16,
    SND_VOICE_COUNT          = 24,
    SND_VOLUME_MAX           = 0x3FFF
};

/* D_80149010 */
extern u16 g_SndVoicePan[SND_VOICE_COUNT];
/* D_80149040 */
extern u16 g_SndVoiceTargetPan[SND_VOICE_COUNT];
/* D_80149070 */
extern u16 g_SndVoicePanPosition[SND_VOICE_COUNT];
/* D_8018E140 */
extern s32 g_SndVoiceStatus[SND_VOICE_COUNT];

/* The XA streaming state block (flush before g_EmiStreamMode). */
#define SND_XA_CD_RESULT_SIZE 8
#define SND_XA_PAD_2A_BYTES   2

typedef struct SndXAState {
    s32    start_sector;                     /* 0x00 - g_SndXAStartSector */
    s32    end_sector;                       /* 0x04 - g_SndXAEndSector */
    s32    current_sector;                   /* 0x08 - g_SndXACurrentSector */
    s16    stream_status;                    /* 0x0C - D_80146818 */
    u16    stream_id;                        /* 0x0E - g_SndXAStreamId */
    u16    wait_frames;                      /* 0x10 - g_SndXAWaitFrames */
    u16    state_frame;                      /* 0x12 - g_SndXAStateFrame */
    u16    retry_count;                      /* 0x14 - g_SndXARetryCount */
    u16    pad_16;                           /* 0x16 */
    u8     cd_result[SND_XA_CD_RESULT_SIZE]; /* 0x18 - g_SndXACDResult */
    s8     stop_requested;                   /* 0x20 - g_SndXAStopRequested */
    s8     emi_service_state;                /* 0x21 - g_EmiServiceState */
    s8     sync_result;                      /* 0x22 - g_SndXASyncResult */
    u8     play_status;                      /* 0x23 - D_8014682F */
    u8     cd_volume;                        /* 0x24 - g_SndCDVolume */
    u8     pad_25;                           /* 0x25 */
    s8     seek_done;                        /* 0x26 - D_80146832 */
    u8     pad_27;                           /* 0x27 */
    u8     filter_file;                      /* 0x28 - g_SndXAFilterFile */
    u8     filter_channel;                   /* 0x29 - g_SndXAFilterChannel */
    u8     pad_2A[SND_XA_PAD_2A_BYTES];      /* 0x2A */
    CdlLOC seek_pos;                         /* 0x2C */
    CdlATV cd_mix;                           /* 0x30 - g_SndCDMix */
} SndXAState;

ASSERT_OFFSET(SndXAState, start_sector, 0x00);
ASSERT_OFFSET(SndXAState, end_sector, 0x04);
ASSERT_OFFSET(SndXAState, current_sector, 0x08);
ASSERT_OFFSET(SndXAState, stream_id, 0x0E);
ASSERT_OFFSET(SndXAState, cd_result, 0x18);
ASSERT_OFFSET(SndXAState, stop_requested, 0x20);
ASSERT_OFFSET(SndXAState, filter_file, 0x28);
ASSERT_OFFSET(SndXAState, filter_channel, 0x29);
ASSERT_OFFSET(SndXAState, seek_pos, 0x2C);
ASSERT_OFFSET(SndXAState, cd_mix, 0x30);
ASSERT_SIZE(SndXAState, 0x34);

/* D_8014680C */
extern SndXAState g_SndXA;

/* D_80145029 */
FAKE_ALIAS_DECL(u8 g_SndBGMId); /* active row of the BGM selection table (g_BGMTracks) */
/* D_80181EB8 */
#ifdef FAKE_DECL_BGM_TRACKS_NONCONST
extern PORT(const) BGMTrack g_BGMTracks[BGM_TRACK_COUNT];
#else
extern const BGMTrack g_BGMTracks[BGM_TRACK_COUNT];
#endif
#endif
