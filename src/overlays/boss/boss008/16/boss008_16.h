#ifndef OVERLAY_BOSS_BOSS008_16_H
#define OVERLAY_BOSS_BOSS008_16_H

/* The boss/boss008/16 overlay. */

#include "overlays/boss/boss.h"

/* The scratchpad work area is a PartyMember record in this image. */

/* D_800C264C */
extern u8       g_BossElementalScripts[];
/* D_800C2658 */
extern u16      g_BossElementalSoundIds[];
/* D_800C26A8 */
extern Callback g_BossDefeatSubStepHandlers[];
/* D_800C26B0 */
extern Callback g_BossDissolveStepHandlers[];
/* D_800C26C0 */
extern Callback g_BossTorastScriptHandlers[];
/* D_800C26CC */
extern Callback g_BossKassenModeHandlers[];
/* D_800C26FC */
extern Callback g_BossKassenScriptHandlers[];
/* D_800C2708 */
extern Callback g_BossGaltelModeHandlers[];
/* D_800C2738 */
extern Callback g_BossGaltelScriptHandlers[];
/* D_800C2744 */
extern Callback g_BossDoksenModeHandlers[];
/* D_800C2774 */
extern Callback g_BossDoksenScriptHandlers[];

/* The enemy-work mode dispatch each installer publishes at script_handler. */
/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss008+16.toml. */
/* D_801EB630 */

/* The end-of-battle setup of one enemy slot. */
#define BOSS008_END_BATTLE_BEGIN(slot)                   \
    Battle_ShowActorEntry(slot);                         \
    SELF_SET((PartyMember*)Battle_FindActorEntry(slot)); \
    Area_SceneSelectRecord(0x83)

#define BOSS008_END_BATTLE_END()                                          \
    Script_Select(0);                                                     \
    SELF(PartyMember)->script_pc   = g_BattleEnemyBattlers[0].script_pc;  \
    SELF(PartyMember)->frame_cells = g_BattleEnemyBattlers[0].frame_cells

/* One enemy type's colour, from type 8 up. */
/* D_800C2640 */
extern RGBU8 g_BossDissolveColors[];

void Boss_DoNothing(void);
void Boss_StepScriptAnimation(void);

void Battle_EnemyRunHPChange(void);

#endif
