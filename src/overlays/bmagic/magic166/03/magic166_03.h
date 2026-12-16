#ifndef OVERLAY_BMAGIC_MAGIC166_03_H
#define OVERLAY_BMAGIC_MAGIC166_03_H

/* The bmagic/magic166/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

extern u8           g_BMagicMonopolizeTintColors[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EF724[];
#define BMAGIC_EFFECT_SLOTS       D_801EF724
#define BMAGIC_EFFECT_COUNT       64
#define BMAGIC_EFFECT_SPAWN_COUNT 32

void BMagic_MonopolizeStarRun(void);

#endif
