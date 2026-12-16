/* The step table of the world-map screen: the slide in, the update and the banner. */
/* D_801F4F64 (area115), D_801F511C (area016), D_801F5290 (area065) */
PORT(const)
Callback g_AreaStepHandlers[AREA_WORLD_STEP_HANDLER_COUNT] = {Area_SlideScreenLeft, Area_SlideScreenX, Area_Update,
                                                              Area_SlideHUDBannerLeft};
