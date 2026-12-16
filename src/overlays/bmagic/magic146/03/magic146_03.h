#ifndef OVERLAY_BMAGIC_MAGIC146_03_H
#define OVERLAY_BMAGIC_MAGIC146_03_H

/* The bmagic/magic146/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_NOTING_QUAD_MODE_COUNT          1
#define BMAGIC_NOTING_QUAD_STEP_COUNT          3
#define BMAGIC_NOTING_TARGET_EFFECT_COUNT      64
#define BMAGIC_NOTING_TARGET_QUAD_OFFSET_COUNT 3
#define BMAGIC_NOTING_TARGET_STEP_COUNT        2

/* D_801EF9B8 */
extern PORT(const) Callback g_BMagicNotingTargetStepHandlers[BMAGIC_NOTING_TARGET_STEP_COUNT];
/* D_801EF9C0 */
extern Callback g_BMagicNotingQuadModeHandlers[BMAGIC_NOTING_QUAD_MODE_COUNT];
/* g_BMagicNotingQuadStepHandlers */
/* D_801EF9C4 */
extern PORT(const) Callback g_BMagicNotingQuadStepHandlers[BMAGIC_NOTING_QUAD_STEP_COUNT];
extern Vec3S32      g_BMagicNotingTargetQuadOffsets[BMAGIC_NOTING_TARGET_QUAD_OFFSET_COUNT];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicNotingTargetEffects[BMAGIC_NOTING_TARGET_EFFECT_COUNT];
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
