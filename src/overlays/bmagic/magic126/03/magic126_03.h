#ifndef OVERLAY_BMAGIC_MAGIC126_03_H
#define OVERLAY_BMAGIC_MAGIC126_03_H

/* The bmagic/magic126/03 overlay (ShadowBreath, ability 0x7E). Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 3

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_SHADOW_BREATH_MOTE_COUNT 128
#define BMAGIC_MAGIC126_PAD_18_BYTES    4

/* The effects the task spawns: header.mode picks the routine g_BMagicEffectModeHandlers runs. */
typedef enum BMagicShadowBreathEffectMode {
    BMAGIC_SHADOW_BREATH_EFFECT_GLOW,
    BMAGIC_SHADOW_BREATH_EFFECT_PILLAR,
    BMAGIC_SHADOW_BREATH_EFFECT_ORB
} BMagicShadowBreathEffectMode;

/* The orbs the task starts, and the motes the burst starts. */
#define BMAGIC_SHADOW_BREATH_ORB_COUNT   8
#define BMAGIC_SHADOW_BREATH_BURST_MOTES 64

/* One of the 128 records BMagic_AllocEffect claims. */
typedef struct ShadowBreathMote {
    TaskHeader   header; /* 0x00 */
    u8           pad_03;
    u8           spawn_index; /* +0x04 spawn index; the angle is its low four bits */
    u8           half_width;
    u8           fade_frame;
    u8           pad_07;
    s32          vz;
    u16          screen_x;
    u16          screen_y;
    s32          world_x;
    s32          world_y;
    u8           pad_18[BMAGIC_MAGIC126_PAD_18_BYTES];
    PartyMember* battler; /* +0x1C */
} ShadowBreathMote;

ASSERT_OFFSET(ShadowBreathMote, spawn_index, 0x04);
ASSERT_OFFSET(ShadowBreathMote, vz, 0x08);
ASSERT_OFFSET(ShadowBreathMote, screen_x, 0x0C);
ASSERT_OFFSET(ShadowBreathMote, screen_y, 0x0E);
ASSERT_OFFSET(ShadowBreathMote, world_x, 0x10);
ASSERT_OFFSET(ShadowBreathMote, world_y, 0x14);
ASSERT_PSX_OFFSET(ShadowBreathMote, battler, 0x1C);
ASSERT_PSX_SIZE(ShadowBreathMote, 0x20);

#define BMAGIC_EFFECT_SLOTS g_BMagicShadowBreathMotes
#define BMAGIC_EFFECT_COUNT 128

/* D_801F12BC */
extern ShadowBreathMote g_BMagicShadowBreathMotes[BMAGIC_SHADOW_BREATH_MOTE_COUNT];
/* D_801F22BC */
extern PartyMember*     g_BMagicShadowBreathMote;
/* The current record as a mote: g_BMagicShadowBreathMote points into g_BMagicShadowBreathMotes. */
#define MAGIC126_MOTE ((ShadowBreathMote*)g_BMagicShadowBreathMote)

void Effect_CopyBattlerCoords(void);
void Effect_StepWhileTickUnderTwo(void);
void Effect_TickOnTimerZero(void);
void Effect_CountUpTimersAndStep(void);
void Effect_TickOnTimerNegative(void);

#endif
