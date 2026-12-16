#include "area151_13.h"

/* D_801F542C */
Callback g_AreaKombinatWorldMapCellTypeStepHandlers[AREA151_CELL_TYPE_STEP_COUNT] = {
    Area_WorldMapStartScene, Area_WorldMapSelectKeyScript, Area_WidenActor, Area_RequestRestartOnEntryChange,
    Area_ActorZoomOut};
/* D_801F5440 */
Callback g_AreaModeHandlers[AREA151_MODE_HANDLER_COUNT]        = {Area_ActorNextStep, Area_UpdateHUD};
/* D_801F5448 */
Callback g_AreaStepHandlers[AREA151_STEP_HANDLER_COUNT]        = {Area_SlideScreenLeft, Area_SlideScreenX, Area_Update,
                                                                  Area_SlideHUDBannerLeft};
/* D_801F5458 */
Callback g_AreaSubStepHandlers[AREA151_SUB_STEP_HANDLER_COUNT] = {Area_SetScreenBottom, Area_RaiseHUDBanner,
                                                                  Area_CountHUDBannerHold, Area_StepHUDBannerDown};
