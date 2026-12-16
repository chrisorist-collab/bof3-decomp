#ifndef OVERLAY_BMAGIC_MAGIC059_03_H
#define OVERLAY_BMAGIC_MAGIC059_03_H

/* The bmagic/magic059/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_TORNADO_EFFECT_COUNT       24
#define BMAGIC_TORNADO_FACING_PHASE_COUNT 4
#define BMAGIC_TORNADO_FUNNEL_STEP_COUNT  5

/* The orbit angle cell the effect path keeps in the scratchpad. */

/* D_8003AC00 */

/* The facing lookup that seeds the actor's effect timer. */
extern u32 g_BMagicTornadoFacingPhases[BMAGIC_TORNADO_FACING_PHASE_COUNT];
extern PORT(const) Callback g_BMagicTornadoFunnelStepHandlers[BMAGIC_TORNADO_FUNNEL_STEP_COUNT];

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicTornadoEffects[BMAGIC_TORNADO_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicTornadoEffects
#define BMAGIC_EFFECT_COUNT 24

#endif
