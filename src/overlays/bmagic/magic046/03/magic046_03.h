#ifndef OVERLAY_BMAGIC_MAGIC046_03_H
#define OVERLAY_BMAGIC_MAGIC046_03_H

/* The bmagic/magic046/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_FIREBREATH_EFFECT_COUNT 48

/* D_801EEC10 */
extern const BMagicBreathStepHandlers g_BMagicEffectStepHandlers;

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicFirebreathEffects[BMAGIC_FIREBREATH_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicFirebreathEffects
#define BMAGIC_EFFECT_COUNT BATTLE_EFFECT_COUNT

void BMagic_FirebreathPlace(void);
void BMagic_FirebreathSpawnMotes(void);
void Effect_TickOnZeroTick(void);
void BMagic_FirebreathEnemyStart(void);
void Effect_AddActor(void);
void Effect_End(void);

#endif
