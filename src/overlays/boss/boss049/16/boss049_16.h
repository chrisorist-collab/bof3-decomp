#ifndef OVERLAY_BOSS_BOSS049_16_H
#define OVERLAY_BOSS_BOSS049_16_H

/* The boss/boss049/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C1B28 */
extern u16 g_BossEnemySoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C1B6C */
extern PORT(const) Callback g_BossManmoModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C1B9C */
extern PORT(const) Callback g_BossManmoScriptHandlers[BOSS_SCRIPT_MODE_COUNT];

void Boss_DoNothing(void);
void Boss_Sample7ScriptIdle1(void);
void Boss_Sample7ScriptIdle2(void);
void Boss_ManmoScriptIdle0(void);
void Boss_ManmoScriptIdle1(void);
void Boss_ManmoScriptIdle2(void);

#endif
