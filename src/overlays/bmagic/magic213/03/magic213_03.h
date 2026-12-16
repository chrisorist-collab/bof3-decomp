#ifndef OVERLAY_BMAGIC_MAGIC213_03_H
#define OVERLAY_BMAGIC_MAGIC213_03_H

/* The bmagic/magic213/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_NOTING_EFFECT_COUNT 64

/* D_801EF8A4 */
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicNotingEffects[BMAGIC_NOTING_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS         g_BMagicNotingEffects
#define BMAGIC_EFFECT_COUNT         64
#define BMAGIC_EFFECT_SETUP_HANDLER BMagic_NotingStart
#define BMAGIC_EFFECT_START_HANDLER Effect_StartOnZeroTick
#define BMAGIC_EFFECT_SLOT_STEP     BMagic_NotingSparkleUpdate

void Effect_TickOnZeroTick(void);

#endif
