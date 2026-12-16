#ifndef OVERLAY_BOSS_BOSS012_16_H
#define OVERLAY_BOSS_BOSS012_16_H

/* The boss/boss012/16 overlay. */

#include "overlays/boss/boss.h"

#define BOSS012_AMALGAM_ACTION_COUNT 34
#define BOSS012_PALETTE_ANIM_COUNT   4
#define BOSS012_DEATH_STEP_COUNT     4

/* D_800C1E14 */
extern u8       g_BossAmalgamEnemyScript[BOSS_ENEMY_SCRIPT_COUNT];
/* D_800C1E20 */
extern u16      g_BossAmalgamEnemyActions[BOSS012_AMALGAM_ACTION_COUNT];
/* D_800C1E64 */
extern u8*      g_BossAmalgamPaletteAnimation[BOSS012_PALETTE_ANIM_COUNT];
/* D_800C1EBC */
extern Callback g_BossAmalgamDeathStepHandlers[BOSS012_DEATH_STEP_COUNT];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss012+16.toml. */

#endif
