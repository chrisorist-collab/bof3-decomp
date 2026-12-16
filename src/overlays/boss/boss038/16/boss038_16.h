#ifndef OVERLAY_BOSS_BOSS038_16_H
#define OVERLAY_BOSS_BOSS038_16_H

/* The boss/boss038/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* D_800C1C10 */
extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C1C1C */
extern u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT];
extern PORT(const) Callback g_BossAmmoniteScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
extern PORT(const) Callback g_BossSample6ModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C1C90 */
extern PORT(const) Callback g_BossSample6ScriptHandlers[BOSS_SCRIPT_MODE_COUNT];

void Boss_DoNothing(void);

#endif
