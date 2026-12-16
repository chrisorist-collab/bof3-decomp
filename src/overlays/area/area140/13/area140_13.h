#ifndef OVERLAY_WORLD03_AREA140_13_H
#define OVERLAY_WORLD03_AREA140_13_H

/* The world03/area140/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA140_BLOCK_ROOM_GATE_STEP_HANDLERS_COUNT      6
#define AREA140_BLOCK_ROOM_LIFT_STEP_HANDLERS_COUNT      6
#define AREA140_BLOCK_ROOM_LIFT_TRIGGERS_COUNT           3
#define AREA140_BLOCK_ROOM_LIFT_CORNER_OFFSETS_ROWS      3
#define AREA140_BLOCK_ROOM_LIFT_CORNER_OFFSETS_BYTES     4
#define AREA140_BLOCK_ROOM_LIFT_CORNER_OFFSETS_DIM2      3
#define AREA140_BLOCK_ROOM_LIFT_QUADS_ROWS               2
#define AREA140_BLOCK_ROOM_LIFT_QUADS_BYTES              6
#define AREA140_BLOCK_ROOM_LIFT_QUADS_DIM2               4
#define AREA140_BLOCK_ROOM_LIFT_HEIGHTS_COUNT            2
#define AREA140_BLOCK_ROOM_LIFT_TILE_FLAGS_BYTES         4
#define AREA140_BLOCK_ROOM_MOVE_SCRIPTS_COUNT            4
#define AREA140_BLOCK_ROOM_PAD_REMAP_BYTES               16
#define AREA140_BLOCK_ROOM_COUNTDOWN_MODE_HANDLERS_COUNT 3
#define AREA140_BLOCK_ROOM_SPAWN_COORDS_COUNT            4

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */
/* The shared flag word the release path clears a bit of. */
/* The request selector and the bytes the cancel path sets. */

/* The x step of each facing in the resident facing table, and the y step as the
 * second byte. */

/* The state handler tables the dispatchers index. */
extern PORT(const) Callback g_AreaBlockRoomGateStepHandlers[AREA140_BLOCK_ROOM_GATE_STEP_HANDLERS_COUNT];
/* D_801F47DC */
extern PORT(const) Callback g_AreaBlockRoomLiftStepHandlers[AREA140_BLOCK_ROOM_LIFT_STEP_HANDLERS_COUNT];

/* Start cell, facing and initial parameter byte (step) for each block-room actor. */
extern SceneTrigger g_AreaBlockRoomLiftTriggers[AREA140_BLOCK_ROOM_LIFT_TRIGGERS_COUNT];

/* The overlay step the timer enters. */

/* The four corner offsets (x, y, z) of each quad shape, biased by 0x80 in x and y. */
extern s8  g_AreaBlockRoomLiftCornerOffsets[AREA140_BLOCK_ROOM_LIFT_CORNER_OFFSETS_ROWS]
                                           [AREA140_BLOCK_ROOM_LIFT_CORNER_OFFSETS_BYTES]
                                           [AREA140_BLOCK_ROOM_LIFT_CORNER_OFFSETS_DIM2];
/* The six quads of each facing: cell x and y step, shape and tile column. */
extern u8  g_AreaBlockRoomLiftQuads[AREA140_BLOCK_ROOM_LIFT_QUADS_ROWS][AREA140_BLOCK_ROOM_LIFT_QUADS_BYTES]
                                   [AREA140_BLOCK_ROOM_LIFT_QUADS_DIM2];
/* The base height of each facing's quads. */
extern u16 g_AreaBlockRoomLiftHeights[AREA140_BLOCK_ROOM_LIFT_HEIGHTS_COUNT];
/* The tile row of each quad shape. */
extern u8  g_AreaBlockRoomLiftTileFlags[AREA140_BLOCK_ROOM_LIFT_TILE_FLAGS_BYTES];

/* The script index and the mirror flag of each facing pair, read by Area_BlockRoomControlCrane. */
/* D_801F4A6C */
extern ScriptSelectorSpec g_AreaBlockRoomMoveScripts[AREA140_BLOCK_ROOM_MOVE_SCRIPTS_COUNT];
/* D_801F4A74 */
extern u8                 g_AreaBlockRoomPadRemap[AREA140_BLOCK_ROOM_PAD_REMAP_BYTES];
/* D_801F4AC4 */
extern PORT(const) Callback g_AreaBlockRoomCountdownModeHandlers[AREA140_BLOCK_ROOM_COUNTDOWN_MODE_HANDLERS_COUNT];

/* Draws the six semi-transparent quads of a facing around the task, lowered by height. */

/* A cell and facing that sets a scene flag, recolours the cell and may spawn its effect or wait for the party. */
typedef struct Area140Trigger {
    u8 x;
    u8 y;
    u8 facing;
    u8 flag;
    u8 spawn; /* nonzero spawns the effect actor on the cell */
    u8 type;  /* nonzero indexes D_801F4AB4: the cell the party must leave first */
} Area140Trigger;

ASSERT_SIZE(Area140Trigger, 0x06);

/* The trigger cell count Area_BlockRoomCellHook walks. */
#define AREA140_TRIGGER_COUNT 8

/* D_801F4A84 */
extern Area140Trigger g_AreaBlockRoomTriggers[AREA140_TRIGGER_COUNT];
/* The cells a party member's projected position must not touch. */
/* D_801F4AB4 */
extern Vec2U16        g_AreaBlockRoomSpawnCoords[AREA140_BLOCK_ROOM_SPAWN_COORDS_COUNT];

/* func_801F40C0 */
void Area_BlockRoomRunSceneEvent(void);
s32  Area_BlockRoomStepHook(s32 entry_x, s32 entry_y);
/* func_801F4674 */
void Area_BlockRoomEndCraneMode(void);

#endif
