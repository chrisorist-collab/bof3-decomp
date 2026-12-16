#ifndef OVERLAY_BMAGIC_MAGIC043_03_H
#define OVERLAY_BMAGIC_MAGIC043_03_H

/* The bmagic/magic043/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_WARD_OF_LIGHT_EFFECT_COUNT 64

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicWardOfLightEffects[BMAGIC_WARD_OF_LIGHT_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicWardOfLightEffects
#define BMAGIC_EFFECT_COUNT 64
/* func_800AED5C */
u8 Battle_TryStatChange(s32 stat_index, u32 battler_index);

#endif
