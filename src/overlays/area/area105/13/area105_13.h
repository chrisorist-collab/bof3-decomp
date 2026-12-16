#ifndef OVERLAY_WORLD02_AREA105_13_H
#define OVERLAY_WORLD02_AREA105_13_H

/* The world02/area105/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA105_CELL_ROWS_COUNT    3

#define AREA105_STEP_HANDLER_COUNT 4
extern PORT(const) Callback g_AreaStepHandlers[AREA105_STEP_HANDLER_COUNT];

/* A cell row Area_TideDrawQuads draws: its first cell and its size, in cells. */
extern AreaCellRect g_Area105CellRows[AREA105_CELL_ROWS_COUNT]; /* g_AreaStepHandlers + 0x10 */

/* func_801F2C48 */
void Area_TideWaitScenarioProgress(void);
/* func_801F2C94 */
void Area_TideWaitSceneMode1(void);
/* func_801F2CDC */
void Area_TideWaitSceneMode2(void);
/* func_801F2D38 */
void Area_TideAnimateAndClear(void);
/* func_801F3180 */
void Area_TideRunBlockEvent(void);
/* func_801F3210 */
s32  Area_TideCheckBlockedStep(s32 x, s32 y);
/* func_801F32B0 */
void Area_TideInitEntryFlag(void);

#endif
