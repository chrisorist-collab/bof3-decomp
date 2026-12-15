#ifndef OVERLAY_BOSS_BOSS042_16_H
#define OVERLAY_BOSS_BOSS042_16_H

/* The boss/boss042/16 overlay. */

#include "overlays/boss/boss.h"

extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
extern u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT];

void Boss_DoNothing(void);
void Boss_DoNothing_800C18EC(void);
void Boss_DoNothing_800C18F4(void);

#endif
