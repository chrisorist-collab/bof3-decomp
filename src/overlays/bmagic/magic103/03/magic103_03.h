#ifndef OVERLAY_BMAGIC_MAGIC103_03_H
#define OVERLAY_BMAGIC_MAGIC103_03_H

/* The bmagic/magic103/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 3

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_SIMOON_GLOW_OFFSET_COUNT 2
#define BMAGIC_SIMOON_GLOW_STEP_COUNT   4
#define BMAGIC_SIMOON_SHADOW_STEP_COUNT 4

/* The effects the task starts: header.mode picks the handler g_BMagicEffectModeHandlers runs. */
typedef enum BMagicSimoonEffectMode {
    BMAGIC_SIMOON_EFFECT_DOME   = 0,
    BMAGIC_SIMOON_EFFECT_GLOW   = 1,
    BMAGIC_SIMOON_EFFECT_SHADOW = 2
} BMagicSimoonEffectMode;

/* D_801F07AC */
extern Vec3S32 g_BMagicSimoonGlowOffsets[BMAGIC_SIMOON_GLOW_OFFSET_COUNT];

/* D_801F07C4 */
extern PORT(const) Callback g_BMagicSimoonGlowStepHandlers[BMAGIC_SIMOON_GLOW_STEP_COUNT];

/* D_801F07D4 */
extern PORT(const) Callback g_BMagicSimoonShadowStepHandlers[BMAGIC_SIMOON_SHADOW_STEP_COUNT];

void BMagic_SimoonGlowEnd(void);
void BMagic_SimoonGlowGrow(void);
void BMagic_SimoonGlowPlace(void);
void BMagic_SimoonGlowRise(void);
void BMagic_SimoonShadowGrow(void);
void BMagic_SimoonShadowPlace(void);
void Effect_CountDownTimerCapped(void);
void Effect_HoldShadowStep(void);

void BMagic_SimoonInit(void);
void Effect_Hit(void);

#endif
