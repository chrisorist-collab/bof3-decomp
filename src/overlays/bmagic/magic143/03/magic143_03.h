#ifndef OVERLAY_BMAGIC_MAGIC143_03_H
#define OVERLAY_BMAGIC_MAGIC143_03_H

/* The bmagic/magic143/03 overlay. Only this image includes the file. */

/* The scratchpad base here is the 32-bit depth word. */

#define BMAGIC_EFFECT_MODE_COUNT 5

#include "overlays/bmagic/bmagic.h"

/* The bolt's first segment length, and the flicker of the later ones: base plus or minus a random part. */
#define BOLT_RADIUS       0x80
#define BOLT_FLICKER_MASK 0x1F
#define BOLT_FLICKER_BASE 0xA0
#define BOLT_FLICKER_CELL g_ScratchPad.cells.words[0]

/* The bolt point g_ScratchPadVectors, also read as halfwords, and the scratch words of the bolt. */

#endif
