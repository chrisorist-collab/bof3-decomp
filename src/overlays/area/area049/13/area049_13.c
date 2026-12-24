#include "area049_13.h"

/* area049: one source file; the bytes show no boundary inside this image. */

static void Area_GlowDraw(s32 brightness, s32 unused);

static void Area_ShardInit(void* shard);

static void Area_SparkScatter(void);
static u8   Area_SparksDraw(void);
static u8   Area_ShardsDraw(void);
static void Area_DimPalette(s32 scale);

/* func_80117004 */
MATCH void Area_SparkUpdateMode(void) {
    SYS_DISPATCH_TASK(g_AreaPlantSparkModeHandlers, mode, g_Self);
}

/* func_80117048 */
MATCH static void Area_SparkStart(void) {
    SELF(Actor)->pos.x.fixed = TO_COORD(11) + COORD_HALF;
    SELF(Actor)->pos.y.fixed = TO_COORD(84) + COORD_HALF;
    COORD_SET_INT(SELF(Actor)->pos.z, 256);
    Area_SparkScatter();
    SELF(Actor)->header.mode += 1;
}

/* func_801170A4 */
MATCH static void Area_SparkRun(void) {
    if (!(Area_SparksDraw() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801170D8 */
MATCH static void Area_SparkDraw(AreaSprite* sprite) {
    DVECTOR   screen;
    u16       size[AREA049_SPARK_SIZE_AXES];
    s32*      object;
    POLY_FT4* prim;
    u8        flags;
    u8        red;
    u8        green;
    u8        blue;

    object = (s32*)&sprite->origin;
    prim   = GFX_CURSOR(POLY_FT4);

    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    Camera_ProjectPoint(object, &screen);
    size[0] = sprite->half_size;
    size[1] = sprite->half_size;
    Game_ProjectWorldPoint(object, size, size);

    setXY4(prim, screen.vx - ((s16)size[0] >> 1), screen.vy - ((s16)size[1] >> 1),
           (screen.vx - ((s16)size[0] >> 1)) + size[0], screen.vy - ((s16)size[1] >> 1),
           screen.vx - ((s16)size[0] >> 1), (screen.vy - ((s16)size[1] >> 1)) + size[1],
           (screen.vx - ((s16)size[0] >> 1)) + size[0], (screen.vy - ((s16)size[1] >> 1)) + size[1]);
    /* The tile rectangle and texture page have no owner names; every matched sibling spells
     * these values raw. The palette row is the stage palette plus three rows. */
    setUV4(prim, 224, 48, 255, 48, 224, 79, 255, 79);
    setClut(prim, 80, STAGE_PALETTE_Y + 3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    flags       = sprite->color_mask;
    red         = 0;
    if (flags & 4) {
        red = sprite->timer;
    }
    green = 0;
    if (flags & 2) {
        green = sprite->timer;
    }
    blue = 0;
    if (flags & 1) {
        blue = sprite->timer;
    }
    setRGB0(prim, red, green, blue);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_FT4));
}

/* func_801172D0 */
MATCH static void Area_SparkScatter(void) {
    Actor*      actor;
    AreaSprite* work;
    u8          i;
    s32         speed;
    u16         angle;

    g_AreaPlantActiveSprite = AREA_SPRITES;
    i                       = 0;
    do {
        actor                               = SELF(Actor);
        work                                = g_AreaPlantActiveSprite;
        work->origin.x                      = actor->pos.x.fixed;
        work->origin.y                      = actor->pos.y.fixed;
        work->origin.z                      = actor->pos.z.fixed;
        speed                               = RANDOM_MASK(0x7F);
        angle                               = RANDOM_MASK(ANGLE_90 - 1) + ANGLE_45;
        g_AreaPlantActiveSprite->normal.vx  = ((speed << 2) * rcos(angle)) >> 7;
        g_AreaPlantActiveSprite->normal.vy  = ((speed << 2) * rsin(angle)) >> 7;
        g_AreaPlantActiveSprite->flags      = 1;
        g_AreaPlantActiveSprite->stage      = 0;
        g_AreaPlantActiveSprite->half_size  = 0;
        g_AreaPlantActiveSprite->timer      = 64;
        g_AreaPlantActiveSprite->color_mask = 7;
        g_AreaPlantActiveSprite->count      = 4;
        i++;
        g_AreaPlantActiveSprite++;
    } while (i < 16);
}

/* func_80117410 */
MATCH static u8 Area_SparksDraw(void) {
    u8  scratch[AREA049_CAMERA_SCRATCH_BYTES];
    u8  i;
    s32 result;

    Camera_SetMatrix(scratch);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT,
                            GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));

    result                  = 0;
    g_AreaPlantActiveSprite = AREA_SPRITES;
    i                       = 0;

    do {
        if (g_AreaPlantActiveSprite->flags != 0) {
            g_AreaPlantSparkStageHandlers[g_AreaPlantActiveSprite->stage]();
            Area_SparkDraw(g_AreaPlantActiveSprite);
            result = 1;
        }
        g_AreaPlantActiveSprite++;
        i++;
    } while (i < 16);

    return result;
}

/* func_80117514 */
MATCH static void Area_SparkFly(void) {
    AreaSprite* work = g_AreaPlantActiveSprite;
    u8          count;

    count = work->count - 1;
    work->origin.x += work->normal.vx * 2;
    work->origin.y += work->normal.vy * 2;
    work->count = count;
    work->half_size += 0x80;
    if (!(count & BYTE_MASK)) {
        ((AreaSprite*)g_AreaPlantActiveSprite)->count = 0x40;
        ((AreaSprite*)g_AreaPlantActiveSprite)->stage++;
    }
}

/* func_8011759C */
MATCH static void Area_SparkDrift(void) {
    AreaSprite* work = g_AreaPlantActiveSprite;
    u8          count;

    work->origin.x += work->normal.vx;
    work->timer--;
    work->origin.y += work->normal.vy;
    count = --((AreaSprite*)g_AreaPlantActiveSprite)->count;
    if (!(count & BYTE_MASK)) {
        ((AreaSprite*)g_AreaPlantActiveSprite)->flags = 0;
    }
}

/* func_80117610 */
MATCH static void Area_ShardsUpdate(void) {
    SYS_DISPATCH_TASK(g_AreaPlantShardsModeHandlers, mode, g_Self);
    Area_ShardsDraw();
}

/* func_8011765C */
MATCH static void Area_ShardsStart(void) {
    g_GameFlags |= GAME_FLAG_MENU_LOCK;
    Area_SparkScatter();
    SELF(Actor)->timer = 180;
    SELF(Actor)->header.mode += 1;
}

/* func_801176B8 */
MATCH static void Area_ShardsEmit(void) {
    u8     timer;
    Actor* task;

    if (!(g_FrameCount & 3)) {
        g_AreaPlantActiveSprite = (AreaSprite*)Area_FindFreeWorkRow();
        if (g_AreaPlantActiveSprite != 0) {
            Area_ShardInit(g_AreaPlantActiveSprite);
            g_AreaPlantActiveSprite->normal.vz = TO_COORD(32);
        }
    }
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        task        = SELF(Actor);
        task->timer = 64;
        task->vel.x = TO_COORD(32);
        SELF(Actor)->header.mode += 1;
    }
}

/* func_80117768 */
MATCH static void Area_ShardsEmitSlower(void) {
    u8 timer;

    if (!(g_FrameCount & 3)) {
        g_AreaPlantActiveSprite = (AreaSprite*)Area_FindFreeWorkRow();
        if (g_AreaPlantActiveSprite != 0) {
            Area_ShardInit(g_AreaPlantActiveSprite);
            SELF(Actor)->vel.x -= TO_COORD(1);
            g_AreaPlantActiveSprite->normal.vz = SELF(Actor)->vel.x;
        }
    }
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_80117818 */
MATCH static void Area_ShardsFade(void) {
    if (Area_ShardsDraw() == 0) {
        Actor_Clear();
        g_GameFlags &= ~0x40;
    }
}

/* func_80117864 */
MATCH static void Area_ShardInit(void* shard) {
    AreaSprite* p = shard;
    Actor*      a = SELF(Actor);
    s32         v;

    p->origin.x   = a->pos.x.fixed;
    p->origin.y   = a->pos.y.fixed;
    v             = a->pos.z.fixed;
    p->flags      = 1;
    p->half_size  = 0x80;
    p->timer      = 192;
    p->color_mask = 2;
    p->normal.vz  = 0;
    p->stage      = 0;
    p->count      = 0x20;
    p->origin.z   = v;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FindFreeWorkRow.inc.c"

/* func_80117900 */
MATCH static u8 Area_ShardsDraw(void) {
    u8          scratch[AREA049_CAMERA_SCRATCH_BYTES];
    u8          i;
    u8          count;
    s32         result;
    AreaSprite* work;

    Camera_SetMatrix(scratch);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT,
                            GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));

    result                  = 0;
    g_AreaPlantActiveSprite = AREA_SPRITES;
    i                       = 0;

    do {
        work = g_AreaPlantActiveSprite;
        if (work->flags != 0) {
            work->origin.z += work->normal.vz;
            work->timer -= 6;
            work->half_size += 8;
            count = --g_AreaPlantActiveSprite->count;
            if (!(count & BYTE_MASK)) {
                g_AreaPlantActiveSprite->flags = 0;
            }
            Area_SparkDraw(g_AreaPlantActiveSprite);
            result = 1;
        }
        g_AreaPlantActiveSprite++;
        i++;
    } while (i < 16);

    return result;
}

/* func_80117A30 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_80117A74 */
MATCH static void Area_DimPaletteStart(void) {
    if (SYS_TestFlag(g_Scenario9Flags, 62) != 0) {
        Area_DimPalette(0x40);
        Actor_Clear();
    }
    SELF(Actor)->header.step++;
}

/* func_80117ACC */
MATCH static void Area_DimPaletteFade(void) {
    if (SYS_TestFlag(g_Scenario9Flags, 62) != 0) {
        SELF(Actor)->timer++;
        Area_DimPalette(0x80 - (SELF(Actor)->timer >> 1));
        if (SELF(Actor)->timer >= 128) {
            Actor_Clear();
        }
    }
}

/* func_80117B60 */
MATCH static void Area_DimPalette(s32 scale) {
    u32  color;
    s32  red;
    s32  green;
    s32  blue;
    u16* dest;
    s32  i;

    i    = 0;
    dest = &g_AreaPaletteCopy[3][160];
    do {
        color = dest[-0x2000];
        red   = ((s32)(PSX_COLOR_R(color)) * scale) / 0x80;
        green = (color & HALF_MASK) >> 5 & 0x1F;
        blue  = ((s32)((color & HALF_MASK) >> 10 & 0x1F) * scale) / 0x80;
        *dest = (u16)((color & PSX_COLOR_STP_BIT) | (blue << 10) | (green << 5) | red);
        dest++;
        i++;
    } while (i < 0x10);
    g_GfxPalettePending = 1;
}

/* func_80117BF4 */
MATCH static void Area_UpdateStep2(void) {
    SYS_DISPATCH_BYTE(g_AreaStep2StepHandlers, SELF(Actor)->header.step);
}

/* func_80117C38 */
MATCH void Area_AdvanceActorStepOp(void) {
    Scene_AdvanceActorStep();
}

/* func_80117C58 */
MATCH static void Area_SpawnShardsOnFlag(void) {
    u32 slot;

    if (SYS_TestFlag(g_Scenario9Flags, g_AreaPlantShardFlags[COORD_INT(SELF(Actor)->pos.x)]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 10));
        slot = Actor_FindFreeSpawned() & BYTE_MASK;
        if (slot != GAME_NONE) {
            g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[slot].type         = 0x6E;
            g_SpawnedActors[slot].pos.x.fixed  = g_AreaPlantShardSpawnOffsets[COORD_INT(SELF(Actor)->pos.x)].x;
            g_SpawnedActors[slot].pos.y.fixed  = g_AreaPlantShardSpawnOffsets[COORD_INT(SELF(Actor)->pos.x)].y;
            COORD_SET_INT(g_SpawnedActors[slot].pos.z, 1920);
        }
        slot = Actor_FindFreeSpawned() & BYTE_MASK;
        if (slot != GAME_NONE) {
            g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[slot].type         = 0x6D;
            g_SpawnedActors[slot].area_slot    = COORD_INT(SELF(Actor)->pos.x);
        }
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step += 1;
    }
    Area_GlowDraw(0x80, 0);
}

/* func_80117DF0 */
MATCH static void Area_GlowFadeOut(void) {
    if (!(g_FrameCount & 0x1)) {
        SELF(Actor)->timer += 1;
    }
    if (SELF(Actor)->timer >= 128U) {
        Actor_Clear();
    }
    Area_GlowDraw(128 - SELF(Actor)->timer, 0);
}

/* func_80117E78 */
MATCH static void Area_GlowDraw(s32 brightness, s32 unused) {
    Actor*    actor;
    POLY_FT4* prim;
    SVECTOR*  corner;
    s32       row;
    s32       col;
    s32       half;
    s32       sum;
    /* FAKE: only the first two words of the 24-byte projection frame area are used. */
    s32       projection[AREA049_PROJECTION_WORDS];

    actor = SELF(Actor);
    row   = g_AreaPlantGlowBounds[COORD_INT(actor->pos.x)][1];
    if (row >= g_AreaPlantGlowBounds[COORD_INT(actor->pos.x)][3]) {
        return;
    }

    corner = g_ScratchPadVectors;
    do {
        col = g_AreaPlantGlowBounds[COORD_INT(actor->pos.x)][0];
        if (col < g_AreaPlantGlowBounds[COORD_INT(actor->pos.x)][2]) {
            do {
                /* FAKE: compute projection Y from the current row on each selected tile. */
                FAKE_OPAQUE(row);
                sum = row + col;
                if (sum & 1) {
                    setVector(corner, (col - 0x80) * 128 + 0x40, (row - 0x80) * 128 + 0x40, -0x340);
                    RotTransPers(corner, (s32*)SPAD_SCREEN_U16, &projection[0], &projection[1]);
                    prim = GFX_CURSOR(POLY_FT4);
                    half = abs(3 - ((g_FrameCount / 3 + sum) & 7)) + 24;
                    SetPolyFT4(prim);
                    SetShadeTex(prim, 0);
                    setXY4(prim, SPAD_SCREEN_VU16[0] - half, SPAD_SCREEN_VU16[1] - half, SPAD_SCREEN_VU16[0] + half,
                           SPAD_SCREEN_VU16[1] - half, SPAD_SCREEN_VU16[0] - half, SPAD_SCREEN_VU16[1] + half,
                           SPAD_SCREEN_VU16[0] + half, SPAD_SCREEN_VU16[1] + half);
                    PSX_SET_SEMI_TRANSPARENT(prim);
                    setUV4(prim, 224, 48, 255, 48, 224, 79, 255, 79);
                    {
                        s32 tile_x;
                        s32 tile_y;

                        tile_x = TO_COORD(col);
                        tile_y = TO_COORD(row);

                        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
                        prim->clut  = getClut(80, STAGE_PALETTE_Y + 3);
                        setRGB0(prim, brightness / 2, brightness, brightness / 2);
                        Area_CellAddPrim(tile_x, tile_y, 1, sizeof(POLY_FT4));
                    }
                }
            } while (++col < g_AreaPlantGlowBounds[COORD_INT(SELF(Actor)->pos.x)][2]);
        }
        actor = SELF(Actor);
    } while (++row < g_AreaPlantGlowBounds[COORD_INT(actor->pos.x)][3]);
}

/* D_8011818C */
PORT(const) Callback g_AreaPlantSparkModeHandlers[AREA049_SPARK_MODE_COUNT]   = {Area_SparkStart, Area_SparkRun};
/* D_80118194 */
PORT(const) Callback g_AreaPlantSparkStageHandlers[AREA049_SPARK_STAGE_COUNT] = {Area_SparkFly, Area_SparkDrift};
/* D_8011819C */
PORT(const)
Callback g_AreaPlantShardsModeHandlers[AREA049_SHARDS_MODE_COUNT] = {Area_ShardsStart, Area_ShardsEmit,
                                                                     Area_ShardsEmitSlower, Area_ShardsFade};

/* D_801181AC */
PORT(const) Callback g_AreaStepHandlers[AREA049_STEP_COUNT] = {Area_DimPaletteStart, Area_DimPaletteFade};

/* D_801181B4 */
PORT(const)
Callback g_AreaStep2StepHandlers[AREA049_STEP2_COUNT] = {Area_AdvanceActorStepOp, Area_SpawnShardsOnFlag,
                                                         Area_GlowFadeOut};

/* D_801181C0 */
Offset2 g_AreaPlantShardSpawnOffsets[AREA049_SHARD_SPAWN_COUNT] ALIGNED(4) = {
    {1294336, 3129344},
    {573440,  3325952}
};

/* D_801181D0 */
u8 g_AreaPlantShardFlags[AREA049_SHARD_FLAG_BYTES] ALIGNED(4) = {0x26, 0x27, 0x00, 0x00};

/* D_801181D4 */
u8 g_AreaPlantGlowBounds[AREA049_GLOW_SET_COUNT][AREA049_GLOW_BOUND_COUNT] ALIGNED(4) = {
    {17, 45, 20, 53},
    {6,  48, 12, 51}
};

/* D_801181DC */
AreaSprite* g_AreaPlantActiveSprite = NULL;
