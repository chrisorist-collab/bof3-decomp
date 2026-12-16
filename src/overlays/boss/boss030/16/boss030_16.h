#ifndef OVERLAY_BOSS_BOSS030_16_H
#define OVERLAY_BOSS_BOSS030_16_H

/* The boss/boss030/16 overlay. */

#include "overlays/boss/boss.h"

extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C1AC0 */
extern u8  g_BossScyllaCharybdisScripts[BOSS_ENEMY_SCRIPT_COUNT];
extern u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT];
/* D_800C1AD4 */
extern u16 g_BossScyllaCharybdisSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C1B18 */
extern PORT(const) Callback g_BossScyllaCharybdisModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C1B48 */
extern PORT(const) Callback g_BossScyllaCharybdisScriptHandlers[BOSS_SCRIPT_MODE_COUNT];

void Boss_DoNothing(void);
void Boss_GisshanScriptIdle1(void);
void Boss_GisshanScriptIdle2(void);

#endif
