#ifndef OVERLAY_BMAGIC_MAGIC218_03_H
#define OVERLAY_BMAGIC_MAGIC218_03_H

/* The bmagic/magic218/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_AURA_BREATH_DOME_STEP_COUNT 3

/* Per ring of BMagic_AuraBreathDomeDraw, indexed ring - 1: the texture row its band starts at, and the band height. */
/* D_801EF780 */
extern u8 g_BMagicAuraBreathRingStarts[];
/* D_801EF788 */
extern u8 g_BMagicAuraBreathRingHeights[];
extern s8 g_BMagicAuraBreathHitFlags[];

/* func_801EEEE4 */
void BMagic_AuraBreathDomeStart(void);

void BMagic_AuraBreathDomeFade(void);

#endif
