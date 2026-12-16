#ifndef OVERLAY_WORLD01_AREA041_13_H
#define OVERLAY_WORLD01_AREA041_13_H

/* The world01/area041/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world01.h"

#define AREA041_WYNDIA_BASEMENT_SLIDE_STEP_HANDLERS_COUNT 4
#define AREA041_WYNDIA_BASEMENT_CHEESE_MESSAGES_COUNT     2
#define AREA041_SUB_STEP_HANDLERS_COUNT                   4
#define AREA041_WYNDIA_BASEMENT_TRIGGER_FLAGS_BYTES       2

#define AREA_WYNDIA_BASEMENT_SLIDE_COUNT                  4
#define AREA_WYNDIA_BASEMENT_PILLAR_TILE_COUNT            2
#define AREA_WYNDIA_BASEMENT_TOPPLE_ANGLE_COUNT           44
#define AREA_WYNDIA_BASEMENT_CRASH_COUNT                  16
#define AREA_WYNDIA_BASEMENT_FALLEN_CELL_BYTES            12
#define AREA_WYNDIA_BASEMENT_FALLEN_TILE_COUNT            8
#define AREA_WYNDIA_BASEMENT_EXITS_BYTES                  132
#define AREA_WYNDIA_BASEMENT_TILE_RUNS_BYTES              72
#define AREA_WYNDIA_BASEMENT_SETUP_STREAM_BYTES           2408

/* Area_SlideDraw */
/* Area_SlideDraw */
/* Area_SlideDrawTop */
/* Area_SlideDrawTop */

extern u8       g_AreaWyndiaBasementSlideCellsY[AREA_WYNDIA_BASEMENT_SLIDE_COUNT];
extern u8       g_AreaWyndiaBasementSlideFlagRows[AREA_WYNDIA_BASEMENT_SLIDE_COUNT];
extern u8       g_AreaWyndiaBasementSlideFlags[AREA_WYNDIA_BASEMENT_SLIDE_COUNT];
extern u32      g_AreaWyndiaBasementPillarTiles[AREA_WYNDIA_BASEMENT_PILLAR_TILE_COUNT];
extern Callback g_AreaWyndiaBasementSlideStepHandlers[AREA041_WYNDIA_BASEMENT_SLIDE_STEP_HANDLERS_COUNT];
extern u8       g_AreaWyndiaBasementToppleAngles[AREA_WYNDIA_BASEMENT_TOPPLE_ANGLE_COUNT];
extern u8       g_AreaWyndiaBasementCrashAngles[AREA_WYNDIA_BASEMENT_CRASH_COUNT];
extern u8       g_AreaWyndiaBasementCrashOffsets[AREA_WYNDIA_BASEMENT_CRASH_COUNT];
extern s8       g_AreaWyndiaBasementCrashVelocities[AREA_WYNDIA_BASEMENT_CRASH_COUNT];
/* The six-row sprite's cell pairs: row n's x is the byte at 2n and its y the byte one after. */
extern u8       g_AreaWyndiaBasementFallenCells[AREA_WYNDIA_BASEMENT_FALLEN_CELL_BYTES];
/* The six sprite words' low bytes, one per row. */
extern u8       g_AreaWyndiaBasementFallenTiles[AREA_WYNDIA_BASEMENT_FALLEN_TILE_COUNT];
extern u16      g_AreaWyndiaBasementCheeseMessages[AREA041_WYNDIA_BASEMENT_CHEESE_MESSAGES_COUNT];
/* D_801F567C */
extern Callback g_AreaSubStepHandlers[AREA041_SUB_STEP_HANDLERS_COUNT];
extern u8       g_AreaWyndiaBasementTriggerFlags[AREA041_WYNDIA_BASEMENT_TRIGGER_FLAGS_BYTES];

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

#define AREA041_STEP_HANDLER_COUNT 7
extern Callback g_AreaStepHandlers[AREA041_STEP_HANDLER_COUNT];

#endif
