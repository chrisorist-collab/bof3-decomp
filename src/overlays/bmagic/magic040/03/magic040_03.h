#ifndef OVERLAY_BMAGIC_MAGIC040_03_H
#define OVERLAY_BMAGIC_MAGIC040_03_H

/* The bmagic/magic040/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_ENLIGHTEN_CHARACTER_OFFSET_COUNT 11
#define BMAGIC_ENLIGHTEN_FORM_OFFSET_COUNT      11
#define BMAGIC_ENLIGHTEN_FORM_TYPE_COUNT        24

extern Pos2 g_BMagicEnlightenCharacterOffsets[BMAGIC_ENLIGHTEN_CHARACTER_OFFSET_COUNT][VEC2_AXIS_COUNT];
extern Pos2 g_BMagicEnlightenFormOffsets[BMAGIC_ENLIGHTEN_FORM_OFFSET_COUNT][VEC2_AXIS_COUNT];
extern u8   g_BMagicEnlightenFormTypes[BMAGIC_ENLIGHTEN_FORM_TYPE_COUNT];

void Effect_HoldWaveStep(void);
void Effect_CountUpTimersAndStep(void);

u8 Battle_TryStatChange(s32 stat_index, u32 battler_index);

void BMagic_EnlightenStart(void);
void BMagic_EnlightenApply(void);

#endif
