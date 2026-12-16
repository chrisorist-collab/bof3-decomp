#ifndef OVERLAY_BOSS_BOSS035_16_H
#define OVERLAY_BOSS_BOSS035_16_H

/* The boss/boss035/16 overlay. */

#include "overlays/boss/boss.h"

/* D_800C1D04 */
extern u8  g_BossGaistScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C1D10 */
extern u8  g_BossTorchScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C1D1C */
extern u16 g_BossGaistSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C1D24 */
extern u16 g_BossTorchSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C1D68 */
extern PORT(const) Callback g_BossTorchModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C1D98 */
extern PORT(const) Callback g_BossTorchScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C1DA4 */
extern PORT(const) Callback g_BossSample9ModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C1DD4 */
extern PORT(const) Callback g_BossSample9ScriptHandlers[BOSS_SCRIPT_MODE_COUNT];

void Boss_DoNothing(void);
void Boss_GaistScriptIdle0(void);
/* func_800C190C */
void Boss_ClearWindowBusy(void);

#endif
