#include "magic073_03.h"

/* D_801F05A4 */
Pos2 g_BMagicVitalizeSparkleOffsets[40] ALIGNED(4) = {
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
/* D_801F0644 */
u8 g_BMagicVitalizeSparkleColors[2][4][3] ALIGNED(4) = {
    {{0x08, 0x0E, 0x06}, {0x06, 0x0E, 0x08}, {0x03, 0x0E, 0x03}, {0x07, 0x0E, 0x07}},
    {{0x0E, 0x0E, 0x07}, {0x0A, 0x0E, 0x07}, {0x07, 0x0E, 0x07}, {0x0C, 0x0E, 0x07}}
};
/* D_801F065C */
u8       g_BMagicVitalizeSparkleCounts[4] ALIGNED(4) = {0x14, 0x14, 0x00, 0x00};
/* D_801F0660 */
u8       g_BMagicVitalizeSparkleDelays[4] ALIGNED(4) = {0x05, 0x04, 0x00, 0x00};
/* D_801F0664 */
u8       g_BMagicVitalizeSparkleRises[4] ALIGNED(4)  = {0x06, 0x0C, 0x00, 0x00};
/* D_801F0668 */
Callback g_BMagicEffectModeHandlers[1] ALIGNED(4)    = {(Callback)BMagic_VitalizeRunStep};
/* D_801F066C */
Callback g_BMagicVitalizeSlotModeHandlers[BMAGIC_VITALIZE_SLOT_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_VitalizeSparkleUpdate};
/* D_801F0670 */
BMagicEffect                          g_BMagicVitalizeSparkles[160] ALIGNED(4) = {{0}};
/* D_801F21F0 */
BMagicEffect* g_BMagicVitalizeSparkle ALIGNED(4)                               = NULL;
