#ifndef OVERLAY_BOSS_BOSS028_16_H
#define OVERLAY_BOSS_BOSS028_16_H

/* The boss/boss028/16 overlay. */

#define BOSS_STEP_COUNT BOSS_SUB_STEP_COUNT
#include "overlays/boss/boss.h"

#define BOSS028_DROP_STEP_COUNT 4

/* The scratchpad work area is the party member the boss moves; each use reloads the cell. */

/* D_800C2140 */
extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C214C */
extern u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT];
/* D_800C2190 */
extern PORT(const) Callback g_BossDropHitStepHandlers[BOSS_PAIR_STEP_COUNT];
/* D_800C21A4 */
extern PORT(const) Callback g_BossDropEffectModeHandlers[BOSS_PAIR_STEP_COUNT];
/* D_800C21AC */
extern PORT(const) Callback g_BossDropStepHandlers[BOSS028_DROP_STEP_COUNT];
/* D_800C21BC */
extern PORT(const) Callback g_BossShadowStepHandlers[BOSS_SUB_STEP_COUNT];

#endif
