#include "area099_13.h"

/* D_801F4988 */
Callback g_AreaRiseHandlers[2] = {Area_RiseStart, Area_RiseStep};

/* D_801F4990 */
s8 g_AreaMountBoumoreRiseOffsets[16] = {-1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0};

/* D_801F49A0 */
Callback g_AreaHopHandlers[2] = {Area_HopStart, Area_HopStep};
