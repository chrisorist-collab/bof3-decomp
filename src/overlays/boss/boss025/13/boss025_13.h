#ifndef OVERLAY_BOSS_BOSS025_13_H
#define OVERLAY_BOSS_BOSS025_13_H

/* The boss/boss025/13 overlay. */

#include "overlays/boss/boss.h"

#define BOSS025_TURNS_LEFT_TEXT_BYTES  12
#define BOSS025_TURN_COUNTER_FMT_BYTES 4
#include "platform/platform.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern const u8 g_BossBeydTurnCounterFormat[BOSS025_TURN_COUNTER_FMT_BYTES];
extern u8       g_BossBeydEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C3180 */
extern u8       g_BossZigScripts[BOSS_ENEMY_SCRIPT_COUNT];
extern u16      g_BossBeydEnemyActions[BOSS_ENEMY_ACTION_COUNT];
/* D_800C3194 */
extern u16      g_BossZigSoundIds[BOSS_ENEMY_SOUND_COUNT];
extern PORT(const) Callback g_BossBeydEnemyScriptModeHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C31F0 */
extern PORT(const) Callback g_BossBeydDuelModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C3220 */
extern PORT(const) Callback g_BossBeydDuelHitStepHandlers[BOSS_HIT_STEP_COUNT];
/* D_800C3238 */
extern PORT(const) Callback g_BossBeydDuelScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C3244 */
extern PORT(const) Callback g_BossZigModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C3274 */
extern PORT(const) Callback g_BossZigStrikeStepHandlers[BOSS_PAIR_STEP_COUNT];
extern PORT(const) Callback g_BossZigHitStepHandlers[BOSS_HIT_STEP_COUNT];
/* D_800C3294 */
extern PORT(const) Callback g_BossZigScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C32A0 */
extern PORT(const) Callback g_BossTurnCounterModeHandlers[BOSS_PAIR_STEP_COUNT];
/* D_800C32A8 */
extern u8 g_BossTurnsLeftText[BOSS025_TURNS_LEFT_TEXT_BYTES];
extern u8 g_BossSavedTrainingHP;
extern u8 g_BossSavedTrainingAP;
/* The word at g_Battle.scroll_dir: its bytes are the scroll direction, g_Battle.boss_flags, D_801462EE and g_Battle.selection_latch. Boss_ZigPickEnemyScript tests the boss flag bits 3 and 5 together through it. */
FAKE_ALIAS_DECL(u16 D_801462E8);
FAKE_ALIAS_DECL(u32 D_801462EC);
FAKE_ALIAS_DECL(volatile u8 D_80146322);
FAKE_ALIAS_DECL(u32 D_801463D0);

void Boss_DoNothing(void);

void Battle_EnemyRunHPChange(void);

#endif
