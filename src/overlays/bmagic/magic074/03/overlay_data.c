#include "magic074_03.h"

/* D_801F0490 */
Pos2 g_BMagicVigorSparkleOffsets[BMAGIC_VIGOR_SPARKLE_OFFSET_COUNT] ALIGNED(4) = {
    {8,   56},
    {-16, 56},
    {0,   24},
    {-16, 32},
    {-8,  48},
    {0,   40},
    {-8,  40},
    {16,  32},
    {0,   24},
    {16,  56},
    {8,   40},
    {16,  48},
    {-8,  56},
    {-16, 24},
    {0,   32},
    {-16, 40},
    {0,   48},
    {-8,  32},
    {8,   48},
    {16,  24},
    {8,   48},
    {-16, 48},
    {0,   16},
    {-16, 22},
    {-8,  40},
    {0,   32},
    {-8,  32},
    {16,  22},
    {0,   16},
    {16,  48},
    {8,   40},
    {16,  48},
    {-8,  56},
    {-16, 24},
    {0,   32},
    {-16, 40},
    {0,   48},
    {-8,  32},
    {8,   48},
    {16,  24}
};
/* D_801F0530 */
u8 g_BMagicVigorSparkleColors[BMAGIC_VIGOR_SPARKLE_COLOR_SET_COUNT][BMAGIC_VIGOR_SPARKLE_COLOR_STOP_COUNT]
                             [BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
                                 {{0x08, 0x0E, 0x06}, {0x06, 0x0E, 0x08}, {0x03, 0x0E, 0x03}, {0x07, 0x0E, 0x07}},
                                 {{0x0E, 0x0E, 0x07}, {0x0A, 0x0E, 0x07}, {0x07, 0x0E, 0x07}, {0x0C, 0x0E, 0x07}}
};
/* D_801F0548 */
u8 g_BMagicVigorSparkleCounts[BMAGIC_VIGOR_SPARKLE_COUNT_COUNT] ALIGNED(4)           = {0x14, 0x14, 0x00, 0x00};
/* D_801F054C */
u8 g_BMagicVigorSparkleDelays[BMAGIC_VIGOR_SPARKLE_DELAY_COUNT] ALIGNED(4)           = {0x05, 0x04, 0x00, 0x00};
/* D_801F0550 */
u8 g_BMagicVigorSparkleRises[BMAGIC_VIGOR_SPARKLE_RIS_COUNT] ALIGNED(4)              = {0x06, 0x0C, 0x00, 0x00};
/* D_801F0554 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_VigorRunStep};
/* D_801F0558 */
Callback g_BMagicVigorSlotModeHandlers[BMAGIC_VIGOR_SLOT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_VigorSparkleUpdate};
/* D_801F055C */
BMagicEffect                       g_BMagicVigorSparkles[BMAGIC_VIGOR_SPARKLE_COUNT] ALIGNED(4) = {{0}};
/* D_801F20DC */
BMagicEffect* g_BMagicVigorSparkle ALIGNED(4)                                                   = NULL;
