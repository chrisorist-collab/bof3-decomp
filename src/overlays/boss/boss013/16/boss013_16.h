#ifndef OVERLAY_BOSS_BOSS013_16_H
#define OVERLAY_BOSS_BOSS013_16_H

/* The boss/boss013/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* D_800C25D8 */
extern u8  g_BossBalioScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C25E4 */
extern u8  g_BossSunderScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C25F0 */
extern u8  g_BossNinaCaptiveScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C25FC */
extern u8  g_BossNinaRevealedScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C2608 */
extern u16 g_BossBalioSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C2610 */
extern u16 g_BossSunderSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C2618 */
extern u16 g_BossNinaSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C2650 */
extern PORT(const) Callback g_BossBalioScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C265C */
extern PORT(const) Callback g_BossSunderModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C268C */
extern PORT(const) Callback g_BossSunderScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C2698 */
extern PORT(const) Callback g_BossNinaModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C26C8 */
extern PORT(const) Callback g_BossNinaFleeStepHandlers[BOSS_SUB_STEP_COUNT];
/* D_800C26D4 */
extern PORT(const) Callback g_BossNinaScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C26E0 */
extern u8 g_BossNinaEscapeTurns;
FAKE_ALIAS_DECL(u8 g_BattleTurnCursor);
/* The selection-type byte: battle/records.h names the cell as g_Battle.active_battler but declares only the 6375 byte. */
extern u8 D_80181B11;

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss013+16.toml. */

/* func_800C18FC */
void Boss_RunBalioScript(s32 mode);

void Boss_DoNothing(void);
/* func_800C1A04 */
void Boss_KeepBalioAlive(void);

void Battle_EnemyEndEscape(void);

#endif
