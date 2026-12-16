/* area125: one source file; the bytes show no boundary inside this image. */
#include "area125_13.h"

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
