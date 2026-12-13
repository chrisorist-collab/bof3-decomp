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
typedef struct SndXAState {
    s32    start_sector;      /* 0x00 - g_SndXAStartSector */
    s32    end_sector;        /* 0x04 - g_SndXAEndSector */
    s32    current_sector;    /* 0x08 - g_SndXACurrentSector */
    s16    stream_status;     /* 0x0C - D_80146818 */
    u16    stream_id;         /* 0x0E - g_SndXAStreamId */
    u16    wait_frames;       /* 0x10 - g_SndXAWaitFrames */
    u16    state_frame;       /* 0x12 - g_SndXAStateFrame */
    u16    retry_count;       /* 0x14 - g_SndXARetryCount */
    u16    pad_16;            /* 0x16 */
    u8     cd_result[8];      /* 0x18 - g_SndXACDResult */
    s8     stop_requested;    /* 0x20 - g_SndXAStopRequested */
    s8     emi_service_state; /* 0x21 - g_EmiServiceState */
    s8     sync_result;       /* 0x22 - g_SndXASyncResult */
    u8     play_status;       /* 0x23 - D_8014682F */
    u8     cd_volume;         /* 0x24 - g_SndCDVolume */
    u8     pad_25;            /* 0x25 */
    u16    seek_done;         /* 0x26 - D_80146832 */
    u8     filter_file;       /* 0x28 - g_SndXAFilterFile */
    u8     filter_channel;    /* 0x29 - g_SndXAFilterChannel */
    u8     pad_2A[2];         /* 0x2A */
    CdlLOC seek_pos;          /* 0x2C */
    CdlATV cd_mix;            /* 0x30 - g_SndCDMix */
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

/* One 0x28-byte SE voice-layer staging record (4 layers). */
typedef struct SndSELayer {
    s32 prog;        /* 0x00 */
    s32 vab_id;      /* 0x04 (layer 0 holds vab_id) */
    s32 tone;        /* 0x08 */
    s32 note;        /* 0x0C */
    s32 spu_voice;   /* 0x10 */
    s32 keyed_voice; /* 0x14 */
    s32 fine;        /* 0x18 */
    s32 vol_l;       /* 0x1C */
    s32 vol_r;       /* 0x20 */
    s32 pan;         /* 0x24 */
} SndSELayer;

ASSERT_SIZE(SndSELayer, 0x28);

/* The SE dispatcher's scratch state, immediately after SndSELayer[4]. */
typedef struct SndSEDispatchState {
    s16 vol_l;          /* 0x00 - g_SndSEVolumeL */
    u16 pad_02;         /* 0x02 */
    s16 vol_r;          /* 0x04 - g_SndSEVolumeR */
    u16 pad_06;         /* 0x06 */
    s16 alias_bank;     /* 0x08 - g_SndSEAliasBank */
    u16 pad_0A;         /* 0x0A */
    s16 layers;         /* 0x0C - g_SndSELayers */
    u16 pad_0E;         /* 0x0E */
    s16 retrigger;      /* 0x10 - g_SndSERetrigger */
    u16 pad_12;         /* 0x12 */
    s16 last_retrigger; /* 0x14 - g_SndSELastRetrigger */
    u16 pad_16;         /* 0x16 */
    s16 last_voice;     /* 0x18 - g_SndSELastVoice */
    u16 pad_1A;         /* 0x1A */
    s16 use_volume;     /* 0x1C - g_SndSEUseVolume */
    u8  pad_1E[0x0E];   /* 0x1E */
    u16 se_index;       /* 0x2C - g_SndSERecord */
    u16 pad_2E;         /* 0x2E */
    u16 bank;           /* 0x30 - g_SndSEBank */
    u8  pad_32[0x12];   /* 0x32 */
} SndSEDispatchState;

ASSERT_OFFSET(SndSEDispatchState, alias_bank, 0x08);
ASSERT_OFFSET(SndSEDispatchState, last_voice, 0x18);
ASSERT_OFFSET(SndSEDispatchState, se_index, 0x2C);
ASSERT_OFFSET(SndSEDispatchState, bank, 0x30);
ASSERT_SIZE(SndSEDispatchState, 0x44);

/* The 24-voice sound mixer block (flush before g_UIMessageState). */
typedef struct SndVoiceMixer {
    s16 vab_ids[7];          /* 0x00 */
    u16 pad_0E;              /* 0x0E */
    u8  selection_voices[7]; /* 0x10 */
    u8  pad_17;              /* 0x17 */
    u8  vol[24];             /* 0x18 */
    u8  vol_step[24];        /* 0x30 */
    u8  target_vol[24];      /* 0x48 */
    u16 pan[24];             /* 0x60 */
    u16 target_pan[24];      /* 0x90 */
    u16 pan_pos[24];         /* 0xC0 */
} SndVoiceMixer;

ASSERT_OFFSET(SndVoiceMixer, selection_voices, 0x10);
ASSERT_OFFSET(SndVoiceMixer, vol, 0x18);
ASSERT_OFFSET(SndVoiceMixer, target_vol, 0x48);
ASSERT_OFFSET(SndVoiceMixer, pan, 0x60);
ASSERT_OFFSET(SndVoiceMixer, target_pan, 0x90);
ASSERT_OFFSET(SndVoiceMixer, pan_pos, 0xC0);
ASSERT_SIZE(SndVoiceMixer, 0xF0);

/* D_80145029 */
FAKE_ALIAS_DECL(u8 g_SndBGMId); /* active row of the BGM selection table (g_BGMTracks) */
/* D_80181EB8 */
#ifdef FAKE_DECL_BGM_TRACKS_NONCONST
extern PORT(const) BGMTrack g_BGMTracks[BGM_TRACK_COUNT];
#else
extern const BGMTrack g_BGMTracks[BGM_TRACK_COUNT];
#endif
#endif
