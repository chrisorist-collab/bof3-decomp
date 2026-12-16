#ifndef OVERLAY_BMAGIC_MAGIC075_03_H
#define OVERLAY_BMAGIC_MAGIC075_03_H

/* The bmagic/magic075/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 3

#include "overlays/bmagic/bmagic.h"

/* The step table is the second view of the g_BMagicEffectModeHandlers base, one entry on. */

void BMagic_PurifyStart(void);
void BMagic_PurifyGlow(void);
void BMagic_PurifyFadeDown(void);

#endif
