#ifndef OVERLAY_BMAGIC_MAGIC050_03_H
#define OVERLAY_BMAGIC_MAGIC050_03_H

/* The bmagic/magic050/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_POLLEN_MOTE_DELAY_COUNT  12
#define BMAGIC_POLLEN_MOTE_OFFSET_COUNT 10

extern u8      g_BMagicPollenMoteDelays[BMAGIC_POLLEN_MOTE_DELAY_COUNT];
/* The 16.16 offsets added to the area scroll target, one row per effect level. */
extern Offset2 g_BMagicPollenMoteOffsets[BMAGIC_POLLEN_MOTE_OFFSET_COUNT];

void BMagic_PollenStart(void);
void BMagic_PollenSounds(void);
void BMagic_PollenMoteUpdate(void);

#endif
