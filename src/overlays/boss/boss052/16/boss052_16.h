#ifndef OVERLAY_BOSS_BOSS052_16_H
#define OVERLAY_BOSS_BOSS052_16_H

/* The boss/boss052/16 overlay. */

#include "overlays/boss/boss.h"

extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
extern u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT];
/* D_800C1FA4 */
extern PORT(const) Callback g_BossCastOverlayModeHandlers[BOSS_SINGLE_STEP_COUNT];

void Boss_InitCastOverlay(void);
void Boss_ResetEffect(void);
void Boss_StepCastOverlay(void);

#endif
