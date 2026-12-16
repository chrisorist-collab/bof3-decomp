/* area060: one source file; the bytes show no boundary inside this image. */
#include "area060_13.h"
#include "hooks/viewport.h"

#define AREA060_EXITS_BYTES           24
#define AREA060_SETUP_STREAM_BYTES    8
#define AREA060_SCRIPTS_COUNT         1
#define AREA060_SCRIPT_14_0_BYTES     8
#define AREA060_SCRIPT_14_1_BYTES     80
#define AREA060_SCRIPT_14_2_BYTES     44
#define AREA060_SCRIPT_14_3_BYTES     56
#define AREA060_SCRIPTS_14_COUNT      4
#define AREA060_CAMERA_SCRIPT_0_BYTES 4
#define AREA060_CAMERA_SCRIPTS_COUNT  1

static void Area_ReservePrimBytes(u8 size);

/* func_801F2C04 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaBridgeBackdropStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2C48 */
MATCH void Area_BridgeBackdropStart(void) {
    g_AreaCameraAngle.vx = -0x340;
    SetGeomOffset(0xA0, 0x90);
    SELF(Actor)->header.step += 1;
}

/* Column `col` of the map bundle's per-cell shade words; index it by a row's first cell. */
#define CELL_COLUMN(col)       ((u32*)(AREA_MAP_BUNDLE + 1) + (col))
/* One cell's shade word: `high` in its two upper bytes and `low` in its two lower ones. */
#define CELL_SHADES(high, low) (((high) << 24) | ((high) << 16) | ((low) << 8) | (low))

/* The map reveal: the scrolling backdrop, the shade band and the cell rows around the target. */
/* func_801F2C90 */
MATCH void Area_BridgeDrawBackdrop(void) {
    POLY_FT4* poly;
    POLY_G4*  quads;
    POLY_G4*  quad;
    RECT*     rect;
    u16*      x_stops;
    u16*      x_next;
    u8        phase;
    s32       i;
    s32       band_offset;
    s32       x;
    s32       col;
    s32       width;
    s32       y;

    rect = GFX_CURSOR(RECT);
    g_GfxPrimCursor += sizeof(RECT);
    rect->x = 0xE0;
    rect->y = 0;
    rect->w = rect->h = 0x20;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), rect);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_MODE));

    poly = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(poly);
    SetShadeTex(poly, 1);
    setXY4(poly, HOOK_VIEWPORT_LEFT(), 0x38, HOOK_VIEWPORT_RIGHT(), 0x38, HOOK_VIEWPORT_LEFT(), 0x58,
           HOOK_VIEWPORT_RIGHT(), 0x58);
    setUV4(poly, 0, 0, 0xFF, 0, 0, 0x40, 0xFF, 0x40);
    poly->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    poly->clut  = getClut(0, 484);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_FT4));

    rect = GFX_CURSOR(RECT);
    g_GfxPrimCursor += sizeof(RECT);
    rect->x = 0;
    rect->y = 0;
    rect->w = rect->h = 0x100;
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), rect);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(DR_MODE));

    for (i = DECOMP_WS_CLOUD_START(); i < 3; i++) {
        poly = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(poly);
        SetShadeTex(poly, 1);
        phase    = g_FrameCount >> 3;
        x        = phase + (i - 1) * 0x100;
        poly->y0 = 0;
        poly->y1 = 0;
        poly->y2 = 0x40;
        poly->y3 = 0x40;
        setUV4(poly, 0, 0, 0xFF, 0, 0, 0x40, 0xFF, 0x40);
        poly->x0    = x;
        poly->x1    = x + 0x100;
        poly->x2    = x;
        poly->x3    = x + 0x100;
        poly->tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 576, 256);
        poly->clut  = getClut(0, 486);
        Area_ReservePrimBytes(sizeof(POLY_FT4));
    }

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_ReservePrimBytes(sizeof(DR_MODE));

    /* The step table's payload: the band's x stops and its top and bottom rows. */
    x_stops     = g_AreaBridgeBackdropStopsX;
    band_offset = -((g_AreaScrollTargetX - 0x2D0000) >> 15);
    x_next      = x_stops + 1;
    quads       = GFX_CURSOR(POLY_G4);
    for (i = 0; i < 4; i++) {
        quad = &quads[i];
        SetPolyG4(quad);
        PSX_SET_SEMI_TRANSPARENT(quad);
        setXY4(quad, DECOMP_WS_LEFT_IF(i == 0, x_stops[i]), 0x40, DECOMP_WS_RIGHT_IF(i == 3, x_next[i]), 0x40,
               DECOMP_WS_LEFT_IF(i == 0, x_stops[i]), g_AreaBridgeBackdropStopsY[i] + band_offset,
               DECOMP_WS_RIGHT_IF(i == 3, x_next[i]), g_AreaBridgeBackdropStopsY[1 + i] + band_offset);
        setRGB0(quad, 0xFF, 0xFF, 0xFF);
        setRGB1(quad, 0xFF, 0xFF, 0xFF);
        setRGB2(quad, 0, 0, 0);
        setRGB3(quad, 0, 0, 0);
        Area_ReservePrimBytes(sizeof(POLY_G4));
    }

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256), NULL);
    Area_ReservePrimBytes(sizeof(DR_MODE));

    for (i = 0; i < 10; i++) {
        s32 row = i + 4;

        y = COORD_INT(g_AreaScrollTargetCoordY);
        for (col = 0x2D; col < 0x31; col++) {
            width                               = AREA_MAP_BUNDLE->width;
            CELL_COLUMN(col)[(y + 3) * width]   = CELL_SHADES(0x20, 0x20);
            CELL_COLUMN(col)[(y + row) * width] = CELL_SHADES(((i + 1) / 2) + 0x20, (i / 2) + 0x20);
        }
    }
    for (i = 0; i < 14; i++) {
        s32 row = i + 4;

        y = COORD_INT(g_AreaScrollTargetCoordY);
        for (col = 0x2D; col < 0x31; col++) {
            width                               = AREA_MAP_BUNDLE->width;
            CELL_COLUMN(col)[(y - 3) * width]   = CELL_SHADES(0x20, 0x20);
            CELL_COLUMN(col)[(y - row) * width] = CELL_SHADES((i / 2) + 0x20, ((i + 1) / 2) + 0x20);
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ReservePrimBytes.inc.c"

/* func_801F3310 */
MATCH static void Area_BridgeSetWalkFlag(void) {
    g_GameFlags |= 0x2000;
}

/* D_801F3330 */
PORT(const)
Callback g_AreaBridgeBackdropStepHandlers[AREA060_BRIDGE_BACKDROP_STEP_HANDLERS_COUNT] = {Area_BridgeBackdropStart,
                                                                                          Area_BridgeDrawBackdrop};

/* D_801F3338 */
u16 g_AreaBridgeBackdropStopsX[AREA060_BRIDGE_BACKDROP_STOPS_X_COUNT] = {0, 60, 160, 260, 320, 0};

/* D_801F3344 */
u8 g_AreaBridgeBackdropStopsY[AREA060_BRIDGE_BACKDROP_STOPS_Y_BYTES] = {90, 87, 85, 87, 90, 0, 0, 5};

u8 g_AreaExits[AREA060_EXITS_BYTES] = {45, 71, 65, 0, 0, 28, 0, 25, 0, 4, 4, 0,
                                       45, 36, 87, 0, 0, 34, 0, 57, 0, 4, 4, 0};

u8 g_AreaSetupStream[AREA060_SETUP_STREAM_BYTES] = {224, 24, 0, 0, 0, 0, 21, 255};

void* g_AreaScripts[AREA060_SCRIPTS_COUNT] = {g_AreaScripts};

u8 g_AreaScript14_0[AREA060_SCRIPT_14_0_BYTES] = {3, 1, 0, 2, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA060_SCRIPT_14_1_BYTES] = {
    13, 47,  0,   83, 0,   40, 95, 14,  82,  0,  0,   253, 145, 0,   28,  159, 228, 32, 24,  227,
    0,  162, 161, 2,  146, 0,  28, 159, 161, 4,  145, 0,   28,  159, 16,  72,  227, 4,  162, 161,
    6,  232, 4,   16, 95,  28, 28, 28,  28,  75, 64,  56,  162, 161, 8,   238, 14,  13, 0,   1,
    31, 29,  227, 5,  95,  95, 95, 227, 6,   95, 95,  95,  160, 9,   161, 99,  239, 0,  0,   0};

u8 g_AreaScript14_2[AREA060_SCRIPT_14_2_BYTES] = {13,  45,  5,  86,  5,   24,  30,  161, 2,  148, 0,   24, 159, 161, 3,
                                                  148, 0,   24, 159, 162, 161, 5,   148, 0,  24,  159, 28, 162, 28,  28,
                                                  28,  161, 7,  153, 0,   28,  159, 162, 31, 29,  161, 99, 239, 0};

u8 g_AreaScript14_3[AREA060_SCRIPT_14_3_BYTES] = {13,  45,  5,   84,  5,   24,  160, 0,   30,  161, 1,   32, 40, 48,
                                                  14,  107, 0,   0,   253, 227, 1,   228, 48,  14,  32,  0,  0,  82,
                                                  227, 2,   162, 228, 40,  14,  65,  0,   0,   253, 228, 32, 24, 31,
                                                  31,  30,  28,  227, 3,   160, 3,   235, 161, 99,  239, 0,  0,  0};

u8* g_AreaScripts14[AREA060_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1, g_AreaScript14_2,
                                                 g_AreaScript14_3};

u8 g_AreaCameraScript0[AREA060_CAMERA_SCRIPT_0_BYTES] = {239, 0, 0, 0};

u8* g_AreaCameraScripts[AREA060_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[1],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       1,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       NULL,
                       Area_BridgeSetWalkFlag};
