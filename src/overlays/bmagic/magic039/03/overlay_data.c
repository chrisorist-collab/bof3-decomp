#include "magic039_03.h"

/* D_801F0404 */
u8 g_BMagicFocusAuraDiscColors[BMAGIC_FOCUS_AURA_DISC_COLOR_COUNT][BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
    {0x06, 0x02, 0x02},
    {0x06, 0x06, 0x02}
};
/* D_801F040C */
u8 g_BMagicFocusMoteColors[BMAGIC_FOCUS_MOTE_COLOR_COUNT][BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
    {0x80, 0x20, 0x01},
    {0x80, 0x80, 0x01}
};
/* D_801F0414 */
u8 g_BMagicFocusAuraRingColors[BMAGIC_FOCUS_AURA_RING_COLOR_COUNT][BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
    {0x0C, 0x03, 0x03},
    {0x0C, 0x0C, 0x03}
};
/* D_801F041C */
u8 g_BMagicFocusMoteStartDelays[BMAGIC_FOCUS_MOTE_START_DELAY_COUNT] ALIGNED(4) = {0x00, 0x0C, 0x03, 0x0F,
                                                                                   0x06, 0x12, 0x09, 0x15};
/* D_801F0424 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_FocusAuraUpdate,
                                                                            (Callback)BMagic_FocusMoteUpdate};
