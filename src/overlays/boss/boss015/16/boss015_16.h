#ifndef OVERLAY_BOSS_BOSS015_16_H
#define OVERLAY_BOSS_BOSS015_16_H

/* The boss/boss015/16 overlay. */

#include "overlays/boss/boss.h"

extern u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT];
extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss015+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

#endif
