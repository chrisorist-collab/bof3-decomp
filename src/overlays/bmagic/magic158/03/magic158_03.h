#ifndef OVERLAY_BMAGIC_MAGIC158_03_H
#define OVERLAY_BMAGIC_MAGIC158_03_H

/* The bmagic/magic158/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_CHARM_TINT_COLOR_COUNT 24

/* The angle cell the effect's sine and cosine pair share. */
/* The tint rows the effect picks from: three bytes (red, green, blue) each. */
extern u8 g_BMagicCharmTintColors[BMAGIC_CHARM_TINT_COLOR_COUNT];
#define BMAGIC_EFFECT_COUNT       64
#define BMAGIC_EFFECT_SPAWN_COUNT 16
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicCharmEffects[BMAGIC_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS         g_BMagicCharmEffects
#define BMAGIC_EFFECT_SETUP_HANDLER BMagic_SpawnHiddenEffects
#define BMAGIC_EFFECT_START_HANDLER Effect_MarkDamagedOnZeroTick
#define BMAGIC_EFFECT_SLOT_STEP     BMagic_DispatchEffectMode

void BMagic_CharmMoteRun(void);

#endif
