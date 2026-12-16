#ifndef OVERLAY_BOSS_BOSS014_16_H
#define OVERLAY_BOSS_BOSS014_16_H

/* The boss/boss014/16 overlay. */

#include "overlays/boss/boss.h"

#define BOSS014_ENEMY_ACTION_COUNT 8

/* D_800C1B28 */
extern u8  g_BossEnemyScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C1B34 */
extern u16 g_BossEnemyActions[BOSS014_ENEMY_ACTION_COUNT];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss014+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

/* D_800C1B80 */
extern PORT(const) Callback g_BossSample8ModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C1BB0 */
extern PORT(const) Callback g_BossSample8ScriptHandlers[BOSS_SCRIPT_MODE_COUNT];

void Boss_DoNothing(void);

#endif
