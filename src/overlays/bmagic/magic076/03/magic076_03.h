#ifndef OVERLAY_BMAGIC_MAGIC076_03_H
#define OVERLAY_BMAGIC_MAGIC076_03_H

/* The bmagic/magic076/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_REVIVE_EFFECT_COUNT      64
#define BMAGIC_REVIVE_PILLAR_STEP_COUNT 4

typedef StepHandlers6 BMagicReviveStepHandlers;

ASSERT_PSX_SIZE(BMagicReviveStepHandlers, 0x18);

extern BMagicReviveStepHandlers g_BMagicReviveModeHandlers;
extern Callback                 g_BMagicRevivePillarStepHandlers[BMAGIC_REVIVE_PILLAR_STEP_COUNT];
/* The number of effects each type spawns. */
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect             g_BMagicReviveEffects[BMAGIC_REVIVE_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicReviveEffects
#define BMAGIC_EFFECT_COUNT 64

/* func_801EF2E8 */
u8   BMagic_ActionIsNotRaiseDead(void);
/* func_801EF8A8 */
void BMagic_ReviveSlotUpdate(void);

void BMagic_ReviveStart(void);
void Effect_BrightenPalette(void);
void Effect_DarkenPalette(void);
void Effect_NextStep(void);
void Effect_PreparePalette(void);
void Effect_CountDownAndStep(void);
void Effect_TickOnTimerZero(void);

void BMagic_ReviveSparkLaunch(void);
void Effect_RingSpreadRise(void);
void Effect_RingSpreadFade(void);

#endif
