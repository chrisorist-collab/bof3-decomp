#ifndef OVERLAY_BOSS_BOSS054_16_H
#define OVERLAY_BOSS_BOSS054_16_H

/* The boss/boss054/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"

#define BOSS054_ENEMY_ACTION_COUNT 6

extern ModeHandlers10 g_BossBarrageModeHandlers;

extern StepHandlers3 g_BossDropProjectileStepHandlers;

/* D_801EC2E0 */
extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
extern u16 g_BossEnemyActions[BOSS054_ENEMY_ACTION_COUNT];

void Boss_EndBarrageWindup(void);
void Boss_FallDropProjectile(void);
void Boss_HitDropProjectile(void);
void Boss_InitDropProjectile(void);
void Boss_SpawnBarrageDrop(void);
void Boss_StartBarrageAnim(void);
void Boss_WaitBarrageHit(void);
void Boss_WaitBarrageSound(void);

#endif
