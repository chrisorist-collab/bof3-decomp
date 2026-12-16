#ifndef OVERLAY_BMAGIC_MAGIC042_03_H
#define OVERLAY_BMAGIC_MAGIC042_03_H

/* The bmagic/magic042/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_COUNTER_CHARACTER_OFFSET_COUNT 11
#define BMAGIC_COUNTER_FORM_OFFSET_COUNT      11
#define BMAGIC_COUNTER_FORM_TYPE_COUNT        24

/* D_801EFB74 */
extern Pos2 g_BMagicCounterCharacterOffsets[BMAGIC_COUNTER_CHARACTER_OFFSET_COUNT][VEC2_AXIS_COUNT];
/* D_801EFBCC */
extern Pos2 g_BMagicCounterFormOffsets[BMAGIC_COUNTER_FORM_OFFSET_COUNT][VEC2_AXIS_COUNT];
/* D_801EFC24 */
extern u8   g_BMagicCounterFormTypes[BMAGIC_COUNTER_FORM_TYPE_COUNT];

#endif
