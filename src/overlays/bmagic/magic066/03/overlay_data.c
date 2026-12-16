#include "magic066_03.h"

/* D_801F0080 */
Callback g_BMagicTsunamiRingsStepHandlers[BMAGIC_TSUNAMI_RINGS_STEP_COUNT] ALIGNED(4) = {
    (Callback)BMagic_TsunamiRingsStart, (Callback)BMagic_TsunamiRingsGrow, (Callback)BMagic_TsunamiRingsEnd};
/* D_801F008C */
Vec3S32 g_BMagicTsunamiRingOffsets[3] ALIGNED(4) = {
    {0,      0,      12582912},
    {-16384, -32768, 0       },
    {16384,  -32768, 0       }
};
/* D_801F00B0 */
u8 g_BMagicTsunamiRingFrames[4] ALIGNED(4) = {0x00, 0x00, 0x00, 0x00};
