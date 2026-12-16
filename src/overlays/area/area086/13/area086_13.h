#ifndef OVERLAY_WORLD02_AREA086_13_H
#define OVERLAY_WORLD02_AREA086_13_H

/* The world02/area086/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA086_GATE_COUNT         3
#define AREA086_GATE_PHASE_COUNT   4
#define AREA_FREIGHTER_DEPTH_COUNT 4
#define AREA086_QUAD_SHAPE_COUNT   5
#define AREA086_QUAD_CORNER_COUNT  4
#define AREA086_QUAD_AXIS_COUNT    3
#define AREA086_QUAD_PART_COUNT    58
#define AREA086_SWITCH_COUNT       3
#define AREA086_STEP_HANDLER_COUNT 3

/* The cell span of each gate position, indexed by the task's cell x. */
extern AreaCellSpan g_AreaFreighterGateSpans[AREA086_GATE_COUNT];

extern u8  g_AreaFreighterGateFlags[AREA086_GATE_PHASE_COUNT];
extern u16 g_AreaFreighterGateHeights[AREA086_GATE_PHASE_COUNT];

/* The ground height step of each cell, read by Area_FreighterGateMove in signed rows. */
extern s8 g_AreaFreighterGateStepDeltas[AREA086_GATE_PHASE_COUNT];

/* The two cell depths of each depth row: [0] while pos.z is -0x200, else [1]. */
extern AreaCellDepthPair g_AreaFreighterCellDepths[AREA_FREIGHTER_DEPTH_COUNT];
/* The first and end part of each part range Area_FreighterDrawGate draws. */
extern RangeU8           g_AreaFreighterPartRanges[AREA086_GATE_PHASE_COUNT];
/* The four corner offsets (x, y, z) of each quad shape, in 128-unit steps. */
extern s8                g_AreaFreighterQuadCornerOffsets[AREA086_QUAD_SHAPE_COUNT][AREA086_QUAD_CORNER_COUNT]
                                                         [AREA086_QUAD_AXIS_COUNT];
extern AreaQuadPart      g_AreaFreighterQuadParts[AREA086_QUAD_PART_COUNT];

/* The three cell triggers: cell position, facing that arms one, and flag it toggles. */
extern AreaSwitchTrigger g_AreaFreighterSwitchTriggers[AREA086_SWITCH_COUNT];
/* The cell rectangle each trigger scans before toggling. */
extern AreaCellSpan      g_AreaFreighterGateClearSpans[AREA086_SWITCH_COUNT];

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

extern PORT(const) Callback g_AreaStepHandlers[AREA086_STEP_HANDLER_COUNT];

#endif
