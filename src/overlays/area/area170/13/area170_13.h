#ifndef OVERLAY_WORLD04_AREA170_13_H
#define OVERLAY_WORLD04_AREA170_13_H

/* The world04/area170/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"

#define AREA170_HE_SHELLS_DIAL_MODE_HANDLERS_COUNT  4
#define AREA170_HE_SHELLS_BRIDGE_TILES_ROWS         2
#define AREA170_HE_SHELLS_BRIDGE_TILES_BYTES        7
#define AREA170_HE_SHELLS_BRIDGE_TILES_DIM2         9
#define AREA170_HE_SHELLS_BRIDGE_CELL_CODES_ROWS    7
#define AREA170_HE_SHELLS_BRIDGE_CELL_CODES_BYTES   9
#define AREA170_HE_SHELLS_LIFT_STEP_HANDLERS_COUNT  5
#define AREA170_HE_SHELLS_LIFT_PLACEMENTS_BYTES     24
#define AREA170_HE_SHELLS_LIFT_ROW_SCALES_BYTES     4
#define AREA170_HE_SHELLS_GATE_STEP_HANDLERS_COUNT  3
#define AREA170_HE_SHELLS_GATE_TILES_COUNT          2
#define AREA170_HE_SHELLS_DIAL_GLYPHS_ROWS          3
#define AREA170_HE_SHELLS_DIAL_GLYPHS_BYTES         7
#define AREA170_HE_SHELLS_DIAL_GLYPHS_DIM2          9
#define AREA170_HE_SHELLS_DIAL_PHASES_BYTES         4
#define AREA170_HE_SHELLS_REVERSED_DIRECTIONS_BYTES 16

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET                          0x30
#define ACTOR_SCREEN_X_STEP                         0x10
#define ACTOR_SCREEN_X_THRESHOLD                    0xC0

/* The scratchpad cell holding this mode's work pointer. */

/* The overlay's flag word. */

/* The game-overlay state bytes the request writes. */

/* The shared game work word the flag mask sets. */

/* The party position in 16.16 fixed point. */
/* The payload includes the per-state handler tables. */
extern Callback g_AreaHeShellsDialModeHandlers[AREA170_HE_SHELLS_DIAL_MODE_HANDLERS_COUNT];

/* The per-cell tile bytes and the cell primitives. */
extern u8       g_AreaHeShellsBridgeTiles[AREA170_HE_SHELLS_BRIDGE_TILES_ROWS][AREA170_HE_SHELLS_BRIDGE_TILES_BYTES]
                                         [AREA170_HE_SHELLS_BRIDGE_TILES_DIM2];
extern u8       g_AreaHeShellsBridgeCellCodes[AREA170_HE_SHELLS_BRIDGE_CELL_CODES_ROWS]
                                             [AREA170_HE_SHELLS_BRIDGE_CELL_CODES_BYTES];
extern Callback g_AreaHeShellsLiftStepHandlers[AREA170_HE_SHELLS_LIFT_STEP_HANDLERS_COUNT];
extern u8       g_AreaHeShellsLiftPlacements[AREA170_HE_SHELLS_LIFT_PLACEMENTS_BYTES];
/* The row scale bytes the floor quad multiplies by. */
extern u8       g_AreaHeShellsLiftRowScales[AREA170_HE_SHELLS_LIFT_ROW_SCALES_BYTES];
extern Callback g_AreaHeShellsGateStepHandlers[AREA170_HE_SHELLS_GATE_STEP_HANDLERS_COUNT];
extern u32      g_AreaHeShellsGateTiles[AREA170_HE_SHELLS_GATE_TILES_COUNT];
extern s8       g_AreaHeShellsDialGlyphs[AREA170_HE_SHELLS_DIAL_GLYPHS_ROWS][AREA170_HE_SHELLS_DIAL_GLYPHS_BYTES]
                                        [AREA170_HE_SHELLS_DIAL_GLYPHS_DIM2];
extern u8       g_AreaHeShellsDialPhases[AREA170_HE_SHELLS_DIAL_PHASES_BYTES];

extern u8 g_AreaHeShellsReversedDirections[AREA170_HE_SHELLS_REVERSED_DIRECTIONS_BYTES];

void Area_HeShellsDialStart(void);
void Area_HeShellsDialInput(void);
/* func_801F2F48 */
void Area_HeShellsDialApply(void);
void Area_ClearActor(void);
/* func_801F3994 */
void Area_HeShellsSetMap(void);
void Area_HeShellsLiftStart(void);
void Area_ActorAdvanceWhenPartyNear(void);
void Area_SlideScreenX(void);
void Area_ActorAdvanceOutsidePartyCell(void);
void Area_SlideScreenDown16(void);

s32 Area_HeShellsStepHook(s32 x, s32 y);

#endif
