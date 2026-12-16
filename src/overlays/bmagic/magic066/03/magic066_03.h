#ifndef OVERLAY_BMAGIC_MAGIC066_03_H
#define OVERLAY_BMAGIC_MAGIC066_03_H

/* The bmagic/magic066/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

/* D_801F006C */
extern Vec3S32 g_BMagicTsunamiRingOffsets[];
extern u8      g_BMagicTsunamiRingFrames[];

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
