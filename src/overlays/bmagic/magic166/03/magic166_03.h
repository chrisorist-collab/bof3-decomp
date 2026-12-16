#ifndef OVERLAY_BMAGIC_MAGIC166_03_H
#define OVERLAY_BMAGIC_MAGIC166_03_H

/* The bmagic/magic166/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_MONOPOLIZE_TINT_COLOR_COUNT 24

extern u8 g_BMagicMonopolizeTintColors[BMAGIC_MONOPOLIZE_TINT_COLOR_COUNT];
#define BMAGIC_EFFECT_COUNT 64
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicMonopolizeEffects[BMAGIC_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS       g_BMagicMonopolizeEffects
#define BMAGIC_EFFECT_SPAWN_COUNT 32

void BMagic_MonopolizeStarRun(void);

#endif
