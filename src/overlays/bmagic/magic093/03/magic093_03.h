#ifndef OVERLAY_BMAGIC_MAGIC093_03_H
#define OVERLAY_BMAGIC_MAGIC093_03_H

/* The bmagic/magic093/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 10

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_INFERNO_EFFECT_COUNT     32
#define BMAGIC_INFERNO_SPARK_STEP_COUNT 4

FAKE_ALIAS_DECL(u16 g_ScratchPadHalf5);

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern PORT(const) Callback g_BMagicInfernoSparkStepHandlers[BMAGIC_INFERNO_SPARK_STEP_COUNT];
extern BattleEffect g_BMagicInfernoEffects[BMAGIC_INFERNO_EFFECT_COUNT];
void                BMagic_InfernoEnd(void);
#define BMAGIC_EFFECT_SLOTS         g_BMagicInfernoEffects
#define BMAGIC_EFFECT_COUNT         32
#define BMAGIC_EFFECT_SETUP_HANDLER BMagic_InfernoStart
#define BMAGIC_EFFECT_START_HANDLER BMagic_InfernoEnd
#define BMAGIC_EFFECT_SLOT_STEP     BMagic_InfernoSlotUpdate

#endif
