#ifndef OVERLAY_WORLD04_AREA173_14_H
#define OVERLAY_WORLD04_AREA173_14_H

/* The world04/area173/14 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world04.h"
#include "platform/platform.h"

#define AREA173_MYRIA_STATION_TILE_CODE_TABLES_BYTES    16
#define AREA173_CELLS_ROWS                              4
#define AREA173_CELLS_BYTES                             3
#define AREA173_MYRIA_STATION_TILE_STEP_HANDLERS_COUNT  6
#define AREA173_MYRIA_STATION_TILE_CYCLE_Y_BYTES        8
#define AREA173_MYRIA_STATION_DOOR_STEP_HANDLERS_COUNT  8
#define AREA173_MYRIA_STATION_DOOR_PARTS_COUNT          49
#define AREA173_MYRIA_STATION_DOOR_PART_RANGES_COUNT    4
#define AREA173_MYRIA_STATION_PANEL_STEP_HANDLERS_COUNT 5
#define AREA173_MYRIA_STATION_PANEL_CELLS_COUNT         2
#define AREA173_MYRIA_STATION_PANEL_FLAGS_BYTES         4
#define AREA173_MYRIA_STATION_PANEL_SHIFTS_BYTES        4
#define AREA173_MYRIA_STATION_PANEL_OFFSETS_ROWS        3
#define AREA173_MYRIA_STATION_PANEL_OFFSETS_COLS        4
#define AREA173_MYRIA_STATION_PANEL_TILES_ROWS          2
#define AREA173_MYRIA_STATION_PANEL_TILES_COLS          2
#define AREA173_MYRIA_STATION_PANEL_TILES_DIM2          3
#define AREA173_MYRIA_STATION_GATE_STEP_HANDLERS_COUNT  5
#define AREA173_MYRIA_STATION_GATE_SHIFTS_BYTES         4
#define AREA173_PARTY_MEMBER_MESSAGES_COUNT             2

/* The cell code tables the map update copies: two 6-byte runs in the
 * D_801F2C04 data block. */
extern u8 g_AreaMyriaStationTileCodeTables[AREA173_MYRIA_STATION_TILE_CODE_TABLES_BYTES];

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET       0x30
#define ACTOR_SCREEN_X_STEP      0x10
#define ACTOR_SCREEN_X_THRESHOLD 0xC0

/* The per-sprite-row screen scale of the quad's far edge: a signed byte a row. */
#define AREA_ROW_SCALE_OFFSET    0x4C8

/* The current work record and its second halfword table. */

/* The scratchpad cell holding this mode's work pointer. */

#define AREA_PART_PAD_BYTES      2

/* A part row: the base cell and the four corner cell offsets around it. */
typedef struct AreaPart {
    u8  x;                                              /* 0x00 */
    u8  y;                                              /* 0x01 */
    u8  cells[AREA173_CELLS_ROWS][AREA173_CELLS_BYTES]; /* 0x02 */
    u8  pad_0E[AREA_PART_PAD_BYTES];                    /* 0x0E */
    u32 cell;                                           /* 0x10 */
} AreaPart;

ASSERT_OFFSET(AreaPart, cells, 0x02);
ASSERT_OFFSET(AreaPart, cell, 0x10);
ASSERT_SIZE(AreaPart, 0x14);

/* The projected quad's origin: x then y. */

/* The payload's first words: the per-state handler pointers. */
extern PORT(const) Callback g_AreaMyriaStationTileStepHandlers[AREA173_MYRIA_STATION_TILE_STEP_HANDLERS_COUNT];
extern u8 g_AreaMyriaStationTileCycleY[AREA173_MYRIA_STATION_TILE_CYCLE_Y_BYTES];
extern PORT(const) Callback g_AreaMyriaStationDoorStepHandlers[AREA173_MYRIA_STATION_DOOR_STEP_HANDLERS_COUNT];

/* The part rows: the cell pair, four vertex cells and the part word, 20 bytes each. */
extern AreaPart g_AreaMyriaStationDoorParts[AREA173_MYRIA_STATION_DOOR_PARTS_COUNT];

/* Each sweep frame's first and last cell row. */
extern RangeU8 g_AreaMyriaStationDoorPartRanges[AREA173_MYRIA_STATION_DOOR_PART_RANGES_COUNT];
extern PORT(const) Callback g_AreaMyriaStationPanelStepHandlers[AREA173_MYRIA_STATION_PANEL_STEP_HANDLERS_COUNT];

/* The two boards Area_MyriaStationPanelDraw draws: the scroll factor of each mode, the
 * four corner vertex offsets of each of the three runs, and the texture word
 * of each part. */
extern Cell2 g_AreaMyriaStationPanelCells
    [AREA173_MYRIA_STATION_PANEL_CELLS_COUNT]; /* the cell a state lands on, in tile units */
extern u8      g_AreaMyriaStationPanelFlags[AREA173_MYRIA_STATION_PANEL_FLAGS_BYTES];
/* D_801F530C */
extern u8      g_AreaMyriaStationPanelShifts[AREA173_MYRIA_STATION_PANEL_SHIFTS_BYTES];
extern Vec3S16 g_AreaMyriaStationPanelOffsets[AREA173_MYRIA_STATION_PANEL_OFFSETS_ROWS]
                                             [AREA173_MYRIA_STATION_PANEL_OFFSETS_COLS];
extern u32 g_AreaMyriaStationPanelTiles[AREA173_MYRIA_STATION_PANEL_TILES_ROWS][AREA173_MYRIA_STATION_PANEL_TILES_COLS]
                                       [AREA173_MYRIA_STATION_PANEL_TILES_DIM2];
extern PORT(const) Callback g_AreaMyriaStationGateStepHandlers[AREA173_MYRIA_STATION_GATE_STEP_HANDLERS_COUNT];
extern u8 g_AreaMyriaStationGateShifts[AREA173_MYRIA_STATION_GATE_SHIFTS_BYTES];
/* The cell pair a part draw stages, then the drawer's own x and z offsets, as unsigned halfwords. */
/* D_1F800034 viewed unsigned via SPAD_SCREEN_U16 in sys/scratchpad.h. */

/* D_801F5914 */
extern PartyMemberMessages g_PartyMemberMessages[AREA173_PARTY_MEMBER_MESSAGES_COUNT];

/* The mode byte the request handler writes. */

/* Steps the cycling frame timer and copies the frame row at table offset to dest_y every sixth tick. */
#define AREA_CYCLE_FRAME(offset, dest_y)                                                                    \
    SELF(Actor)->timer++;                                                                                   \
    if (SELF(Actor)->timer % 6 == 0) {                                                                      \
        SELF(Actor)->timer = (SELF(Actor)->timer < 24) ? SELF(Actor)->timer : 0;                            \
        Area_MyriaStationCopyRect(g_AreaMyriaStationTileCycleY[(offset) + SELF(Actor)->timer / 6], dest_y); \
    }

/* Sweeps the three Area_MyriaStationDoorDrawPart frames by the step timer and moves to the next step after limit ticks. */
#define AREA_SWEEP_STEP(limit)                  \
    s16* slot;                                  \
    u8   x;                                     \
                                                \
    slot                = &g_ScratchPadScreen2; \
    x                   = SELF(Actor)->timer;   \
    g_ScratchPadScreen3 = 0;                    \
    *slot               = -(x * 8);             \
    Area_MyriaStationDoorDrawPart(0);           \
    *slot = SELF(Actor)->timer * 8;             \
    Area_MyriaStationDoorDrawPart(1);           \
    *slot = 0;                                  \
    Area_MyriaStationDoorDrawPart(2);           \
    SELF(Actor)->timer += 1;                    \
    if (SELF(Actor)->timer >= (limit)) {        \
        SELF(Actor)->timer = 0;                 \
        SELF(Actor)->header.step += 1;          \
    }

void Area_MyriaStationTilesStart(void);
void Area_MyriaStationTilesWait(void);
void Area_MyriaStationTilesStep(void);
void Area_MyriaStationTilesSet(void);
/* func_801F2EF0 */
void Area_MyriaStationTilesCycleOff(void);
/* func_801F2FA8 */
void Area_MyriaStationTilesCycleOn(void);
void Area_MyriaStationDoorStart(void);
void Area_MyriaStationDoorWait(void);
void Area_MyriaStationDoorSlideOut(void);
void Area_MyriaStationDoorHold(void);
void Area_MyriaStationDoorSlideWide(void);
void Area_MyriaStationDoorLift(void);
void Area_MyriaStationDoorReopen(void);
void Area_MyriaStationDoorClose(void);
void Area_MyriaStationPanelPlace(void);
void Area_MyriaStationPanelWaitNear(void);
void Area_MyriaStationPanelOpen(void);
/* func_801F3E4C */
void Area_MyriaStationPanelWaitAway(void);
void Area_MyriaStationPanelClose(void);
/* func_801F4298 */
void Area_MyriaStationGateStart(void);
void Area_MyriaStationGateWaitNear(void);
void Area_SlideScreenX(void);
/* func_801F44B4 */
void Area_MyriaStationGateWaitAway(void);
void Area_SlideScreenDown16(void);
void Area_MyriaStationInit(void);
void Area_MyriaStationShowPartyMessage(void);
void Area_SetSceneMode1(void);
void Area_SkipIfGarr(void);
void UI_MessageShowParty(void);
/* func_801F4A4C */
void Area_MyriaStationPlaceSampleActor(void);
/* func_801F4ADC */
void Area_MyriaStationSpawnEffect9DSlot0(void);
/* func_801F4BB0 */
void Area_MyriaStationSpawnEffect9DSlot1(void);

s32 Area_MyriaStationArriveHook(s32 entry_x, s32 entry_y);

#endif
