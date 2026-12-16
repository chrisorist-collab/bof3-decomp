#ifndef OVERLAY_BMAGIC_MAGIC173_03_H
#define OVERLAY_BMAGIC_MAGIC173_03_H

/* The bmagic/magic173/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_TRAIL_ROW_COUNT 2
#define BMAGIC_TRAIL_COL_COUNT 32

/* The counter (byte 0x09) drops by 4 per frame. */
#define EFFECT_TIMER_TICK      4

/* D_801F09B0 */
extern BMagicTrailPoint BMagic_Trail[BMAGIC_TRAIL_ROW_COUNT][BMAGIC_TRAIL_COL_COUNT];

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

void BMagic_IntimidateStreakUpdate(void);
void BMagic_IntimidateImpactUpdate(void);

#endif
