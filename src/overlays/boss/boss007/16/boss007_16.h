#ifndef OVERLAY_BOSS_BOSS007_16_H
#define OVERLAY_BOSS_BOSS007_16_H

/* The boss/boss007/16 overlay. */

#include "overlays/boss/boss.h"

extern u8  g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C1D84 */
extern u8  g_BossOperatorScripts[BOSS_ENEMY_SCRIPT_COUNT];
extern u16 g_BossEnemyActions[BOSS_ENEMY_ACTION_COUNT];
/* D_800C1D98 */
extern u16 g_BossOperatorSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C1DDC */
extern PORT(const) Callback g_BossOperatorModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C1E0C */
extern PORT(const) Callback g_BossOperatorScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* The text buffer SYS_CopyString fills with an ability name. */
/* The battle cell base is declared by src/overlays/battle/battle.h; this overlay only clears the halfword at +0x4. */

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss007+16.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

void Boss_DoNothing(void);
void Boss_WorkerScriptIdle1(void);
void Boss_OperatorScriptIdle0(void);
void Boss_OperatorScriptIdle2(void);

#endif
