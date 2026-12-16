#ifndef OVERLAY_BOSS_BOSS036_16_H
#define OVERLAY_BOSS_BOSS036_16_H

/* The boss/boss036/16 overlay. */

#define BOSS_STEP_COUNT BOSS_PAIR_STEP_COUNT
#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* D_800C2020 */
extern u8  g_BossLungeScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C202C */
extern u16 g_BossLungeSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C206C */
extern PORT(const) Callback g_BossLungeRetreatStepHandlers[BOSS_PAIR_STEP_COUNT];
/* D_800C2080 */
extern PORT(const) Callback g_BossSample5ModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C20B0 */
extern PORT(const) Callback g_BossSample5ScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C20BC */
extern PORT(const) Callback g_BossCastOverlayModeHandlers[BOSS_SINGLE_STEP_COUNT];

u8 Battle_IsEnemyBlocked(void);

void Boss_DoNothing(void);
/* func_800C18FC */
void Boss_StartLungeAttack(void);
/* func_800C1B6C */
void Boss_SpawnCastOverlay(void);

void Boss_InitCastOverlay(void);
void Boss_ResetEffect(void);
void Boss_StepCastOverlay(void);

#endif
