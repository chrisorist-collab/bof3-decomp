#ifndef OVERLAY_WORLD03_AREA149_13_H
#define OVERLAY_WORLD03_AREA149_13_H

/* The world03/area149/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA149_MODE_HANDLERS_COUNT     4
#define AREA149_SUB_STEP_HANDLERS_COUNT 4

FAKE_ALIAS_DECL(u16 g_AreaFocusCellX);

extern PORT(const) Callback g_AreaModeHandlers[AREA149_MODE_HANDLERS_COUNT];
extern PORT(const) Callback g_AreaSubStepHandlers[AREA149_SUB_STEP_HANDLERS_COUNT];

void Area_LiftCameraStart(void);
void Area_DrawScreenTintOp(void);
void Area_LiftCameraPull(void);
/* func_801F2DAC */
void Area_AdvanceLiftCamera(void);
void Area_ActorPlaceAtFocus(void);
void Area_RunSubStep(void);
void Area_LiftRideInit(void);

#endif
