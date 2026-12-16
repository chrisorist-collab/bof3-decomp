#include "area099_13.h"

/* D_801F4988 */
PORT(const) Callback g_AreaRiseHandlers[AREA099_RISE_HANDLER_COUNT] = {Area_RiseStart, Area_RiseStep};

/* D_801F4990 */
s8 g_AreaMountBoumoreRiseOffsets[AREA099_RISE_OFFSET_COUNT] = {-1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0};

/* D_801F49A0 */
PORT(const) Callback g_AreaHopHandlers[AREA099_HOP_HANDLER_COUNT] = {Area_HopStart, Area_HopStep};
