#ifndef OVERLAY_BMAGIC_MAGIC097_03_H
#define OVERLAY_BMAGIC_MAGIC097_03_H

/* The bmagic/magic097/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 5

#include "overlays/bmagic/bmagic.h"

/* The scratch words g_ScratchPad read as halfwords: the bolt radius, angle, flicker and segment count. */
/* The bolt point g_ScratchPadVectors, also read as halfwords. */

/* The height in pixels of the band each bolt segment spans. */
#define MAGIC097_BAND_HEIGHT 12

/* func_801EF5C4 */
void BMagic_JoltBoltDrawBand(s16 band_height, u16 radius, u16 jitter_mask);
/* func_801F083C */
void BMagic_JoltBoltDrawFlash(void);

void Effect_CountDownAndPickRandom(void);
void Effect_CountDownByTwoAndEnd(void);
void Effect_ReleaseTarget(void);

#endif
