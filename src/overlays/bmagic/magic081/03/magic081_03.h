#ifndef OVERLAY_BMAGIC_MAGIC081_03_H
#define OVERLAY_BMAGIC_MAGIC081_03_H

/* The bmagic/magic081/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_ROTTEN_BREATH_EFFECT_COUNT 48

/* D_801EC2E0 */
extern BattleEffect* g_BattleActiveEffect;

/* D_801EEC20 */
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicRottenBreathEffects[BMAGIC_ROTTEN_BREATH_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicRottenBreathEffects
#define BMAGIC_EFFECT_COUNT BATTLE_EFFECT_COUNT

/* Retail orders the target load after the palette store; the plain member form lets the compiler move it up, so the address goes through its own type. */
static inline PartyMember* Effect_GetTarget(BattleEffect* effect) {
    return *(PartyMember**)&effect->target.party;
}

void Effect_TickOnZeroTick(void);

#endif
