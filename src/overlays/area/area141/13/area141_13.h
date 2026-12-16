#ifndef OVERLAY_WORLD03_AREA141_13_H
#define OVERLAY_WORLD03_AREA141_13_H

/* The world03/area141/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

/* The fixed work record the dispatch compares the work pointer against. */

/* The state handler tables the dispatchers index. */
/* D_801F47E8 */
extern Callback g_AreaRyuDreamTilesStepHandlers[];
/* The angular speed of the marker ring's wave, one per row parity. */
extern s8       g_AreaRyuDreamSetupStream[];
extern u8       D_801F4D94[];
/* The 5-byte cell-run rows at rows 2, 4 and 6 of the D_801F4D94 table; the
 * 0x7A, 0x7B and 0x7C flags retire them. */
extern u8       D_801F4D9E[];
extern u8       D_801F4DA8[];
extern u8       D_801F4DB2[];
extern u8       D_801F4DBC[];
/* D_801F4DC4 */
extern Callback g_AreaRyuDreamShadeDownHandlers[];

/* func_801F3740 */
void Area_RyuDreamShadeDownStep(void);
/* func_801F390C */
void Area_RyuDreamShadeUpStep(void);

/* D_801F4DCC */
extern Callback g_AreaRyuDreamShadeUpHandlers[];
extern u8       D_801F4DDC[];
extern u8       D_801F4E0C[];
extern u8       D_801F4E2C[];

/* func_801F4300 */
void Area_CellSetRun(u8* table, u8 arg);

/* The cells that start the scene events of Area_StartSceneTrigger. */
extern SceneTrigger D_801F4DD4[];
extern u8           D_801F4DFC[];

/* The game-overlay state bytes the cancel path resets. */
extern u8 D_801F4E50[];

/* The five-bit fade field of a cell entry: bit 19, filled up to CELL_FADE_MAX by the fade-in step. */
#define CELL_FADE_SHIFT  19
#define CELL_FADE_MAX    0x10
/* The part-word bits the upload steps clear before a cell re-stages its rows. */
#define CELL_UPLOAD_MASK (~(0x1F << CELL_FADE_SHIFT))

extern AreaCellSpan D_801F47D4[];
/* The primitive rows one cell id selects, two per row. */

void Area_RyuDreamTilesPlace(void);
/* func_801F2F14 */
void Area_RyuDreamTilesWaitFlag(void);
void Area_RyuDreamTilesFade(void);
/* func_801F3234 */
void Area_RyuDreamDrawSparkRing(void);
void Area_RyuDreamShadeOff(void);
void Area_WalkToColumn69(void);
void Area_RyuDreamUpdateShadeDown(void);
/* func_801F36CC */
void Area_RyuDreamShadeDownStart(void);
void Area_RyuDreamUpdateShadeUp(void);
void Area_RyuDreamShadeUpStart(void);
/* func_801F3A38 */
void Area_RyuDreamAnswerRoute(void);
void UI_MessageClear(void);
void Area_RyuDreamInitCells(void);
/* func_801F4230 */
void Area_RyuDreamDispatchTrigger(Actor* actor);
/* func_801F4674 */
void Area_SpawnPairFromRecord(void);

#endif
