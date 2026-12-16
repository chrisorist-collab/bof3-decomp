#include "magic168_03.h"

/* D_801F00B8 */
Pos2 g_BMagicSparkleOffsets[EFFECT_SPARKLE_OFFSET_COUNT] ALIGNED(4) = {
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
/* D_801F0158 */
u8 g_BMagicSparkleColors[EFFECT_SPARKLE_TYPE_COUNT][EFFECT_SPARKLE_COLOR_STOP_COUNT]
                        [EFFECT_SPARKLE_RGB_CHANNELS] ALIGNED(4) = {
                            {{0x08, 0x0E, 0x06}, {0x06, 0x0E, 0x08}, {0x03, 0x0E, 0x03}, {0x07, 0x0E, 0x07}},
                            {{0x07, 0x07, 0x0E}, {0x07, 0x0E, 0x0E}, {0x07, 0x0E, 0x0A}, {0x07, 0x0E, 0x07}},
                            {{0x0E, 0x0E, 0x07}, {0x0A, 0x0E, 0x07}, {0x07, 0x0E, 0x07}, {0x0C, 0x0E, 0x07}},
                            {{0x06, 0x0E, 0x06}, {0x0E, 0x0E, 0x06}, {0x0E, 0x08, 0x06}, {0x06, 0x06, 0x0E}},
                            {{0x0E, 0x06, 0x06}, {0x0E, 0x0A, 0x0A}, {0x0E, 0x0C, 0x06}, {0x0E, 0x06, 0x0C}}
};
/* D_801F0194 */
u8 g_BMagicSparkleCounts[EFFECT_SPARKLE_PARAM_COUNT] ALIGNED(4) = {0x1E, 0x3C, 0x3C, 0x3C, 0x3C, 0x00, 0x00, 0x00};
/* D_801F019C */
u8 g_BMagicSparkleDelays[EFFECT_SPARKLE_PARAM_COUNT] ALIGNED(4) = {0x05, 0x04, 0x05, 0x04, 0x04, 0x00, 0x00, 0x00};
/* D_801F01A4 */
u8 g_BMagicSparkleRises[EFFECT_SPARKLE_PARAM_COUNT] ALIGNED(4)  = {0x06, 0x09, 0x0F, 0x0C, 0x0C, 0x00, 0x00, 0x00};
/* D_801F01AC */
Callback g_BMagicSparkleRecordModeHandlers[EFFECT_SPARKLE_RECORD_MODE_COUNT] ALIGNED(4) = {
    (Callback)Effect_SparkleStep};
/* D_801F01B0 */
BMagicEffect                  g_BMagicSparkles[EFFECT_SPARKLE_COUNT] ALIGNED(4) = {{0}};
/* D_801F17B0 */
BMagicEffect* g_BMagicSparkle ALIGNED(4)                                        = NULL;
