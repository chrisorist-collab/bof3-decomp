#ifndef OVERLAY_BMAGIC_MAGIC137_03_H
#define OVERLAY_BMAGIC_MAGIC137_03_H

/* The bmagic/magic137/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 3

#include "overlays/bmagic/bmagic.h"

/* D_801EEC10 */
extern const BMagicBreathStepHandlers g_BMagicEffectStepHandlers;

void Effect_ArmCounterNextStep(void);
void Effect_CountDownAndStep(void);
void Effect_CountUpAndStep(void);
void Effect_DispatchStep(void);
void Effect_Drift(void);
void Effect_TickOnTimerZero(void);

void BMagic_CoronaStart(void);
void Effect_CountDownTimerCallSelector(void);
void BMagic_CoronaEnd(void);
void BMagic_CoronaEnemyStart(void);
void Effect_AddActor(void);
void Effect_End(void);

#endif
