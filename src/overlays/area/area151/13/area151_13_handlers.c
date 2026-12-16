#include "area151_13.h"

/* D_801F542C */
Callback g_AreaKombinatWorldMapCellTypeStepHandlers[5] = {Area_WorldMapStartScene, Area_WorldMapSelectKeyScript,
                                                          Area_WidenActor, Area_RequestRestartOnEntryChange,
                                                          Area_ActorZoomOut};
/* D_801F5440 */
Callback g_AreaModeHandlers[2]                         = {Area_ActorNextStep, Area_UpdateHUD};
/* D_801F5448 */
Callback g_AreaStepHandlers[4]    = {Area_SlideScreenLeft, Area_SlideScreenX, Area_Update, Area_SlideHUDBannerLeft};
/* D_801F5458 */
Callback g_AreaSubStepHandlers[4] = {Area_SetScreenBottom, Area_RaiseHUDBanner, Area_CountHUDBannerHold,
                                     Area_StepHUDBannerDown};
