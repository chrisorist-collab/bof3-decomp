#ifndef OVERLAY_BOSS_BOSS034_16_H
#define OVERLAY_BOSS_BOSS034_16_H

/* The boss/boss034/16 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* This boss's bits of g_Battle.boss_flags, each set once. */
typedef enum Boss034Flags {
    BOSS034_FLAG_FIRST_TURN_INSERTED = 1 << 0,
    BOSS034_FLAG_WERETIGER_GRANTED   = 1 << 1,
} Boss034Flags;

/* D_800C26B8 */
extern u8       g_BossMikbaScripts[];
/* D_800C26C4 */
extern u16      g_BossMikbaSoundIds[];
/* D_800C2714 */
extern Callback g_BossSpinDefeatHandlers[];
/* D_800C273C */
extern Callback g_BossSample3ModeHandlers[];
/* D_800C276C */
extern Callback g_BossSample3ScriptHandlers[];
extern u8       g_BossReiPartySlot;
extern u8       D_80181B14;

void Boss_DoNothing(void);
void Boss_StepScriptAnimation(void);
/* func_800C1A78 */
void Boss_StartSpinEffect(void);
/* func_800C1B40 */
void Boss_StepSpinEffect(void);
void Boss_Sample3ScriptIdle1(void);
void Boss_Sample3ScriptIdle2(void);

void Battle_EnemyRunHPChange(void);

/* battle/03 defines Battle_InsertTurnFirst(s8); passing u8 keeps the caller's unsigned byte load without sign extension. */
void Battle_InsertTurnFirst(u8 battler);
#endif
