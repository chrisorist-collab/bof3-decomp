#ifndef OVERLAY_BOSS_BOSS025_13_H
#define OVERLAY_BOSS_BOSS025_13_H

/* The boss/boss025/13 overlay. */

#include "overlays/boss/boss.h"
#include "platform/platform.h"

/* The scratchpad work area is a PartyMember record in this image. */

extern const u8 g_BossBeydTurnCounterFormat[];
extern u8       g_BossBeydEnemyScript[];
/* D_800C3180 */
extern u8       g_BossZigScripts[];
extern u16      g_BossBeydEnemyActions[];
/* D_800C3194 */
extern u16      g_BossZigSoundIds[];
extern Callback g_BossBeydEnemyScriptModeHandlers[];
/* D_800C31F0 */
extern Callback g_BossBeydDuelModeHandlers[];
/* D_800C3220 */
extern Callback g_BossBeydDuelHitStepHandlers[];
/* D_800C3238 */
extern Callback g_BossBeydDuelScriptHandlers[];
/* D_800C3244 */
extern Callback g_BossZigModeHandlers[];
/* D_800C3274 */
extern Callback g_BossZigStrikeStepHandlers[];
extern Callback g_BossZigHitStepHandlers[];
/* D_800C3294 */
extern Callback g_BossZigScriptHandlers[];
/* D_800C32A0 */
extern Callback g_BossTurnCounterModeHandlers[];
/* D_800C32A8 */
extern u8       g_BossTurnsLeftText[];
extern u8       D_800C32B4;
extern u8       D_800C32B8;
/* The word at g_Battle.scroll_dir: its bytes are the scroll direction, g_Battle.boss_flags, D_801462EE and g_Battle.selection_latch. Boss_ZigPickEnemyScript tests the boss flag bits 3 and 5 together through it. */
FAKE_ALIAS_DECL(u16 D_801462E8);
FAKE_ALIAS_DECL(u32 D_801462EC);
FAKE_ALIAS_DECL(volatile u8 D_80146322);
FAKE_ALIAS_DECL(u32 D_801463D0);

extern u16 D_801EB6C4;
extern u8  D_801EB724;
extern u8  D_801EB725;
extern u32 D_801EB730;
extern u8  D_801FE4E4;
extern u8  D_801FE4EC[];

void Boss_DoNothing(void);

void Battle_EnemyRunHPChange(void);

#endif
