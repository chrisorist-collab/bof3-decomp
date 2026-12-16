#ifndef OVERLAY_BOSS_BOSS017_16_H
#define OVERLAY_BOSS_BOSS017_16_H

/* The boss/boss017/16 overlay. */

#include "overlays/boss/boss.h"

#define BOSS017_ENEMY_SCRIPT_COUNT 36

enum {
    BOSS017_ENEMY_ACTION_COUNT = 12
};

extern u16 g_BossEnemyActions[BOSS017_ENEMY_ACTION_COUNT];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss017+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

extern u8 g_BossEnemyScript[BOSS017_ENEMY_SCRIPT_COUNT];

#endif
