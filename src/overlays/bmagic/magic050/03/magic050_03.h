#ifndef OVERLAY_BMAGIC_MAGIC050_03_H
#define OVERLAY_BMAGIC_MAGIC050_03_H

/* The bmagic/magic050/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u8      g_BMagicPollenMoteDelays[];
/* The 16.16 offsets added to the area scroll target, one row per effect level. */
extern Offset2 g_BMagicPollenMoteOffsets[];

void BMagic_PollenStart(void);
void BMagic_PollenSounds(void);
void BMagic_PollenMoteUpdate(void);

#endif
