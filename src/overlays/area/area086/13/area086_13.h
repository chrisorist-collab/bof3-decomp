#ifndef OVERLAY_WORLD02_AREA086_13_H
#define OVERLAY_WORLD02_AREA086_13_H

/* The world02/area086/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

/* The cell span of each gate position, indexed by the task's cell x. */
extern AreaCellSpan D_801F364C[];

extern u8  D_801F3664[];
extern u16 D_801F3668[];

/* The ground height step of each cell, read by Area_FreighterGateMove in signed rows. */
extern s8 D_801F3670[];

#define AREA_FREIGHTER_DEPTH_COUNT 4
/* The two cell depths of each depth row: [0] while pos.z is -0x200, else [1]. */
extern AreaCellDepthPair D_801F3674[AREA_FREIGHTER_DEPTH_COUNT];
/* The first and end part of each part range Area_FreighterDrawGate draws. */
extern RangeU8           D_801F367C[];
/* The four corner offsets (x, y, z) of each quad shape, in 128-unit steps. */
extern s8                D_801F3684[][4][3];
extern AreaQuadPart      D_801F36C0[];

/* The three cell triggers: the cell pair, the facing that arms one and the flag it turns on. */
extern u8 D_801F3CEC[];
extern u8 D_801F3CED[];
extern u8 D_801F3CEE[];
extern u8 D_801F3CEF[];
/* The cell rectangle each trigger scans. */
extern u8 D_801F3CF8[];
extern u8 D_801F3CF9[];
extern u8 D_801F3CFA[];
extern u8 D_801F3CFB[];

/* func_801F2C48 */
void Area_FreighterGateInit(void);
/* func_801F2D28 */
void Area_FreighterGateMove(void);
/* func_801F3070 */
void Area_FreighterDrawGate(void);
/* func_801F3350 */
s32  Area_FreighterTryTriggerSwitch(s32 x, s32 y);
/* func_801F3604 */
void Area_FreighterOnLoad(void);

#endif
