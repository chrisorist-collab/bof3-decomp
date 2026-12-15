#ifndef OVERLAY_BOSS_BOSS051_16_H
#define OVERLAY_BOSS_BOSS051_16_H

/* The boss/boss051/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

enum {
    BOSS051_STRIKE_EFFECT_STEP_COUNT = 4
};

extern Callback g_BossStrikeEffectStepHandlers[BOSS051_STRIKE_EFFECT_STEP_COUNT];
/* D_800C1DB0 */
extern u8       g_BossEnemyScript[];
/* D_800C1DBC */
extern u16      g_BossEnemyActions[];

void Boss_EndStrikeEffect(void);
void Boss_InitStrikeEffect(void);
void Boss_StepStrikeEffect(void);

#endif
