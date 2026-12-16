#ifndef OVERLAY_BMAGIC_MAGIC044_03_H
#define OVERLAY_BMAGIC_MAGIC044_03_H

/* The bmagic/magic044/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_TRAIL_ROW_COUNT           2
#define BMAGIC_TRAIL_COL_COUNT           32
#define BMAGIC_EVIL_EYE_SPARK_STEP_COUNT 3

/* D_801F0A2C */
extern PORT(const) Callback g_BMagicEvilEyeSparkStepHandlers[BMAGIC_EVIL_EYE_SPARK_STEP_COUNT];
/* D_801F0A38 */
extern BMagicTrailPoint BMagic_Trail[BMAGIC_TRAIL_ROW_COUNT][BMAGIC_TRAIL_COL_COUNT];

void Effect_EndTrail(void);
void BMagic_EvilEyeSparkFade(void);
void BMagic_EvilEyeSparkGrow(void);
void BMagic_EvilEyeSparkStart(void);

void Battle_StepRangeToward(VECTOR pos, s16 step);

void BMagic_EvilEyeBeamUpdate(void);
void BMagic_EvilEyeSparkUpdate(void);

#endif
