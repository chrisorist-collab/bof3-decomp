#ifndef OVERLAY_WORLD03_AREA147_13_H
#define OVERLAY_WORLD03_AREA147_13_H

/* The world03/area147/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"

#define AREA_HONEY_ROOM_DOOR_COUNT       8
#define AREA_HONEY_ROOM_FLOOR_TILE_COUNT 5
#define AREA_HONEY_ROOM_EXITS_BYTES      228
#define AREA_HONEY_ROOM_TILE_RUNS_BYTES  88
#define AREA_HONEY_ROOM_SETUP_BYTES      124
#define AREA_HONEY_ROOM_SCRIPT0_BYTES    4

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

void Area_Update(s32 arg);

/* The global state byte the area update gates on. */

/* The party position in 16.16 fixed point. */
/* The state handler tables the dispatchers index. */
extern u16 g_AreaHoneyRoomDoorHeights[AREA_HONEY_ROOM_DOOR_COUNT];
extern u16 g_AreaHoneyRoomDoorTileOffsets[AREA_HONEY_ROOM_DOOR_COUNT];

/* The payload Area_HoneyRoomDoorStart steps by: x and y cell bytes, the z and screen-x
 * words, and the unk_32 byte indexed by the x cell alone. */
extern Cell2 g_AreaHoneyRoomDoorCells[AREA_HONEY_ROOM_DOOR_COUNT];
extern u8    g_AreaHoneyRoomDoorSortKeys[AREA_HONEY_ROOM_DOOR_COUNT];

/* The part words Area_Update passes to Area_ApplyTileToQuad: the extra quad's word per unk_32
 * row, whose first two bytes also scale the two floor-part quads. */
extern u32 g_AreaHoneyRoomFloorPartTiles[AREA_HONEY_ROOM_FLOOR_TILE_COUNT];

/* The part word each floor-part quad is queued with: the quad's tile adds into the low half. */
#define AREA147_FLOOR_PART_WORD (0x1450u << 16)

void Area_ActorAdvanceOutsidePartyCell(void);
void Area_SlideScreenToEdge(void);
void Area_AdvanceCountdown(void);
void Area_WorldMapAdvanceAreaWhenPartyNear(void);

#define AREA147_STEP_HANDLER_COUNT 5
extern PORT(const) Callback g_AreaStepHandlers[AREA147_STEP_HANDLER_COUNT];

#endif
