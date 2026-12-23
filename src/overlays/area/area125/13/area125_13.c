#include "area125_13.h"

/* area125: one source file; the bytes show no boundary inside this image. */

static void Area_DesertBattlefieldQuadSpriteSpawn(s32 slot);

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(125);

static s32  Area_DesertBattlefieldQuadSpritesRun(void);
static void Area_DesertBattlefieldQuadSpritesSpawnRandom(u8 count);

/* area125's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static void Area_RunMode(void) {
    SYS_DISPATCH_BYTE(g_AreaDesertBattlefieldQuadSpriteModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_DesertBattlefieldQuadSpritesInit(void) {
    Area_ClearWorkColumn();
    SELF(Actor)->header.mode++;
}

/* func_801F2C80 */
MATCH void Area_DesertBattlefieldQuadSpritesLaunch(void) {
    Area_DesertBattlefieldQuadSpriteSpawn(6);
    Area_DesertBattlefieldQuadSpriteSpawn(9);
    Area_DesertBattlefieldQuadSpriteSpawn(0xD);
    SELF(Actor)->timer = 60;
    SELF(Actor)->header.mode++;
}

/* func_801F2CD8 */
MATCH void Area_DesertBattlefieldQuadSpritesWait(void) {
    Actor* actor;

    Area_DesertBattlefieldQuadSpritesRun();
    actor = SELF(Actor);
    actor->timer--;
    if (actor->timer == 0) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2D3C */
MATCH void Area_DesertBattlefieldQuadSpritesBurstStart(void) {
    SELF(Actor)->timer = 150;
    SELF(Actor)->header.mode++;
}

/* func_801F2D6C */
MATCH void Area_DesertBattlefieldQuadSpritesBurst(void) {
    u8 count;

    if (SELF(Actor)->timer % 15 == 0) {
        Area_DesertBattlefieldQuadSpritesSpawnRandom(2);
    }
    Area_DesertBattlefieldQuadSpritesRun();
    ACTOR_COUNT_DOWN(SELF(Actor), count, timer);
    if (count == 0) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2E10 */
MATCH void Area_DesertBattlefieldQuadSpritesDrain(void) {
    if (!(Area_DesertBattlefieldQuadSpritesRun() & BYTE_MASK)) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2E58 */
MATCH void Area_DesertBattlefieldQuadSpritesResetScreen(void) {
    SELF(Actor)->screen_x = 0;
    SELF(Actor)->screen_y = 0;
    SELF(Actor)->header.mode++;
}

/* func_801F2E7C */
MATCH void Area_DesertBattlefieldQuadSpritesSpawnLoop(void) {
    s16 screen_x;
    s16 screen_y;

    screen_x = SELF(Actor)->screen_x;
    if (screen_x < 420) {
        if (screen_x < 60) {
            g_AreaDesertBattlefieldQuadSpriteWave = 0;
        } else if (screen_x < 180) {
            g_AreaDesertBattlefieldQuadSpriteWave = 1;
        } else if (screen_x < 300) {
            g_AreaDesertBattlefieldQuadSpriteWave = 2;
        } else if (screen_x < 360) {
            g_AreaDesertBattlefieldQuadSpriteWave = 3;
        } else {
            g_AreaDesertBattlefieldQuadSpriteWave = 4;
        }
        screen_y = SELF(Actor)->screen_y;
        if (screen_y == 0) {
            Area_DesertBattlefieldQuadSpritesSpawnRandom(
                g_AreaDesertBattlefieldWaveSpawnCounts[g_AreaDesertBattlefieldQuadSpriteWave]);
            SELF(Actor)->screen_y = g_AreaDesertBattlefieldWaveIntervals[g_AreaDesertBattlefieldQuadSpriteWave];
        } else {
            SELF(Actor)->screen_y = screen_y - 1;
        }
        SELF(Actor)->screen_x++;
    } else {
        SELF(Actor)->header.mode++;
    }
    Area_DesertBattlefieldQuadSpritesRun();
}

/* func_801F2F90 */
MATCH void Area_DesertBattlefieldQuadSpritesEnd(void) {
    if (!(Area_DesertBattlefieldQuadSpritesRun() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801F2FC4 */
MATCH static void Area_DesertBattlefieldQuadSpriteDraw(void* sprite) {
    DVECTOR         screen;
    u16             size[AREA125_PROJ_SIZE_COUNT];
    s16             buf[AREA125_DRAW_WORK_SLOTS];
    AreaQuadSprite* work;
    s32*            object;
    POLY_FT4*       prim;

    work   = sprite;
    object = &work->origin.x;
    prim   = GFX_CURSOR(POLY_FT4);

    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    Camera_ProjectPoint(object, &screen);
    size[0] = work->half_size;
    size[1] = work->half_size;
    Game_ProjectWorldPoint(object, size, size);

    setXY4(prim, screen.vx - ((s16)size[0] >> 1), screen.vy - ((s16)size[1] >> 1),
           (screen.vx - ((s16)size[0] >> 1)) + size[0], screen.vy - ((s16)size[1] >> 1),
           screen.vx - ((s16)size[0] >> 1), (screen.vy - ((s16)size[1] >> 1)) + size[1],
           (screen.vx - ((s16)size[0] >> 1)) + size[0], (screen.vy - ((s16)size[1] >> 1)) + size[1]);
    setUV4(prim, 224u, 48u, 255u, 48u, 224u, 79u, 255u, 79u);
    setClut(prim, 160, STAGE_PALETTE_Y + 3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    setRGB0(prim, work->shade, (work->shade >> 2) * 3, work->shade >> 1);

    Area_CellAddPrim(work->origin.x, work->origin.y, 3, sizeof(POLY_FT4));
}

/* func_801F31B0 */
MATCH static void Area_DesertBattlefieldQuadSpriteSpawn(s32 slot) {
    AreaQuadSprite* sprite;
    u8              index;
    s32             x;
    s32             y;
    s32             z;
    s32             w;

    index  = slot;
    sprite = (AreaQuadSprite*)Area_FindFreeWorkRow();
    if (sprite != NULL) {
        sprite->active    = 1;
        sprite->shade     = 0x20;
        sprite->stage     = 0;
        sprite->count     = 0;
        sprite->half_size = 0x80;
        x                 = g_AreaDesertBattlefieldQuadSpriteOrigins[index].vx << 8;
        sprite->origin.x  = x;
        y                 = g_AreaDesertBattlefieldQuadSpriteOrigins[index].vy << 8;
        sprite->origin_z  = 0;
        sprite->origin.y  = y;
        z                 = g_AreaDesertBattlefieldQuadSpriteVelocities[index].vx << 5;
        sprite->vx        = z;
        w                 = g_AreaDesertBattlefieldQuadSpriteVelocities[index].vy << 5;
        sprite->vz        = 0;
        sprite->vy        = w;
    }
}

/* func_801F3268 */
MATCH static void Area_DesertBattlefieldQuadSpritesSpawnRandom(u8 count) {
    u8 order[AREA125_QUAD_SPRITE_SLOT_COUNT];
    u8 i;
    u8 a;
    u8 b;
    u8 held;

    for (i = 0; i < ARRAY_COUNT(order); i++) {
        order[i] = i;
    }
    for (i = 0; i < 16; i++) {
        a        = RANDOM_MASK(0xF);
        b        = RANDOM_MASK(0xF);
        held     = order[a];
        order[a] = order[b];
        order[b] = held;
    }
    for (i = 0; i < count; i++) {
        Area_DesertBattlefieldQuadSpriteSpawn(order[i]);
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FindFreeWorkRow.inc.c"

#include "shared/Area_ClearWorkColumn.inc.c"

/* func_801F33B0 */
MATCH static s32 Area_DesertBattlefieldQuadSpritesRun(void) {
    u8              scratch[AREA125_CAMERA_MATRIX_BYTES];
    AreaQuadSprite* sprite;
    u8              handled;
    u8              count;
    u8              i;
    s32             y;

    Camera_SetMatrix(scratch);
    handled = 0;
    sprite  = AREA_QUAD_SPRITES;
    i       = 0;
    do {
        if (sprite->active != 0) {
            handled = 1;
            switch (sprite->stage) {
                case 0:
                    sprite->shade += 4;
                    count = sprite->count += 1;
                    if (count == 0x10) {
                        sprite->stage += 1;
                    }
                    break;
                case 1:
                    sprite->shade -= 4;
                    count = sprite->count += 1;
                    if (count == 0x20) {
                        sprite->active = 0;
                    }
                    break;
            }
            sprite->origin.x += sprite->vx;
            sprite->half_size += 8;
            y                = sprite->origin.y + sprite->vy;
            sprite->origin.y = y;
            sprite->origin_z = TO_COORD(Area_HeightSample(sprite->origin.x, y));
            Area_DesertBattlefieldQuadSpriteDraw(sprite);
        }
        sprite++;
        i++;
    } while (i < 0x10);
    return handled;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SpawnWeightedActor.inc.c"

/* func_801F362C */
MATCH void Area_BattlefieldSpawnWeightedActor(void) {
    Area_SpawnWeightedActor();
}

/* D_801F364C */
DVECTOR g_AreaDesertBattlefieldQuadSpriteOrigins[AREA125_QUAD_SPRITE_SLOT_COUNT] ALIGNED(4) = {
    {0x1880, 0x1680},
    {0x1880, 0x1600},
    {0x1880, 0x1580},
    {0x1900, 0x1580},
    {0x1980, 0x1580},
    {0x1A00, 0x1580},
    {0x1A80, 0x1580},
    {0x1A80, 0x1600},
    {0x1A80, 0x1680},
    {0x1A80, 0x1700},
    {0x1A80, 0x1780},
    {0x1A00, 0x1780},
    {0x1980, 0x1780},
    {0x1900, 0x1780},
    {0x1880, 0x1780},
    {0x1880, 0x1700},
};
/* D_801F368C */
DVECTOR g_AreaDesertBattlefieldQuadSpriteVelocities[AREA125_QUAD_SPRITE_SLOT_COUNT] ALIGNED(4) = {
    {-0x0100, 0x0000 },
    {-0x0100, -0x0080},
    {-0x0100, -0x0100},
    {-0x0080, -0x0100},
    {0x0000,  -0x0100},
    {0x0080,  -0x0100},
    {0x0100,  -0x0100},
    {0x0100,  -0x0080},
    {0x0100,  0x0000 },
    {0x0100,  0x0080 },
    {0x0100,  0x0100 },
    {0x0080,  0x0100 },
    {0x0000,  0x0100 },
    {-0x0080, 0x0100 },
    {-0x0100, 0x0100 },
    {-0x0100, 0x0080 },
};
/* D_801F36CC */
PORT(const)
Callback g_AreaDesertBattlefieldQuadSpriteModeHandlers[AREA125_MODE_HANDLER_COUNT] ALIGNED(4) = {
    (Callback)Area_DesertBattlefieldQuadSpritesInit,        (Callback)Area_DesertBattlefieldQuadSpritesLaunch,
    (Callback)Area_DesertBattlefieldQuadSpritesWait,        (Callback)Area_DesertBattlefieldQuadSpritesBurstStart,
    (Callback)Area_DesertBattlefieldQuadSpritesBurst,       (Callback)Area_DesertBattlefieldQuadSpritesDrain,
    (Callback)Area_DesertBattlefieldQuadSpritesResetScreen, (Callback)Area_DesertBattlefieldQuadSpritesSpawnLoop,
    (Callback)Area_DesertBattlefieldQuadSpritesEnd};
/* D_801F36F0 */
u8        g_AreaDesertBattlefieldWaveSpawnCounts[AREA125_WAVE_COUNT] ALIGNED(4)     = {0x02, 0x04, 0x04, 0x02, 0x01};
/* D_801F36F8 */
u8        g_AreaDesertBattlefieldWaveIntervals[AREA125_WAVE_COUNT] ALIGNED(4)       = {0x1E, 0x1E, 0x0F, 0x1E, 0x0F};
static u8 s_AreaDesertBattlefieldSetupStream[AREA125_SETUP_STREAM_BYTES] ALIGNED(4) = {
    0x90, 0x00, 0x4F, 0x00, 0x00, 0x51, 0x00, 0x28, 0xFF, 0x03, 0x00, 0x00, 0x01, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x51,
    0x00, 0x28, 0xFF, 0x0A, 0x00, 0x00, 0x01, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x51, 0x00, 0x28, 0xFF, 0x05, 0x00, 0x00,
    0x01, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x51, 0x00, 0x28, 0xFF, 0x07, 0x00, 0x00, 0x01, 0x90, 0x00, 0x4F, 0x00, 0x00,
    0x51, 0x00, 0x28, 0xFF, 0x1D, 0x00, 0x00, 0x01, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x51, 0x00, 0x28, 0xFF, 0x1E, 0x00,
    0x00, 0x01, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x51, 0x00, 0x28, 0xFF, 0x0F, 0x00, 0x00, 0x01, 0x90, 0x00, 0x4F, 0x00,
    0x00, 0x51, 0x00, 0x28, 0xFF, 0x21, 0x00, 0x00, 0x01, 0xF0, 0x0C, 0x75, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x1B, 0x00,
    0x18, 0x91, 0x3F, 0x01, 0x00, 0x00, 0xFE, 0xF0, 0x0C, 0x76, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x1B, 0x00, 0x18, 0x92,
    0x0F, 0x00, 0x00, 0x01, 0xFE, 0xF0, 0x0C, 0x8B, 0x90, 0x00, 0x4C, 0x00, 0x00, 0x1B, 0x00, 0x18, 0xA1, 0x1F, 0x02,
    0x00, 0x01, 0xFE, 0xF0, 0x0C, 0x8C, 0x90, 0x00, 0x4E, 0x00, 0x00, 0x1B, 0x00, 0x18, 0xA2, 0x18, 0x01, 0x00, 0x01,
    0xFE, 0xF0, 0x0C, 0x8D, 0x90, 0x00, 0x55, 0x00, 0x00, 0x1B, 0x00, 0x18, 0xA3, 0x03, 0x03, 0x00, 0x00, 0xFE, 0xF0,
    0x0C, 0x8E, 0x90, 0x00, 0x4F, 0x00, 0x00, 0x1B, 0x00, 0x18, 0xA4, 0x0F, 0x00, 0x00, 0x01, 0xFE, 0xFF, 0x00,
};
static u8 s_AreaDesertBattlefieldScript0[AREA125_SCRIPT0_BYTES] ALIGNED(4) = {0xFF, 0x00, 0x00, 0x00};
/* D_801F37D4 */
void*     g_AreaDesertBattlefieldScripts[AREA125_SCRIPT_COUNT] ALIGNED(4)  = {(void*)s_AreaDesertBattlefieldScript0};
/* D_801F37D8 */
Cell2     g_AreaSpawnPositions[AREA125_SPAWN_COUNT] ALIGNED(4)             = {
    {0x15, 0x10},
    {0x23, 0x13},
    {0x1F, 0x20},
    {0x0C, 0x25},
    {0x1F, 0x1B},
    {0x15, 0x16},
    {0x25, 0x0B},
    {0x23, 0x23},
};
/* D_801F37E8 */
u8       g_AreaSpawnWeights[AREA125_SPAWN_COUNT] ALIGNED(4) = {0x10, 0x0C, 0x0C, 0x08, 0x08, 0x04, 0x02, 0x02};
/* D_801F37F0 */
AreaLoad g_AreaLoad                                         = {
    s_AreaDesertBattlefieldSetupStream,
    NULL,
    g_AreaSpawnPositions,
    NULL,
    g_AreaDesertBattlefieldScripts,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    0,
    0,
    6,
    0,
    NULL,
    NULL,
    NULL,
    Area_BattlefieldSpawnWeightedActor,
};
/* D_801F3834 */
u8 g_AreaDesertBattlefieldQuadSpriteWave ALIGNED(4) = 0x00;
