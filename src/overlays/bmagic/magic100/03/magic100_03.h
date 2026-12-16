#ifndef OVERLAY_BMAGIC_MAGIC100_03_H
#define OVERLAY_BMAGIC_MAGIC100_03_H

/* The bmagic/magic100/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

/* The step handlers the module runner dispatches. */

void BMagic_CycloneStart(void);
void BMagic_CycloneWait(void);

#endif
