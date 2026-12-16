#ifndef OVERLAY_BMAGIC_MAGIC040_03_H
#define OVERLAY_BMAGIC_MAGIC040_03_H

/* The bmagic/magic040/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern Pos2 g_BMagicEnlightenCharacterOffsets[][2];
extern Pos2 g_BMagicEnlightenFormOffsets[][2];
extern u8   g_BMagicEnlightenFormTypes[];

void Effect_HoldWaveStep(void);
void Effect_CountUpTimersAndStep(void);

u8 Battle_TryStatChange(s32 stat_index, u32 battler_index);

void BMagic_EnlightenStart(void);
void BMagic_EnlightenApply(void);

#endif
