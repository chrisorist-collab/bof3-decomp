#ifndef OVERLAY_WORLD02_AREA096_13_H
#define OVERLAY_WORLD02_AREA096_13_H

/* The world02/area096/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

#define AREA096_FLOOR_TILE_CELLS_COUNT 16

/* The cell each of the payload's fifteen quads is drawn at. */
/* D_801F3624 */
extern AreaQuadCell g_AreaFloorTileCells[AREA096_FLOOR_TILE_CELLS_COUNT];

/* The payload's fifteen quad cells, three bytes each. */
#define AREA_PAYLOAD_QUAD_COUNT 15

/* The quad part word: the tag in the high half, the tile in the low half. */
#define AREA_QUAD_PART_WORD     ((0xB600u << 16) | 0xB102u)

void Area_FloorTilesCountdown(void);
void Area_FloorTilesStart(void);
void Area_FloorTilesWait(void);
void Area_SweepDepthStep(void);

/* func_801F3078 */
void Area_RewindCursorForSpawnedActor(void);
/* func_801F3188 */
void Area_MountGlausSpawnBoulder(void);
/* func_801F32FC */
void Area_StepToGround(void);
void Area_StartDirectionalScript(Actor* actor);
void Area_TurnAtCell(void);
void Area_ToggleCellCode(void);
void Area_FlipStoredActorFacingX(void);
void Area_UpdateCameraHeight(void);

#define AREA096_STEP_HANDLER_COUNT 4
extern PORT(const) Callback g_AreaStepHandlers[AREA096_STEP_HANDLER_COUNT];

#endif
