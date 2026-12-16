#ifndef OVERLAY_BOSS_BOSS033_16_H
#define OVERLAY_BOSS_BOSS033_16_H

/* The boss/boss033/16 overlay. */

#define BOSS_STEP_COUNT BOSS_SUB_STEP_COUNT
#include "overlays/boss/boss.h"

#define BOSS033_ENEMY_ACTION_COUNT 6
#define BOSS033_DIVE_STEP_COUNT    7
#include "overlays/battle/battle.h"

/* D_800C2798 */
extern PORT(const) Callback g_BossRetreatStepHandlers[BOSS_PAIR_STEP_COUNT];
/* D_800C27AC */
extern PORT(const) Callback g_BossDiveEffectModeHandlers[BOSS_PAIR_STEP_COUNT];
/* D_800C27B4 */
extern PORT(const) Callback g_BossDiveStepHandlers[BOSS033_DIVE_STEP_COUNT];
/* D_800C27D0 */
extern PORT(const) Callback g_BossAfterimageStepHandlers[BOSS_PAIR_STEP_COUNT];
extern u16                 g_BossEnemyActions[BOSS033_ENEMY_ACTION_COUNT];
extern BossEnemyScriptByte g_BossEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];

/* The battle target calls the battle image defines. */

s32 Battle_FindActorByEntry(s32 entry_id);

#endif
