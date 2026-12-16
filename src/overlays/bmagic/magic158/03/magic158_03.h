#ifndef OVERLAY_BMAGIC_MAGIC158_03_H
#define OVERLAY_BMAGIC_MAGIC158_03_H

/* The bmagic/magic158/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* The angle cell the effect's sine and cosine pair share. */
/* The tint rows the effect picks from: three bytes (red, green, blue) each. */
extern u8           g_BMagicCharmTintColors[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect D_801EF794[];
#define BMAGIC_EFFECT_SLOTS         D_801EF794
#define BMAGIC_EFFECT_COUNT         64
#define BMAGIC_EFFECT_SPAWN_COUNT   16
#define BMAGIC_EFFECT_SETUP_HANDLER BMagic_SpawnHiddenEffects
#define BMAGIC_EFFECT_START_HANDLER Effect_MarkDamagedOnZeroTick
#define BMAGIC_EFFECT_SLOT_STEP     BMagic_DispatchEffectMode

void BMagic_CharmMoteRun(void);

#endif
