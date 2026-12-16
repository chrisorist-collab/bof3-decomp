#ifndef SCENARIO_EFFECT_H
#define SCENARIO_EFFECT_H

#include "platform/mem.h"
#include "types.h"
#include "scenario/party.h"

#define PARTY_STATE_BASE           0x80140000u
#define SCENE_SAMPLE_SET_UNK_COUNT 2

/* Game RAM at 0x80140000 that scenario overlays and battle also write; the
 * party state is the only part modelled here.
 *
 * Only the fields below are modelled. The spans left as pad are
 * not free memory: overlays that map over this base reuse them, e.g.
 * battle/battle/03 func_801D9428 writes the bytes at +0x83C2..+0x83C7 and battle/battle/15
 * Battle_ResetPartyStats the halfwords at +0x5F1E..+0x5F4E. Read a pad as "not modelled
 * here", never as "unused". */
#define PARTY_STATE_PAD_0000_BYTES 0x4f59
#define SCENE_SAMPLE_PAD_00_BYTES  2
#define SCENE_SAMPLE_COUNT         12
#define SCENE_SAMPLE_WEIGHT_COUNT  3
#define SCENE_SAMPLE_PAD_20_BYTES  8

typedef struct PartyState {
    u8                       pad_0000[PARTY_STATE_PAD_0000_BYTES];
    /* 0x4F59 */ volatile u8 menu_flags; /* sisyou reads it as the master-menu flags byte */
    /* 0x4F5A */ volatile u8
        field_order[PARTY_SLOT_COUNT]; /* party order out of battle, 0xFF = empty (FORMATION_SLOT_EMPTY) */
    /* 0x4F5D */ volatile u8 battle_order[PARTY_SLOT_COUNT]; /* party order in battle, 0xFF = empty */
    u8                       pad_4F60[0x6254 - 0x4f60];
    /* 0x6254 */ volatile u8
        party_count; /* func_801667A4 appends to both order arrays at this index while it is below PARTY_SLOT_COUNT */
} PartyState;

ASSERT_SIZE(PartyState, 0x6255);

/* The party bytes agree with the addresses scenario/party.h owns. */
ASSERT_OFFSET(PartyState, menu_flags, PARTY_FLAGS - PARTY_STATE_BASE);
ASSERT_OFFSET(PartyState, field_order, PARTY_FIELD_ORDER_BASE - PARTY_STATE_BASE);
ASSERT_OFFSET(PartyState, battle_order, PARTY_BATTLE_ORDER_BASE - PARTY_STATE_BASE);

/* One 0x28-byte sample track row shared by scenario and stage fade/shatter effects
 * (scena00 Scene_StepShatterSamples, area108 Area_ZombieDragonPlaceEvent): twelve sample offsets and three weights. */
typedef struct SceneSample {
    u8  pad_00[SCENE_SAMPLE_PAD_00_BYTES];
    s16 sample[SCENE_SAMPLE_COUNT];
    s16 weight[SCENE_SAMPLE_WEIGHT_COUNT];
    u8  pad_20[SCENE_SAMPLE_PAD_20_BYTES];
} SceneSample;

ASSERT_OFFSET(SceneSample, sample, 0x02);
ASSERT_OFFSET(SceneSample, weight, 0x1A);
ASSERT_SIZE(SceneSample, 0x28);

/* The sample rows an area/stage event fades: the row count, the event flag byte and the rows. */
typedef struct SceneSampleSet {
    s8           count;                              /* 0x00 */
    u8           unk_01[SCENE_SAMPLE_SET_UNK_COUNT]; /* 0x01 */
    u8           flags;                              /* 0x03 */
    SceneSample* tracks;                             /* 0x04 */
} SceneSampleSet;

ASSERT_OFFSET(SceneSampleSet, flags, 0x03);
ASSERT_PSX_OFFSET(SceneSampleSet, tracks, 0x04);
ASSERT_PSX_SIZE(SceneSampleSet, 0x08);

#endif
