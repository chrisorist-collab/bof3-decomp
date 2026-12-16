#ifndef OVERLAY_BMAGIC_MAGIC045_00_H
#define OVERLAY_BMAGIC_MAGIC045_00_H

/* The bmagic/magic045/00 overlay. Only this image includes the file. */

#define BMAGIC_BONE_DART_MODE_COUNT 2
#define BMAGIC_EFFECT_MODE_COUNT    BMAGIC_BONE_DART_MODE_COUNT

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_BONE_DART_STEP_COUNT 4

/* func_800AF3A0 */
void Battle_StepRangeToward(VECTOR pos, s16 step);

#endif
