#ifndef OVERLAY_BOSS_BOSS022_13_H
#define OVERLAY_BOSS_BOSS022_13_H

/* The boss/boss022/13 overlay. */

#include "overlays/boss/boss.h"

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss022+13.toml. */

/* D_800C1B18 */
extern u8  g_BossGarrEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C1B24 */
extern u16 g_BossGarrEnemyActions[BOSS_ENEMY_ACTION_COUNT];
/* FAKE: g_Game.battle_order as a global of its own; the stores match only through a separate symbol. */
FAKE_ALIAS_DECL(u8 g_BattlePartyOrder);

#endif
