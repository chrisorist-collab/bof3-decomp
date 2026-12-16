#ifndef OVERLAY_BOSS_BOSS002_16_H
#define OVERLAY_BOSS_BOSS002_16_H

/* The boss/boss002/16 overlay. */

#define BOSS_STEP_COUNT BOSS_PAIR_STEP_COUNT
#include "overlays/boss/boss.h"

#define BOSS002_NUE_SCRIPT_COUNT 16

/* D_800C1F9C */
extern u8  g_BossNueScripts[BOSS002_NUE_SCRIPT_COUNT];
/* D_800C1FAC */
extern u16 g_BossNueSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C1FB4 */
extern u16 g_BossSample1SoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C2000 */
extern PORT(const) Callback g_BossNueCaveModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C2030 */
extern PORT(const) Callback g_BossNueCaveHitStepHandlers[BOSS_HIT_STEP_COUNT];
/* D_800C2048 */
extern PORT(const) Callback g_BossNueCaveScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C2054 */
extern PORT(const) Callback g_BossSample1ModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C2084 */
extern PORT(const) Callback g_BossSample1ScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_801EB630 */

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss002+16.toml. */

/* func_800AC7D0 */
s32 Battle_FindActorByEntry(s32 entry_id);

void Boss_DoNothing(void);

void Battle_EnemyRunHPChange(void);

#endif
