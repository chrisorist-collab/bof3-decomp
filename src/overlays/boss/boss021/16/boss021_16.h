#ifndef OVERLAY_BOSS_BOSS021_16_H
#define OVERLAY_BOSS_BOSS021_16_H

/* The boss/boss021/16 overlay. */

#include "overlays/boss/boss.h"

/* g_BossEmitaiEnemyScript */
extern u8  g_BossEmitaiEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C1CBC */
extern u8  g_BossGolemScripts[BOSS_ENEMY_SCRIPT_COUNT];
extern u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT];
/* D_800C1CD0 */
extern u16 g_BossGolemSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C1D2C */
extern PORT(const) Callback g_BossGolemModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C1D5C */
extern PORT(const) Callback g_BossGolemScriptHandlers[BOSS_SCRIPT_MODE_COUNT];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss021+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

void Boss_DoNothing(void);

void Battle_EnemyRunHPChange(void);

#endif
