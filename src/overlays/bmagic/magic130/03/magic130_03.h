#ifndef OVERLAY_BMAGIC_MAGIC130_03_H
#define OVERLAY_BMAGIC_MAGIC130_03_H

/* The bmagic/magic130/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_VENOM_SPRITE_WIDTH_COUNT 6

/* D_801EFA5C */
extern u16 g_BMagicVenomSpriteWidths[BMAGIC_VENOM_SPRITE_WIDTH_COUNT];

/* func_801EF1E0 */
void BMagic_VenomSpriteFade(void);

void BMagic_VenomStart(void);
void Effect_RequestTargetOnTimerZero(void);

#endif
