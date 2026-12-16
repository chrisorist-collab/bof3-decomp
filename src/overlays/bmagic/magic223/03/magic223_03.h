#ifndef OVERLAY_BMAGIC_MAGIC223_03_H
#define OVERLAY_BMAGIC_MAGIC223_03_H

/* The bmagic/magic223/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 5

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_TEMPEST_EFFECT_COUNT       64
#define BMAGIC_TEMPEST_FACING_ANGLE_COUNT 4
#define BMAGIC_TEMPEST_GUST_MODE_COUNT    1
#define BMAGIC_TEMPEST_GUST_STEP_COUNT    3

/* D_801EFC40 */
extern PORT(const) Callback g_BMagicTempestGustModeHandlers[BMAGIC_TEMPEST_GUST_MODE_COUNT];
/* D_801EFC44 */
extern PORT(const) Callback g_BMagicTempestGustStepHandlers[BMAGIC_TEMPEST_GUST_STEP_COUNT];

/* The four facing angle offsets the wind sway adds to the phase. */
extern s32          g_BMagicTempestFacingAngles[BMAGIC_TEMPEST_FACING_ANGLE_COUNT];
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicTempestEffects[BMAGIC_TEMPEST_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS     g_BMagicTempestEffects
#define BMAGIC_EFFECT_COUNT     64
#define BMAGIC_EFFECT_SLOT_STEP BMagic_TempestGustUpdate
/* D_801EEC04 */
extern MagicModuleStepHandlers g_BMagicOverlayModeHandlers;

void Effect_ArmCounterNextStep(void);
void Effect_CountUpAndStep(void);
void Effect_StepWhileTickUnderTwo(void);
void Effect_TickOnTimerZero(void);
void BMagic_TempestGustDrift(void);
void BMagic_TempestGustLaunch(void);
void BMagic_TempestGustSweep(void);

void BMagic_TempestGustStep(void);

/* func_801EF3C0 */
void BMagic_TempestGustUpdate(void);

void BMagic_TempestStart(void);
void Effect_RequestTargetOnTimerZero(void);
void BMagic_TempestEnd(void);

#endif
