#ifndef OVERLAY_BOSS_BOSS051_16_H
#define OVERLAY_BOSS_BOSS051_16_H

/* The boss/boss051/16 overlay. */

#define BOSS_STEP_COUNT BOSS_PAIR_STEP_COUNT
#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

enum {
    BOSS051_STRIKE_EFFECT_STEP_COUNT = 4
};

extern PORT(const) Callback g_BossStrikeEffectStepHandlers[BOSS051_STRIKE_EFFECT_STEP_COUNT];
/* D_800C1DB0 */
extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C1DBC */
extern u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT];

void Boss_EndStrikeEffect(void);
void Boss_InitStrikeEffect(void);
void Boss_StepStrikeEffect(void);

#endif
