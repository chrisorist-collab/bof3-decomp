#ifndef OVERLAY_WORLD00_AREA026_13_H
#define OVERLAY_WORLD00_AREA026_13_H

/* The area026 world overlay's local declarations: the 0x40-byte world work
 * record, its handler table and prototypes. Only this image includes the
 * file. */

#include "overlays/area/worlds/world00.h"

extern u8 D_801F341C[6336];
extern u8 g_AreaMcNeilCourtyardTailByte;

/* func_801F300C */
void Area_AnswerPickMessageScript(void);
/* func_801F305C */
void UI_MessageAnswerSelectValue(void);
/* func_801F309C */
void Area_SwitchGuardWatchY(void);
/* func_801F30D4 */
void Area_DisableGuardWatchY(void);
/* func_801F30FC */
void Area_EnableGuardWatchX(void);
/* func_801F3124 */
void Area_DisableGuardWatchX(void);
/* func_801F314C */
void Area_EnablePatrolWatchX(void);
/* func_801F3174 */
void Area_DisablePatrolWatchX(void);
/* func_801F319C */
void Area_EnablePatrolWatchY(void);
/* func_801F31C4 */
void Area_DisablePatrolWatchY(void);
/* func_801F31EC */
void Area_GiveEgg(void);
/* func_801F3230 */
void Area_SubCameraOffsetY20(void);
/* func_801F3258 */
void Area_AddCameraOffsetY20(void);
/* func_801F3280 */
void Area_ResetCameraBGM(void);
/* func_801F32B8 */
void Area_SpawnEmotionIcon(void);
/* func_801F3338 */
void Area_DisableGateWatch(void);
/* func_801F3360 */
void Area_SpawnSpinEffect(void);

#endif
