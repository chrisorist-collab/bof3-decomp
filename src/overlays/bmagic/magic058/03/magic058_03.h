#ifndef OVERLAY_BMAGIC_MAGIC058_03_H
#define OVERLAY_BMAGIC_MAGIC058_03_H

/* The bmagic/magic058/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_SANCTUARY_EFFECT_COUNT   36
#define BMAGIC_SANCTUARY_HIT_FLAG_COUNT 12

extern u8 D_801EC2E4;
/* The scratchpad base read as a halfword: the radius the range test uses. */

typedef StepHandlers3 BMagicSanctuaryStepHandlers;

ASSERT_PSX_SIZE(BMagicSanctuaryStepHandlers, 0x0C);

/* D_801EEC04 */
extern BMagicSanctuaryStepHandlers       g_BMagicSanctuaryStepHandlers;
/* D_801EEC10 */
extern const BMagicSanctuaryStepHandlers g_BMagicSanctuaryWaveStepHandlers;
/* D_801EEC1C */
extern const BMagicSanctuaryStepHandlers g_BMagicSanctuaryRippleStepHandlers;
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect                      g_BMagicSanctuaryEffects[BMAGIC_SANCTUARY_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicSanctuaryEffects
#define BMAGIC_EFFECT_COUNT 36

/* One claim byte per battler slot: set to -1 once the slot has drawn its effects. */
/* D_801F0FD4 */
extern s8 g_BMagicSanctuaryHitFlags[BMAGIC_SANCTUARY_HIT_FLAG_COUNT];

void BMagic_SanctuaryStart(void);
void BMagic_SanctuaryMessage(void);
void BMagic_SanctuaryEnd(void);
void BMagic_SanctuaryRingStart(void);
void BMagic_SanctuaryWaveExpand(void);
void Effect_TickDownAndClear(void);
void BMagic_SanctuaryMoteWait(void);
void BMagic_SanctuaryMoteSlow(void);
void BMagic_SanctuaryRippleFade(void);

#endif
