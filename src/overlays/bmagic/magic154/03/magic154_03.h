#ifndef OVERLAY_BMAGIC_MAGIC154_03_H
#define OVERLAY_BMAGIC_MAGIC154_03_H

/* The bmagic/magic154/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 6

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern BMagicRingStepHandlers g_BMagicOverlayModeHandlers;

void Effect_SetDuration(void);

void BMagic_MightyChopStart(void);
void BMagic_MightyChopThrow(void);
void BMagic_MightyChopEnd(void);

#endif
