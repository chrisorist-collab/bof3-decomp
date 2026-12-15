#ifndef OVERLAY_BOSS_BOSS023_16_H
#define OVERLAY_BOSS_BOSS023_16_H

/* The boss/boss023/16 overlay. */

#include "overlays/boss/boss.h"

extern u8  g_BossDefaultEnemyScripts[BOSS_ENEMY_SCRIPT_COUNT];
extern u8  g_BossType3EnemyScripts[BOSS_ENEMY_SCRIPT_COUNT];
extern u16 g_BossType3SoundIds[BOSS_ENEMY_ACTION_COUNT];
extern u16 g_BossType4SoundIds[BOSS_ENEMY_ACTION_COUNT];
extern u16 g_BossDefaultSoundIds[BOSS_ENEMY_ACTION_COUNT];

/* The mode handler sets the image installs into the battle hooks; the addresses are in config/symbols/emi+boss+boss023+16.toml. */

#endif
