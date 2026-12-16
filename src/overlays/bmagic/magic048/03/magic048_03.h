#ifndef OVERLAY_BMAGIC_MAGIC048_03_H
#define OVERLAY_BMAGIC_MAGIC048_03_H

/* The bmagic/magic048/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

void BMagic_DreamBreathStart(void);
void Effect_CountDownTimerQueueEffect(void);

#endif
