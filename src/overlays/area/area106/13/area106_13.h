#ifndef OVERLAY_WORLD02_AREA106_13_H
#define OVERLAY_WORLD02_AREA106_13_H

/* The world02/area106/13 overlay: one file per split function
 * and its data. Only this image includes the file. */

#include "overlays/area/worlds/world02.h"

enum {
    AREA106_RING_HEIGHT_COUNT  = 28,
    AREA106_WATER_DEPTH_COUNT  = 28,
    AREA106_WATER_HEIGHT_COUNT = 16,
    AREA106_TILE_COUNT         = 4,
    AREA106_CORNER_COUNT       = 4,
    AREA106_TILE_ORDER_COUNT   = 8,
    AREA106_WATER_ROW_COUNT    = 3,
    AREA106_WATER_COORD_COUNT  = 3,
    AREA106_EXIT_BYTES         = 144,
    AREA106_SETUP_BYTES        = 88,
    AREA106_SCRIPT_BYTES       = 144
};

/* D_801F3E90 */
extern u8 g_AreaTidalCavesInnerRingHeights[AREA106_RING_HEIGHT_COUNT];
/* D_801F3EBC */
extern u8 g_AreaTidalCavesInnerWaterDepths[AREA106_WATER_DEPTH_COUNT];
/* D_801F3ED8 */
extern u8 g_AreaTidalCavesInnerWaterHeights[AREA106_WATER_HEIGHT_COUNT];

#define AREA106_FLAG_CELL_COUNT 4

/* The cell the scene-flag pair selects. */
extern Cell2 g_AreaTidalCavesInnerFlagCells[AREA106_FLAG_CELL_COUNT];

/* The four corner vectors RotTransPers4 projects; g_ScratchPadVectors forwards. */

/* The corner x, y and signed depth bytes of the four tiles a quad call draws, the
 * tile ids it walks, and the part word and depth scale of each tile. */
/* A tile corner: x and y and depth, in 128ths of a cell. */
typedef struct Area106Corner {
    u8 x;
    u8 y;
    u8 depth;
} Area106Corner;

ASSERT_SIZE(Area106Corner, 0x3);

/* D_801F3EE8 */
extern Area106Corner g_AreaTidalCavesInnerRingCorners[AREA106_TILE_COUNT][AREA106_CORNER_COUNT];
/* D_801F3F18 */
extern u8            g_AreaTidalCavesInnerTileOrder[AREA106_TILE_ORDER_COUNT];
/* D_801F3F20 */
extern u32           g_AreaTidalCavesInnerTileWords[AREA106_TILE_COUNT];
/* D_801F3F30 */
extern s8            g_AreaTidalCavesInnerTileDepthScales[AREA106_TILE_COUNT];

/* The quad corner rows: four corners of x, y and depth bytes each. */
/* D_801F3F34 */
extern u8 g_AreaTidalCavesInnerWaterCorners[AREA106_WATER_ROW_COUNT][AREA106_CORNER_COUNT][AREA106_WATER_COORD_COUNT];

/* The quad part word: the tag in the high half, the tile in the low half. */
#define AREA106_QUAD_PART_WORD ((0xBB00u << 16) | 0x9120u)

/* The bits of a tile word a depth-scaled offset may change. */
#define AREA106_TILE_WORD_MASK (0xFFF8u << 16)

/* The ring centre x and y Area_TidalCavesInnerDrawRippleRings keeps on the scratchpad, read back as unsigned halfwords. */
/* D_1F800034[0..1] declared in sys/scratchpad.h. */

void Area_TidalCavesInnerRingStart(void);
/* func_801F2CB4 */
void Area_TidalCavesInnerRingWait(void);
void Area_TidalCavesInnerRingTurn(void);
void Area_TidalCavesInnerRingHold(void);
/* func_801F38E8 */
void Area_TidalCavesInnerTriggerRing(void);
void Area_PlaceByFlags(void);
void Area_PlaceByFlagPair(void);
/* func_801F3B4C */
void Area_TidalCavesInnerSwitchEvent(void);

s32 Area_TidalCavesInnerStepHook(s32 entry_x, s32 entry_y);

#define AREA106_STEP_HANDLER_COUNT 4
extern PORT(const) Callback g_AreaStepHandlers[AREA106_STEP_HANDLER_COUNT];

#endif
