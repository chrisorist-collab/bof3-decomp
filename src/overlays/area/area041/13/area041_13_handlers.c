#include "area041_13.h"

/* D_801F42DC */
Callback g_AreaWyndiaBasementSlideStepHandlers[AREA041_WYNDIA_BASEMENT_SLIDE_STEP_HANDLERS_COUNT] = {
    Area_SlideStart, Area_SlideWait, Area_SlideDown, Area_SlideDraw};
/* D_801F42EC */
Callback g_AreaStepHandlers[AREA041_STEP_HANDLER_COUNT] = {Area_ToppleStart,     Area_ToppleWait, Area_ToppleShake,
                                                           Area_ToppleWaitPush,  Area_ToppleFall, Area_ToppleCrash,
                                                           Area_ToppleDrawFallen};
