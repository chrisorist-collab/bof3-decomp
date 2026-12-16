#include "area141_13.h"

/* D_801F4DC4 */
PORT(const)
Callback g_AreaRyuDreamShadeDownHandlers[AREA141_RYU_DREAM_SHADE_DOWN_HANDLERS_COUNT] = {Area_RyuDreamShadeDownStart,
                                                                                         Area_RyuDreamShadeDownStep};
/* D_801F4DCC */
PORT(const)
Callback g_AreaRyuDreamShadeUpHandlers[AREA141_RYU_DREAM_SHADE_UP_HANDLERS_COUNT] = {Area_RyuDreamShadeUpStart,
                                                                                     Area_RyuDreamShadeUpStep};
