#ifndef OVERLAY_BMAGIC_MAGIC124_03_H
#define OVERLAY_BMAGIC_MAGIC124_03_H

/* The bmagic/magic124/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 6

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_THUNDER_BREATH_EFFECT_COUNT 64

/* D_801F08F4 */
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicThunderBreathEffects[BMAGIC_THUNDER_BREATH_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicThunderBreathEffects
#define BMAGIC_EFFECT_COUNT 64
/* func_800B0118 */
void Battle_SetDragonBreathOffset(void);

void Effect_RequestTargetOnTimerZero(void);

#endif
