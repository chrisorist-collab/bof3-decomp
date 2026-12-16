#ifndef OVERLAY_BOSS_BOSS032_16_H
#define OVERLAY_BOSS_BOSS032_16_H

/* The boss/boss032/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* D_800C1C2C */
extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C1C38 */
extern u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT];

#endif
