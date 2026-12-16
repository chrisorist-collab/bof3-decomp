#ifndef OVERLAY_BMAGIC_MAGIC145_03_H
#define OVERLAY_BMAGIC_MAGIC145_03_H

/* The bmagic/magic145/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_NOTING_CASTER_QUAD_OFFSET_COUNT 3

/* The per-ticker position offset BMagic_NotingQuadPlace adds to the selected actor. */
extern Vec3S32 g_BMagicNotingCasterQuadOffsets[BMAGIC_NOTING_CASTER_QUAD_OFFSET_COUNT];

void BMagic_NotingStart(void);
void Effect_NextStepOnZeroTick(void);
void Effect_PlayOnce(void);
void BMagic_NotingQuadUpdate(void);

#endif
