#ifndef OVERLAY_BMAGIC_MAGIC226_03_H
#define OVERLAY_BMAGIC_MAGIC226_03_H

/* The bmagic/magic226/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_METEOR_STRIKE_FRAGMENT_TINT_COUNT 4
#define BMAGIC_METEOR_STRIKE_STEP_COUNT          5
#define BMAGIC_METEOR_WAVE_TIMER_COUNT           4

/* The scratch angle cell the meteor arc sets and reads. */

/* D_801F0C44 */
extern PORT(const) Callback g_BMagicMeteorStrikeStepHandlers[BMAGIC_METEOR_STRIKE_STEP_COUNT];

/* The per-row bytes the meteor copies into each effect slot it spawns. */
/* D_801F0C58 */
extern u8 g_BMagicMeteorStrikeFragmentTints[BMAGIC_METEOR_STRIKE_FRAGMENT_TINT_COUNT];
extern u8 g_BMagicMeteorWaveTimers[BMAGIC_METEOR_WAVE_TIMER_COUNT];

/* The four rise speeds (z velocity) the meteor's arc picks by param.timer & 3. */

/* The effects the slot table holds: header.mode picks the handler of s_BMagicMeteorStrikeSlotModeHandlers. */
typedef enum BMagicMeteorStrikeSlotMode {
    BMAGIC_METEOR_STRIKE_SLOT_FRAGMENT = 0,
    BMAGIC_METEOR_STRIKE_SLOT_RING     = 1
} BMagicMeteorStrikeSlotMode;

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicMeteorEffects[BATTLE_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS     g_BMagicMeteorEffects
#define BMAGIC_EFFECT_COUNT     BATTLE_EFFECT_COUNT
#define BMAGIC_EFFECT_SLOT_STEP BMagic_MeteorStrikeSlotUpdate
/* D_801EEC04 */
extern MagicModuleStepHandlers g_BMagicOverlayModeHandlers;

void BMagic_MeteorStrikeEnd(void);
void BMagic_MeteorStrikeFall(void);
void BMagic_MeteorStrikeStart(void);
void Effect_StartTint(void);
void Effect_SwingCameraAngle(void);

void BMagic_MeteorStrikeUpdate(void);

/* func_801EFD84 */
void BMagic_MeteorStrikeSlotUpdate(void);

void BMagic_MeteorStrikeInit(void);
void Effect_RequestTargetOnTimerZero(void);

#endif
