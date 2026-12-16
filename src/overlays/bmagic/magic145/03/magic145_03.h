#ifndef OVERLAY_BMAGIC_MAGIC145_03_H
#define OVERLAY_BMAGIC_MAGIC145_03_H

/* The bmagic/magic145/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The per-ticker position offset BMagic_NotingQuadPlace adds to the selected actor. */
extern Vec3S32 g_BMagicNotingCasterQuadOffsets[];

void BMagic_NotingStart(void);
void Effect_NextStepOnZeroTick(void);
void Effect_PlayOnce(void);
void BMagic_NotingQuadUpdate(void);

#endif
