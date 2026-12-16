/* area080: one source file; the bytes show no boundary inside this image. */
#include "hooks/viewport.h"
#include "area080_13.h"

static u16            s_AreaContestGarrChoiceMessages2[AREA080_CHOICE_COUNT];
static AreaRing*      s_AreaContestRing;
static AreaSparkSlot* s_AreaContestSparkCursor;

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(80);

static void  Area_ClearSparks(void);
static void  Area_ProjectRing(AreaRing* ring);
static void  Area_ContestRingDraw(AreaRing* ring);
static void  Area_ContestSparksStep(void);
static void  Area_ContestSparkEmit(void);
static void  Area_ContestRingDrawCone(AreaRing* ring);
static void* Area_FindFreeSpark(void);

/* area080's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaContestGarrRingModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_ContestRingStart(void) {
    Actor*    work;
    AreaRing* ring;

    work = SELF(Actor);
    WorldPos_Copy(&work->pos, &D_80146954);

    ring              = AREA_WORK_AS(AreaRing);
    s_AreaContestRing = ring;
    setVector(&ring->base, work->pos.x.fixed, work->pos.y.fixed, work->pos.z.fixed + TO_COORD(2048));
    setVector(&ring->center, work->pos.x.fixed, work->pos.y.fixed, work->pos.z.fixed);
    ring->cone_shade = 32;
    ring->band_shade = 0;
    ring->radius     = 0;

    Area_ClearSparks();

    SELF(Actor)->timer = AREA_RING_STEP_FRAMES;
    SELF(Actor)->header.mode += 1;
}

/* func_801F2D34 */
MATCH static void Area_ContestRingFadeIn(void) {
    u8 remaining;

    s_AreaContestRing->band_shade += 3;
    Area_ProjectRing(s_AreaContestRing);
    Area_ContestRingDraw(s_AreaContestRing);
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        Area_ClearSparks();
        SELF(Actor)->timer = 120;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2DE0 */
MATCH static void Area_ContestRingSparks(void) {
    u8 remaining;

    Area_ProjectRing(s_AreaContestRing);
    Area_ContestRingDraw(s_AreaContestRing);
    Area_ContestSparksStep();
    Area_ContestSparkEmit();
    remaining          = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = remaining;
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = 30;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2E7C */
MATCH static void Area_ContestRingWiden(void) {
    s16 radius;
    u8  timer;

    radius                    = s_AreaContestRing->radius + 0x30;
    s_AreaContestRing->radius = radius;
    if (radius > 384) {
        s_AreaContestRing->radius = 384;
    }
    Area_ProjectRing(s_AreaContestRing);
    Area_ContestRingDraw(s_AreaContestRing);
    Area_ContestRingDrawCone(s_AreaContestRing);
    Area_ContestSparksStep();
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if ((timer & BYTE_MASK) == 0) {
        SELF(Actor)->timer = 120;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2F50 */
MATCH static void Area_ContestRingFollow(void) {
    u8 remaining;

    setVector(&s_AreaContestRing->center, D_80146954.x.fixed, D_80146954.y.fixed, D_80146954.z.fixed);
    Area_ProjectRing(s_AreaContestRing);
    Area_ContestRingDraw(s_AreaContestRing);
    Area_ContestRingDrawCone(s_AreaContestRing);
    Area_ContestSparksStep();
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = AREA_RING_STEP_FRAMES;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F3018 */
MATCH static void Area_ContestRingFadeOut(void) {
    u8 remaining;

    s_AreaContestRing->band_shade -= 3;
    Area_ProjectRing(s_AreaContestRing);
    Area_ContestRingDraw(s_AreaContestRing);
    Area_ContestRingDrawCone(s_AreaContestRing);
    Area_ContestSparksStep();
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        Actor_Clear();
    }
}

#include "overlays/area/area080/13/Area_ProjectRing.h"

/* Fill the screen above and below the ring with its band shade and draw the
 * band between each pair of ring points. */
/* func_801F31A0 */
MATCH static void Area_ContestRingDraw(AreaRing* ring) {
    POLY_F4* poly;
    TILE*    tile;
    u8       shade;
    s16      top;
    s16      bottom;
    u8       i;
    u8       j;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));

    top    = 0;
    bottom = 0xF0;
    i      = 0;
    do {
        j = (i + 1) & (AREA_RING_POINTS - 1);
        if (top < ring->screen[i].vy) {
            top = ring->screen[i].vy;
        }
        if (ring->screen[i].vy < bottom) {
            bottom = ring->screen[i].vy;
        }

        poly = GFX_CURSOR(POLY_F4);
        SetPolyF4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        poly->x0 = ring->screen[i].vx;
        poly->y0 = poly->y1 = ring->screen[i].vy;
        poly->x2            = ring->screen[j].vx;
        poly->y2 = poly->y3 = ring->screen[j].vy;
        if (ring->screen_center.vx < (ring->screen[i].vx + ring->screen[j].vx) >> 1) {
            poly->x3 = HOOK_VIEWPORT_RIGHT();
            poly->x1 = HOOK_VIEWPORT_RIGHT();
        } else {
            poly->x3 = HOOK_VIEWPORT_LEFT();
            poly->x1 = HOOK_VIEWPORT_LEFT();
        }
        shade    = ring->band_shade;
        poly->b0 = shade;
        poly->g0 = shade;
        poly->r0 = shade;
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F4));
        i++;
    } while (i < AREA_RING_POINTS);

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, HOOK_VIEWPORT_LEFT(), 0);
    setWH(tile, HOOK_VIEWPORT_WIDTH(), bottom);
    shade    = ring->band_shade;
    tile->b0 = shade;
    tile->g0 = shade;
    tile->r0 = shade;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));

    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, HOOK_VIEWPORT_LEFT(), top);
    setWH(tile, HOOK_VIEWPORT_WIDTH(), 0xF0 - top);
    shade    = ring->band_shade;
    tile->b0 = shade;
    tile->g0 = shade;
    tile->r0 = shade;
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801F33DC */
MATCH static void Area_ContestRingDrawCone(AreaRing* ring) {
    POLY_F3* poly;
    u8       shade;
    u8       i;
    u8       j;
    s16      winding;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    for (i = 0; i < AREA_RING_POINTS; i++) {
        j       = (i + 1) & (AREA_RING_POINTS - 1);
        winding = MATH_TriangleWinding((Pos2*)&ring->screen_base, (Pos2*)&ring->screen[i], (Pos2*)&ring->screen[j]);
        if (winding > 0) {
            poly = GFX_CURSOR(POLY_F3);
            SetPolyF3(poly);
            PSX_SET_SEMI_TRANSPARENT(poly);
            setXY3(poly, ring->screen_base.vx, ring->screen_base.vy, ring->screen[i].vx, ring->screen[i].vy,
                   ring->screen[j].vx, ring->screen[j].vy);
            shade    = ring->cone_shade;
            poly->b0 = shade;
            poly->g0 = shade;
            poly->r0 = shade;
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F3));
        }
    }
}

/* func_801F352C */
MATCH static void Area_DrawSpark(AreaSparkSlot* spark) {
    CVECTOR  color;
    CVECTOR  delta;
    MATRIX   camera;
    LINE_F2* line;
    POLY_G4* poly;
    s8       i;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Camera_SetMatrix(&camera);
    i = 2;
    do {
        spark->origin_trail[i + 1] = spark->origin_trail[i];
        spark->pos_trail[i + 1]    = spark->pos_trail[i];
        i--;
    } while (i >= 0);
    Camera_ProjectPoint(&spark->origin.x.fixed, &spark->origin_trail[0]);
    Camera_ProjectPoint(&spark->pos.x.fixed, &spark->pos_trail[0]);

    delta = spark->color;
    color = delta;
    delta.r >>= 2;
    delta.g >>= 2;
    delta.b >>= 2;

    line = GFX_CURSOR(LINE_F2);
    SetLineF2(line);
    PSX_SET_SEMI_TRANSPARENT(line);
    setXY2(line, spark->origin_trail[0].vx, spark->origin_trail[0].vy, spark->pos_trail[0].vx, spark->pos_trail[0].vy);
    setRGB0(line, color.r, color.g, color.b);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_F2));

    for (i = 0; i < 3; i++) {
        poly = GFX_CURSOR(POLY_G4);
        SetPolyG4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        setXY2(poly, spark->origin_trail[i].vx, spark->origin_trail[i].vy, spark->pos_trail[i].vx,
               spark->pos_trail[i].vy);
        setRGB0(poly, color.r, color.g, color.b);
        setRGB1(poly, color.r, color.g, color.b);
        color.r -= delta.r;
        color.g -= delta.g;
        color.b -= delta.b;
        poly->x2 = spark->origin_trail[i + 1].vx;
        poly->y2 = spark->origin_trail[i + 1].vy;
        poly->x3 = spark->pos_trail[i + 1].vx;
        poly->y3 = spark->pos_trail[i + 1].vy;
        setRGB2(poly, color.r, color.g, color.b);
        setRGB3(poly, color.r, color.g, color.b);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    }
}

/* func_801F3834 */
MATCH static void Area_ClearSparks(void) {
    s32 index;

    s_AreaContestSparkCursor = g_AreaSparks;
    index                    = 0;
    do {
        index += 1;
        s_AreaContestSparkCursor->active = 0;
    } while ((index & BYTE_MASK) < AREA_SPARK_SLOT_COUNT);
}

/* func_801F3870 */
MATCH static void Area_ContestSparksStep(void) {
    u8  index;
    s16 height;

    s_AreaContestSparkCursor = g_AreaSparks;
    index                    = 0u;
    do {
        if (s_AreaContestSparkCursor->active) {
            s_AreaContestSparkCursor->pos.x.fixed += s_AreaContestSparkCursor->velocity_x;
            s_AreaContestSparkCursor->pos.y.fixed += s_AreaContestSparkCursor->velocity_y;
            {
                Coord sample_x = {s_AreaContestSparkCursor->pos.x.fixed};
                Coord sample_y = {s_AreaContestSparkCursor->pos.y.fixed};

                height = Area_HeightSample(sample_x.fixed, sample_y.fixed);
            }
            s_AreaContestSparkCursor->pos.z.fixed = TO_COORD(height);
            Area_DrawSpark(s_AreaContestSparkCursor);
            if (--s_AreaContestSparkCursor->life == 0) {
                s_AreaContestSparkCursor->active = 0;
            }
        }
        index += 1;
        s_AreaContestSparkCursor++;
    } while ((index & BYTE_MASK) < AREA_SPARK_SLOT_COUNT);
}

/* func_801F395C */
MATCH static void Area_ContestSparkEmit(void) {
    u8       scratch[AREA080_SPARK_SCRATCH_BYTES];
    CVECTOR* colors;
    u16      angle;
    s16      spread;
    s32      turn;
    u8       i;

    s_AreaContestSparkCursor = Area_FindFreeSpark();
    if ((g_FrameCount & 3) != 0) {
        return;
    }
    if (s_AreaContestSparkCursor == NULL) {
        return;
    }
    s_AreaContestSparkCursor->origin.x.fixed = SELF(Actor)->pos.x.fixed;
    s_AreaContestSparkCursor->origin.y.fixed = SELF(Actor)->pos.y.fixed;
    s_AreaContestSparkCursor->origin.z.fixed = SELF(Actor)->pos.z.fixed + TO_COORD(1536);

    angle  = RANDOM_MASK(ANGLE_MASK);
    spread = RANDOM_MASK(0x1FF) - 0x100;

    s_AreaContestSparkCursor->pos.x.fixed = SELF(Actor)->pos.x.fixed + (rcos(angle) << 8);
    s_AreaContestSparkCursor->pos.y.fixed = SELF(Actor)->pos.y.fixed + (rsin(angle) << 8);
    s_AreaContestSparkCursor->pos.z.fixed =
        TO_COORD(Area_HeightSample(s_AreaContestSparkCursor->pos.x.fixed, s_AreaContestSparkCursor->pos.y.fixed));

    turn                                 = angle + spread + ANGLE_180;
    s_AreaContestSparkCursor->velocity_x = rcos(turn) << 4;
    s_AreaContestSparkCursor->velocity_y = rsin(turn) << 4;
    s_AreaContestSparkCursor->velocity_z = 0;

    /* The eight spark colours follow the handler table in the image's data blob. */
    colors                           = g_AreaContestGarrSparkColors;
    s_AreaContestSparkCursor->color  = colors[RANDOM_MASK(7)];
    s_AreaContestSparkCursor->active = 1;
    s_AreaContestSparkCursor->life   = 0x20;

    Camera_SetMatrix(scratch);
    Camera_ProjectPoint(&s_AreaContestSparkCursor->origin.x.fixed, &s_AreaContestSparkCursor->origin_trail[0]);
    Camera_ProjectPoint(&s_AreaContestSparkCursor->pos.x.fixed, &s_AreaContestSparkCursor->pos_trail[0]);
    for (i = 1; i < AREA_SPARK_TRAIL_POINTS; i++) {
        s_AreaContestSparkCursor->origin_trail[i] = s_AreaContestSparkCursor->origin_trail[0];
        s_AreaContestSparkCursor->pos_trail[i]    = s_AreaContestSparkCursor->pos_trail[0];
    }
}

/* func_801F3B98 */
MATCH static void* Area_FindFreeSpark(void) {
    u8 i;

    s_AreaContestSparkCursor = g_AreaSparks;
    i                        = 0u;
    do {
        if (s_AreaContestSparkCursor->active != 0u) {
            s_AreaContestSparkCursor++;
            i += 1u;
        } else {
            return s_AreaContestSparkCursor;
        }
    } while (i < AREA_SPARK_SLOT_COUNT);

    return 0;
}

/* func_801F3BF4 */
MATCH static void Area_AnswerPickMessageScript(void) {
    g_UIMessageState.request = g_AreaAnswerScriptMessages[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 0xA;
            break;
    }
}

/* func_801F3C44 */
MATCH static void Area_AnswerPickScript2(void) {
    g_UIMessageState.request = g_AreaContestGarrChoiceMessages[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 0xA;
            break;
    }
}

/* func_801F3C94 */
MATCH static void Area_AnswerPickScript3(void) {
    g_UIMessageState.request = s_AreaContestGarrChoiceMessages2[g_UIMessageChoice];
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 1;
            break;
        case 1:
            g_ScriptVars[0] = 0xA;
            break;
    }
}

#include "overlays/area/shared/Area_SubCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_AddCameraOffsetY20.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

#include "overlays/area/shared/Area_ActorSpawn.inc.c"

/* D_801F3DAC */
Callback g_AreaContestGarrRingModeHandlers[AREA080_RING_MODE_COUNT] = {Area_ContestRingStart,  Area_ContestRingFadeIn,
                                                                       Area_ContestRingSparks, Area_ContestRingWiden,
                                                                       Area_ContestRingFollow, Area_ContestRingFadeOut};

/* D_801F3DC4 */
CVECTOR g_AreaContestGarrSparkColors[AREA080_SPARK_COLOR_COUNT] = {
    {64, 0,  0,  0},
    {16, 16, 64, 0},
    {0,  64, 0,  0},
    {64, 64, 0,  0},
    {64, 32, 0,  0},
    {64, 32, 32, 0},
    {64, 64, 64, 0},
    {0,  64, 64, 0}
};

u8 g_AreaExits[AREA080_EXITS_SIZE] = {36,  3,  79, 0, 0, 36,  128, 30, 1,  2, 3,   0,   36,  11, 80, 0, 0, 189,
                                      128, 15, 1,  2, 3, 0,   129, 1,  79, 0, 128, 59,  0,   32, 0,  2, 1, 0,
                                      126, 7,  80, 0, 0, 209, 128, 15, 1,  2, 7,   0,   188, 15, 80, 0, 0, 35,
                                      128, 11, 1,  2, 7, 0,   210, 15, 80, 0, 0,   127, 128, 7,  1,  2, 3, 0};

u8 g_AreaUnk2C[AREA080_UNK2C_SIZE] = {30, 8,   135, 2, 72,  33, 2,   0, 30, 10,  135, 2,
                                      1,  128, 0,   0, 127, 2,  135, 4, 1,  128, 0,   0};

u8 g_AreaSetupStream[AREA080_SETUPSTREAM_SIZE] = {
    244, 8,   246, 1,   241, 2,   59,  16,  1,   35,  0,   1,   1,   0,   32,  0,   8,   6,   0,   0,   88,  0,   17,
    16,  0,   246, 0,   1,   1,   0,   32,  0,   10,  6,   0,   0,   88,  0,   18,  16,  0,   246, 0,   1,   1,   0,
    33,  0,   10,  6,   0,   0,   88,  0,   19,  17,  0,   235, 0,   1,   1,   5,   35,  5,   11,  6,   0,   0,   72,
    0,   20,  253, 241, 2,   60,  17,  0,   235, 0,   1,   1,   5,   35,  5,   11,  6,   0,   0,   72,  0,   45,  17,
    1,   52,  0,   1,   1,   0,   35,  0,   13,  6,   0,   0,   64,  0,   46,  253, 241, 2,   45,  16,  0,   170, 0,
    1,   1,   5,   30,  5,   12,  6,   0,   0,   72,  0,   177, 23,  1,   52,  0,   1,   1,   5,   35,  5,   11,  6,
    0,   0,   64,  0,   178, 253, 241, 2,   46,  4,   0,   170, 0,   3,   3,   0,   31,  0,   10,  4,   2,   0,   72,
    0,   227, 5,   7,   1,   48,  0,   1,   1,   0,   33,  0,   9,   4,   2,   0,   64,  255, 255, 6,   7,   1,   49,
    0,   1,   1,   0,   33,  0,   11,  4,   2,   0,   64,  255, 255, 7,   253, 241, 2,   61,  253, 23,  1,   52,  0,
    3,   3,   5,   35,  5,   11,  6,   0,   0,   64,  0,   230, 254, 254, 254, 254, 254, 248, 246, 5,   241, 2,   59,
    19,  1,   52,  0,   1,   1,   0,   127, 5,   7,   6,   0,   0,   64,  0,   160, 0,   1,   62,  0,   1,   1,   0,
    130, 5,   10,  4,   2,   0,   72,  0,   15,  8,   16,  0,   235, 0,   1,   1,   5,   131, 0,   6,   6,   0,   0,
    88,  0,   16,  253, 241, 2,   60,  19,  1,   52,  0,   1,   1,   0,   127, 5,   7,   6,   0,   0,   64,  0,   160,
    16,  0,   235, 0,   1,   1,   5,   131, 0,   6,   6,   0,   0,   88,  0,   44,  253, 241, 2,   46,  0,   0,   235,
    0,   3,   3,   0,   127, 5,   7,   4,   2,   0,   72,  128, 0,   0,   253, 241, 2,   47,  253, 241, 2,   61,  0,
    0,   170, 0,   1,   1,   0,   128, 0,   7,   4,   2,   0,   72,  255, 255, 4,   16,  0,   235, 0,   1,   1,   0,
    127, 5,   7,   6,   0,   0,   72,  0,   229, 253, 16,  0,   235, 0,   1,   1,   0,   127, 5,   7,   6,   0,   0,
    72,  0,   229, 254, 254, 254, 254, 254, 248, 246, 9,   241, 2,   47,  0,   0,   235, 0,   3,   3,   0,   198, 0,
    14,  4,   2,   0,   88,  255, 255, 1,   112, 0,   170, 3,   3,   0,   189, 5,   15,  4,   2,   0,   73,  255, 255,
    2,   0,   5,   1,   48,  0,   1,   1,   0,   208, 0,   17,  4,   2,   0,   65,  255, 255, 3,   254, 248, 245, 255};

u8 g_AreaScript0[AREA080_SCRIPT0_SIZE] = {160, 0, 161, 2, 14, 1, 0, 0, 253, 160, 3, 230};

u8 g_AreaScript1[AREA080_SCRIPT1_SIZE] = {
    160, 0,   95,  95,  178, 10,  95,  95, 95,  227, 223, 95,  95,  14,  3,   0,   0,   253, 227, 224, 178, 10,
    160, 1,   161, 5,   95,  14,  0,   1,  1,   227, 225, 14,  5,   0,   0,   253, 178, 10,  227, 226, 178, 10,
    160, 6,   161, 8,   14,  0,   1,   1,  160, 9,   161, 12,  223, 95,  95,  227, 119, 14,  5,   0,   0,   253,
    227, 120, 14,  0,   1,   1,   178, 10, 178, 8,   95,  95,  227, 121, 14,  3,   0,   0,   253, 227, 122, 14,
    0,   1,   1,   160, 13,  161, 14,  14, 5,   0,   0,   253, 178, 10,  227, 123, 14,  0,   1,   1,   160, 15,
    145, 0,   48,  159, 161, 18,  147, 0,  48,  159, 227, 126, 147, 0,   48,  159, 95,  95,  160, 20,  255, 0};

u8 g_AreaScript2[AREA080_SCRIPT2_SIZE] = {
    192, 0,   0,   0,   1,   194, 31,  31,  31, 161, 7,   222, 3,  95, 95,  95,  95,  95,  95,  95,  95,
    87,  235, 193, 1,   1,   1,   2,   252, 30, 94,  94,  94,  94, 14, 3,   0,   1,   46,  46,  238, 14,
    0,   0,   0,   253, 160, 8,   161, 10,  95, 95,  227, 117, 95, 95, 227, 118, 205, 160, 11,  161, 12,
    223, 161, 16,  223, 178, 8,   14,  6,   0,  0,   253, 14,  7,  0,  0,   253, 160, 17,  255, 0,   0};

u8 g_AreaScript3[AREA080_SCRIPT3_SIZE] = {161, 13, 223, 235, 78,  78, 76,  160, 14,  161, 15, 145, 0,  52,
                                          159, 90, 232, 4,   77,  77, 24,  227, 124, 160, 16, 161, 17, 14,
                                          20,  0,  1,   227, 125, 95, 160, 18,  255, 0,   0,  0};

u8 g_AreaScript4[AREA080_SCRIPT4_SIZE] = {14,  0,   1,   0,   161, 1,   227, 129, 160, 2, 161, 3,  145, 0, 48,
                                          159, 227, 130, 160, 4,   161, 5,   14,  2,   1, 1,   34, 14,  1, 1,
                                          1,   28,  28,  251, 235, 95,  88,  252, 160, 6, 230, 0,  0,   0};

u8 g_AreaScript5[AREA080_SCRIPT5_SIZE] = {95,  95,  95,  95,  227, 105, 227, 110, 95, 227, 106, 227,
                                          111, 95,  95,  227, 107, 162, 161, 2,   14, 5,   0,   0,
                                          253, 162, 161, 5,   227, 114, 227, 115, 95, 162, 255, 0};

u8 g_AreaScript6[AREA080_SCRIPT6_SIZE] = {161, 4,  14, 20, 1,  1,  227, 112, 88, 227, 113, 162, 161, 6,
                                          14,  18, 1,  0,  84, 14, 19,  1,   0,  84,  14,  18,  1,   0,
                                          84,  14, 19, 1,  0,  84, 227, 116, 95, 160, 7,   255};

u8 g_AreaScript7[AREA080_SCRIPT7_SIZE] = {161, 1,  233, 0, 0,   0,   48, 248, 0,   255, 0,   90,  233, 0,   0,
                                          0,   48, 248, 0, 255, 0,   95, 85,  24,  227, 108, 72,  95,  162, 161,
                                          3,   14, 24,  1, 1,   232, 1,  227, 109, 42,  162, 255, 0,   0};

u8 g_AreaScript8[AREA080_SCRIPT8_SIZE] = {244, 1, 0, 0, 255, 0, 0, 0};

u8* g_AreaScripts[AREA080_SCRIPTS_SIZE] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3, g_AreaScript4,
                                           g_AreaScript5, g_AreaScript6, g_AreaScript7, g_AreaScript8};

u8 g_AreaScript14_0[AREA080_SCRIPT14_0_SIZE] = {3, 0, 1, 6, 0, 1, 2, 0};

u8 g_AreaScript14_1[AREA080_SCRIPT14_1_SIZE] = {3, 0, 1, 5, 3, 4, 5, 0};

u8 g_AreaScript14_2[AREA080_SCRIPT14_2_SIZE] = {1, 0, 6, 0};

u8 g_AreaScript14_3[AREA080_SCRIPT14_3_SIZE] = {1, 0, 7, 0};

u8 g_AreaScript14_4[AREA080_SCRIPT14_4_SIZE] = {3, 0, 1, 6, 8, 9, 10, 0};

u8 g_AreaScript14_5[AREA080_SCRIPT14_5_SIZE] = {3, 0, 1, 5, 11, 12, 13, 0};

u8 g_AreaScript14_6[AREA080_SCRIPT14_6_SIZE] = {
    13, 128, 0,   12,  0, 56,  160, 0,   14, 136, 0,   0,   253, 95,  95, 95,  95, 227, 127, 14,  137, 0,   0, 253,
    90, 227, 128, 160, 1, 161, 2,   147, 0,  34,  159, 161, 7,   228, 34, 160, 8,  178, 9,   161, 8,   239, 0, 0};

u8 g_AreaScript14_7[AREA080_SCRIPT14_7_SIZE] = {13, 127, 0,  10, 0,   56, 161, 2,   147, 0,   28, 159, 161, 4,
                                                48, 40,  32, 24, 161, 6,  56,  227, 131, 160, 7,  161, 8,   239};

u8 g_AreaScript14_8[AREA080_SCRIPT14_8_SIZE] = {13,  128, 0,  13,  0,  40,  14,  74, 0,   1,   161, 2,
                                                238, 14,  75, 0,   0,  253, 147, 0,  20,  159, 95,  160,
                                                3,   161, 4,  228, 42, 95,  160, 5,  161, 8,   239, 0};

u8 g_AreaScript14_9[AREA080_SCRIPT14_9_SIZE] = {13, 128, 0,   12, 0,   56, 160, 0,   14,  136, 0,   0, 253, 95, 95,  95,
                                                95, 227, 127, 14, 137, 0,  0,   253, 227, 128, 160, 1, 161, 2,  147, 0,
                                                34, 159, 161, 7,  228, 34, 160, 8,   178, 9,   161, 8, 239, 0,  0,   0};

u8 g_AreaScript14_10[AREA080_SCRIPT14_10_SIZE] = {13, 127, 0,  10, 0,   56, 161, 2,   147, 0,   28, 159, 161, 4,
                                                  48, 40,  32, 24, 161, 6,  56,  227, 131, 160, 7,  161, 8,   239};

u8 g_AreaScript14_11[AREA080_SCRIPT14_11_SIZE] = {13, 129, 0, 13, 0,  24, 161, 2, 147, 0, 44, 159, 95, 160,
                                                  3,  161, 4, 16, 24, 95, 160, 5, 161, 6, 16, 161, 8,  239};

u8 g_AreaScript14_12[AREA080_SCRIPT14_12_SIZE] = {13, 208, 0, 15, 5, 72, 161, 3, 79, 79, 160, 4, 161, 99, 239, 0};

u8 g_AreaScript14_13[AREA080_SCRIPT14_13_SIZE] = {14, 96, 0, 0, 253, 161, 99, 239};

u8 g_AreaScript14_14[AREA080_SCRIPT14_14_SIZE] = {13, 129, 0,  7,   0,  40, 14,  31, 0,   0,  253, 95, 95, 95,
                                                  95, 95,  95, 228, 76, 88, 160, 1,  161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_15[AREA080_SCRIPT14_15_SIZE] = {13, 131, 0,  11, 0,  56, 14, 33,  0, 0,   253, 161,
                                                  1,  228, 64, 72, 16, 95, 95, 160, 2, 161, 99,  239};

u8 g_AreaScript14_16[AREA080_SCRIPT14_16_SIZE] = {13, 131, 0, 5, 0, 201, 1, 40, 14, 74, 0, 1, 161, 99, 239, 0};

u8 g_AreaScript14_17[AREA080_SCRIPT14_17_SIZE] = {13, 129, 0,  7,   0,  40, 14,  31, 0,   0,  253, 95, 95, 95,
                                                  95, 95,  95, 228, 76, 88, 160, 1,  161, 99, 239, 0,  0,  0};

u8 g_AreaScript14_18[AREA080_SCRIPT14_18_SIZE] = {13, 131, 0,  11, 0,  56, 14, 33,  0, 0,   253, 161,
                                                  1,  228, 64, 72, 16, 95, 95, 160, 2, 161, 99,  239};

u8 g_AreaScript14_19[AREA080_SCRIPT14_19_SIZE] = {13, 131, 0, 5, 0, 40, 14, 31, 0, 0, 253, 161, 99, 239, 0, 0};

u8* g_AreaScripts14[AREA080_SCRIPTS14_SIZE] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,
    g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,
    g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14,
    g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17, g_AreaScript14_18, g_AreaScript14_19};

u8 g_AreaSetupChain0[AREA080_SETUPCHAIN0_SIZE] = {208, 0, 0, 32, 208, 8, 128, 7, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA080_SETUPCHAIN1_SIZE] = {241, 2, 60, 208, 0, 0, 160, 253, 208, 0, 0, 161, 254, 255, 0, 0};

u8* g_AreaSetupLists[AREA080_SETUPLISTS_SIZE] = {g_AreaSetupChain0, g_AreaSetupChain1};

u8 g_AreaCameraScript0[AREA080_CAMERASCRIPT0_SIZE] = {
    232, 4,  45, 45, 45, 45, 160, 3,  161, 4,  79, 79, 78, 160, 5,  161, 6, 78, 78,  78, 160, 7, 232, 2,
    95,  95, 95, 95, 95, 95, 95,  95, 87,  94, 94, 94, 94, 46,  46, 161, 9, 46, 160, 10, 239, 0, 0,   0};

u8* g_AreaCameraScripts[AREA080_CAMERASCRIPTS_SIZE] = {g_AreaCameraScript0};

Callback g_AreaSteps[AREA080_STEPS_SIZE] = {
    Area_AnswerPickMessageScript, Area_AnswerPickScript2,  Area_AnswerPickScript3, Area_SubCameraOffsetY20,
    Area_AddCameraOffsetY20,      Area_ResetCameraOffsetY, Area_ActorSpawn};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       &g_AreaLoad,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[6],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       5,
                       2,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[3],
                       NULL};

/* D_801F4494 */
u16 g_AreaAnswerScriptMessages[AREA080_CHOICE_COUNT] = {104, 33};

/* D_801F4498 */
u16 g_AreaContestGarrChoiceMessages[AREA080_CHOICE_COUNT] = {104, 33};

/* s_AreaContestGarrChoiceMessages2 */
static u16            s_AreaContestGarrChoiceMessages2[AREA080_CHOICE_COUNT] ALIGNED(4) = {104, 33};
/* s_AreaContestRing */
static AreaRing*      s_AreaContestRing                                                 = NULL;
/* s_AreaContestSparkCursor */
static AreaSparkSlot* s_AreaContestSparkCursor                                          = NULL;
static u32            s_gap_801F44A8                                                    = 0;
