#ifndef OVERLAY_BMAGIC_MAGIC039_03_H
#define OVERLAY_BMAGIC_MAGIC039_03_H

/* The bmagic/magic039/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_FOCUS_AURA_DISC_COLOR_COUNT  2
#define BMAGIC_FOCUS_AURA_RING_COLOR_COUNT  2
#define BMAGIC_FOCUS_MOTE_COLOR_COUNT       2
#define BMAGIC_FOCUS_MOTE_START_DELAY_COUNT 8

/* The red, green and blue of each colour row, indexed by the effect byte 0x04: the disc rows, the box rows and the flame rows. */
/* D_801F0404 */
extern u8 g_BMagicFocusAuraDiscColors[BMAGIC_FOCUS_AURA_DISC_COLOR_COUNT][BMAGIC_RGB_CHANNELS];
/* D_801F040C */
extern u8 g_BMagicFocusMoteColors[BMAGIC_FOCUS_MOTE_COLOR_COUNT][BMAGIC_RGB_CHANNELS];
/* D_801F0414 */
extern u8 g_BMagicFocusAuraRingColors[BMAGIC_FOCUS_AURA_RING_COLOR_COUNT][BMAGIC_RGB_CHANNELS];

/* The start phase each of the eight pieces adds to 9, indexed by piece. */
extern u8 g_BMagicFocusMoteStartDelays[BMAGIC_FOCUS_MOTE_START_DELAY_COUNT];

void BMagic_FocusStart(void);
void Effect_NextStepOnZeroTick(void);
void BMagic_FocusAuraUpdate(void);
void BMagic_FocusMoteUpdate(void);

#endif
