#ifndef OVERLAY_BMAGIC_MAGIC116_03_H
#define OVERLAY_BMAGIC_MAGIC116_03_H

/* The bmagic/magic116/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_UTMOST_ATTACK_STREAK_COUNT 128

/* D_801EC2E0 */
extern BattleEffect*          g_BattleActiveEffect;
/* D_801EEC04 */
extern BMagicCastStepHandlers g_BMagicOverlayModeHandlers;

/* Draws every live streak segment and moves it one frame; returns 1 while any segment is live. */

/* One segment of the streak pool at g_BMagicUtmostAttackStreaks. */
typedef struct BMagicStreakSegment {
    /* 0x00 */ u8     active;
    /* 0x01 */ u8     unk_01;
    /* 0x02 */ u8     life;
    /* 0x03 */ u8     pad_03;
    /* 0x04 */ VECTOR head;
    /* 0x14 */ VECTOR tail;
    /* 0x24 */ VECTOR velocity;
    /* 0x34 */ RGBU8  head_color;
    /* 0x37 */ u8     pad_37;
    /* 0x38 */ RGBU8  tail_color;
    /* 0x3B */ u8     pad_3B;
} BMagicStreakSegment;

ASSERT_OFFSET(BMagicStreakSegment, life, 0x02);
ASSERT_OFFSET(BMagicStreakSegment, head, 0x04);
ASSERT_OFFSET(BMagicStreakSegment, tail, 0x14);
ASSERT_OFFSET(BMagicStreakSegment, velocity, 0x24);
ASSERT_OFFSET(BMagicStreakSegment, head_color, 0x34);
ASSERT_OFFSET(BMagicStreakSegment, tail_color, 0x38);
ASSERT_SIZE(BMagicStreakSegment, 0x3C);

extern BMagicStreakSegment g_BMagicUtmostAttackStreaks[BMAGIC_UTMOST_ATTACK_STREAK_COUNT];

void func_801AFE18(void);

void BMagic_UtmostAttackStart(void);
void BMagic_UtmostAttackWaitCaster(void);
void BMagic_UtmostAttackStream(void);
void BMagic_UtmostAttackEnd(void);

#endif
