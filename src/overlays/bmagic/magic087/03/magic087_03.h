#ifndef OVERLAY_BMAGIC_MAGIC087_03_H
#define OVERLAY_BMAGIC_MAGIC087_03_H

/* The bmagic/magic087/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_SILENCE_EFFECT_COUNT       80
#define BMAGIC_SILENCE_RADIUS_SCALE_COUNT 4

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BattleEffect g_BMagicSilenceEffects[BMAGIC_SILENCE_EFFECT_COUNT];
#define BMAGIC_EFFECT_SLOTS         g_BMagicSilenceEffects
#define BMAGIC_EFFECT_COUNT         80
#define BMAGIC_EFFECT_SETUP_HANDLER BMagic_SilenceStart
#define BMAGIC_EFFECT_START_HANDLER Effect_MarkDamagedOnZeroTick
#define BMAGIC_EFFECT_SLOT_STEP     BMagic_SilenceSlotUpdate
/* The shade step of the square's outline for each value of the frame counter (unk_04). */

extern u8 g_BMagicSilenceRadiusScales[BMAGIC_SILENCE_RADIUS_SCALE_COUNT];

void BMagic_SilenceChildPhase(void);
void BMagic_SilenceChildSpawn(void);
void BMagic_SilenceChildWait(void);
void BMagic_SilenceChildRing(void);
void BMagic_SilenceChildGrow(void);
void BMagic_SilenceChildEnd(void);
void BMagic_SilenceOrbitUpdate(void);
void BMagic_SilenceTriangleRun(void);

void BMagic_SilenceSlotUpdate(void);
void BMagic_SilenceStart(void);

#define BMAGIC_SILENCE_CHILD_STEP_COUNT 5
/* D_801F050C */
extern Callback g_BMagicSilenceChildStepHandlers[BMAGIC_SILENCE_CHILD_STEP_COUNT];

#define BMAGIC_SILENCE_SLOT_MODE_COUNT 4
/* D_801F0520 */
extern Callback g_BMagicSilenceSlotModeHandlers[BMAGIC_SILENCE_SLOT_MODE_COUNT];

#endif
