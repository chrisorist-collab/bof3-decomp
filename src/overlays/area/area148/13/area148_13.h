#ifndef OVERLAY_WORLD03_AREA148_13_H
#define OVERLAY_WORLD03_AREA148_13_H

/* The world03/area148/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world03.h"
#include "platform/platform.h"

/* The scratchpad work pointer; the dispatch entry bytes select a handler. */

void Area_Update(s32 arg);

/* The active battle-step selector. */

/* The shared flag word the close path clears a bit of. */
/* The scenario state bytes the hit path sets. */

/* The party position in 16.16 fixed point. */

enum {
    AREA148_DOOR_STEP_COUNT        = 5,
    AREA148_DOOR_HEIGHT_COUNT      = 6,
    AREA148_DOOR_SCREEN_X_COUNT    = 6,
    AREA148_DOOR_TILE_OFFSET_COUNT = 5,
    AREA148_DOOR_CELL_COUNT        = 6,
    AREA148_DOOR_SORT_KEY_COUNT    = 8,
    AREA148_FLOOR_PART_TILE_COUNT  = 3,
    AREA148_STEP_HANDLER_COUNT     = 4,
    AREA148_BEAM_DIR_COUNT         = 4,
    AREA148_BEAM_QUAD_COUNT        = 3,
    AREA148_BEAM_QUAD_CORNER_COUNT = 4,
    AREA148_BEAM_QUAD_AXIS_COUNT   = 3,
    AREA148_BEAM_MODE_COUNT        = 3,
    AREA148_EXIT_BYTES             = 144,
    AREA148_UNK2C_BYTES            = 64,
    AREA148_SETUP_STREAM_BYTES     = 192,
    AREA148_SCRIPT_STREAM_BYTES    = 136,
    AREA148_SCRIPT_COUNT           = 6,
    AREA148_SCRIPT14_STREAM_BYTES  = 480,
    AREA148_SCRIPTS14_COUNT        = 20,
    AREA148_SETUP_CHAIN0_BYTES     = 28,
    AREA148_SETUP_CHAIN1_BYTES     = 16,
    AREA148_SETUP_LIST_COUNT       = 2,
    AREA148_DEF_QUAD0_BYTES        = 2200,
    AREA148_DEF_QUAD1_BYTES        = 720,
    AREA148_DEF_ROW_COUNT          = 2,
    AREA148_ROUTE_POINT_BYTES      = 36,
    AREA148_AREA_STEP_COUNT        = 8,
    AREA148_BEAM_COLOR_COUNT       = 4,
    AREA148_BEAM_COLOR_CHANNELS    = 3,
    AREA148_PARTY_MSG_COUNT        = 2,
    AREA148_SCENE_TRIGGER_COUNT    = 1,
};

/* The facing routes the projection reads, one Offset2 per spawn index. */
/* D_80181AC0 */
extern PORT(const) Offset2 g_FacingOffsets[FACING_COUNT];
/* The state handler tables the dispatchers index. */
extern PORT(const) Callback g_CaerXhanLiftDoorStepHandlers[AREA148_DOOR_STEP_COUNT];
/* D_801F4FD8 */
extern u16   g_CaerXhanLiftDoorHeights[AREA148_DOOR_HEIGHT_COUNT];
/* D_801F4FE4 */
extern u16   g_CaerXhanLiftDoorScreenX[AREA148_DOOR_SCREEN_X_COUNT];
/* D_801F4FF0 */
extern s32   g_CaerXhanLiftDoorTileOffsets[AREA148_DOOR_TILE_OFFSET_COUNT];
/* D_801F5004 */
extern Cell2 g_CaerXhanLiftDoorCells[AREA148_DOOR_CELL_COUNT];
/* D_801F5010 */
extern u8    g_CaerXhanLiftDoorSortKeys[AREA148_DOOR_SORT_KEY_COUNT];

/* The part words Area_Update passes to Area_ApplyTileToQuad, one per unk_32 row;
 * the two low bytes of the first word scale the two floor-part quads it draws. */
/* D_801F5018 */
extern u32 g_CaerXhanLiftFloorPartTiles[AREA148_FLOOR_PART_TILE_COUNT];

/* The three part quads Area_LiftBeamDraw draws: their vertex offsets, the scroll
 * factors of each direction, and the texture word of each mode. */
extern s8                  g_CaerXhanLiftBeamDirections[AREA148_BEAM_DIR_COUNT];
/* D_801F5038 */
extern u16                 g_CaerXhanLiftBeamQuads[AREA148_BEAM_QUAD_COUNT][AREA148_BEAM_QUAD_CORNER_COUNT]
                                                  [AREA148_BEAM_QUAD_AXIS_COUNT];
/* D_801F5080 */
extern u32                 g_CaerXhanLiftBeamTiles[AREA148_BEAM_MODE_COUNT][AREA148_BEAM_QUAD_COUNT];
extern u8*                 g_CaerXhanLiftScripts[AREA148_SCRIPT_COUNT];
extern u8                  g_CaerXhanLiftScript14Stream[AREA148_SCRIPT14_STREAM_BYTES];
extern u8*                 g_CaerXhanLiftScripts14[AREA148_SCRIPTS14_COUNT];
extern u8                  g_CaerXhanLiftSetupChain0[AREA148_SETUP_CHAIN0_BYTES];
/* The red, green and blue bytes of each task colour. */
extern u8                  g_CaerXhanLiftBeamColors[AREA148_BEAM_COLOR_COUNT][AREA148_BEAM_COLOR_CHANNELS];
/* D_801F6144 */
extern PartyMemberMessages g_PartyMemberMessages[AREA148_PARTY_MSG_COUNT];
extern SceneTrigger        g_CaerXhanLiftSceneTriggers[AREA148_SCENE_TRIGGER_COUNT];
/* D_801F6160 */
extern PORT(const) Callback g_AreaLiftBeamModeHandlers[AREA148_BEAM_MODE_COUNT];
#define PARTY_TRAIL_PHASE_COUNT    10
#define PARTY_TRAIL_FOLLOWER_COUNT 2
#define PARTY_TRAIL_OFFSET_COUNT   32

/* The two follower trail step indices for one walk phase. */
typedef struct PartyTrailStepPair {
    s8 steps[PARTY_TRAIL_FOLLOWER_COUNT];
} PartyTrailStepPair;

ASSERT_SIZE(PartyTrailStepPair, 2);

/* The trail step of each follower per walk phase, and the cell offset of a
 * trail step by facing block: one winding around the walking leader. */
/* D_801F616C */
extern PartyTrailStepPair g_PartyTrailStep[PARTY_TRAIL_PHASE_COUNT];
/* D_801F6180 */
extern Step2              g_PartyTrailOffset[PARTY_TRAIL_OFFSET_COUNT];

/* The setup step the selector enters. */
/* Area_LiftBeamDraw */
/* func_801F2CA0 */
void Area_LiftDoorStart(void);
void Area_WorldMapAdvanceAreaWhenPartyNear(void);
void Area_SlideScreenToEdge(void);
void Area_ActorAdvanceOutsidePartyCell(void);
void Area_AdvanceCountdown(void);

extern PORT(const) Callback g_AreaStepHandlers[AREA148_STEP_HANDLER_COUNT];

#endif
