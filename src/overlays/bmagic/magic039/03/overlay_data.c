#include "magic039_03.h"

/* D_801F0404 */
u8 g_BMagicFocusAuraDiscColors[2][3] ALIGNED(4) = {
    {0x06, 0x02, 0x02},
    {0x06, 0x06, 0x02}
};
/* D_801F040C */
u8 g_BMagicFocusMoteColors[2][3] ALIGNED(4) = {
    {0x80, 0x20, 0x01},
    {0x80, 0x80, 0x01}
};
/* D_801F0414 */
u8 g_BMagicFocusAuraRingColors[2][3] ALIGNED(4) = {
    {0x0C, 0x03, 0x03},
    {0x0C, 0x0C, 0x03}
};
/* D_801F041C */
u8       g_BMagicFocusMoteStartDelays[8] ALIGNED(4) = {0x00, 0x0C, 0x03, 0x0F, 0x06, 0x12, 0x09, 0x15};
/* D_801F0424 */
Callback g_BMagicEffectModeHandlers[2] ALIGNED(4)   = {(Callback)BMagic_FocusAuraUpdate,
                                                       (Callback)BMagic_FocusMoteUpdate};
