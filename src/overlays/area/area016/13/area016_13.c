#include "area016_13.h"
#include "overlays/area/shared/world_cloud.h"

#define AREA016_EXITS_BYTES        276
#define AREA016_TILE_RUNS_BYTES    16
#define AREA016_SETUP_STREAM_BYTES 168
#define AREA016_SCRIPTS_COUNT      1
#define AREA016_STEPS_COUNT        1

/* area016: the overlay's own code, ahead of the first recurring or proven edge. */

/* Declared file-locally: this module's shared header omits the byte; sibling
 * overlays' area016_13.h declare it s8. */
#include "overlays/area/shared/UI_MessageClearOnCancel.inc.c"

#include "overlays/area/shared/Area_ShowWorldMapSpot.inc.c"

/* func_801F2C38 */
MATCH void Fishing_ShowLocation(void) {
    AREA_SHOW_WORLDMAP_SPOT_STRIDED(g_AreaRegionMessages, 9, g_AreaMapPoints, g_AreaFishingSpots, g_AreaFishingSpotFish,
                                    3, 5, 5, g_AreaManilloName);
}

/* func_801F2EEC */
#include "overlays/area/shared/Area_StepByCellCode.inc.c"

/* area016: code that recurs in other area overlays. */

#include "overlays/area/shared/Area_InitSceneSpriteActor.inc.c"

/* The screen slide, zoom and HUD banner routines shared by the area overlays. */

#define AREA_WORLD_MAP_KEYS g_AreaYraalWorldMapKeys
#include "overlays/area/shared/Area_SelectWorldMapKeyScript.inc.c"

static void Area_SetScreenOrigin(void);
static void Area_DrawGradientDiamond(s16 x, s16 y);
static void Area_RunStep(void);
static void Area_UpdateSubStepByWork0(void);

#include "overlays/area/shared/Area_RestartOnEntry.inc.c"

#include "overlays/area/shared/Area_ActorZoomOut.inc.c"

#include "overlays/area/shared/Area_SetScreenOrigin.inc.c"

/* func_801F341C */
MATCH static void Area_RunScreenMode(void) {
    SYS_DISPATCH_BYTE(g_AreaScreenModeHandlers, SELF(Actor)->header.mode);
}

#include "overlays/area/shared/Area_ActorNextStep.inc.c"

#include "overlays/area/shared/Area_RunStepAndSubStep.inc.c"

/* func_801F34C8 */
#include "overlays/area/shared/Area_RunStep.inc.c"

#include "overlays/area/shared/Area_SlideScreenLeft.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_UpdateBanner.inc.c"

/* func_801F368C */
#include "overlays/area/shared/Area_UpdateSubStepByWork0.inc.c"

#include "overlays/area/shared/Area_SetScreenBottom.inc.c"

#include "overlays/area/shared/Area_PanelSteps.inc.c"

#include "overlays/area/shared/Area_DrawHUDParts.inc.c"

/* The flock of birds and the world map clouds shared by the area overlays. */

/* Holds the text stream's offset in the 0x80010000 block. */

/* func_801F40C4 */
MATCH void Area_DrawHUDValue(s16 x, s16 y) {
    if ((g_AreaDrawFlags & (AREA_DRAW_SORTED_RECORDS | AREA_DRAW_NEGATIVE_DEPTH | AREA_DRAW_APPEND_ACTOR_PRIMITIVES |
                            AREA_DRAW_APPEND_AREA_PRIMITIVES)) == 0) {
        return;
    }
    Area_DrawHUDSprite(x, y, 4);
    Area_DrawHUDSprite((s16)(x + 0x80), y, 5);
    UI_TextDraw(x + 4, y + 4, UI_TEXT_NORMAL, TEXT_LENGTH_MAX, (u8*)AREA_MESSAGE_TABLE + g_TextArenaOffset4);
}

/* func_801F4178 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaFlockModeHandlers, SELF(Actor)->header.mode);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_Flock.inc.c"

/* func_801F45CC */
#include "overlays/area/shared/Area_UpdateMode2.inc.c"

/* Each access reloads the work cell: the stores go through its pointer, which
 * the compiler must assume may alias the cell. */

#include "overlays/area/shared/Area_StartCellActor.inc.c"

/* func_801F4610 */
MATCH void Area_InitMapMarker(void){
    AREA_START_MAP_POINT_ACTOR(g_AreaMapPoints)
}
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StepStreamSetDrawMode.inc.c"

#include "overlays/area/shared/Area_WorldMapUpdateCloudsBody.inc.c"

/* func_801F4768 */
MATCH static void Area_UpdateMapCloud(void){AREA_WORLDMAP_UPDATE_CLOUDS_BODY(g_WorldMapCloudTexture.u_origin,
                                                                             g_WorldMapCloudTexture.v_origin,
                                                                             g_WorldMapCloudTexture.cell_size)}

/* D_801F4D7C */
WorldMapKey g_AreaYraalWorldMapKeys[AREA016_YRAAL_WORLD_MAP_KEYS_COUNT] = {
    {0x0017, 0x08, 0x00},
    {0x0003, 0x06, 0x00},
    {0x0000, 0x04, 0x00},
    {0x000D, 0x05, 0x00},
    {0x0012, 0x0A, 0x00},
    {0x005F, 0x02, 0x00},
    {0x0046, 0x09, 0x00},
    {0x0024, 0x02, 0x00},
    {0x003D, 0x02, 0x00},
};

/* The first three rows are the fishing spots: x, y, the fishing area (AREA_ID_FISHING_YRAAL) and the spot selector
 * Fishing_ShowLocation matches against D_801F50E4; it walks the rows until x and y equal the party cell. func_801F4610
 * marks the cell of the row chosen by the work byte 0x0B. The rows after them hold other records at the same stride
 * (the stage readers and map scripts); none is proven to be a node or link graph. */
/* D_801F4DA0 */
WorldMapPoint g_AreaMapPoints[AREA016_MAP_POINTS_COUNT] = {
    {0x27, 0x2C, 0x1E, 0x00},
    {0x30, 0x24, 0x1E, 0x01},
    {0x23, 0x31, 0x1E, 0x0B},
};

u8 g_AreaExits[AREA016_EXITS_BYTES] = {
    0x12, 0x15, 0x17, 0x00, 0x00, 0x4A, 0x80, 0x41, 0x00, 0x01, 0x07, 0x00, 0x1B, 0x14, 0x03, 0x00, 0x80, 0x17, 0x00,
    0x02, 0x00, 0x01, 0x05, 0x00, 0x1F, 0x1B, 0x03, 0x00, 0x00, 0x38, 0x00, 0x25, 0x00, 0x01, 0x07, 0x00, 0x16, 0x18,
    0x03, 0x00, 0x00, 0x02, 0x00, 0x0B, 0x00, 0x01, 0x03, 0x00, 0x27, 0x1E, 0x00, 0x00, 0x00, 0x02, 0x00, 0x14, 0x00,
    0x01, 0x03, 0x00, 0x29, 0x1C, 0x00, 0x00, 0x80, 0x15, 0x00, 0x02, 0x00, 0x02, 0x05, 0x00, 0x2B, 0x1E, 0x00, 0x00,
    0x00, 0x26, 0x80, 0x18, 0x01, 0x02, 0x07, 0x00, 0x2F, 0x1E, 0x0D, 0x00, 0x00, 0x02, 0x80, 0x1F, 0x00, 0x01, 0x03,
    0x00, 0x33, 0x1E, 0x0D, 0x00, 0x00, 0x4C, 0x80, 0x22, 0x00, 0x01, 0x07, 0x00, 0x38, 0x1E, 0x12, 0x00, 0x00, 0x02,
    0x80, 0x1B, 0x00, 0x01, 0x03, 0x00, 0x3A, 0x1C, 0x12, 0x00, 0x80, 0x1F, 0x00, 0x03, 0x00, 0x02, 0x05, 0x00, 0x3A,
    0x20, 0x12, 0x00, 0x80, 0x1F, 0x00, 0x4C, 0x00, 0x02, 0x01, 0x00, 0x14, 0x12, 0x5F, 0x00, 0x00, 0x02, 0x80, 0x11,
    0x00, 0x01, 0x03, 0x00, 0x16, 0x14, 0x5F, 0x00, 0x80, 0x3C, 0x00, 0x50, 0x00, 0x01, 0x01, 0x00, 0x39, 0x38, 0x46,
    0x00, 0x00, 0x38, 0x80, 0x2F, 0x00, 0x01, 0x07, 0x00, 0x36, 0x3B, 0x46, 0x00, 0x80, 0x16, 0x00, 0x3A, 0x00, 0x01,
    0x01, 0x00, 0x2C, 0x31, 0x24, 0x00, 0x00, 0x14, 0x00, 0x19, 0x00, 0x04, 0x01, 0x00, 0x2C, 0x32, 0x24, 0x00, 0x00,
    0x14, 0x00, 0x19, 0x01, 0x02, 0x01, 0x00, 0x2E, 0x35, 0x24, 0x00, 0x00, 0x14, 0x00, 0x19, 0x00, 0x02, 0x01, 0x00,
    0x30, 0x32, 0x24, 0x00, 0x00, 0x14, 0x00, 0x19, 0x01, 0x03, 0x01, 0x00, 0x25, 0x27, 0x3D, 0x00, 0x00, 0x2C, 0x00,
    0x13, 0x01, 0x01, 0x07, 0x00, 0x3A, 0x16, 0x2D, 0x00, 0x00, 0x29, 0x00, 0x3D, 0x00, 0x02, 0x01, 0x00, 0x19, 0x3B,
    0x73, 0x00, 0x00, 0x41, 0x00, 0x2B, 0x00, 0x01, 0x07, 0x00,
};

u8 g_AreaTileRuns[AREA016_TILE_RUNS_BYTES] = {
    0x23, 0x1B, 0x87, 0x01, 0x02, 0x80, 0x01, 0x00, 0x39, 0x24, 0x87, 0x01, 0x03, 0x80, 0x01, 0x00,
};

u8 g_AreaSetupStream[AREA016_SETUP_STREAM_BYTES] = {
    0xE0, 0x18, 0x00, 0x0A, 0x00, 0x00, 0x02, 0xE0, 0x18, 0x00, 0x14, 0x00, 0x14, 0x03, 0xE0, 0x18, 0x00, 0x1C, 0x00,
    0x28, 0x03, 0xE0, 0x18, 0x00, 0x23, 0x00, 0x1E, 0x02, 0xE0, 0x18, 0x00, 0x37, 0x00, 0x46, 0x03, 0xE0, 0x18, 0x00,
    0x46, 0x00, 0x32, 0x02, 0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x16, 0x00, 0x0A, 0x00, 0x00, 0x00, 0xE0,
    0x0E, 0x00, 0x27, 0x00, 0x2E, 0x00, 0xE0, 0x0E, 0x00, 0x30, 0x00, 0x26, 0x01, 0xE0, 0x0E, 0x00, 0x23, 0x00, 0x2F,
    0x02, 0xE0, 0x58, 0x00, 0x00, 0x00, 0x00, 0x00, 0xF0, 0x00, 0x01, 0x15, 0x00, 0x52, 0x00, 0x03, 0x03, 0x00, 0x3A,
    0x00, 0x1E, 0x06, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFE, 0xF0, 0x00, 0x02, 0xF1, 0x02, 0x20, 0x15, 0x00, 0x52, 0x00,
    0x03, 0x03, 0x00, 0x3A, 0x00, 0x1E, 0x06, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFE, 0xFE, 0xF0, 0x00, 0x08, 0x15, 0x00,
    0x52, 0x00, 0x03, 0x03, 0x01, 0x3A, 0x00, 0x1E, 0x06, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFE, 0x15, 0x00, 0x52, 0x00,
    0x03, 0x03, 0x00, 0x38, 0x00, 0x39, 0x06, 0x00, 0x00, 0x01, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00,
};

u8* g_AreaScripts[AREA016_SCRIPTS_COUNT] = {(u8*)g_AreaScripts};

PORT(const) Callback g_AreaSteps[AREA016_STEPS_COUNT] = {UI_MessageClearOnCancel};

/* D_801F4F80 */
AreaLoad g_AreaLoad = {
    g_AreaSetupStream,
    NULL,
    g_AreaSteps,
    NULL,
    g_AreaScripts,
    NULL,
    NULL,
    NULL,
    g_AreaExits,
    NULL,
    NULL,
    g_AreaTileRuns,
    22,
    1,
    1,
    0,
    g_AreaSteps,
    NULL,
    NULL,
    NULL,
};

/* Key rows: column 0 is matched against g_GameEntryAreaId, columns 1-15 are the
 * values. */
/* D_801F4FC4 */
u16 g_AreaRegionMessages[AREA016_REGION_MESSAGES_ROWS][AREA016_REGION_MESSAGES_COLS] = {
    {3,  5,  5,  5,  5,  5,  5,  5,  13, 5,  5,  5,  5,  5,  5,  5 },
    {95, 6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6,  6 },
    {23, 7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7,  7 },
    {0,  8,  8,  8,  8,  8,  8,  8,  8,  14, 14, 14, 14, 14, 14, 14},
    {13, 9,  9,  9,  9,  9,  9,  9,  9,  15, 15, 15, 15, 15, 15, 15},
    {18, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10},
    {70, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11},
    {36, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12},
    {61, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16},
};

/* Item pool: 0x00/0x01 record selectors and "Manillo" text. */
/* D_801F50E4 */
u8 g_AreaFishingSpots[AREA016_FISHING_SPOTS_BYTES] = {
    0x00, 0x00, 0x01, 0x04, 0xFF, 0x01, 0x01, 0x02, 0x03, 0x16, 0x0B, 0x02, 0x03, 0x08, 0xFF, 0x00,
};
/* D_801F50F4 */
u8 g_AreaManilloName[AREA016_MANILLO_NAME_BYTES] = "Manillo";

/* Step handlers. */
/* D_801F5100 */
PORT(const)
Callback g_AreaCellCodeStepHandlers[AREA016_CELL_CODE_STEP_HANDLERS_COUNT] = {
    Area_InitSceneSpriteActor, Area_SelectWorldMapKeyScript, Area_WidenActor, Area_RequestRestartOnEntryChange,
    Area_ActorZoomOut,
};

/* D_801F5114 */
PORT(const)
Callback g_AreaScreenModeHandlers[AREA016_SCREEN_MODE_HANDLERS_COUNT] = {
    Area_ActorNextStep,
    Area_RunStepAndSubStep,
};

/* Shared code, placed here for link order. */
#include "overlays/area/shared/g_AreaStepHandlers.inc.c"

/* D_801F512C */
PORT(const)
Callback g_AreaSubStepHandlers[AREA016_SUB_STEP_HANDLERS_COUNT] = {
    Area_SetScreenBottom,
    Area_RaiseHUDBanner,
    Area_HoldHUDBanner,
    Area_LowerHUDBanner,
};

/* Sprite cells: w, h, u0, v0 per sprite id. */
/* D_801F513C */
u8 g_AreaHUDSpriteCells[AREA016_HUD_SPRITE_CELLS_BYTES] = {
    112, 48, 0,  0,  56, 16, 8,  80,  56, 8,  8,  96,  56, 16, 8,  104, 128, 24,  0,  56, 8,  24,
    0,   80, 8,  8,  64, 80, 8,  8,   72, 80, 8,  8,   64, 88, 8,  8,   72,  88,  8,  8,  64, 96,
    8,   8,  72, 96, 8,  8,  64, 104, 8,  8,  72, 104, 8,  8,  80, 80,  8,   8,   88, 80, 8,  8,
    80,  88, 8,  8,  88, 88, 8,  8,   80, 96, 8,  8,   88, 96, 8,  8,   80,  104, 8,  8,  88, 104,
};

/* Panel markers selected by the controller bits. */
/* clang-format off */
/* D_801F5194 */
WorldMapMarker g_AreaHUDMarkers[AREA016_HUD_MARKERS_COUNT] = {
    {0x0010, 6, 0x00},
    {0x0080, 8, 0x00},
    {0x0020, 10, 0x00},
    {0x0040, 12, 0x00},
    {0x0008, 14, 0x00},
    {0x0004, 18, 0x00},
};

/* clang-format on */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/g_AreaFlockModeHandlers.inc.c"

/* Spawn offsets selected by the work byte at +0x08. */
/* D_801F51B8 */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] = {
    {0,                    SPAWN_OFFSET_BACK   },
    {SPAWN_OFFSET_BACK,    0                   },
    {0,                    SPAWN_OFFSET_FORWARD},
    {SPAWN_OFFSET_FORWARD, 0                   },
};

/* D_801F51C8 */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};

/* D_801F51D0 */
PORT(const)
Callback g_AreaMode2ModeHandlers[AREA016_MODE_2_MODE_HANDLERS_COUNT] = {
    Area_InitMapMarker,
    Area_StepStreamSetDrawMode,
};

/* D_801F51D8 */
WorldCloudTexture g_WorldMapCloudTexture = {
    {0, 80, 0, 0},
    {160, 192, 0, 0},
    {10, 12},
};
