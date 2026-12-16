#ifndef OVERLAY_BMAGIC_MAGIC115_03_H
#define OVERLAY_BMAGIC_MAGIC115_03_H

/* The bmagic/magic115/03 overlay. Only this image includes the file. */

/* The scratchpad base here is the 32-bit word the effect angles orbit on. */

#define BMAGIC_REMEDY_MODE_COUNT 2
#define BMAGIC_EFFECT_MODE_COUNT BMAGIC_REMEDY_MODE_COUNT

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_REMEDY_STEP_COUNT 4

/* D_801EEC04 */
extern BMagicCastStepHandlers g_BMagicOverlayModeHandlers;

void BMagic_RemedyStart(void);
void BMagic_RemedyTintUp(void);
void BMagic_RemedyFadeOut(void);

#endif
