#ifndef OVERLAY_BMAGIC_MAGIC041_03_H
  #define OVERLAY_BMAGIC_MAGIC041_03_H

/* The bmagic/magic041/03 overlay. Only this image includes the file. */

  #define BMAGIC_EFFECT_MODE_COUNT 2

  #include "overlays/bmagic/bmagic.h"

/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;

void Effect_CountUpByTwoAndStep(void);
void Effect_NextStepOnLastTick(void);
void Effect_TickOnTimerZero(void);

void BMagic_BerserkStart(void);
void BMagic_BerserkTint(void);
void BMagic_BerserkBrighten(void);
void Effect_NextStepOnWorkLastTick(void);
void BMagic_BerserkFade(void);

#endif

/* func_801EF27C */
void BMagic_BerserkRingStart(void);
