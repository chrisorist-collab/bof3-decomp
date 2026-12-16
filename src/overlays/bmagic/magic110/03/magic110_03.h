#ifndef OVERLAY_BMAGIC_MAGIC110_03_H
#define OVERLAY_BMAGIC_MAGIC110_03_H

/* The bmagic/magic110/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 3

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_RAGNAROK_RING_STEP_COUNT    4
#define BMAGIC_RAGNAROK_SPARK_OFFSET_COUNT 6

/* The scratch shade the screen fade draws with. */
/* D_801EEC04 */
extern BMagicSequenceModeHandlers g_BMagicOverlayModeHandlers;

/* Six points. */
extern Offset2 g_BMagicRagnarokSparkOffsets[BMAGIC_RAGNAROK_SPARK_OFFSET_COUNT];

void Effect_CountDownTimerStep(void);
void Effect_StepWhileTickUnderThree(void);
void Effect_TickOnTimerZero(void);

extern PORT(const) Callback g_BMagicRagnarokRingStepHandlers[BMAGIC_RAGNAROK_RING_STEP_COUNT];

void BMagic_RagnarokStart(void);
void BMagic_RagnarokWaitChildren(void);
void BMagic_RagnarokFadeIn(void);
void BMagic_RagnarokBurst(void);
void BMagic_RagnarokFadeOut(void);

#endif
