/* area047: one source file; the bytes show no boundary inside this image. */
#include "area047_13.h"

#define AREA047_EXITS_BYTES           48
#define AREA047_SETUP_STREAM_BYTES    172
#define AREA047_SCRIPT_0_BYTES        100
#define AREA047_SCRIPT_1_BYTES        84
#define AREA047_SCRIPT_2_BYTES        108
#define AREA047_SCRIPT_3_BYTES        132
#define AREA047_SCRIPT_4_BYTES        108
#define AREA047_SCRIPT_5_BYTES        84
#define AREA047_SCRIPT_6_BYTES        8
#define AREA047_SCRIPT_7_BYTES        20
#define AREA047_SCRIPTS_COUNT         8
#define AREA047_SCRIPT_14_0_BYTES     4
#define AREA047_SCRIPT_14_1_BYTES     220
#define AREA047_SCRIPTS_14_COUNT      2
#define AREA047_CAMERA_SCRIPT_0_BYTES 24
#define AREA047_CAMERA_SCRIPTS_COUNT  1
#define AREA047_AREA_SCRIPTS_COUNT    2

static void Area_ClearEffectRows(void);
static void Area_RingEffectDrawGlow(s16 scale);
static u8   Area_RingEffectStep(void);
static void Area_AllocRing(void);

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunMode.inc.c"

/* func_801F2C48 */
MATCH static void Area_RingEffectStart(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->vel.x       = 60;
    actor->header.mode = actor->header.mode + 1;
}

/* func_801F2C6C */
MATCH static void Area_RingEffectWait(void) {
    s32 remaining;

    remaining          = SELF(Actor)->vel.x - 1;
    SELF(Actor)->vel.x = remaining;
    if (remaining == 0) {
        SELF(Actor)->vel.x = 560;
        Area_ClearEffectRows();
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2CC8 */
MATCH static void Area_RingEffectGlow(void) {
    Actor* work;

    Area_RingEffectDrawGlow(0x80);
    Area_RingEffectStep();
    if ((g_FrameCount & 0x7) == 0) {
        Area_AllocRing();
    }
    work = SELF(Actor);
    if (--work->vel.x == 0) {
        work->vel.x = 16;
        work->header.mode++;
    }
}

/* func_801F2D44 */
MATCH static void Area_RingEffectFade(void) {
    s32 val;

    val = SELF(Actor)->vel.x;
    if (val > 0) {
        SELF(Actor)->vel.x = val - 1;
    }
    Area_RingEffectDrawGlow((SELF(Actor)->vel.x << 19) >> 16);
    if ((u8)Area_RingEffectStep() == 0) {
        Actor_Clear();
    }
}

/* func_801F2DB4 */
MATCH static void Area_RingEffectDrawFan(s32* pos, s16 radius, u8 center_shade, u8 rim_shade) {
    DVECTOR  screen;
    Pos2     size;
    Vec2U16  projected;
    MATRIX   matrix;
    POLY_G3* prim;
    u16      angle;
    u16      next;
    u16      other;
    s16      screen_radius;

    Camera_SetMatrix(&matrix);
    Camera_ProjectPoint(pos, &screen);
    size.vx = radius;
    Game_ProjectWorldPoint(pos, &size, &projected);

    screen_radius = projected.x + ((g_FrameCount & 1) * 2);
    angle         = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        next  = angle + (ONE / 32);
        other = next & ANGLE_MASK;
        setXY0(prim, screen.vx, screen.vy);
        prim->x1 = (s16)(screen.vx + FIXED_MUL(screen_radius, rcos(angle)));
        prim->y1 = (s16)(screen.vy + FIXED_MUL(screen_radius, rsin(angle)));
        prim->x2 = (s16)(screen.vx + FIXED_MUL(screen_radius, rcos(other)));
        prim->y2 = (s16)(screen.vy + FIXED_MUL(screen_radius, rsin(other)));
        setRGB0(prim, center_shade, center_shade, center_shade);
        setRGB1(prim, rim_shade, rim_shade, rim_shade);
        setRGB2(prim, rim_shade, rim_shade, rim_shade);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        angle = next;
    } while ((u16)angle < ONE);
}

/* func_801F2F60 */
MATCH static void Area_DrawRingQuads(AreaRingEffect* ring) {
    DVECTOR  screen;
    DVECTOR  size;
    DVECTOR  scale;
    POLY_G4* prim;
    s32      ring_size;
    s32      pass_size;
    u16      pass;
    u16      angle;
    u16      next;
    u16      other;

    Camera_ProjectPoint((s32*)ring, &screen);
    pass = 0;
    do {
        ring_size = ring->size;
        if (pass == 0) {
            pass_size = ring_size + ring->size_delta;
            size.vx   = pass_size;
        } else {
            pass_size = ring_size - ring->size_delta;
            size.vx   = pass_size;
        }
        size.vy = (u16)ring->size;
        Game_ProjectWorldPoint(ring, &size, &scale);
        angle = 0;
        do {
            prim  = GFX_BeginPolyG4(1);
            next  = angle + (ONE / 32);
            other = next & ANGLE_MASK;
            setXY4(prim, screen.vx + FIXED_MUL((s16)scale.vx, rcos(angle)),
                   screen.vy + FIXED_MUL((s16)scale.vx, rsin(angle)), screen.vx + FIXED_MUL((s16)scale.vx, rcos(other)),
                   screen.vy + FIXED_MUL((s16)scale.vx, rsin(other)), screen.vx + FIXED_MUL((s16)scale.vy, rcos(angle)),
                   screen.vy + FIXED_MUL((s16)scale.vy, rsin(angle)), screen.vx + FIXED_MUL((s16)scale.vy, rcos(other)),
                   screen.vy + FIXED_MUL((s16)scale.vy, rsin(other)));
            setRGB0(prim, 0, 0, 0);
            setRGB1(prim, 0, 0, 0);
            setRGB2(prim, ring->shade, ring->shade, ring->shade);
            setRGB3(prim, ring->shade, ring->shade, ring->shade);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
            angle = next;
        } while ((u16)angle < ONE);
        pass++;
    } while (pass < 2);
}

/* func_801F31F4 */
MATCH static void Area_RingEffectDrawGlow(s16 scale) {
    VECTOR pos;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100) & HALF_MASK);
    setVector(&pos, g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed,
              g_Game.members[0].pos.z.fixed + 0x800000);
    Area_RingEffectDrawFan(&pos.vx, scale, 0x60, 0);
}

/* func_801F3298 */
MATCH static void Area_ClearEffectRows(void) {
    s32             index;
    AreaRingEffect* cell;

    cell  = AREA_WORK_AS(AreaRingEffect);
    index = 0;
    do {
        cell->active = 0;
        index += 1;
        cell += 1;
    } while ((index & BYTE_MASK) < 0x10U);
}

/* func_801F32C4 */
MATCH static void Area_AllocRing(void) {
    u8* p;
    u8  i;

    p = AREA_WORK_AS(u8);
    for (i = 0; i < AREA_RING_COUNT; i++) {
        if (p[AREA_RING_FLAG_OFFSET] == 0) {
            p[AREA_RING_FLAG_OFFSET]     = 1;
            p[AREA_RING_FLAG_OFFSET + 1] = 0;
            return;
        }
        p += AREA_RING_STRIDE;
    }
}

/* func_801F330C */
MATCH static u8 Area_RingEffectStep(void) {
    AreaRingEffect* ring;
    s32*            pos;
    u8              alive;
    u8              timer;
    u8              shade;
    u8              i;

    alive = 0;
    ring  = AREA_WORK_AS(AreaRingEffect);
    i     = 0;
    shade = 0x20;
    pos   = &g_Game.members[0].pos.x.fixed;
    for (; i < AREA_RING_COUNT; i++) {
        if (ring->active != 0) {
            alive = 1;
            switch (ring->stage) {
                case 0:
                    ring->size       = 0;
                    ring->size_delta = 0x10;
                    ring->shade      = shade;
                    ring->timer      = shade;
                    ring->stage += 1;
                    break;
                case 1:
                    ring->pos.x.fixed = pos[0];
                    ring->pos.y.fixed = pos[1];
                    ring->pos.z.fixed = pos[2] + TO_COORD(0x80);
                    ring->size += 8;
                    timer       = ring->timer - 1;
                    ring->timer = timer;
                    ring->shade -= 1;
                    if (timer == 0) {
                        ring->active = 0;
                    }
                    Area_DrawRingQuads(ring);
                    break;
            }
        }
        ring += 1;
    }
    return alive;
}

/* func_801F3448 */
MATCH void Area_BalconyBannerUpdate(void) {
    if (SELF(Actor)->header.step == 0) {
        SELF(Actor)->pos.x.fixed = -0x3900;
        SELF(Actor)->pos.y.fixed = -0x3880;
        SELF(Actor)->pos.z.fixed = -0x7F0;
        SELF(Actor)->header.step += 1;
    }
    Area_BalconyDrawBanner();
}

/* Draws the animated ribbon around the actor. */
/* func_801F34A0 */
MATCH void Area_BalconyDrawBanner(void) {
    SVECTOR   position;
    SVECTOR   rotation;
    MATRIX    matrix;
    POLY_GT4* quad;
    s32       depth;
    s32       flag;
    s32       i;
    s32       angle;
    s32       shade;
    s32       u;
    s32       next;
    s32       last;

    PushMatrix();
    GFX_ADD_DITHERED_DRAW_MODE(4, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    rotation.vx = rotation.vy = rotation.vz = 0;
    setVector(&position, SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->pos.z.fixed);
    RotTransMatrix(&position, matrix, &flag);
    RotMatrix(&rotation, &matrix);
    MulMatrix2(&g_CameraMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    i = 0;
    u = 40;
    for (; i < 16; i++) {
        quad = GFX_CURSOR(POLY_GT4);
        SetPolyGT4(quad);
        SetShadeTex(quad, 0);
        quad->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 704, 256);
        setUV4(quad, u - i * 2 - i / 2, 112, u - i / 2 - i * 2 - ((i & 1) + 2), 112, u - i * 2 - i / 2, 144,
               u - i / 2 - i * 2 - ((i & 1) + 2), 144);
        quad->clut = getClut(240, 483);
        shade      = g_FrameCount * 512;
        if (i == 0) {
            angle = shade & ANGLE_MASK;
        } else {
            angle = (shade + (i - 1) * 512) & ANGLE_MASK;
        }
        shade    = rcos(angle);
        quad->b0 = i == 0 ? (u32)i + 128 : (u32)(shade * (i - 1) >> 11) + 128;
        quad->r0 = quad->g0 = quad->b0 = quad->b0;
        quad->r1 = quad->g1 = quad->b1 = quad->r2 = quad->g2 = quad->b2 =
            (rcos(((i + g_FrameCount) * 512) & 0xE00) * i >> 11) - 128;
        next     = i + 1;
        quad->r3 = quad->g3 = quad->b3 = (rcos(((next + g_FrameCount) * 512) & 0xE00) * next >> 11) - 128;

        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx = i * 16;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx = next * 16;
        angle                                                 = g_FrameCount * 512;
        if (i == 0) {
            angle &= ANGLE_MASK;
        } else {
            angle = (angle - (i - 1) * 512) & ANGLE_MASK;
        }
        shade                     = rsin(angle);
        g_ScratchPadVectors[0].vy = i == 0 ? (s16)i : shade * (i - 1) >> 12;
        shade                     = FIXED_MUL(rsin(((g_FrameCount - i) * 512) & 0xE00), i);
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = shade;
        last                                                  = i + 1;
        g_ScratchPadVectors[3].vy = FIXED_MUL(rsin(((g_FrameCount - last) * 512) & 0xE00), last);
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = -192;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = 0;
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&quad->x0, (s32*)&quad->x1, (s32*)&quad->x2, (s32*)&quad->x3,
                      &depth, &flag);
        GFX_AddPrim(4, sizeof(POLY_GT4));
    }
    GFX_ADD_LAYER_DRAW_MODE(4, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    PopMatrix();
}

/* func_801F38F4 */
MATCH static void Area_PlaceAtStart(void) {
    SELF(Actor)->pos.x.fixed    = TO_COORD(18);
    g_AreaCamera.scroll_x.fixed = TO_COORD(18);
    SELF(Actor)->pos.y.fixed    = TO_COORD(36);
    g_AreaCamera.scroll_y.fixed = TO_COORD(36);
    Area_InitMapRenderer();
    COORD_INT(SELF(Actor)->pos.z) = 0x1220;
    Area_ScrollAdvance(4640);
    g_AreaCameraAngle.vx = -0x48A;
    g_AreaCameraAngleZ   = 0xF8;
}

/* func_801F396C */
MATCH static void Area_BalconySpawnEffect(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->type         = 0x3D;
}

/* D_801F39C8 */
PORT(const)
Callback g_AreaModeHandlers[AREA047_MODE_HANDLERS_COUNT] = {
    Area_RingEffectStart,
    Area_RingEffectWait,
    Area_RingEffectGlow,
    Area_RingEffectFade,
};

u8 g_AreaExits[AREA047_EXITS_BYTES] = {92, 11, 47,  0,  0,  130, 128, 54, 1,   2,  7,  0,  131, 54, 47, 0,
                                       0,  93, 128, 11, 1,  2,   3,   0,  113, 8,  39, 0,  128, 67, 0,  54,
                                       0,  2,  1,   0,  19, 50,  45,  0,  0,   20, 0,  32, 1,   3,  4,  0};

u8 g_AreaSetupStream[AREA047_SETUP_STREAM_BYTES] = {
    240, 0,   6,   241, 2,  7,  253, 241, 2,   9,   1,   1,  68, 0,  1,  1,  5,   113, 0,   12,  4,  2,   0,   128, 255,
    255, 0,   5,   0,   70, 0,  1,   1,   0,   103, 5,   13, 4,  2,  0,  8,  255, 255, 1,   5,   0,  70,  0,   1,   1,
    0,   101, 5,   13,  4,  2,  0,   8,   255, 255, 2,   5,  0,  70, 0,  1,  1,   0,   100, 5,   13, 4,   2,   0,   8,
    255, 255, 3,   5,   0,  70, 0,   1,   1,   0,   98,  5,  13, 4,  2,  0,  8,   255, 255, 4,   6,  0,   70,  0,   1,
    1,   0,   101, 5,   9,  4,  2,   0,   8,   255, 255, 5,  6,  0,  70, 0,  1,   1,   0,   101, 5,  9,   4,   2,   0,
    9,   255, 255, 6,   0,  1,  85,  0,   1,   1,   0,   18, 0,  37, 4,  2,  0,   200, 255, 255, 7,  254, 254, 254, 224,
    24,  0,   0,   0,   0,  22, 144, 0,   75,  0,   0,   34, 0,  40, 67, 20, 0,   0,   0,   255, 0,  0};

u8 g_AreaScript0[AREA047_SCRIPT_0_BYTES] = {
    161, 1,   149, 0,   10,  159, 162, 161, 3,   232, 4,   74, 74,  74,  74, 74,  74,  74, 74,  74,
    74,  74,  162, 74,  74,  162, 74,  74,  74,  162, 75,  40, 162, 161, 8,  147, 0,   10, 159, 56,
    162, 66,  48,  232, 2,   161, 10,  233, 0,   4,   0,   32, 255, 0,   0,  0,   13,  18, 0,   36,
    5,   244, 23,  0,   0,   235, 222, 1,   178, 3,   161, 12, 244, 9,   0,  160, 244, 10, 0,   160,
    235, 178, 4,   233, 252, 4,   0,   32,  254, 0,   7,   0,  178, 5,   14, 9,   0,   0,  253, 255};

u8 g_AreaScript1[AREA047_SCRIPT_1_BYTES] = {
    244, 8,   128, 0,   161, 4,   178, 0, 14,  1,   0,   1,   250, 5,   2,   8,   26,  250, 5,   2,   7,
    180, 250, 5,   2,   7,   78,  250, 5, 2,   7,   72,  250, 5,   2,   6,   226, 250, 5,   2,   7,   72,
    250, 5,   2,   7,   78,  250, 5,   2, 7,   180, 250, 5,   2,   8,   26,  250, 5,   2,   8,   128, 250,
    5,   2,   8,   128, 250, 5,   2,   8, 128, 250, 5,   2,   8,   128, 250, 5,   2,   8,   128, 230, 0};

u8 g_AreaScript2[AREA047_SCRIPT_2_BYTES] = {
    244, 8,   128, 0,   161, 5,   14,  1,   0,   1,   250, 5,   2,   8,   192, 250, 5,   2,   9,   0,   250, 5,
    2,   9,   64,  250, 5,   2,   9,   128, 250, 5,   2,   9,   192, 250, 5,   2,   10,  0,   250, 5,   2,   10,
    64,  250, 5,   2,   10,  128, 250, 5,   2,   10,  192, 250, 5,   2,   11,  0,   250, 5,   2,   11,  64,  250,
    5,   2,   11,  128, 250, 5,   2,   11,  192, 250, 5,   2,   12,  0,   250, 5,   2,   12,  64,  250, 5,   2,
    12,  128, 250, 5,   2,   12,  192, 250, 5,   2,   13,  0,   250, 5,   2,   13,  64,  230, 0,   0};

u8 g_AreaScript3[AREA047_SCRIPT_3_BYTES] = {
    244, 8,   128, 0,   161, 5,   14,  1,   0,   1,   250, 5,   2,   8,   26,  250, 5,   2,   7,   180, 250, 5,
    2,   7,   78,  250, 5,   2,   7,   72,  250, 5,   2,   6,   226, 250, 5,   2,   7,   72,  250, 5,   2,   7,
    78,  250, 5,   2,   7,   180, 250, 5,   2,   8,   26,  250, 5,   2,   8,   128, 250, 5,   2,   8,   230, 250,
    5,   2,   9,   76,  250, 5,   2,   9,   166, 250, 5,   2,   10,  12,  250, 5,   2,   10,  114, 250, 5,   2,
    10,  216, 250, 5,   2,   11,  62,  250, 5,   2,   11,  164, 250, 5,   2,   12,  10,  250, 5,   2,   12,  112,
    250, 5,   2,   12,  214, 250, 5,   2,   13,  60,  250, 5,   2,   13,  162, 250, 5,   2,   14,  8,   230, 0};

u8 g_AreaScript4[AREA047_SCRIPT_4_BYTES] = {
    244, 8,   128, 0,   161, 6,   14,  1,   0,   1,   250, 5,   2,   8,   192, 250, 5,   2,   9,   0,   250, 5,
    2,   9,   64,  250, 5,   2,   9,   128, 250, 5,   2,   9,   192, 250, 5,   2,   10,  0,   250, 5,   2,   10,
    64,  250, 5,   2,   10,  128, 250, 5,   2,   10,  192, 250, 5,   2,   11,  0,   250, 5,   2,   11,  64,  250,
    5,   2,   11,  128, 250, 5,   2,   11,  192, 250, 5,   2,   12,  0,   250, 5,   2,   12,  64,  250, 5,   2,
    12,  128, 250, 5,   2,   12,  192, 250, 5,   2,   13,  0,   250, 5,   2,   13,  64,  230, 0,   0};

u8 g_AreaScript5[AREA047_SCRIPT_5_BYTES] = {
    244, 8,  128, 0,   161, 8,  14,  0,   0,   1,   250, 1,   2,   8,   192, 250, 1,  2,   9,   0,   250,
    1,   2,  9,   64,  250, 1,  2,   9,   128, 250, 1,   2,   9,   192, 250, 1,   2,  10,  0,   250, 1,
    2,   10, 64,  250, 1,   2,  10,  128, 250, 1,   2,   10,  192, 250, 1,   2,   11, 0,   250, 1,   2,
    11,  64, 250, 1,   2,   11, 128, 250, 1,   2,   11,  192, 250, 1,   2,   12,  0,  230, 0,   0,   0};

u8 g_AreaScript6[AREA047_SCRIPT_6_BYTES] = {161, 12, 95, 88, 227, 5, 230, 0};

u8 g_AreaScript7[AREA047_SCRIPT_7_BYTES] = {161, 10,  244, 23, 0, 0,   161, 12, 244, 9,
                                            0,   160, 244, 10, 0, 160, 230, 0,  0,   0};

u8* g_AreaScripts[AREA047_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,
                                            g_AreaScript4, g_AreaScript5, g_AreaScript6, g_AreaScript7};

u8 g_AreaScript14_0[AREA047_SCRIPT_14_0_BYTES] = {1, 1, 0, 0};

u8 g_AreaScript14_1[AREA047_SCRIPT_14_1_BYTES] = {
    13,  113, 5,   9,   0,   56,  220, 161, 2,   145, 0,   28,  227, 1,   162, 195, 1,   0,   0,   0,   0,   232,
    4,   60,  14,  14,  0,   1,   74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  77,  238, 228,
    56,  161, 7,   227, 2,   162, 161, 9,   145, 0,   18,  159, 14,  14,  0,   1,   68,  238, 227, 3,   149, 0,
    28,  56,  232, 2,   162, 233, 0,   7,   0,   32,  255, 0,   0,   0,   235, 227, 4,   162, 238, 13,  18,  0,
    37,  0,   244, 23,  0,   0,   95,  95,  95,  95,  95,  95,  162, 244, 9,   0,   160, 244, 10,  0,   160, 235,
    14,  106, 0,   0,   253, 88,  238, 14,  59,  0,   1,   244, 7,   0,   160, 14,  82,  0,   0,   253, 227, 6,
    145, 0,   28,  159, 14,  5,   0,   0,   253, 238, 14,  14,  0,   1,   66,  238, 227, 7,   14,  54,  0,   0,
    147, 0,   28,  159, 95,  95,  227, 8,   14,  5,   0,   0,   14,  49,  0,   0,   84,  14,  5,   0,   0,   82,
    14,  41,  0,   0,   84,  14,  5,   0,   0,   82,  14,  49,  0,   0,   84,  14,  5,   0,   0,   82,  14,  41,
    0,   0,   84,  14,  5,   0,   0,   82,  227, 9,   14,  54,  0,   0,   253, 95,  95,  162, 161, 99,  239, 0};

u8* g_AreaScripts14[AREA047_SCRIPTS_14_COUNT] = {g_AreaScript14_0, g_AreaScript14_1};

u8 g_AreaCameraScript0[AREA047_CAMERA_SCRIPT_0_BYTES] = {161, 10, 244, 6,   0,   0,   161, 11,  222, 0,   161, 12,
                                                         244, 13, 128, 160, 162, 244, 8,   192, 160, 239, 0,   0};

u8* g_AreaCameraScripts[AREA047_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

PORT(const) Callback g_AreaAreaScripts[AREA047_AREA_SCRIPTS_COUNT] = {Area_PlaceAtStart, Area_BalconySpawnEffect};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       NULL,
                       g_AreaAreaScripts,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[1],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       3,
                       0,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};
