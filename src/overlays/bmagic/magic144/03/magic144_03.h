#ifndef OVERLAY_BMAGIC_MAGIC144_03_H
#define OVERLAY_BMAGIC_MAGIC144_03_H

/* The bmagic/magic144/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_WALL_OF_FIRE_EFFECT_COUNT      48
#define BMAGIC_WALL_OF_FIRE_TARGET_STEP_COUNT 4

/* The pixels BMagic_WallOfFireGlowUpdate moves a glow each frame: toward the side param.timer picks, and up. */
#define BMAGIC_WALL_OF_FIRE_GLOW_DRIFT_X      16
#define BMAGIC_WALL_OF_FIRE_GLOW_RISE_Y       12

/* The effect the task starts: header.mode picks the routine g_BMagicEffectModeHandlers runs. */
typedef enum BMagicWallOfFireEffectMode {
    BMAGIC_WALL_OF_FIRE_EFFECT_TARGET = 0
} BMagicWallOfFireEffectMode;

/* The effects of the record table: header.mode picks the handler of s_BMagicWallOfFireSlotModeHandlers. */
typedef enum BMagicWallOfFireSlotMode {
    BMAGIC_WALL_OF_FIRE_SLOT_FLAME = 0,
    BMAGIC_WALL_OF_FIRE_SLOT_GLOW  = 1
} BMagicWallOfFireSlotMode;

/* D_801F04D4 */
extern PORT(const) Callback g_BMagicWallOfFireTargetStepHandlers[BMAGIC_WALL_OF_FIRE_TARGET_STEP_COUNT];

/* D_801F04FC */
/* The effect slot table BMagic_AllocEffect scans, and its row count. */
/* D_801F050C */
extern BattleEffect g_BMagicWallOfFireEffects[BMAGIC_WALL_OF_FIRE_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS g_BMagicWallOfFireEffects
#define BMAGIC_EFFECT_COUNT BATTLE_EFFECT_COUNT
/* func_801EF294 */
void BMagic_WallOfFireDrawShadow(void);
/* func_801EF510 */
void BMagic_WallOfFireSlotUpdate(void);

void BMagic_WallOfFireTargetEnd(void);
void BMagic_WallOfFireTargetHit(void);
void BMagic_WallOfFireTargetSpawn(void);
void Effect_StepOnOwnTickFlag(void);
void Effect_CountDownByTwoEndAtOne(void);
void Effect_FlameColumnRise(void);
void Effect_StartAtTarget(void);
void Effect_AppearAtTarget(void);
void Effect_StepOnTickFlag(void);
void Effect_TickCounter(void);

void BMagic_WallOfFireTargetUpdate(void);

#endif
