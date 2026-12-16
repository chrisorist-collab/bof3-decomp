#ifndef OVERLAY_WORLD03_AREA135_14_H
#define OVERLAY_WORLD03_AREA135_14_H

/* The world03/area135/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "scenario/effect.h"
#include "platform/platform.h"

#define AREA135_DECIMAL_FORMAT_BYTES                   8
#define AREA135_BLACK_SHIP_BEAM_MODE_HANDLERS_COUNT    2
#define AREA135_BLACK_SHIP_MARKERS_MODE_HANDLERS_COUNT 4
#define AREA135_BLACK_SHIP_PANEL_MODE_HANDLERS_COUNT   6
#define AREA135_BLACK_SHIP_GATE_STEP_HANDLERS_COUNT    5
#define AREA135_BLACK_SHIP_EARLY_SPAWN_EXITS_BYTES     376
#define AREA135_BLACK_SHIP_QUEUE_HANDLERS_COUNT        2
#define AREA135_BLACK_SHIP_EARLY_QUEUE_TARGET_XS_BYTES 4
#define AREA135_BLACK_SHIP_WALK_HANDLERS_COUNT         2
#define AREA135_BLACK_SHIP_LIFT_HANDLERS_COUNT         9
#define AREA135_BLACK_SHIP_SPAWN_HANDLERS_COUNT        2

/* The fixed work record the dispatch compares the work pointer against. */
/* The area flag byte the request step sets. */
/* The four party work rows, and the shadow record each party row owns: 0x10
 * bytes, its flag byte first. */

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

/* The shared flag word the close path clears a bit of. */

/* The battle-step selector and the pan word the callers step. */
/* The shared message buffer the setup publishes and its frame extent. */
/* The battle-step selector the close path clears. */
/* The shared flag word the cancel path clears a bit of. */

/* The shared flag byte the request path sets a bit of. */
/* The request selector and the bytes the cancel path sets. */
/* The field mode bytes the height steps test. */
/* The shared camera-position words the view step copies. */
/* The camera seed halfword the request step stores. */

extern char g_AreaDecimalFormat[AREA135_DECIMAL_FORMAT_BYTES];
/* D_80149340 */

/* The state handler tables the dispatchers index. */
extern PORT(const) Callback g_AreaBlackShipBeamModeHandlers[AREA135_BLACK_SHIP_BEAM_MODE_HANDLERS_COUNT];
/* D_801F6200 */
extern PORT(const) Callback g_AreaBlackShipMarkersModeHandlers[AREA135_BLACK_SHIP_MARKERS_MODE_HANDLERS_COUNT];

/* Panel window bounds passed to UI_WindowDrawPanelBox and UI_WindowDrawBoxOutline. */
typedef struct BlackShipPanelBox {
    u16 x; /* 0x00 */
    u16 y; /* 0x02 */
    u16 w; /* 0x04 */
    u16 h; /* 0x06 */
} BlackShipPanelBox;

ASSERT_SIZE(BlackShipPanelBox, 0x8);

extern BlackShipPanelBox g_BlackShipEarlyPanelBox;

/* Places the task at the area focus point and reads the height there. */
/* Draws the cross of lines at a world point, tinted by the task red. */
/* Whether a party member stands at the cell. */

/* D_801F6218 */
extern PORT(const) Callback g_AreaBlackShipPanelModeHandlers[AREA135_BLACK_SHIP_PANEL_MODE_HANDLERS_COUNT];

enum {
    AREA135_PANEL_RECT_COUNT    = 3,
    AREA135_PANEL_UV_COUNT      = 4,
    AREA135_PANEL_UV_FIELDS     = 4,
    AREA135_DEF_ROW_COUNT       = 6,
    AREA135_ENTRY_CELL_COUNT    = 4,
    AREA135_CAMERA_PAN_COUNT    = 16,
    AREA135_OCCUPIED_CELL_COUNT = 4,
    AREA135_SEARCH_SPOT_COUNT   = 4,
    AREA135_SEARCH_SPOT_BYTES   = 13,
    AREA135_TRIGGER_COUNT       = 2,
    AREA135_MARKER_SPAWN_BYTES  = 16
};

extern RECT g_BlackShipEarlyPanelPieceRects[AREA135_PANEL_RECT_COUNT];
/* D_801F6248 */
extern u8   g_BlackShipEarlyPanelPieceUVs[AREA135_PANEL_UV_COUNT][AREA135_PANEL_UV_FIELDS];

/* D_801F6258 */
extern PORT(const) Callback g_AreaBlackShipGateStepHandlers[AREA135_BLACK_SHIP_GATE_STEP_HANDLERS_COUNT];
extern u8             g_BlackShipEarlySpawnExits[AREA135_BLACK_SHIP_EARLY_SPAWN_EXITS_BYTES];
/* D_801F69AC */
extern SceneSampleSet g_BlackShipEarlyDefRows[AREA135_DEF_ROW_COUNT];
/* D_801F6BC0 */
extern u8             g_SceneActorSlot;
/* The part words the box run's floor and wall quads are queued with: the tag in the high half and
 * the first tile of each face in the low. */
#define AREA135_FLOOR_PART_WORD ((0x2350u << 16) | 0x0125u)
#define AREA135_WALL_PART_WORD  ((0x2380u << 16) | 0x0126u)

/* The x and y entry coordinates the request step indexes. */
extern Cell2 g_BlackShipEarlyEntryCells[AREA135_ENTRY_CELL_COUNT];
/* D_801F6AB4 */
extern Cell2 g_BlackShipEarlyAltEntryCells[AREA135_ENTRY_CELL_COUNT];
/* The x/y byte pairs the step compares the position against. */
/* D_801F6B2C */
extern Cell2 g_BlackShipEarlyOccupiedCells[AREA135_OCCUPIED_CELL_COUNT];

/* One authored camera-pan row: the cell the watched actor stands on, the cell
 * the scroll moves to and the direction the actor turns. */
typedef struct Area135CameraPan {
    u8 x;         /* 0x00 */
    u8 y;         /* 0x01 */
    u8 x_half;    /* 0x02 the target x lands half a cell on */
    u8 target_x;  /* 0x03 */
    u8 y_half;    /* 0x04 */
    u8 target_y;  /* 0x05 */
    u8 direction; /* 0x06 */
} Area135CameraPan;

ASSERT_OFFSET(Area135CameraPan, target_x, 0x03);
ASSERT_OFFSET(Area135CameraPan, direction, 0x06);
ASSERT_SIZE(Area135CameraPan, 0x7);

/* D_801F6ABC */
extern Area135CameraPan g_BlackShipEarlyCameraPans[AREA135_CAMERA_PAN_COUNT];

/* D_801F6B34 */
extern PORT(const) Callback g_AreaBlackShipQueueHandlers[AREA135_BLACK_SHIP_QUEUE_HANDLERS_COUNT];
extern u8 g_BlackShipEarlyQueueTargetXs[AREA135_BLACK_SHIP_EARLY_QUEUE_TARGET_XS_BYTES];
/* The overlay's companion steps the wrappers enter. */

/* D_801F6B40 */
extern PORT(const) Callback g_AreaBlackShipWalkHandlers[AREA135_BLACK_SHIP_WALK_HANDLERS_COUNT];
/* D_801F6B48 */
extern PORT(const) Callback g_AreaBlackShipLiftHandlers[AREA135_BLACK_SHIP_LIFT_HANDLERS_COUNT];
/* D_801F6B6C */
extern PORT(const) Callback g_AreaBlackShipSpawnHandlers[AREA135_BLACK_SHIP_SPAWN_HANDLERS_COUNT];
extern u8 g_BlackShipEarlySearchSpotSpawns[AREA135_SEARCH_SPOT_COUNT][AREA135_SEARCH_SPOT_BYTES];

/* func_80159B9C */
/* No prototype: the retail callers pass the words unnarrowed. */
void                         UI_WindowDrawPanelBox();
/* func_80159FA0; no prototype when matching, as above. */
void UI_WindowDrawBoxOutline FAKE_OMIT_PROTO((s32 x, s32 y, u8 width, u8 height));
/* The engine places a work row from a spawn record. */
/* The owner is src/engine/game/00/game_00.h; that header is not visible to this
 * overlay. */

/* D_801F6BA8 */
extern SceneTrigger g_BlackShipEarlyTriggers[AREA135_TRIGGER_COUNT];
/* The party spawn record Actor_SpawnPartyFromDefRow places when the area request returns. */
/* D_801F6BB0 */
extern u8           g_AreaBlackShipMarkerSpawn[AREA135_MARKER_SPAWN_BYTES];

void Area_BlackShipMarkersDraw(void);
void Area_BlackShipMarkersPlaceFirst(void);
void Area_BlackShipMarkersStart(void);
void Area_BlackShipMarkersWait(void);
/* func_801F2CD0 */
void Area_BlackShipBeamStart(void);
/* func_801F2D20 */
void Area_BlackShipBeamDraw(void);
void Area_BlackShipPanelClose(void);
void Area_BlackShipPanelDraw(void);
void Area_BlackShipPanelOpen(void);
void Area_BlackShipPanelStart(void);
void Area_DrawBlackShipPanel(void);
void Area_BlackShipPanelDrawAlt(void);
void Area_BlackShipGateLower(void);
void Area_BlackShipGateRaise(void);
void Area_BlackShipGateStart(void);
void Area_BlackShipGateWaitClose(void);
void Area_BlackShipGateWaitOpen(void);
void Area_BlackShipQueueMoveX(void);
void Area_BlackShipQueueMoveY(void);
void Area_BlackShipCameraLowerStep(void);
void Area_BlackShipLiftRise(void);
void Area_BlackShipSpawnSearchSpot(void);
/* func_801F4C18 */
void Area_BlackShipWalkToCenterX(void);
/* func_801F4D0C */
void Area_BlackShipWalkToY20(void);
/* func_801F4E7C */
void Area_BlackShipLiftCheckOrigin(void);
/* func_801F5020 */
void Area_BlackShipShatterStep(void);
/* func_801F529C */
void Area_BlackShipRunSceneEvent(void);

void Area_StartEvent12(void);
void Area_ShowPlatformActivated(void);
void Area_BlackShipAnswerChoice(void);
void Area_BlackShipFlagFromMenu(void);
void Area_BlackShipResetSelection(void);
void Area_BlackShipRiseInZone(void);
void Area_BlackShipRiseOutsideZone(void);
void Area_BlackShipTakeExit(void);
void Area_BlackShipRouteFromMarker(void);
void Area_BlackShipFollowMarker(void);
void Area_BlackShipFaceLeader(void);
void Area_BlackShipHeldMoveUp(void);
void Area_BlackShipHeldMoveLeft(void);
void Area_BlackShipFallToFloor(void);
void Area_BlackShipFallDeep(void);
void Area_BlackShipBlockCellsOp(void);
void Area_BlackShipFreeCellsOp(void);
void Area_BlackShipFreeCellsOnLeave(void);
void Area_BlackShipBranchOnOccupied(void);
void Area_BlackShipQueueUpdate(void);
void Area_BlackShipWalkUpdate(void);
void Area_BlackShipLiftUpdate(void);
void Area_BlackShipSpawnUpdate(void);
void Area_BlackShipSpawnAtLeader(void);
void Area_BlackShipInit(void);

#endif
