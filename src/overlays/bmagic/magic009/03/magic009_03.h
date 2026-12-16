#ifndef OVERLAY_BMAGIC_MAGIC009_03_H
#define OVERLAY_BMAGIC_MAGIC009_03_H

/* The bmagic/magic009/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_CHLORINE_CLOUD_OFFSET_COUNT 3

/* func_800B0058 */
u8 Battle_SelectAltStepRule(void);

/* The timer reloads from the second table. */
#define EFFECT_TIMER_RELOAD Battle_SelectAltStepRule

/* D_801EEC04 */
extern BMagicEffectStepHandlers g_BMagicOverlayModeHandlers;

/* D_801EEC18 */
/* The per-ticker position offset BMagic_ChlorineCloudStart adds to the selected actor. */
extern Vec3S32 g_BMagicChlorineCloudOffsets[BMAGIC_CHLORINE_CLOUD_OFFSET_COUNT];

void Effect_SetDuration(void);
void Effect_CountUpTimersByTwoNextStep(void);

void BMagic_ChlorineStart(void);
void BMagic_ChlorineRelease(void);
void Effect_CountDownTimerNextStep(void);
void Effect_NextStepOnZeroTick(void);
void BMagic_ChlorineApply(void);

#endif
