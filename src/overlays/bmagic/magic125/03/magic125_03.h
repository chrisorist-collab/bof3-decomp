#ifndef OVERLAY_BMAGIC_MAGIC125_03_H
#define OVERLAY_BMAGIC_MAGIC125_03_H

/* The bmagic/magic125/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 5

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_DIVINE_BREATH_EFFECT_COUNT 64

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicDivineBreathEffects[BMAGIC_DIVINE_BREATH_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicDivineBreathEffects
#define BMAGIC_EFFECT_COUNT 64

void Effect_RiseUntilTimerZero(void);

#endif
