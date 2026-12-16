#ifndef OVERLAY_BMAGIC_MAGIC039_03_H
#define OVERLAY_BMAGIC_MAGIC039_03_H

/* The bmagic/magic039/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The red, green and blue of each colour row, indexed by the effect byte 0x04: the disc rows, the box rows and the flame rows. */
/* D_801F0404 */
extern u8 g_BMagicFocusAuraDiscColors[][3];
/* D_801F040C */
extern u8 g_BMagicFocusMoteColors[][3];
/* D_801F0414 */
extern u8 g_BMagicFocusAuraRingColors[][3];

/* The start phase each of the eight pieces adds to 9, indexed by piece. */
extern u8 g_BMagicFocusMoteStartDelays[];

void BMagic_FocusStart(void);
void Effect_NextStepOnZeroTick(void);
void BMagic_FocusAuraUpdate(void);
void BMagic_FocusMoteUpdate(void);

#endif
