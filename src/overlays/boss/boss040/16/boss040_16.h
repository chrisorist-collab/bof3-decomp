#ifndef OVERLAY_BOSS_BOSS040_16_H
#define OVERLAY_BOSS_BOSS040_16_H

/* The boss/boss040/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C1B28 */
extern u16 g_BossEnemySoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C1B6C */
extern PORT(const) Callback g_BossHugeSlugModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C1B9C */
extern PORT(const) Callback g_BossHugeSlugScriptHandlers[BOSS_SCRIPT_MODE_COUNT];

void Boss_DoNothing(void);
void Boss_Sample2ScriptIdle1(void);
void Boss_Sample2ScriptIdle2(void);
void Boss_HugeSlugScriptIdle0(void);
void Boss_HugeSlugScriptIdle2(void);

#endif
