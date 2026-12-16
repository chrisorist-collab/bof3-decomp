#ifndef OVERLAY_WORLD01_AREA043_13_H
#define OVERLAY_WORLD01_AREA043_13_H

/* The world01/area043/13 overlay: one file per split function
 * and its data. Only this image includes the file. */
#include "overlays/area/worlds/world01.h"

#define AREA043_ACTOR_STEP_HANDLERS_COUNT 2

/* func_8019651C */

/* func_80196718 */

/* D_801F37F8 */
extern PORT(const) Callback g_AreaActorStepHandlers[AREA043_ACTOR_STEP_HANDLERS_COUNT];

/* func_801F2C48 */
void Area_MikbaFadeOutStart(void);
/* func_801F2D0C */
void Area_MikbaFadeOutStep(void);
/* func_801F3070 */
void Area_MikbaActivateSwitch(void);

#endif
