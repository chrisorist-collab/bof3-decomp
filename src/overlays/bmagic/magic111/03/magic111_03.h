#ifndef OVERLAY_BMAGIC_MAGIC111_03_H
#define OVERLAY_BMAGIC_MAGIC111_03_H

/* The bmagic/magic111/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 3

#include "overlays/bmagic/bmagic.h"

/* The two colour angles of the full-screen glow, kept as scratch halfwords. */

void Effect_CountDownAndStep(void);
void Effect_CountUpAndStep(void);
void Effect_CountUpByTwoAndStep(void);
void Effect_TickOnTimerZero(void);

/* func_801EF0C0 */
void BMagic_PrismActorShow(void);
/* func_801EF158 */
void BMagic_PrismWaveUpdate(void);
/* func_801EF330 */
void BMagic_PrismDrawWave(void);

void BMagic_PrismStart(void);
void BMagic_PrismEnd(void);

#endif
