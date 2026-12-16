#ifndef OVERLAY_BMAGIC_MAGIC132_03_H
#define OVERLAY_BMAGIC_MAGIC132_03_H

/* The bmagic/magic132/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern BMagicEffectStepHandlers g_BMagicOverlayModeHandlers;

void BMagic_DoomBreathStart(void);
void BMagic_DoomBreathBrighten(void);
void BMagic_DoomBreathFade(void);
void Effect_RequestTargetOnTimerZero(void);
void BMagic_DoomBreathEnd(void);

#endif
