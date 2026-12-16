#include "magic104_03.h"

/* D_801F08A8 */
Offset2 g_BMagicSiroccoTargetOffsets[SIROCCO_TARGET_COUNT] ALIGNED(4) = {
    {-0x40000, -0x18000},
    {-0x20000, 0x20000 },
    {-0x20000, -0x10000},
    {-0x40000, 0x18000 },
    {-0x10000, -0x18000},
    {-0x30000, -0x20000},
    {-0x30000, 0x20000 },
    {-0x10000, 0x18000 }
};
/* D_801F08E8 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_SiroccoWhirl,
                                                                            (Callback)BMagic_SiroccoBurst};
