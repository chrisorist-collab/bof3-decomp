#ifndef OVERLAY_BMAGIC_MAGIC057_03_H
#define OVERLAY_BMAGIC_MAGIC057_03_H

/* The bmagic/magic057/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_BONE_DANCE_SHAKE_FRAME_COUNT 3

/* D_801EC2E0 */
extern BattleEffect* volatile g_BattleActiveEffect;

/* The effects the task spawns: header.mode picks the routine s_BMagicBoneDanceEffectModeHandlers runs. */
typedef enum BMagicBoneDanceEffectMode {
    BMAGIC_BONE_DANCE_EFFECT_BONE,
    BMAGIC_BONE_DANCE_EFFECT_SHAKE,
    BMAGIC_BONE_DANCE_EFFECT_GROUND
} BMagicBoneDanceEffectMode;

/* The bones the task spawns, the bounces of each and the shakes of the camera. */
#define BMAGIC_BONE_DANCE_BONE_COUNT   32
#define BMAGIC_BONE_DANCE_BONE_BOUNCES 3
#define BMAGIC_BONE_DANCE_SHAKE_COUNT  3

/* D_801EFADC */
extern u8 g_BMagicBoneDanceShakeFrames[BMAGIC_BONE_DANCE_SHAKE_FRAME_COUNT];

/* The shake phase handlers BMagic_BoneDanceShakeRun runs on byte 0x03. */

void BMagic_BoneDanceInit(void);
void BMagic_BoneDanceTaskUpdate(void);
void BMagic_BoneDanceEnd(void);

#endif
