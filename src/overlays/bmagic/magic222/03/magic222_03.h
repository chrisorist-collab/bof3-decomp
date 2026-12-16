#ifndef OVERLAY_BMAGIC_MAGIC222_03_H
#define OVERLAY_BMAGIC_MAGIC222_03_H

/* The bmagic/magic222/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 4

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_COMBUSTION_WAVE_STEP_COUNT 5

FAKE_ALIAS_DECL(u16 g_ScratchPadHalf5);

/* func_801F0168 */
void BMagic_CombustionSetSparkMatrix(void);
/* func_801F0218 */
void BMagic_CombustionDrawSpark(void);

/* D_801F0D98 */
extern PORT(const) Callback g_BMagicCombustionWaveStepHandlers[BMAGIC_COMBUSTION_WAVE_STEP_COUNT];

void Effect_StartTint(void);
void Effect_CountDownAndStep(void);
void Effect_TickOnTimerZero(void);
void BMagic_CombustionSparkEnd(void);
void BMagic_CombustionSparkFly(void);
void BMagic_FireSparkPlace(void);
void BMagic_CombustionWaveEnd(void);
void BMagic_CombustionWavePlace(void);
void BMagic_CombustionWaveRise(void);
void BMagic_CombustionWaveWait(void);
void Effect_CountUpByTwoAndStep(void);

void BMagic_CombustionInit(void);
void Effect_CountDownTimerQueueEffect(void);
void BMagic_CombustionActorUpdate(void);
void BMagic_CombustionShadowUpdate(void);
void BMagic_CombustionSparkUpdate(void);
void BMagic_CombustionWaveUpdate(void);

#endif
