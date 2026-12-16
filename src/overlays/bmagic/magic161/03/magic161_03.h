#ifndef OVERLAY_BMAGIC_MAGIC161_03_H
#define OVERLAY_BMAGIC_MAGIC161_03_H

/* The bmagic/magic161/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

void Effect_LowerTickerStepOnReady(void);
void Effect_SetDuration(void);

/* func_801EEF3C */
void BMagic_TimedBlowModeRun(void);

void BMagic_TimedBlowStart(void);
void BMagic_TimedBlowWait(void);

#endif
