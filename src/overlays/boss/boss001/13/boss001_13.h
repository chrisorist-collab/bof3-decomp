#ifndef OVERLAY_BOSS_BOSS001_13_H
#define OVERLAY_BOSS_BOSS001_13_H

/* The boss/boss001/13 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* D_800C217C */
extern u8  g_BossGaryScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C2188 */
extern u8  g_BossGaryCharredScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C2194 */
extern u8  g_BossMoguScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C21A0 */
extern u8  g_BossMoguCharredScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C21AC */
extern u16 g_BossGarySoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C21B4 */
extern u16 g_BossMoguSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C2204 */
extern PORT(const) Callback g_BossGaryCollapseStepHandlers[BOSS_SUB_STEP_COUNT];
/* D_800C2210 */
extern PORT(const) Callback g_BossGaryScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C221C */
extern PORT(const) Callback g_BossMoguModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C224C */
extern PORT(const) Callback g_BossMoguHitStepHandlers[BOSS_HIT_STEP_COUNT];
/* D_800C2264 */
extern PORT(const) Callback g_BossMoguCollapseStepHandlers[BOSS_SUB_STEP_COUNT];
/* D_800C2270 */
extern PORT(const) Callback g_BossMoguScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* Battle RAM cell cleared by the mode start; the block around it belongs to include/battle/records.h, which does not name this halfword yet. */
/* D_801EB630 */

/* The three battle hooks the image installs; the addresses are in config/symbols/emi+boss+boss001+13.toml. */

/* The enemy-work mode dispatch each installer publishes at script_handler. */

void Battle_EnemyRunHPChange(void);

#endif
