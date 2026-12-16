#ifndef OVERLAY_WORLD01_AREA041_13_H
#define OVERLAY_WORLD01_AREA041_13_H

/* The world01/area041/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

/* Area_SlideDraw */
/* Area_SlideDraw */
/* Area_SlideDrawTop */
/* Area_SlideDrawTop */

extern u8       D_801F42C8[];
extern u8       D_801F42CC[];
extern u8       D_801F42D0[];
extern u32      D_801F42D4[];
extern Callback g_AreaWyndiaBasementSlideStepHandlers[];
extern u8       D_801F4308[];
extern u8       D_801F4334[];
extern u8       D_801F4344[];
extern s8       D_801F4354[];
/* The six-row sprite's cell pairs: row n's x is the byte at 2n and its y the byte one after. */
extern u8       D_801F4364[];
/* The six sprite words' low bytes, one per row. */
extern u8       D_801F4370[];
extern u16      g_AreaWyndiaBasementCheeseMessages[];
/* D_801F567C */
extern Callback g_AreaSubStepHandlers[];
extern u8       g_AreaWyndiaBasementTriggerFlags[2];

/* Area_ToppleDrawTilted */
/* Area_ToppleDrawTilted */

/* The game-overlay state bytes the cancel path resets. */

/* Area_TintUp */
/* Area_TintUp */

void Area_SlideDown(void);
void Area_SlideDraw(void);
void Area_SlideStart(void);
void Area_SlideWait(void);
void Area_ToppleCrash(void);
void Area_ToppleDrawFallen(void);
void Area_ToppleFall(void);
void Area_ToppleShake(void);
void Area_ToppleStart(void);
void Area_ToppleWait(void);
void Area_ToppleWaitPush(void);
void Area_TintDown(void);
void Area_TintRise(void);
void Area_TintStart(void);
/* func_801F3F68 */
void Area_TintSlide(void);

void Area_AnswerSetupParty(void);
void Area_AnswerPartyAlt(void);
void UI_MessageClearRequest(void);
/* func_801F3B48 */
void Area_AnswerGiveCheese(void);
void Area_AnswerTradeItems(void);
void Area_AnswerMasterSubStep3(void);
void Area_AnswerMasterSubStep5(void);
void Area_AnswerComeAgain(void);
void Area_AnswerComeAgainAlt(void);
void UI_MessageClear(void);
void Area_SetCameraZOffset(void);
void Area_ResetCameraOffsetZ(void);
void Area_RunSubStep(void);
void Area_ClearCellCodes(void);
void Area_StartScrollRoute(void);

#endif
