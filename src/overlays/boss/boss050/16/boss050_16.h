#ifndef OVERLAY_BOSS_BOSS050_16_H
#define OVERLAY_BOSS_BOSS050_16_H

/* The boss/boss050/16 overlay. */

#include "overlays/boss/boss.h"

#define BOSS050_ENEMY_ACTION_COUNT 6

extern PORT(const) Callback g_BossAttackEffectStepHandlers[BOSS_SUB_STEP_COUNT];

/* D_801EC2E0 */
extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
extern u16 g_BossEnemyActions[BOSS050_ENEMY_ACTION_COUNT];

void Boss_StartAttackEffect(void);
void Boss_StepAttackEffect(void);
void Effect_PlayOnce(void);

#endif
