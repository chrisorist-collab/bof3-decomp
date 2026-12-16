#include "magic050_03.h"

/* D_801EFA90 */
u8       g_BMagicPollenMoteDelays[BMAGIC_POLLEN_MOTE_DELAY_COUNT] ALIGNED(4)   = {0x00, 0x08, 0x08, 0x10, 0x10, 0x10,
                                                                                  0x18, 0x18, 0x18, 0x18, 0x00, 0x00};
/* D_801EFA9C */
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4)       = {(Callback)BMagic_PollenMoteUpdate};
/* D_801EFAA0 */
Offset2  g_BMagicPollenMoteOffsets[BMAGIC_POLLEN_MOTE_OFFSET_COUNT] ALIGNED(4) = {
    {65536,  0      },
    {131072, 32768  },
    {131072, -32768 },
    {196608, 65536  },
    {196608, 0      },
    {196608, -65536 },
    {262144, 131072 },
    {262144, 65536  },
    {262144, -65536 },
    {262144, -131072}
};
