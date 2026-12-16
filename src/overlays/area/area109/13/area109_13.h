#ifndef OVERLAY_WORLD02_AREA109_13_H
#define OVERLAY_WORLD02_AREA109_13_H

/* The world02/area109/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA109_SWITCH_PATTERN_ROWS_BYTES 24

extern u8 g_AreaSwitchPatternRows[AREA109_SWITCH_PATTERN_ROWS_BYTES];

/* The ground height and scene mode of each of the eight variants the three
 * scene flags select, after the flag ids. */
#define g_AreaStepHeights ((u16*)(g_AreaSwitchPatternRows + 2))
#define g_AreaStepModes   (g_AreaSwitchPatternRows + 0xF)

s32 Area_SwitchHook(s32 cell_x, s32 cell_y);

#endif
