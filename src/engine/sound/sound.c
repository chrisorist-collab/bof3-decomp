#include "engine/slus/slus.h"
#include "hooks/online.h"

static void SND_SeqInstallFuncs(void);

/* func_8015CD00 */
MATCH void SND_Init(void) {
    u32* voice;

    SsInit();
    SsSetTableSize((s8*)D_80148A50, 2, 4);
    SsSetTickMode(SS_TICK60);
    SsUtSetReverbType(SS_REV_TYPE_ROOM);
    SsUtReverbOn();
    SsSetAutoKeyOffMode(0);
    SsSetReservedVoice(SND_RESERVED_VOICE_FIRST);
    g_SndVABIds[1]             = 1;
    g_SndVABIds[2]             = 2;
    g_SndVABIds[3]             = 3;
    g_SndVABIds[4]             = 4;
    g_SndVABIds[5]             = 5;
    g_SndVABIds[6]             = 6;
    g_SndVABIds[0]             = 0;
    g_SelectionEffectVoices[0] = -1;
    g_SelectionEffectVoices[1] = -1;
    g_SelectionEffectVoices[2] = -1;
    g_SelectionEffectVoices[3] = -1;
    g_SelectionEffectVoices[4] = -1;
    g_SelectionEffectVoices[5] = -1;
    g_SelectionEffectVoices[6] = -1;
    SND_SeqInstallFuncs();
    D_8018B410      = 0xFFFF;
    D_8018B414      = 3;
    g_SndBGMVolumeA = 0x7FF;
    g_SndBGMVolumeB = 0x7FF;
    D_8018B418      = 0x7FF;
    D_8018B41A      = 0x7FF;
    voice           = &g_SndReservedVoiceAttr.voice;
    *voice          = (SPU_16CH | SPU_17CH | SPU_18CH | SPU_19CH | SPU_20CH | SPU_21CH | SPU_22CH | SPU_23CH);
    g_SndReservedVoiceAttr.mask         = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    g_SndReservedVolumeLeft             = SND_VOLUME_MAX;
    g_SndReservedVolumeRight            = SND_VOLUME_MAX;
    g_SndReservedVoiceAttr.volume.left  = SND_VOLUME_MAX;
    g_SndReservedVoiceAttr.volume.right = SND_VOLUME_MAX;
    SpuSetVoiceAttr(&g_SndReservedVoiceAttr);
}

/* Starts the sound system, sets master volume to 0x7F, enables the serial attribute, and sets serial volume to 0x6E on both channels. */
/* func_8015CE70 */
MATCH void SND_Start(void) {
    SsStart2();
    SsSetMVol(0x7F, 0x7F);
    SsSetSerialAttr(SS_SERIAL_A, SS_MIX, SS_SON);
    SsSetSerialVol(SS_SERIAL_A, 0x6E, 0x6E);
}

/* Releases the sound system. */
/* func_8015CEBC */
MATCH void SND_Exit(void) {
    SsUtAllKeyOff(0);
    SsVabClose(g_SndVABIds[0]);
    SsVabClose(g_SndVABIds[1]);
    SsVabClose(g_SndVABIds[2]);
    SsVabClose(g_SndVABIds[3]);
    SsVabClose(g_SndVABIds[4]);
    SsVabClose(g_SndVABIds[5]);
    SsVabClose(g_SndVABIds[6]);
    if (g_SelectionEffectVoices[0] != -1) {
        SsSepClose(g_SelectionEffectVoices[0]);
    }
    if (g_SelectionEffectVoices[1] != -1) {
        SsSepClose(g_SelectionEffectVoices[1]);
    }
    if (g_SelectionEffectVoices[2] != -1) {
        SsSepClose(g_SelectionEffectVoices[2]);
    }
    if (g_SelectionEffectVoices[3] != -1) {
        SsSepClose(g_SelectionEffectVoices[3]);
    }
    if (g_SelectionEffectVoices[4] != -1) {
        SsSepClose(g_SelectionEffectVoices[4]);
    }
    if (g_SelectionEffectVoices[5] != -1) {
        SsSepClose(g_SelectionEffectVoices[5]);
    }
    if (g_SelectionEffectVoices[6] != -1) {
        SsSepClose(g_SelectionEffectVoices[6]);
    }
    SsUtReverbOff();
    SsUtSetReverbType(SS_REV_TYPE_OFF);
    SsUtSetReverbDepth(0, 0);
    SsEnd();
    SND_QuitSPU();
}

/* Polls the key-on status of every SPU voice 0..0x17 through SpuGetKeyStatus and stores each result in the g_SndVoiceStatus table. */
/* func_8015D044 */
MATCH void SND_VoiceUpdateStatus(void) {
    u8 i;

    for (i = 0; i < SND_VOICE_COUNT; i++) {
        g_SndVoiceStatus[i] = SpuGetKeyStatus(SPU_KEYCH(i));
    }
}

/* Adds amount to the indexed g_SndVoiceFadeCounters byte, resetting it at 0x7F. */
/* func_8015D0B8 */
MATCH void SND_StepSlotCounter(s32 slot, s32 amount) {
    u32 index;
    s8  value;

    index                         = slot & HALF_MASK;
    value                         = g_SndVoiceFadeCounters[index] + amount;
    g_SndVoiceFadeCounters[index] = value;
    if (value >= 0x7F) {
        g_SndVoiceFadeCounters[index] = 0;
    }
}

/* Subtracts amount from the indexed g_SndVoiceTargetVolume byte, clamping it at zero. */
/* func_8015D104 */
MATCH void SND_VoiceDecreaseTargetVolume(s32 slot, s32 amount) {
    u32 index;
    s8  volume;

    index                         = slot & HALF_MASK;
    volume                        = g_SndVoiceTargetVolume[index] - amount;
    g_SndVoiceTargetVolume[index] = volume;
    if (volume <= 0) {
        g_SndVoiceTargetVolume[index] = 0;
    }
}

/* Subtracts amount from the voice's pan position and derives its clamped target pan from it. */
/* func_8015D148 */
MATCH void SND_VoicePanLower(s32 voice, s32 amount) {
    u32  index;
    u16* target_pan_slot;
    s16  position;
    s16  target_pan;

    index                        = voice & HALF_MASK;
    position                     = g_SndVoicePanPosition[index] - amount;
    g_SndVoicePanPosition[index] = position;
    target_pan_slot              = &g_SndVoiceTargetPan[index];
    target_pan                   = 0x7F - (position - 0x20) / 2;
    *target_pan_slot             = target_pan;
    if (target_pan >= 127) {
        *target_pan_slot = 0;
    }
}

/* Adds amount to the voice's pan position and derives its clamped target pan from it. */
/* func_8015D1BC */
MATCH void SND_VoicePanRaise(s32 voice, s32 amount) {
    u32  index;
    u16* target_pan_slot;
    s16  position;
    s16  target_pan;

    index                        = voice & HALF_MASK;
    position                     = g_SndVoicePanPosition[index] + amount;
    g_SndVoicePanPosition[index] = position;
    target_pan_slot              = &g_SndVoiceTargetPan[index];
    target_pan                   = 0x7F - (position - 0x20) / 2;
    *target_pan_slot             = target_pan;
    if (target_pan <= 0) {
        *target_pan_slot = 0;
    }
}

/* Starts a volume sweep on the voice from the current level in g_SndVoiceVolume to the target level in g_SndVoiceTargetVolume. */
/* func_8015D228 */
MATCH void SND_StartVolumeSweep(s32 voice) {
    u16 index;

    index = voice;
    SsUtAutoVol(index, g_SndVoiceVolume[index], (s8)g_SndVoiceTargetVolume[index], 1);
    g_SndVoiceVolume[index] = g_SndVoiceTargetVolume[index];
}

/* Starts a pan sweep on the voice from its pan to its target pan, then records the target as its pan. */
/* func_8015D290 */
MATCH void SND_StartPanSweep(s32 voice) {
    u16 index;

    index = voice;
    SsUtAutoPan(index, g_SndVoicePan[index], g_SndVoiceTargetPan[index], 1);
    g_SndVoicePan[index] = g_SndVoiceTargetPan[index];
}

/* Stops the effect voice that the sep_slot's entry in g_SelectionEffectVoices names. */
/* func_8015D300 */
MATCH void SND_SeqPlay(u16 sep_slot, s32 sequence, s32 left_volume, s32 right_volume) {
    s16 seq;

    seq = sequence;
    SsSepStop(g_SelectionEffectVoices[sep_slot], seq);
    if (g_SndBGMMuted == 0u) {
        D_8018B418 = 0x1FFF;
        D_8018B41A = 0x1FFF;
        SsSepSetVol(g_SelectionEffectVoices[sep_slot], seq, left_volume, right_volume);
    } else {
        SsSepSetVol(g_SelectionEffectVoices[sep_slot], seq, 0, 0);
    }
    SsSepPlay(g_SelectionEffectVoices[sep_slot], seq, SSPLAY_PLAY, 1);
}

/* Resolves the effect group's entry in the s8 table at g_SelectionEffectVoices and forwards it, with the caller's effect id, to SsSepStop. */
/* func_8015D404 */
MATCH void SND_SeqStop(s32 group, s16 sequence) {
    SsSepStop(g_SelectionEffectVoices[group & HALF_MASK], sequence);
}

/* Refreshes the SsSepVol pair from the paused stream state and forwards the caller's byte-selected volume entry to SsSepSetVol. */
/* func_8015D438 */
MATCH void SND_SeqSetVolume(s32 group, s16 sequence, s16 left_volume, s16 right_volume) {
    u16 vA;
    u16 vB;

    vA         = g_SndBGMVolumeA;
    vB         = g_SndBGMVolumeB;
    D_8018B418 = vA;
    D_8018B41A = vB;
    SsSepSetVol(g_SelectionEffectVoices[group & HALF_MASK], sequence, left_volume, right_volume);
}

/* Starts the effect group's crescendo: while D_80144954 is clear it pins the SsSepVol pair to 0x7FF and forwards the group's s8 separator id with the caller's cue arguments to SsSepSetCrescendo. */
/* func_8015D49C */
MATCH void SND_SeqFadeIn(s32 group, s16 sequence, s16 volume, s32 time) {
    if (g_SndBGMMuted != 0) {
        return;
    }
    D_8018B418 = 0x7FF;
    D_8018B41A = 0x7FF;
    SsSepSetCrescendo(g_SelectionEffectVoices[group & HALF_MASK], sequence, volume, time);
}

/* Starts the effect group's decrescendo: while D_80144954 is clear it pins the SsSepVol pair to 0x3FF and forwards the group's s8 separator id with the caller's cue arguments to SsSepSetDecrescendo. */
/* func_8015D4F8 */
MATCH void SND_StartDecrescendo(s32 group, s16 sequence, s16 volume, s32 time) {
    if (g_SndBGMMuted != 0) {
        return;
    }
    D_8018B418 = 0x3FF;
    D_8018B41A = 0x3FF;
    SsSepSetDecrescendo(g_SelectionEffectVoices[group & HALF_MASK], sequence, volume, time);
}

/* Ducks the selection effect. */
/* func_8015D554 */
MATCH void SND_SeqFadeOut(u32 effect_group, s32 effect_id, s32 cue_level, s32 cue_shape) {
    if (g_SndBGMMuted == 0) {
        D_8018B418 = 0x1F;
        D_8018B41A = 0x1F;
        SsSepSetDecrescendo(g_SelectionEffectVoices[effect_group & HALF_MASK], effect_id, cue_level, cue_shape);
        SsSepStop(g_SelectionEffectVoices[effect_group & HALF_MASK], effect_id);
    }
}

/* Stops every voice of every live selection effect. */
/* func_8015D5D8 */
MATCH void SND_SeqStopAll(void) {
    u8 i;
    u8 j;

    for (i = 0; i < 5; i++) {
        if (g_SelectionEffectVoices[i] != -1) {
            for (j = 0; j < 4; j++) {
                SND_SeqStop(i, j);
            }
        }
    }
}

/* Returns 1 when no effect voice is free; otherwise returns 0 and writes the first entry with a bound sep id whose seq slot reports end-of-sequence back as (entry index, seq). */
/* func_8015D660 */
MATCH bool SND_VoiceTestEffectsBusy(u8* out_index, u8* out_seq) {
    s32 i;
    s32 j;
    s16 eos;
    s8  sep;

    for (i = 0; (i & BYTE_MASK) == 0; i++) {
        for (j = 0; (j & BYTE_MASK) < 4U; j++) {
            sep = g_SelectionEffectVoices[i & BYTE_MASK];
            if (sep != -1) {
                eos = SsIsEos(sep, j & BYTE_MASK);
                if (eos != 0) {
                    *out_index = i;
                    *out_seq   = j;
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* Four five-bit voice numbers occupy bits 8 through 27 of ActorVoiceFlags. */
enum {
    SE_VOICE_START      = 8,
    SE_VOICE_WIDTH      = 5,
    SE_VOICE_FREE       = (1 << SE_VOICE_WIDTH) - 1,
    SE_VOICE_LAST_SHIFT = SE_VOICE_START + 3 * SE_VOICE_WIDTH,
    SE_VOICES_MASK      = ((1 << (4 * SE_VOICE_WIDTH)) - 1) << SE_VOICE_START
};

/* Marks the keyed voice of each of the four SE layers free (-1), queues SE se_id through SND_SEPlay (which keys the voices on), then packs the voice numbers' low five bits into the work record's state word at +0x70 (bits 8, 13, 18, 23) and sets ACTOR_FLAG_SELECTION_EFFECT in its flag byte. */
/* FAKE: retail accesses the word at +0x70 whole; the member is the byte the entity rows use. */
/* func_8015D71C */
MATCH void SND_SEQueueSelection(s32 se_id) {
    u32    packed;
    Actor* work;

    g_SndSELayer0KeyedVoice = -1;
    g_SndSELayer1KeyedVoice = -1;
    g_SndSELayer2KeyedVoice = -1;
    g_SndSELayer3KeyedVoice = -1;
    SND_SEPlay(se_id);
    packed = ((u8)g_SndSELayer0KeyedVoice & SE_VOICE_FREE) << SE_VOICE_START;
    packed |= ((u8)g_SndSELayer1KeyedVoice & SE_VOICE_FREE) << (SE_VOICE_START + SE_VOICE_WIDTH);
    packed |= ((u8)g_SndSELayer2KeyedVoice & SE_VOICE_FREE) << (SE_VOICE_START + 2 * SE_VOICE_WIDTH);
    packed |= ((u8)g_SndSELayer3KeyedVoice & SE_VOICE_FREE) << SE_VOICE_LAST_SHIFT;
    work                  = SELF(Actor);
    work->voice_flags.raw = work->voice_flags.raw | packed;
    work->header.flags    = (work->header.flags | ACTOR_FLAG_SELECTION_EFFECT);
}

/* Latches the g_SndVolumeLevels u16 level-table entries at left_index and right_index into the volume cells g_SndSEVolumeL (volL) and g_SndSEVolumeR (volR) that SND_SEPlay forwards to SsUtSetDetVVol. */
/* func_8015D7C8 */
MATCH void SND_SEQueueVolume(s32 se_id, s32 left_index, s32 right_index) {
    g_SndSEVolumeL = g_SndVolumeLevels[left_index & HALF_MASK];
    g_SndSEVolumeR = g_SndVolumeLevels[right_index & HALF_MASK];
    SND_SEPlay(se_id & HALF_MASK);
}

#include "engine/actor/task/actor_play_cue_by_distance.c"
#include "engine/sound/se/snd_se_queue_proximity.c"

/* Dispatches an SE's bank and record, updates interpolated channel values, and keys the requested SPU voices. */
/* func_8015DF18 */
MATCH void SND_SEPlay(u16 se_id) {
    s32 scaled;
    s32 next;

#ifdef BOF3_GODOT_ONLINE
    Online_SetupAuditCue(se_id);
#endif
    g_SndSEBank   = EMI_SE_ID_BANK(se_id);
    g_SndSERecord = EMI_SE_ID_INDEX(se_id);
    g_SndSEReaders[EMI_SE_ID_BANK(se_id)]();

    if (g_SndSEUseVolume == 0x80) {
        switch (g_SndSELayers) {
            case 3:
                scaled = g_SndSELayer3VolumeL * (g_SndSEUseVolume - g_SndSELayer3Pan);
                if (scaled < 0) {
                    scaled += 0x7F;
                }
                next                 = g_SndSELayer3VolumeR * g_SndSELayer3Pan;
                g_SndSELayer3VolumeL = scaled >> 7;
                if (next < 0) {
                    next += 0x7F;
                }
                g_SndSELayer3VolumeR = next >> 7;
                /* fall through */
            case 2:
                scaled = g_SndSELayer2VolumeL * (0x80 - g_SndSELayer2Pan);
                if (scaled < 0) {
                    scaled += 0x7F;
                }
                next                 = g_SndSELayer2VolumeR * g_SndSELayer2Pan;
                g_SndSELayer2VolumeL = scaled >> 7;
                if (next < 0) {
                    next += 0x7F;
                }
                g_SndSELayer2VolumeR = next >> 7;
                /* fall through */
            case 1:
                scaled = g_SndSELayer1VolumeL * (0x80 - g_SndSELayer1Pan);
                if (scaled < 0) {
                    scaled += 0x7F;
                }
                next                 = g_SndSELayer1VolumeR * g_SndSELayer1Pan;
                g_SndSELayer1VolumeL = scaled >> 7;
                if (next < 0) {
                    next += 0x7F;
                }
                g_SndSELayer1VolumeR = next >> 7;
                /* fall through */
            case 0:
                scaled = g_SndSELayer0VolumeL * (0x80 - g_SndSELayer0Pan);
                if (scaled < 0) {
                    scaled += 0x7F;
                }
                next                 = g_SndSELayer0VolumeR * g_SndSELayer0Pan;
                g_SndSELayer0VolumeL = scaled >> 7;
                if (next < 0) {
                    next += 0x7F;
                }
                g_SndSELayer0VolumeR = next >> 7;
                break;
        }

        if ((se_id & 0xF000) == 0) {
            g_SndSEVolumeL = 0x17FF;
            g_SndSEVolumeR = 0x17FF;
        }
    }

    if (g_SndSEFirstPlayFlag == 0) {
        if (g_SndSELayers == 1) {
            goto initial_mode1;
        } else if (g_SndSELayers < 2) {
            if (g_SndSELayers == 0) {
                goto initial_mode0;
            }
            return;
        } else if (g_SndSELayers == 2) {
            goto initial_mode2;
        } else if (g_SndSELayers != 3) {
            return;
        }
        g_SndSELayer3KeyedVoice =
            SsUtKeyOnV(g_SndSELayer3SPUVoice, g_SndSEVABId, g_SndSELayer3Program, g_SndSELayer3Tone, g_SndSELayer3Note,
                       g_SndSELayer3Fine, g_SndSELayer3VolumeL, g_SndSELayer3VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer3KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    initial_mode2:
        g_SndSELayer2KeyedVoice =
            SsUtKeyOnV(g_SndSELayer2SPUVoice, g_SndSEVABId, g_SndSELayer2Program, g_SndSELayer2Tone, g_SndSELayer2Note,
                       g_SndSELayer2Fine, g_SndSELayer2VolumeL, g_SndSELayer2VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer2KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    initial_mode1:
        g_SndSELayer1KeyedVoice =
            SsUtKeyOnV(g_SndSELayer1SPUVoice, g_SndSEVABId, g_SndSELayer1Program, g_SndSELayer1Tone, g_SndSELayer1Note,
                       g_SndSELayer1Fine, g_SndSELayer1VolumeL, g_SndSELayer1VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer1KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    initial_mode0:
        g_SndSELayer0KeyedVoice =
            SsUtKeyOnV(g_SndSELayer0SPUVoice, g_SndSEVABId, g_SndSELayer0Program, g_SndSELayer0Tone, g_SndSELayer0Note,
                       g_SndSELayer0Fine, g_SndSELayer0VolumeL, g_SndSELayer0VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer0KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
        g_SndSEFirstPlayFlag = -1;
        g_SndSELastVoice     = g_SndSELayer0SPUVoice;
        g_SndSELastRetrigger = g_SndSERetrigger;
        goto queue_done;
    } else {
        if (g_SndSELastVoice != g_SndSELayer0SPUVoice) {
            if (g_SndSELayers == 1) {
                goto queue_standard1;
            }
            if (g_SndSELayers < 2) {
                goto queue_standard_low;
            }
            goto queue_standard23;
        }
        if (g_SndSELastRetrigger > g_SndSERetrigger) {
            goto queue_array_guard;
        }
        switch (g_SndSELayers) {
            case 3:
                goto queue_special3;
            case 2:
                goto queue_special2;
            case 1:
                goto queue_special1;
            case 0:
                goto queue_special0;
            default:
                return;
        }
    }

queue_special3:
    g_SndSELayer3KeyedVoice =
        SsUtKeyOnV(g_SndSELayer3SPUVoice, g_SndSEVABId, g_SndSELayer3Program, g_SndSELayer3Tone, g_SndSELayer3Note,
                   g_SndSELayer3Fine, g_SndSELayer3VolumeL, g_SndSELayer3VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer3KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_special2:
    g_SndSELayer2KeyedVoice =
        SsUtKeyOnV(g_SndSELayer2SPUVoice, g_SndSEVABId, g_SndSELayer2Program, g_SndSELayer2Tone, g_SndSELayer2Note,
                   g_SndSELayer2Fine, g_SndSELayer2VolumeL, g_SndSELayer2VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer2KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_special1:
    g_SndSELayer1KeyedVoice =
        SsUtKeyOnV(g_SndSELayer1SPUVoice, g_SndSEVABId, g_SndSELayer1Program, g_SndSELayer1Tone, g_SndSELayer1Note,
                   g_SndSELayer1Fine, g_SndSELayer1VolumeL, g_SndSELayer1VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer1KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_special0:
    g_SndSELayer0KeyedVoice =
        SsUtKeyOnV(g_SndSELayer0SPUVoice, g_SndSEVABId, g_SndSELayer0Program, g_SndSELayer0Tone, g_SndSELayer0Note,
                   g_SndSELayer0Fine, g_SndSELayer0VolumeL, g_SndSELayer0VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer0KeyedVoice, g_SndSEVolumeR, g_SndSEVolumeR);
    }
    goto queue_update;

queue_array_guard:
    if (g_SndVoiceStatus[g_SndSELastVoice] != 0) {
        return;
    }
    if (g_SndSELayers == 1) {
        goto queue_standard1;
    }
    if (g_SndSELayers >= 2) {
        goto queue_standard23;
    }
    if (g_SndSELayers == 0) {
        goto queue_standard0;
    }
    return;

    /* A duplicate of the array-guard mode-0 tail: deleting it moves the shared tail and breaks the match. */
queue_standard_low:
    if (g_SndSELayers == 0) {
        goto queue_standard0;
    }
    return;

queue_standard23:
    if (g_SndSELayers != 2) {
        if (g_SndSELayers != 3) {
            return;
        }
        g_SndSELayer3KeyedVoice =
            SsUtKeyOnV(g_SndSELayer3SPUVoice, g_SndSEVABId, g_SndSELayer3Program, g_SndSELayer3Tone, g_SndSELayer3Note,
                       g_SndSELayer3Fine, g_SndSELayer3VolumeL, g_SndSELayer3VolumeR);
        if (g_SndSEUseVolume == 0x80) {
            SsUtSetDetVVol(g_SndSELayer3KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
        }
    }
    g_SndSELayer2KeyedVoice =
        SsUtKeyOnV(g_SndSELayer2SPUVoice, g_SndSEVABId, g_SndSELayer2Program, g_SndSELayer2Tone, g_SndSELayer2Note,
                   g_SndSELayer2Fine, g_SndSELayer2VolumeL, g_SndSELayer2VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer2KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_standard1:
    g_SndSELayer1KeyedVoice =
        SsUtKeyOnV(g_SndSELayer1SPUVoice, g_SndSEVABId, g_SndSELayer1Program, g_SndSELayer1Tone, g_SndSELayer1Note,
                   g_SndSELayer1Fine, g_SndSELayer1VolumeL, g_SndSELayer1VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer1KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_standard0:
    g_SndSELayer0KeyedVoice =
        SsUtKeyOnV(g_SndSELayer0SPUVoice, g_SndSEVABId, g_SndSELayer0Program, g_SndSELayer0Tone, g_SndSELayer0Note,
                   g_SndSELayer0Fine, g_SndSELayer0VolumeL, g_SndSELayer0VolumeR);
    if (g_SndSEUseVolume == 0x80) {
        SsUtSetDetVVol(g_SndSELayer0KeyedVoice, g_SndSEVolumeL, g_SndSEVolumeR);
    }
queue_update:
    g_SndSELastVoice     = g_SndSELayer0SPUVoice;
    g_SndSELastRetrigger = g_SndSERetrigger;
queue_done:;
}

/* Bank 0's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8015E994 */
MATCH void SND_SEReadBank0(void) {
    SLUS_READ_BANK_SE(0, g_SndBankSE[0], g_SndBankHeaders[0]);
}

/* Bank 1's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8015EFAC */
MATCH void SND_SEReadBank1(void) {
    SLUS_READ_BANK_SE_HEAD(1, g_SndBankSE[1], g_SndBankHeaders[1])
    if (g_SndSEAliasBank != 0) {
        g_SndSEVABId = g_SndSEAliasBank & EMI_SE_ALIAS_MASK;
        switch (g_SndSEVABId) {
            SLUS_SE_ALIAS_ARM(2, g_SndBankHeaders[2], g_SndBankSE[2])
            SLUS_SE_ALIAS_ARM(3, g_SndBankHeaders[3], g_SndBankSE[3])
            SLUS_SE_ALIAS_ARM(4, g_SndBankHeaders[4], g_SndBankSE[4])
        }
    }
}

/* Bank 2's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8015F5C8 */
MATCH void SND_SEReadBank2(void) {
    SLUS_READ_BANK_SE_HEAD(2, g_SndBankSE[2], g_SndBankHeaders[2])
    if (g_SndSEAliasBank != 0) {
        g_SndSEVABId = g_SndSEAliasBank & EMI_SE_ALIAS_MASK;
        switch (g_SndSEVABId) {
            SLUS_SE_ALIAS_ARM(1, g_SndBankHeaders[1], g_SndBankSE[1])
            SLUS_SE_ALIAS_ARM(3, g_SndBankHeaders[3], g_SndBankSE[3])
            SLUS_SE_ALIAS_ARM(4, g_SndBankHeaders[4], g_SndBankSE[4])
        }
    }
}

/* Bank 3's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8015FBE4 */
MATCH void SND_SEReadBank3(void) {
    SLUS_READ_BANK_SE_HEAD(3, g_SndBankSE[3], g_SndBankHeaders[3])
    if (g_SndSEAliasBank != 0) {
        g_SndSEVABId = g_SndSEAliasBank & EMI_SE_ALIAS_MASK;
        switch (g_SndSEVABId) {
            SLUS_SE_ALIAS_ARM(1, g_SndBankHeaders[1], g_SndBankSE[1])
            SLUS_SE_ALIAS_ARM(2, g_SndBankHeaders[2], g_SndBankSE[2])
            SLUS_SE_ALIAS_ARM(4, g_SndBankHeaders[4], g_SndBankSE[4])
        }
    }
}

/* Bank 4's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_80160200 */
MATCH void SND_SEReadBank4(void) {
    SLUS_READ_BANK_SE(4, g_SndBankSE[4], g_SndBankHeaders[4]);
}

/* Bank 5's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_8016081C */
MATCH void SND_SEReadBank5(void) {
    SLUS_READ_BANK_SE(5, g_SndBankSE[5], g_SndBankHeaders[5]);
}

/* Bank 6's SE reader: loads SE g_SndSERecord of the bank into layer 0. */
/* func_80160E38 */
MATCH void SND_SEReadBank6(void) {
    SLUS_READ_BANK_SE(6, g_SndBankSE[6], g_SndBankHeaders[6]);
}

enum {
    SE_TRANSITION_Y_MARGIN = 64,
    SE_TRANSITION_Y_SCALE  = 44,
    SE_TRANSITION_X_MARGIN = 40,
    SE_PAN_DISTANCE        = 480,
    SE_DISTANCE_VOLUME     = 0x37FF
};

/* Actor submission passes a pointer or a list index. Both paths use the current actor. */
/* func_80161454 */
MATCH void SND_UpdateSelectionVolume(uptr unused) {
    SpuVoiceAttr voice;
    VECTOR       unused_vector; /* Separate 16-byte slot after the voice attributes. */

    s16 screen_y;
    s16 screen_x;
    s16 left;
    s16 right;
    s32 pan_offset;
    s32 active_voices;
    s32 q;
    s32 dx;
    s32 dy;
    u8  voice_id;
    /* FAKE: The counter pin keeps retail's s1 assignment. */
    FAKE_REG(u8, shift, "s1");
    u32    attenuation;
    u8     pan;
    u32    voice_bit;
    Actor* work;

    active_voices = 0;
    if (g_Game.walk_flags & AREA_WALK_TRANSITION) {
        work     = SELF(Actor);
        screen_y = work->screen_y;
        left     = (screen_y + SE_TRANSITION_Y_MARGIN) * SE_TRANSITION_Y_SCALE;
        if (screen_y < -SE_TRANSITION_Y_MARGIN) {
            left = 0;
        }
        if (screen_y > SCREEN_HEIGHT + SE_TRANSITION_Y_MARGIN) {
            left = SND_VOLUME_MAX;
        }
        right = left;
        if (g_SndMono == 0) {
            screen_x = (s16)work->screen_x;
            pan      = (screen_x + SE_TRANSITION_X_MARGIN) / 4;
            if (screen_x < -SE_TRANSITION_X_MARGIN) {
                pan = 0;
            }
            if (screen_x > SCREEN_WIDTH + SE_TRANSITION_X_MARGIN) {
                pan = PERCENT_FULL;
            }
            right = (right * pan) / PERCENT_FULL;
            left  = (left * (PERCENT_FULL - pan)) / PERCENT_FULL;
        }
    } else {
        dx          = (s32)(SELF(Actor)->pos.x.fixed - g_AreaCamera.scroll_x.fixed) >> 0xC;
        dy          = (s32)(SELF(Actor)->pos.y.fixed - g_AreaCamera.scroll_y.fixed) >> 0xC;
        attenuation = ((u32)csqrt((dx * dx) + (dy * dy)) >> 4) * 0xA;
        if (attenuation >= SE_DISTANCE_VOLUME) {
            right = 0;
            left  = 0;
        } else {
            right = SE_DISTANCE_VOLUME - attenuation;
            left  = right;
        }
        if (g_SndMono == 0) {
            pan_offset = (s16)SELF(Actor)->screen_x - SCREEN_HALF_WIDTH;
            if (pan_offset < 0) {
                q = (pan_offset * (s16)right) / SE_PAN_DISTANCE;
                q = ABS(q);
                if (q < (s16)right) {
                    right = right - (ABS(pan_offset) * (s16)right) / SE_PAN_DISTANCE;
                } else {
                    right = 0;
                }
            } else {
                q = (pan_offset * (s16)left) / SE_PAN_DISTANCE;
                if (q < (s16)left) {
                    left = left - q;
                } else {
                    left = 0;
                }
            }
        }
    }
    shift = SE_VOICE_START;
    if (((s32)SELF(Actor)->voice_flags.raw & SE_VOICES_MASK) == SE_VOICES_MASK) {
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_SELECTION_EFFECT;
        SELF(Actor)->voice_flags.raw &= ~SE_VOICES_MASK;
        return;
    }
    do {
        q        = ((s32)SELF(Actor)->voice_flags.raw >> shift) & SE_VOICE_FREE;
        voice_id = q;
        if (q != SE_VOICE_FREE) {
            voice_bit = SPU_KEYCH(voice_id);
            if (SpuGetKeyStatus(voice_bit) == SPU_OFF) {
                SELF(Actor)->voice_flags.raw |= SE_VOICE_FREE << shift;
            } else {
                active_voices |= voice_bit;
            }
        }
        shift += SE_VOICE_WIDTH;
    } while (shift <= SE_VOICE_LAST_SHIFT);
    voice.voice        = active_voices;
    voice.mask         = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    voice.volume.left  = left;
    voice.volume.right = right;
    SpuSetVoiceAttr(&voice);
}

/* Lays out the seven sound banks of one layout row (0x1C bytes: header size, sequence size and SPU address per bank): the banks follow one another from the sound heap base. */
/* func_80161808 */
MATCH void SND_SetBankLayout(u32 layout) {
    u32 row;
    u32 header0;
    u32 seq0;
    u32 header1;
    u32 seq1;
    u32 header2;
    u32 seq2;
    u32 header3;
    u32 seq3;
    u32 seq4;
    u32 header5;
    u32 seq5;
    u32 header6;
    u32 seq6;
    u32 spu6;

    row                           = layout & BYTE_MASK;
    header0                       = PSX_ARENA_SND_HEAP;
    g_EmiBanks[0].vab_id          = 0;
    seq0                          = header0 + g_SndBankHeaderSize[row][0];
    g_SndBankHeaders[0]           = header0;
    g_EmiBanks[0].vab_header      = header0;
    g_EmiBanks[0].sequence_buffer = seq0;
    g_EmiBanks[0].spu_address     = g_SndBankSPUAddress[row][0];
    g_EmiBanks[0].se_records      = PSX_PACK_ADDR(g_SndBankSE[0]);
    g_SndBankSequences[0]         = seq0;

    g_EmiBanks[1].vab_id          = 1;
    header1                       = seq0 + g_SndBankSequenceSize[row][0];
    seq1                          = header1 + g_SndBankHeaderSize[row][1];
    g_SndBankHeaders[1]           = header1;
    g_EmiBanks[1].sequence_buffer = seq1;
    g_EmiBanks[1].vab_header      = header1;
    g_EmiBanks[1].spu_address     = g_SndBankSPUAddress[row][1];
    g_EmiBanks[1].se_records      = PSX_PACK_ADDR(g_SndBank1SE);
    g_SndBankSequences[1]         = seq1;

    g_EmiBanks[2].vab_id          = 2;
    header2                       = seq1 + g_SndBankSequenceSize[row][1];
    seq2                          = header2 + g_SndBankHeaderSize[row][2];
    g_SndBankHeaders[2]           = header2;
    g_EmiBanks[2].sequence_buffer = seq2;
    g_EmiBanks[2].vab_header      = header2;
    g_EmiBanks[2].spu_address     = g_SndBankSPUAddress[row][2];
    g_EmiBanks[2].se_records      = PSX_PACK_ADDR(g_SndBank2SE);
    g_SndBankSequences[2]         = seq2;

    g_EmiBanks[3].vab_id          = 3;
    header3                       = seq2 + g_SndBankSequenceSize[row][2];
    seq3                          = header3 + g_SndBankHeaderSize[row][3];
    g_SndBankHeaders[3]           = header3;
    g_SndBankSequences[3]         = seq3;
    g_EmiBanks[3].sequence_buffer = seq3;
    g_EmiBanks[3].vab_header      = header3;
    g_EmiBanks[3].spu_address     = g_SndBankSPUAddress[row][3];
    g_EmiBanks[3].se_records      = PSX_PACK_ADDR(g_SndBank3SE);

    g_EmiBanks[4].vab_id = 4;
    seq3 += g_SndBankSequenceSize[row][3];
    seq4                          = seq3 + g_SndBankHeaderSize[row][4];
    g_EmiBanks[4].sequence_buffer = seq4;
    g_EmiBanks[4].vab_header      = seq3;
    g_EmiBanks[4].spu_address     = g_SndBankSPUAddress[row][4];
    g_EmiBanks[4].se_records      = PSX_PACK_ADDR(g_SndBank4SE);

    g_EmiBanks[5].vab_id          = 5;
    header5                       = seq4 + g_SndBankSequenceSize[row][4];
    seq5                          = header5 + g_SndBankHeaderSize[row][5];
    g_EmiBanks[5].sequence_buffer = seq5;
    g_EmiBanks[5].vab_header      = header5;
    g_EmiBanks[5].spu_address     = g_SndBankSPUAddress[row][5];
    g_EmiBanks[5].se_records      = PSX_PACK_ADDR(g_SndBank5SE);

    g_EmiBanks[6].vab_id          = 6;
    header6                       = seq5 + g_SndBankSequenceSize[row][5];
    seq6                          = header6 + g_SndBankHeaderSize[row][6];
    g_EmiBanks[6].sequence_buffer = seq6;
    g_EmiBanks[6].vab_header      = header6;
    spu6                          = g_SndBankSPUAddress[row][6];
    g_SndBank4Header              = seq3;
    g_SndBank4Sequence            = seq4;
    g_SndBank5Header              = header5;
    g_SndBank5Sequence            = seq5;
    g_SndBank6Header              = header6;
    g_SndBank6Sequence            = seq6;
    g_EmiBanks[6].spu_address     = spu6;
    g_EmiBanks[6].se_records      = PSX_PACK_ADDR(g_SndBank6SE);
}

/* Waits for the overlay loader, then starts the selection cue of the requested selection unless it is already the active one. */
/* func_80161B24 */
MATCH void SND_BGMStart(u8 bgm_id, u8 cue_level, u8 cue_shape) {
    if (bgm_id != GAME_NONE) {
        if ((SND_BGMRequest(bgm_id) & BYTE_MASK) != 0) {
            while (!EMI_IsReady()) {
                SYS_ThreadWait(1);
            }
        }
        if (g_SaveData.snd_bgm_id != bgm_id) {
            SND_BGMPlay(bgm_id, cue_level, cue_shape);
        }
    }
}

/* Starts the sound entry when the bgm_id selection disagrees with the active one, or when no selection is active. */
/* func_80161BBC */
MATCH bool SND_BGMRequest(s32 bgm_id) {
    u8  current;
    u16 track_id;

    /* Keep the shift. A product or plain array index spills the address pseudo and leaves an unused 8-byte frame slot that retail does not have. */
    current  = g_SaveData.snd_bgm_id;
    track_id = *(u16*)((u8*)g_BGMTracks + ((bgm_id & BYTE_MASK) << BGM_TRACK_SHIFT));
    if ((PORT(current != GAME_NONE&&) track_id != *(u16*)((u8*)g_BGMTracks + (current << BGM_TRACK_SHIFT))) ||
        (current == GAME_NONE)) {
        EMI_ArchiveLoad(track_id);
        return 1;
    }
    return 0;
}

/* Sets the active selection cue: resolves the selection's two cue bytes, starts and stops the cue, stores the level, and publishes the id. */
/* func_80161C20 */
MATCH void SND_BGMPlay(s32 selection_id, s32 cue_level, s32 cue_shape) {
    u32 index;

    if ((selection_id & BYTE_MASK) != GAME_NONE) {
        index = (selection_id & BYTE_MASK) * BGM_TRACK_SIZE;
        SND_SeqPlay(g_SelectionSepSlots[index], ((u8*)g_SelectionSequences)[index], 0, 0);
        SND_SeqFadeIn(g_SelectionSepSlots[index], ((u8*)g_SelectionSequences)[index], (u8)cue_level, (u8)cue_shape);
        g_SndBGMCueLevel      = cue_level & BYTE_MASK;
        g_SaveData.snd_bgm_id = selection_id;
    }
}

/* Starts the selection's cue effect: for any selection byte other than 0xFF, passes the two bytes of the selection's table row and the cue level and shape, both narrowed to a byte, to SND_SeqFadeOut. */
/* func_80161CD0 */
MATCH void SND_BGMFadeOut(u8 selection_id, s32 cue_level, s32 cue_shape) {
    if (selection_id != GAME_NONE) {
        SND_SeqFadeOut(g_BGMTracks[selection_id].sep_slot, g_BGMTracks[selection_id].sequence, cue_level & BYTE_MASK,
                       cue_shape & BYTE_MASK);
    }
}

/* Pauses the sequence player for the sound entry selected by cue_id unless cue_id is 0xFF. */
/* func_80161D20 */
MATCH void SND_BGMPause(s32 cue_id) {
    Snd_ToggleSequencePlayer(SsSepPause, cue_id);
}

/* Replays the sound entry selected by cue_id unless cue_id is 0xFF. */
/* func_80161D74 */
MATCH void SND_BGMResume(s32 cue_id) {
    Snd_ToggleSequencePlayer(SsSepReplay, cue_id);
}

/* fills the libsnd function table the sequence player dispatches through */
/* func_80161DC8 */
MATCH static void SND_SeqInstallFuncs(void) {
    SsFCALL.noteon                 = (void (*)())_SsNoteOn;
    SsFCALL.programchange          = (void (*)())_SsSetProgramChange;
    SsFCALL.metaevent              = (void (*)())_SsGetMetaEvent;
    SsFCALL.pitchbend              = (void (*)())_SsSetPitchBend;
    SsFCALL.control[CC_NUMBER]     = (void (*)())_SsSetControlChange;
    SsFCALL.control[CC_MAINVOL]    = (void (*)())_SsContMainVol;
    SsFCALL.control[CC_PANPOT]     = (void (*)())_SsContPanpot;
    SsFCALL.control[CC_DAMPER]     = (void (*)())_SsContDamper;
    SsFCALL.control[CC_NRPN1]      = (void (*)())_SsContNrpn1;
    SsFCALL.control[CC_NRPN2]      = (void (*)())_SsContNrpn2;
    SsFCALL.control[CC_RPN1]       = (void (*)())_SsContRpn1;
    SsFCALL.control[CC_RPN2]       = (void (*)())_SsContRpn2;
    SsFCALL.control[CC_BANKCHANGE] = 0;
    SsFCALL.control[CC_EXTERNAL]   = 0;
    SsFCALL.control[CC_RESETALL]   = 0;
    SsFCALL.control[CC_DATAENTRY]  = (void (*)())_SsContDataEntry;
    SsFCALL.ccentry[0]             = 0;
    SsFCALL.ccentry[1]             = 0;
    SsFCALL.ccentry[2]             = 0;
    SsFCALL.ccentry[3]             = 0;
    SsFCALL.ccentry[4]             = 0;
    SsFCALL.ccentry[5]             = 0;
    SsFCALL.ccentry[6]             = 0;
    SsFCALL.ccentry[7]             = 0;
    SsFCALL.ccentry[8]             = 0;
    SsFCALL.ccentry[9]             = 0;
    SsFCALL.ccentry[10]            = 0;
    SsFCALL.ccentry[11]            = 0;
    SsFCALL.ccentry[12]            = 0;
    SsFCALL.ccentry[13]            = 0;
    SsFCALL.ccentry[14]            = 0;
    SsFCALL.ccentry[15]            = 0;
    SsFCALL.ccentry[16]            = 0;
    SsFCALL.ccentry[17]            = 0;
    SsFCALL.ccentry[18]            = 0;
    SsFCALL.ccentry[19]            = 0;
}
