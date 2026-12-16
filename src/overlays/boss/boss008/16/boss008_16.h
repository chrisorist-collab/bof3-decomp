#ifndef OVERLAY_BOSS_BOSS008_16_H
#define OVERLAY_BOSS_BOSS008_16_H

/* The boss/boss008/16 overlay. */

#include "overlays/boss/boss.h"

#define BOSS008_RING_POINT_COUNT     64
#define BOSS008_DISSOLVE_COLOR_COUNT 4
#define BOSS008_DISSOLVE_STEP_COUNT  4

/* The scratchpad work area is a PartyMember record in this image. */

/* D_800C264C */
extern u8  g_BossElementalScripts[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C2658 */
extern u16 g_BossElementalSoundIds[BOSS_ENEMY_SOUND_COUNT];
/* D_800C26A8 */
extern PORT(const) Callback g_BossDefeatSubStepHandlers[BOSS_PAIR_STEP_COUNT];
/* D_800C26B0 */
extern PORT(const) Callback g_BossDissolveStepHandlers[BOSS008_DISSOLVE_STEP_COUNT];
/* D_800C26C0 */
extern PORT(const) Callback g_BossTorastScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C26CC */
extern PORT(const) Callback g_BossKassenModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C26FC */
extern PORT(const) Callback g_BossKassenScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C2708 */
extern PORT(const) Callback g_BossGaltelModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C2738 */
extern PORT(const) Callback g_BossGaltelScriptHandlers[BOSS_SCRIPT_MODE_COUNT];
/* D_800C2744 */
extern PORT(const) Callback g_BossDoksenModeHandlers[BATTLE_ENEMY_MODE_COUNT];
/* D_800C2774 */
extern PORT(const) Callback g_BossDoksenScriptHandlers[BOSS_SCRIPT_MODE_COUNT];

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
extern RGBU8 g_BossDissolveColors[BOSS008_DISSOLVE_COLOR_COUNT];

void Boss_DoNothing(void);
void Boss_StepScriptAnimation(void);

void Battle_EnemyRunHPChange(void);

#endif
