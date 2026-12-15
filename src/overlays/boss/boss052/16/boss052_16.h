#ifndef OVERLAY_BOSS_BOSS052_16_H
#define OVERLAY_BOSS_BOSS052_16_H

/* The boss/boss052/16 overlay. */

#include "overlays/boss/boss.h"

extern u8       g_BossEnemyScript[];
extern u16      g_BossEnemyActions[];
/* D_800C1FA4 */
extern Callback g_BossCastOverlayModeHandlers[];

void Boss_InitCastOverlay(void);
void Boss_ResetEffect(void);
void Boss_StepCastOverlay(void);

#endif
