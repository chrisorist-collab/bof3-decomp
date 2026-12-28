#include "engine/slus/slus.h"
#include "hooks/online.h"

/* Records the ground height as the camera height and advances the vertical scroll accumulator by twice its change while the mode flag g_AreaMapBundle.scroll is clear. */
/* func_80154FD8 */
MATCH void Area_ScrollAdvance(s16 height) {
#ifdef BOF3_GODOT_ONLINE
    Online_CameraHeight(&height);
#endif
    if (g_AreaMapBundle.scroll == 0) {
        g_AreaTileRemainderY -= (height - g_AreaCamera.height) * 2;
    }
    g_AreaCamera.height      = height;
    g_AreaCameraRefreshCount = 2;
}
