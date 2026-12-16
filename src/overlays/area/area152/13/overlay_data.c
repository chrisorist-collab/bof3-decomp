#include "area152_13.h"

#define AREA152_EXIT_BYTES      36
#define AREA152_SETUP_BYTES     24
#define AREA152_SCRIPT_COUNT    1
#define AREA152_SCRIPTS14_BYTES 24
#define AREA152_SCRIPTS14_COUNT 3
#define AREA152_STEP_COUNT      1

/* D_801F4C48 */
WorldMapPoint g_AreaMapPoints[AREA152_MAP_POINT_COUNT] ALIGNED(4) = {
    {0x20, 0x2B, 0x1E, 0x00},
};

static u8 s_AreaDragnierWorldMapExits[AREA152_EXIT_BYTES] ALIGNED(4) = {
    0x1F, 0x1D, 0x93, 0x00, 0x00, 0x3B, 0x80, 0x22, 0x00, 0x01, 0x07, 0x00, 0x24, 0x19, 0x92, 0x00, 0x00, 0x1D,
    0x00, 0x2D, 0x00, 0x01, 0x01, 0x00, 0x30, 0x2B, 0x96, 0x00, 0x00, 0x0B, 0x80, 0x1A, 0x00, 0x01, 0x03, 0x00,
};

static u8 s_AreaDragnierWorldMapSetupStream[AREA152_SETUP_BYTES] ALIGNED(4) = {
    0xE0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xE0, 0x58, 0x00, 0x00, 0x00,
    0x00, 0x00, 0xE0, 0x18, 0x00, 0x23, 0x00, 0x1E, 0x03, 0xFF, 0x00, 0x00,
};

/* D_801F4C88 */
void* g_AreaDragnierWorldMapScripts[AREA152_SCRIPT_COUNT] ALIGNED(4) = {(void*)g_AreaDragnierWorldMapScripts};
/* D_801F4C8C */
u8    g_AreaDragnierWorldMapScripts14Stream[AREA152_SCRIPTS14_BYTES] ALIGNED(4) = {
    0x31, 0x07, 0x00, 0x00, 0xEB, 0xDA, 0xE3, 0x05, 0xA1, 0x0E, 0xA0, 0x00,
    0xFF, 0x00, 0x00, 0x00, 0xE8, 0x02, 0xF2, 0x01, 0x22, 0xA2, 0xEF, 0x00};
/* D_801F4CA4 */
u8* g_AreaDragnierWorldMapScripts14[AREA152_SCRIPTS14_COUNT] ALIGNED(4) = {
    g_AreaDragnierWorldMapScripts14Stream, g_AreaDragnierWorldMapScripts14Stream + 0x4,
    g_AreaDragnierWorldMapScripts14Stream + 0x10};
PORT(const) Callback g_AreaSteps[AREA152_STEP_COUNT] = {UI_MessageClearOnCancel};

/* D_801F4CB4 */
AreaLoad g_AreaLoad = {
    s_AreaDragnierWorldMapSetupStream,
    NULL,
    g_AreaSteps,
    NULL,
    g_AreaDragnierWorldMapScripts,
    g_AreaDragnierWorldMapScripts14,
    &g_AreaDragnierWorldMapScripts14[1],
    &g_AreaDragnierWorldMapScripts14[2],
    s_AreaDragnierWorldMapExits,
    NULL,
    NULL,
    NULL,
    2,
    0,
    1,
    0,
    g_AreaSteps,
    NULL,
    NULL,
    Area_Init,
};
/* D_801F4CF8 */
WorldMapMessageRow g_AreaDragnierWorldMapMessages[WORLD_MAP_MESSAGE_ROWS] ALIGNED(4) = {
    {{150, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}},
    {{146, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2}},
    {{147, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3}}};

/* D_801F4D58 */
PORT(const)
Callback g_AreaDragnierWorldMapCellTypeStepHandlers[AREA152_CELL_TYPE_STEP_COUNT] ALIGNED(4) = {
    (Callback)Area_WorldMapStartScene, (Callback)Area_WorldMapSelectKeyScript, (Callback)Area_WidenActor,
    (Callback)Area_RequestRestartOnEntryChange, (Callback)Area_ActorZoomOut};

/* D_801F4D6C */
PORT(const)
Callback g_AreaDragnierWorldMapModeHandlers[AREA152_MODE_HANDLER_COUNT] ALIGNED(4) = {(Callback)Area_ActorNextStep,
                                                                                      (Callback)Area_UpdateHUD};

/* D_801F4D74 */
PORT(const)
Callback g_AreaDragnierWorldMapStepHandlers[AREA152_STEP_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Area_SlideScreenLeft, (Callback)Area_SlideScreenX, (Callback)Area_Update,
    (Callback)Area_SlideHUDBannerLeft};

/* D_801F4D84 */
PORT(const)
Callback g_AreaDragnierWorldMapSubStepHandlers[AREA152_SUB_STEP_COUNT] ALIGNED(4) = {
    (Callback)Area_SetScreenBottom, (Callback)Area_RaiseHUDBanner, (Callback)Area_CountHUDBannerHold,
    (Callback)Area_StepHUDBannerDown};

/* D_801F4D94 */
u8 g_AreaDragnierWorldMapHUDSpriteCells[AREA_HUD_SPRITE_CELL_BYTES] ALIGNED(4) = {
    0x70, 0x30, 0x00, 0x00, 0x38, 0x10, 0x08, 0x50, 0x38, 0x08, 0x08, 0x60, 0x38, 0x10, 0x08, 0x68, 0x80, 0x18,
    0x00, 0x38, 0x08, 0x18, 0x00, 0x50, 0x08, 0x08, 0x40, 0x50, 0x08, 0x08, 0x48, 0x50, 0x08, 0x08, 0x40, 0x58,
    0x08, 0x08, 0x48, 0x58, 0x08, 0x08, 0x40, 0x60, 0x08, 0x08, 0x48, 0x60, 0x08, 0x08, 0x40, 0x68, 0x08, 0x08,
    0x48, 0x68, 0x08, 0x08, 0x50, 0x50, 0x08, 0x08, 0x58, 0x50, 0x08, 0x08, 0x50, 0x58, 0x08, 0x08, 0x58, 0x58,
    0x08, 0x08, 0x50, 0x60, 0x08, 0x08, 0x58, 0x60, 0x08, 0x08, 0x50, 0x68, 0x08, 0x08, 0x58, 0x68,
};

/* D_801F4DEC */
WorldMapMarker g_AreaDragnierWorldMapHUDMarkers[AREA_HUD_MARKER_COUNT] ALIGNED(4) = {
    {0x0010, 6,  0x00},
    {0x0080, 8,  0x00},
    {0x0020, 10, 0x00},
    {0x0040, 12, 0x00},
    {0x0008, 14, 0x00},
    {0x0004, 18, 0x00},
};

/* D_801F4E04 */
PORT(const)
Callback g_AreaDragnierWorldMapFlockModeHandlers[AREA152_FLOCK_MODE_COUNT] ALIGNED(4) = {
    (Callback)Area_ActorSpawnFlock, (Callback)Area_ActorStartFlying, (Callback)Area_ActorFly};
/* D_801F4E10 */
Vec2U16 g_FlockVelocity[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0,     57344},
    {57344, 0    },
    {0,     8192 },
    {8192,  0    }
};
/* D_801F4E20 */
FlockFacingScript g_FlockScript[FLOCK_FACING_COUNT] ALIGNED(4) = {
    {0x00, 0x00},
    {0x00, 0x01},
    {0x01, 0x00},
    {0x01, 0x01}
};
/* D_801F4E28 */
PORT(const)
Callback g_AreaDragnierWorldMapCellActorModeHandlers[AREA152_CELL_ACTOR_MODE_COUNT] ALIGNED(4) = {
    (Callback)Area_WorldMapStartCellActor, (Callback)Area_StepStreamSetDrawMode};
