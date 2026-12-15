#ifndef OVERLAY_BOSS_BOSS054_16_H
#define OVERLAY_BOSS_BOSS054_16_H

/* The boss/boss054/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"

extern ModeHandlers10 D_800C1804;

extern StepHandlers3 D_800C182C;
extern u8            D_800C2078[];
extern u16           D_800C2084[];

/* D_801EC2E0 */
extern BattleEffect*       g_BattleActiveEffect;
extern u8                  g_BossEnemyScript[];
extern BossEnemyScriptByte g_BossEnemyActions[];

void Boss_EndBarrageWindup(void);
void Boss_FallDropProjectile(void);
void Boss_HitDropProjectile(void);
void Boss_InitDropProjectile(void);
void Boss_SpawnBarrageDrop(void);
void Boss_StartBarrageAnim(void);
void Boss_WaitBarrageHit(void);
void Boss_WaitBarrageSound(void);

#endif
