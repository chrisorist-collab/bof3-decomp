#ifndef OVERLAY_BMAGIC_MAGIC146_03_H
#define OVERLAY_BMAGIC_MAGIC146_03_H

/* The bmagic/magic146/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801EF9B8 */
extern Callback     g_BMagicNotingTargetStepHandlers[];
/* D_801EF9C0 */
extern Callback     g_BMagicNotingQuadModeHandlers[];
/* g_BMagicNotingQuadStepHandlers */
/* D_801EF9C4 */
extern Callback     g_BMagicNotingQuadStepHandlers[];
extern Vec3S32      g_BMagicNotingTargetQuadOffsets[];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicNotingTargetEffects[];
#define BMAGIC_EFFECT_SLOTS g_BMagicNotingTargetEffects
#define BMAGIC_EFFECT_COUNT 64

/* D_801EEC04 */
extern MagicModuleStepHandlers g_BMagicNotingModeHandlers;

void BMagic_NotingStart(void);
void Effect_NextStepOnZeroTick(void);
void Effect_PlayOnce(void);
void BMagic_NotingTargetUpdate(void);
void BMagic_NotingTargetStart(void);
void Effect_EndOnZeroTick(void);
void BMagic_NotingQuadDraw(void);
void BMagic_NotingQuadPlace(void);
void Effect_CountUpTimersByTwoNextStep(void);
void BMagic_NotingQuadEnd(void);

#endif
