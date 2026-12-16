#include "sce15ef1_00.h"

/* D_801D3B28 */
SpinEffect                           g_WorldSpins[SCE15EF1_WORLD_SPINS_COUNT] ALIGNED(4) = {{0}};
/* D_801D40A8 */
u16 g_Scenario15TrailDotCount        ALIGNED(4)                                          = 0;
/* D_801D40AC */
u8 g_Scenario15CaptureRectIndex      ALIGNED(4)                                          = 0;
/* D_801D40B0 */
u16* g_Scenario15CapturePixel        ALIGNED(4)                                          = NULL;
/* D_801D40B4 */
TrailDot* g_Scenario15TrailDotCursor ALIGNED(4)                                          = NULL;
