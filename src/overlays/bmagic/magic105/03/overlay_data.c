#include "magic105_03.h"

/* D_801F0048 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_KyrieOrbUpdate};
/* D_801F004C */
s16      g_BMagicKyrieWaveEdges[KYRIE_ORB_COUNT + 1] ALIGNED(4)          = {-288, -192, -128, -64, 0, 64, 128, 224};
/* D_801F005C */
u8       g_BMagicKyrieOrbColors[BMAGIC_KYRIE_ORB_COLOR_COUNT][BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
    {0x01, 0x01, 0x01},
    {0x80, 0x01, 0x01},
    {0x80, 0x40, 0x01},
    {0x80, 0x80, 0x01},
    {0x01, 0x80, 0x01},
    {0x01, 0x01, 0x80},
    {0x40, 0x01, 0x80},
    {0x01, 0x01, 0x01}
};
/* D_801F0074 */
Callback g_BMagicKyrieSlotModeHandlers[BMAGIC_KYRIE_SLOT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_KyrieMoteUpdate};
