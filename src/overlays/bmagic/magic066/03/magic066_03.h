#ifndef OVERLAY_BMAGIC_MAGIC066_03_H
#define OVERLAY_BMAGIC_MAGIC066_03_H

/* The bmagic/magic066/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 2

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_TSUNAMI_RING_FRAME_COUNT  4
#define BMAGIC_TSUNAMI_RING_OFFSET_COUNT 3

/* D_801F006C */
extern Vec3S32 g_BMagicTsunamiRingOffsets[BMAGIC_TSUNAMI_RING_OFFSET_COUNT];
extern u8      g_BMagicTsunamiRingFrames[BMAGIC_TSUNAMI_RING_FRAME_COUNT];

void BMagic_TsunamiStart(void);
void BMagic_TsunamiRings(void);
void Effect_PlayOnIdleTick(void);
void BMagic_TsunamiRingsStart(void);
void BMagic_TsunamiRingsGrow(void);
void BMagic_TsunamiRingsEnd(void);

#define BMAGIC_TSUNAMI_RINGS_STEP_COUNT 3
/* D_801F0080 */
extern Callback g_BMagicTsunamiRingsStepHandlers[BMAGIC_TSUNAMI_RINGS_STEP_COUNT];

#endif
