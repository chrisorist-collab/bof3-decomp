#include "magic162_03.h"

/* D_801EEC00 */
OverlayHeader g_BMagicModule = {0x1AF};

/* D_801EEC04 */
BMagicSparkleModeHandlers g_BMagicSparkleModeHandlers ALIGNED(4) = {
    {(Callback)BMagic_SparkleInitQueueSound, (Callback)Effect_ReplacePaletteFade, (Callback)Effect_BrightenPalette,
     (Callback)Effect_SparkleWait, (Callback)Effect_FadePaletteOut, (Callback)Effect_MarkDamagedOnZeroTick}
};
/* D_801EEC1C */
BMagicSparkleStepHandlers g_BMagicSparkleStepHandlers ALIGNED(4) = {
    {(Callback)Effect_SparkleLaunch, (Callback)Effect_SparkleGrow, (Callback)Effect_SparkleFade}
};
