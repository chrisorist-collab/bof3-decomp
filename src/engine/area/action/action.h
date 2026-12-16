#ifndef OVERLAY_AREA_ACTION_H
#define OVERLAY_AREA_ACTION_H

#include "types.h"

/* func_801ACE10 */
void AreaAction_Run(s32 step_index);
/* func_801ACEBC */
void AreaAction_UpdateSteps(void);
/* func_801ACF2C */
void AreaAction_RollStep(void);
/* func_801AD0EC */
void AreaAction_ShowSmallZenny(void);
/* func_801AD184 */
void AreaAction_ShowLargeZenny(void);
/* func_801AD218 */
void AreaAction_End(void);
/* func_801AD2CC */
void AreaAction_WaitMessage(void);
/* func_801AD35C */
void AreaAction_UpdateReact(void);
/* func_801AD44C */
void AreaAction_None(void);
/* func_801AD46C */
void AreaAction_UpdateAltSteps(void);
/* func_801AD4DC */
void AreaAction_RollAltStep(void);
/* func_801AD69C */
void AreaAction_ClearPending(void);
/* func_801AD6BC */
void AreaAction_UpdateFadeSteps(void);
/* func_801AD734 */
void AreaAction_RollFade(void);
/* func_801AD90C */
void AreaAction_ShowFind(void);
/* func_801AD9C4 */
void AreaAction_WaitMessageFade(void);
/* func_801AD9F0 */
void AreaAction_Fade(void);

#endif
