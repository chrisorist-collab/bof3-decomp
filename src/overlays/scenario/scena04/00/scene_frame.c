#include "scena04_00.h"
#include "menu/save_data.h"

/* scena04: scene modes. */

/* Addressing the byte array directly keeps the retail area ID load. */
#define CLEAR_SCENE_VARS() (*(u32_alias*)g_ScriptVars = 0)

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

static void Scene_BoxDrawLines(u8 weight, u8 shade);

static void           Scene_SeedLaserRays(void);
static void           Scene_BoxFillVertices(SceneBox* box);
static void           Scene_BoxDrawQuad(u8 v0, u8 v1, u8 v2, u8 v3, s32 shade0, s32 shade1);
static void           Scene_ParticlesClear(void);
static SceneParticle* Scene_ParticleFindFree(void);
static void           Scene_ParticlesDrawAll(void);

/* func_801F6D44 */
MATCH static void Scene_InitLaserBox(void) {
    SceneBox* box;
    Actor*    work;

    work              = SELF(Actor);
    box               = (SceneBox*)&work->vel.x;
    work->vel.z       = TO_COORD(256);
    box->far.pos.vz   = TO_COORD(256);
    work->vel.x       = 5668864;
    work->vel.y       = 1212416;
    work->args[1]     = 0;
    work->gravity     = TO_COORD(544);
    box->far.pos.vx   = 5668864;
    box->far.pos.vy   = 1212416;
    work->pos.x.fixed = 0x4000;
    COORD_SET_INT(work->pos.y, 544);
    Scene_SeedLaserRays();
    SELF(Actor)->timer = 8;
    SELF(Actor)->header.mode += 1;
}

/* func_801F6DD4 */
MATCH void Scene_ExpandLaserBox(void) {
    Actor*    work;
    SceneBox* box;
    s32       fraction;

    work     = SELF(Actor);
    box      = (SceneBox*)&work->vel.x;
    fraction = (0x10 - work->timer * 2) & 0xFE;
    box->far.pos.vx += COORD_ONE;
    work->pos.x.fixed += 0x2000;
    work->pos.y.fixed += 0x220000;
    Scene_BoxDrawLines(fraction, 0xFF);
    Scene_BoxFillVertices(box);
    if (--SELF(Actor)->timer == 0) {
        SELF(Actor)->timer = 64;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F6EA4 */
MATCH void Scene_HoldLaserBox(void) {
    Actor* work;
    Actor* actor;
    u8     mode;

    work = SELF(Actor);
    Scene_BoxFillVertices((SceneBox*)&work->vel.x);
    Scene_BoxDrawLines(0x10, 0xFF);
    actor        = SELF(Actor);
    mode         = actor->timer - 1;
    actor->timer = mode;
    if (mode == 0) {
        SELF(Actor)->timer = 4;
        SELF(Actor)->header.mode += 1;
    }
}

/* Steps the scene's entrance focus one cell and fades out the shade as the timer runs down. */
/* func_801F6F2C */
MATCH static void Scene_FadeLaserBox(void) {
    Actor* work;
    Actor* actor;
    u8     mode;
    u8     level;

    work              = SELF(Actor);
    work->args[1]     = work->args[1] + 0x4000;
    work->pos.x.fixed = work->pos.x.fixed + TO_COORD(1);
    Scene_BoxFillVertices((SceneBox*)&work->vel.x);
    level = SELF(Actor)->timer;
    Scene_BoxDrawLines(0x10, (level == 8) ? 0xFF : level << 5);
    actor        = SELF(Actor);
    mode         = actor->timer - 1;
    actor->timer = mode;
    if (mode == 0) {
        SELF(Actor)->timer = 32;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F6FF8 */
MATCH static void Scene_LingerLaserBox(void) {
    Actor* work;

    Scene_BoxFillVertices((SceneBox*)&SELF(Actor)->vel.x);
    work = SELF(Actor);
    work->timer--;
    if (work->timer == 0) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F7064 */
MATCH static void Scene_ClearActor(void) {
    Actor_Clear();
}

/* Fill the eight vertex records of the box: each cross-section's corner point and its two half extents. */
/* func_801F7084 */
MATCH static void Scene_BoxFillVertices(SceneBox* box) {
    ScenePathPoint* vertex;
    s32*            scratch;
    u16             tpage;

    tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
    GFX_AddDitheredDrawMode(GFX_LAYER_UI, tpage);
    vertex = g_SceneLaserCorners;
    setVector(vertex, box->near.pos.vx, box->near.pos.vy + box->near.half_y, box->near.pos.vz + box->near.half_z);
    vertex++;
    setVector(vertex, box->near.pos.vx, box->near.pos.vy - box->near.half_y, box->near.pos.vz + box->near.half_z);
    vertex++;
    setVector(vertex, box->near.pos.vx, box->near.pos.vy + box->near.half_y, box->near.pos.vz);
    vertex++;
    setVector(vertex, box->near.pos.vx, box->near.pos.vy - box->near.half_y, box->near.pos.vz);
    vertex++;
    setVector(vertex, box->far.pos.vx, box->far.pos.vy + box->far.half_y, box->far.pos.vz + box->far.half_z);
    vertex++;
    setVector(vertex, box->far.pos.vx, box->far.pos.vy - box->far.half_y, box->far.pos.vz + box->far.half_z);
    vertex++;
    setVector(vertex, box->far.pos.vx, box->far.pos.vy + box->far.half_y, box->far.pos.vz);
    scratch = &vertex->vx;
    vertex++;
    setVector(vertex, box->far.pos.vx, box->far.pos.vy - box->far.half_y, box->far.pos.vz);
    Camera_SetMatrix(scratch);
    Scene_BoxDrawQuad(0, 1, 2, 3, 1, 1);
    Scene_BoxDrawQuad(0, 1, 4, 5, 1, 0);
    Scene_BoxDrawQuad(2, 0, 6, 4, 1, 0);
    Scene_BoxDrawQuad(1, 3, 5, 7, 1, 0);
    Scene_BoxDrawQuad(2, 3, 6, 7, 1, 0);
}

/* Draws a Gouraud quad through four path points, two corners per shade, flickering with the frame parity. */
/* func_801F732C */
MATCH static void Scene_BoxDrawQuad(u8 v0, u8 v1, u8 v2, u8 v3, s32 shade0, s32 shade1) {
    POLY_G4* prim;
    u8       color0;
    u8       color1;

    prim = GFX_BeginPolyG4(1);
    Camera_ProjectPoint((s32*)&g_SceneLaserCorners[v0], (DVECTOR*)&prim->x0);
    Camera_ProjectPoint((s32*)&g_SceneLaserCorners[v1], (DVECTOR*)&prim->x1);
    Camera_ProjectPoint((s32*)&g_SceneLaserCorners[v2], (DVECTOR*)&prim->x2);
    Camera_ProjectPoint((s32*)&g_SceneLaserCorners[v3], (DVECTOR*)&prim->x3);
    color0 = (shade0 << 7) | ((g_FrameCount & 1) << 2);
    color1 = (shade1 << 7) | ((g_FrameCount & 1) << 2);
    setRGB0(prim, color0, color0, color0 >> 1);
    setRGB1(prim, color0, color0, color0 >> 1);
    setRGB2(prim, color1, color1, color1 >> 1);
    setRGB3(prim, color1, color1, color1 >> 1);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
}

/* func_801F747C */
MATCH static void Scene_SeedLaserRays(void) {
    s32* key;

    key                   = &g_SceneLaserRays[0].start_x;
    *key                  = 0x568000;
    g_SceneRayFirstStartY = 0x118000;
    g_SceneRayFirstStartZ = TO_COORD(768);
    g_SceneRayFirstEndX   = 0x5E8000;
    g_SceneRayFirstEndY   = 0xF0000;
    g_SceneRayFirstEndZ   = TO_COORD(1024);
    key += 8;
    *key                   = 0x568000;
    g_SceneRaySecondStartY = 0x118000;
    g_SceneRaySecondStartZ = TO_COORD(576);
    g_SceneRaySecondEndX   = 0x5E8000;
    g_SceneRaySecondEndY   = 0xF0000;
    g_SceneRaySecondEndZ   = TO_COORD(576);
    key += 8;
    *key                  = 0x568000;
    g_SceneRayThirdStartY = 0x138000;
    g_SceneRayThirdStartZ = TO_COORD(768);
    g_SceneRayThirdEndX   = 0x5E8000;
    g_SceneRayThirdEndY   = 0x158000;
    g_SceneRayThirdEndZ   = TO_COORD(1024);
    key += 8;
    *key                   = 0x568000;
    g_SceneRayFourthStartY = 0x138000;
    g_SceneRayFourthStartZ = TO_COORD(640);
    g_SceneRayFourthEndX   = 0x5E8000;
    g_SceneRayFourthEndY   = 0x160000;
    g_SceneRayFourthEndZ   = TO_COORD(704);
    key += 8;
    *key                  = 0x568000;
    g_SceneRayFifthStartY = 0x138000;
    g_SceneRayFifthStartZ = TO_COORD(288);
    g_SceneRayFifthEndX   = 0x5E8000;
    g_SceneRayFifthEndY   = 0x160000;
    g_SceneRayFifthEndZ   = TO_COORD(288);
}

#define KEY_WORD(off, n) (*(s32*)((u8*)g_SceneLaserRays + (off) + (n) * 4))

/* func_801F75BC */
MATCH static void Scene_BoxDrawLines(u8 weight, u8 shade) {
    LINE_G2* line;
    s32      point[VEC3_AXIS_COUNT];
    u8       i;
    u32      off;
    u32      flicker;
    u8       first_tint;
    s16      tint;

    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    /* Passing NULL to the unused parameter changes retail's unprototyped call bytes. */
    FAKE_NO_PROTO(Camera_SetMatrix)(PORT(NULL));
    for (i = 0; i < 5; i++) {
        line = GFX_CURSOR(LINE_G2);
        SetLineG2(line);
        PSX_SET_SEMI_TRANSPARENT(line);
        off      = i << 5;
        point[0] = (((KEY_WORD(off, 4) - KEY_WORD(off, 0)) * weight) >> 4) + KEY_WORD(off, 0);
        point[1] = (((KEY_WORD(off, 5) - KEY_WORD(off, 1)) * weight) >> 4) + KEY_WORD(off, 1);
        point[2] = (((KEY_WORD(off, 6) - KEY_WORD(off, 2)) * weight) >> 4) + KEY_WORD(off, 2);
        Camera_ProjectPoint((s32*)((u8*)g_SceneLaserRays + off), (DVECTOR*)&line->x0);
        Camera_ProjectPoint(point, (DVECTOR*)&line->x1);
        flicker    = (g_FrameCount & 1) << 2;
        first_tint = (u8)(((flicker + 0x80) * shade) >> 8);
        setRGB0(line, ((flicker + 0x80) * shade) >> 8, ((flicker + 0x80) * shade) >> 8, first_tint >> 1);
        tint = (flicker * shade) >> 8;
        setRGB1(line, tint, tint, (u8)tint >> 1);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(LINE_G2));
    }
}

/* func_801F77A8 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_UpdateActorMode.inc.c"

/* func_801F77EC */
MATCH static void Scene_InitPlumePath(void) {
    ScenePath* work;
    u8         i;

    work = &SCENE_PARTICLE_PATH_WORK->path;
    setVector(&work->focus, g_PartyActors[0].pos.x.fixed, g_AreaFocus.y.fixed, g_PartyActors[0].pos.z.fixed >> 8);
    i = 0;
    do {
        work->points[i].vx = work->focus.vx + g_ScenePlumeOffsetsX[i];
        work->points[i].vy = work->focus.vy + g_ScenePlumeOffsetsY[i];
        {
            Coord sample_x = {work->points[i].vx};
            Coord sample_y = {work->points[i].vy};

            work->points[i].vz = (s16)Area_HeightSample(sample_x.fixed, sample_y.fixed) << 8;
        }
        i++;
    } while (i < ARRAY_COUNT(work->points));
    Scene_ParticlesClear();
    SELF(Actor)->vel.x = 512;
    SELF(Actor)->header.mode++;
}

/* Every 16 ticks, spawn a particle from the path origin toward each path point; then follow the focus and leave on the last tick. */
/* func_801F78F4 */
MATCH static void Scene_PathSpawnParticles(void) {
    /* FAKE: retail reserves 16 bytes of unused stack. */
    FAKE_STACK_PADS(u8, 16);
    ScenePath*     work;
    SceneParticle* particle;
    u8             i;

    work = &SCENE_PARTICLE_PATH_WORK->path;
    if ((SELF(Actor)->vel.x & 0xF) == 0) {
        i = 0;
        do {
            particle = Scene_ParticleFindFree();
            if (particle != NULL) {
                *(ScenePathPoint*)particle = *(ScenePathPoint*)work;
                particle->velocity.vx      = (work->points[i].vx - work->focus.vx) >> 4;
                particle->velocity.vy      = (work->points[i].vy - work->focus.vy) >> 4;
                particle->velocity.vz      = (work->points[i].vz - work->focus.vz) >> 4;
                VectorNormal(&particle->velocity, &particle->velocity);
                particle->shade = 0x80;
                particle->scale = 0x1000;
                particle->life  = 0x80;
            }
            i++;
        } while (i < 8);
    }
    setVector(&work->focus, g_PartyActors[0].pos.x.fixed, g_AreaFocus.y.fixed, g_PartyActors[0].pos.z.fixed >> 8);
    Scene_ParticlesDrawAll();
    if (--SELF(Actor)->vel.x == 0) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F7A64 */
MATCH static void Scene_ClearPlumePath(void) {
    Actor_Clear();
}

/* func_801F7A84 */
MATCH static void Scene_UpdateRocketSmoke(void) {
    SYS_DISPATCH_TASK(g_SceneSmokeHandlers, mode, g_Self);
}

/* func_801F7AC8 */
MATCH void Scene_InitRocketSmoke(void) {
    Actor* work;

    Scene_ParticlesClear();
    work = SELF(Actor);
    work->header.mode += 1;
}

/* func_801F7B00 */
MATCH static void Scene_EmitRocketSmoke(void) {
    /* FAKE: unused frame, 16 bytes. */
    FAKE_STACK_PADS(u8, 16);
    SceneParticle* particle;
    s32            height;

    if ((g_FrameCount & 0x7) == 0) {
        particle = Scene_ParticleFindFree();
        if (particle != NULL) {
            particle->pos.vx      = g_Actors[1].pos.x.fixed;
            particle->pos.vy      = g_Actors[1].pos.y.fixed;
            height                = g_Actors[1].pos.z.fixed;
            particle->velocity.vx = 0;
            particle->velocity.vy = 0;
            particle->velocity.vz = 0;
            particle->shade       = 0x80;
            particle->scale       = 0x800;
            particle->life        = 0x80;
            particle->pos.vz      = height >> 8;
        }
    }
    Scene_ParticlesDrawAll();
    if (g_ScriptVarsReq.byte == 3) {
        Scene_AdvanceActorMode();
    }
}

/* func_801F7BC0 */
MATCH void Scene_BurstRocketSmoke(void) {
    SceneParticle* particle;
    u8             i;
    s32            angle;
    s32*           spot;

    i    = 0;
    spot = &g_Actors[1].pos.x.fixed;
    for (; i < 16; i++) {
        particle = Scene_ParticleFindFree();
        if (particle != NULL) {
            particle->pos.vx      = spot[0];
            angle                 = i << 8;
            particle->pos.vy      = spot[1];
            particle->pos.vz      = spot[2] >> 8;
            particle->velocity.vx = rsin(angle) >> 2;
            particle->velocity.vy = rcos(angle) >> 2;
            particle->velocity.vz = 0;
            particle->shade       = 0x40;
            particle->scale       = 0x800;
            particle->life        = 0x40;
        }
    }
    Scene_ParticlesDrawAll();
    SELF(Actor)->vel.x = 0x40;
}

/* func_801F7CA8 */
MATCH static void Scene_FadeRocketSmoke(void) {
    Scene_ParticlesDrawAll();
    SELF(Actor)->vel.x = SELF(Actor)->vel.x - 1;
    if (SELF(Actor)->vel.x == 0) {
        Actor_Clear();
    }
}

/* Draw one particle as a semi-transparent billboard quad at its projected position, shaded by its brightness. */
/* func_801F7CF0 */
MATCH static void Scene_ParticleDraw(SceneParticle* particle) {
    POLY_FT4* prim;
    DVECTOR   screen;
    DVECTOR   scale;
    VECTOR    pos;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256) & HALF_MASK, NULL);
    {
        Coord cell_x = {particle->pos.vx};
        Coord cell_y = {particle->pos.vy};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 1, sizeof(DR_MODE));
    }
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    screen.vx = (u32)particle->scale >> 6;
    pos       = particle->pos;
    pos.vz <<= 8;
    Game_ProjectWorldPoint(&pos, &screen, &scale);
    Camera_ProjectPoint((s32*)&pos, &screen);
    prim->x0 = prim->x2 = screen.vx - scale.vx;
    prim->x1 = prim->x3 = screen.vx + scale.vx;
    prim->y0 = prim->y1 = screen.vy - scale.vx;
    prim->y2 = prim->y3 = screen.vy + scale.vx;
    setClut(prim, 160, STAGE_PALETTE_Y + 3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    setUVWH(prim, 224, 48, 31, 31);
    setRGB0(prim, particle->shade, particle->shade, particle->shade);
    {
        Coord cell_x = {particle->pos.vx};
        Coord cell_y = {particle->pos.vy};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 1, sizeof(POLY_FT4));
    }
}

/* func_801F7EC0 */
MATCH static void Scene_ParticlesDrawAll(void) {
    u8             camera[SCENA04_CAMERA_WORK_BYTES];
    SceneParticle* particle;
    u8             i;
    s32            height;

    Camera_SetMatrix(camera);
    particle = SCENE_PARTICLE_PATH_WORK->particles;
    for (i = 0; i < 128; particle++, i++) {
        if (particle->life != 0) {
            Scene_ParticleDraw(particle);
            particle->pos.vx += particle->velocity.vx;
            particle->pos.vy += particle->velocity.vy;
            particle->pos.vz += particle->velocity.vz;
            height = Area_HeightSample(particle->pos.vx, particle->pos.vy);
            if (particle->pos.vz < height) {
                particle->pos.vz      = height;
                particle->velocity.vz = 0;
                VectorNormal(&particle->velocity, &particle->velocity);
            }
            particle->shade--;
            particle->scale += 4;
            particle->life--;
        }
    }
}

/* func_801F7FCC */
MATCH static void Scene_ParticlesClear(void) {
    s32            index;
    SceneParticle* cell;

    cell  = SCENE_PARTICLE_PATH_WORK->particles;
    index = 0;
    do {
        cell->life = 0;
        index += 1;
        cell += 1;
    } while ((index & BYTE_MASK) < 0x80U);
}

/* func_801F7FF8 */
MATCH static SceneParticle* Scene_ParticleFindFree(void) {
    SceneParticle* p;
    u8             i;

    p = SCENE_PARTICLE_PATH_WORK->particles;
    for (i = 0; i < 128; i++) {
        if (p->life == 0) {
            return p;
        }
        p++;
    }
    return NULL;
}

/* Area_CellAddPrim with the caller's tag stored in the slot and an unmasked size. */
/* func_801F8034 */
MATCH static void Scene_AddTaggedPrim(s32 x, s32 y, s32 depth, s32 size, u32 tag) {
    u8*  cursor;
    u8*  next;
    u8*  packet;
    u32* slot;
    u32  offset;
    u8*  limit;
    s32  index;
    s32  value;
    s32  cell;
    s32  seed;
    s32  count;
    s32  addend;

    index = FIX_INT(x) - g_AreaTileOriginX;
    value = FIX_INT(y) - g_AreaTileOriginY;
    if (x & HALF_MASK) {
        value += 1;
    }
    /* FAKE: keeps index in its own pseudo so the sum lands in a fresh register, as in Area_CellAddPrim. */
    FAKE(index++; index--);
    cell = index;
    cell += value;
    seed = (s8)depth;
    if (y & HALF_MASK) {
        addend = seed + 1;
        count  = cell + addend;
    } else {
        count = cell + seed;
    }
    if ((u32)count < 56) {
        cursor = g_GfxPrimCursor;
        limit  = MEM_PTR(u8, g_GfxBufferIndex * 0x9000 + PRIM_ARENA_BASE);
        next   = cursor + size;
        if (next < limit) {
            offset = (g_GfxBufferIndex + 4) * sizeof(AreaCellPacketList) + count * sizeof(g_AreaCellPacketLists[0]);
            packet = *(u8**)((u8*)&g_AreaCellPacketLists[0][0].tail + offset);
            setaddr(packet, cursor);
            g_GfxPrimCursor                                             = next;
            *(P_TAG**)((u8*)&g_AreaCellPacketLists[0][0].tail + offset) = (P_TAG*)(uptr)tag;
        }
    }
}

/* func_801F8124 */
MATCH void Scene_RunFrame(void) {
    SYS_DISPATCH_BYTE(g_SceneFrameHandlers, g_ScenarioMode);
}

/* func_801F8160 */
MATCH static void Scene_InitTowerChapter(void) {
    SCENE_INIT_CHAPTER_FLAGS(g_Scenario4Flags[0]);
}

/* Momo Tower First Floor: run the scene hand-over for area 0x28, then the area 0x2A, 0x30, 0x36 and 0x41 tail. */
/* func_801F817C */
MATCH static void Scene_MomoTowerHandOver(void) {
    u8  index;
    u8* slot;
    u8* pad_flag;

    if (g_GameAreaId == AREA_ID_MOMO_TOWER_FIRST_FLOOR) {
        if (g_GameCellType == 7) {
            if (SYS_TestFlag(g_SceneFlags, 3) == 0) {
                SYS_SetFlag(g_SceneFlags, 3);
                CLEAR_SCENE_VARS();
                SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                SND_BGMPlay(0x3F, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                Game_SetScriptActive();
                g_ScenarioState.step     = 1;
                g_ScenarioState.sub_step = 7;
                Scene_RunScenario(1);
                Scene_SetupParty(1);
            }
        }
        if (SYS_TestFlag(g_SceneFlags, 4) != 0) {
            if (SYS_TestFlag(g_SceneFlags, 5) == 0) {
                switch (g_ScriptVars[1]) {
                    case 0:
                        g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                        break;
                    case 1:
                        Area_ScrollStartRoute(1);
                    case 2:
                    default:
                        Party_BattlersHide();
                        break;
                }
            }
        }
    }
    if (g_GameAreaId == AREA_ID_MOMO_TOWER_OUTSIDE) {
        if (SYS_TestFlag(g_SceneFlags, 1) == 0) {
            SYS_SetFlag(g_SceneFlags, 1);
            CLEAR_SCENE_VARS();
            Scene_RunScenario(0);
            Scene_SetupParty(0);
        }
        if (SYS_TestFlag(g_SceneFlags, 3) != 0) {
            if (SYS_TestFlag(g_SceneFlags, 4) == 0) {
                Party_BattlersHide();
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            }
        }
    }
    if (g_GameAreaId == AREA_ID_MOMO_TOWER_TOP) {
        if (g_GameCellType == 3) {
            CLEAR_SCENE_VARS();
            if (SYS_TestFlag(g_SceneFlags, 6) == 0) {
                SYS_SetFlag(g_SceneFlags, 6);
                g_GameRequestType = 5;
                Scene_SetupParty(3);
            }
            if (SYS_TestFlag(g_SceneFlags, 7) == 0) {
                Area_CellSetCode(0x83, 6, 0x51);
                Area_CellSetCode(0x84, 6, 0x51);
            }
        }
    }
    if (g_GameAreaId == AREA_ID_ROCKET_LANDING) {
        CLEAR_SCENE_VARS();
    }
    if (g_GameAreaId == AREA_ID_MOMO_TOWER_WORLD_MAP) {
        if (SYS_TestFlag(g_SceneFlags, 7) != 0) {
            if (SYS_TestFlag(g_SceneFlags, 0xC) == 0) {
                CLEAR_SCENE_VARS();
                Area_ScrollStartRoute(0);
                pad_flag = &g_Game.members[0].active_flags;
                *pad_flag &= 0xDF;
                g_Game.members[1].active_flags &= 0xDF;
                g_Game.members[2].active_flags &= 0xDF;
                /* kept: the slot index round-trips through the scratch word so each row address re-reads it; a local index drops 0xA8 bytes (0x418 vs 0x4C0) and typed g_SpawnedActors rows drop 0xC0. */
                slot  = (u8*)&g_ScratchPad;
                index = Actor_FindFreeSpawned();
                *slot = index;
                if (index != 0xFF) {
                    /* FAKE: retail indexes D_80143FC8/CD/D1 by 0x74-byte PS1 stride; host uses typed g_SpawnedActors. */
                    FAKE(D_80143FC8[*slot * 0x74u] = 1;)
                    PORT(g_SpawnedActors[*slot].header.flags = 1;)
                    FAKE(D_80143FCD[*slot * 0x74u] = 0x13;)
                    PORT(g_SpawnedActors[*slot].type = 0x13;)
                    g_SpawnedActors[*slot].camera_angle.x = -0xC6;
                    FAKE_BARRIER();
                    g_SpawnedActors[*slot].camera_angle.y = g_AreaCameraAngleY;
                    FAKE_BARRIER();
                    g_SpawnedActors[*slot].camera_angle.z = g_AreaCameraAngleZ;
                    FAKE_BARRIER();
                    FAKE(D_80143FD1[*slot * 0x74u] = 0x40;)
                    PORT(g_SpawnedActors[*slot].layer = 0x40;)
                }
                index = Actor_FindFreeSpawned();
                *slot = index;
                if (index != 0xFF) {
                    /* FAKE: retail indexes D_80143FC8/CD by 0x74-byte PS1 stride; host uses typed g_SpawnedActors. */
                    FAKE(D_80143FC8[*slot * 0x74u] = 1;)
                    PORT(g_SpawnedActors[*slot].header.flags = 1;)
                    FAKE(D_80143FCD[*slot * 0x74u] = 0x2E;)
                    PORT(g_SpawnedActors[*slot].type = 0x2E;)
                }
            }
        }
    }
    g_ScenarioMode = 2;
}

/* func_801F863C */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801F8678 */
MATCH void Scene_ModeIdle(void) {
}

/* Runs one step of the scena04 scenario script, picked by g_ScenarioState.step. */
/* func_801F8680 */
MATCH void Scene_RunTowerVisit(void) {
    u8 slot;

    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_GameFlags &= ~GAME_FLAG_SCRIPT_ACTIVE;
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
        case 1: {
            u16* timer;

            timer = &g_ScenarioState.timer;
            if (*timer != 0) {
                *timer = *timer - 1;
                break;
            }
            Scene_SetupParty(0);
            g_ScenarioState.sub_step = 2;
            break;
        }
        case 2:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            Area_CellSetPalette(0x57, 0x12);
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            slot                              = Actor_FindFreeSpawned();
            g_ScenarioState.staged_actor_slot = slot;
            if ((s8)slot != -1) {
                g_SpawnedActors[(s8)slot].header.flags                      = ACTOR_FLAG_IN_USE;
                g_SpawnedActors[(s8)g_ScenarioState.staged_actor_slot].type = 0x29;
            }
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            if ((g_SpawnedActors[(s8)g_ScenarioState.staged_actor_slot].header.flags & ACTOR_FLAG_IN_USE) != 0) {
                break;
            }
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 5;
            break;
        case 5: {
            u16* timer;

            timer = &g_ScenarioState.timer;
            if (*timer != 0) {
                *timer = *timer - 1;
                break;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            *timer                   = 60;
            g_ScenarioState.sub_step = 6;
            g_ScriptVars[0]++;
            break;
        }
        case 6:
            if (g_ScenarioState.timer != 0) {
                g_AreaCameraHeight += g_SceneBlastTremors[g_ScenarioState.timer & 3] * 0x40;
                g_AreaCameraRefreshCount = 2;
                g_ScenarioState.timer--;
                break;
            }
            Game_ClearScriptActive();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            g_ScriptVars[0]++;
            break;
        case 7:
            if (g_ScriptVars[0] != 0x14) {
                break;
            }
            SND_StartDecrescendo(0, 1, BGM_CUE_LEVEL_DEFAULT, 0x40);
            SND_XAStartStream(4, 1);
            g_ScenarioState.sub_step = 8;
            break;
        case 8: {
            u16* timer;

            timer = &g_ScenarioState.timer;
            if (*timer != 128) {
                g_AreaCameraOffsetZ      = *timer * 9;
                g_AreaCameraRefreshCount = 2;
                (*timer)++;
                break;
            }
            SND_SeqStop(0, 1);
            g_ScenarioState.sub_step = 9;
            *timer                   = *timer >> 1;
            break;
        }
        case 9: {
            u16* timer;

            timer = &g_ScenarioState.timer;
            if (*timer != 0) {
                *timer = *timer - 1;
                break;
            }
            SCENARIO_MESSAGE_WAIT(MSG_SCENA04_013, 10);
            break;
        }
        case 10:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                g_ScenarioState.sub_step = 0xB;
            }
            break;
        case 11:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            g_ScenarioState.timer    = 60;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0xC;
            break;
        case 12: {
            u16* timer;

            timer = &g_ScenarioState.timer;
            if (*timer != 0) {
                *timer = *timer - 1;
                break;
            }
            SCENARIO_MESSAGE_WAIT(MSG_SCENA04_014, 13);
            break;
        }
        case 13:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_ScriptVars[0]++;
            SND_BGMPlay(0x3F, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
            g_AreaCameraOffsetZ      = 0;
            g_AreaCameraRefreshCount = 2;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step = 0xE;
            break;
        case 14:
            if (g_ScriptVars[0] == 0x23) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 0xF;
            }
            break;
        case 15:
            if (WINDOW_EFFECT_BUSY()) {
                break;
            }
            Char_RebuildPartyStats();
            SND_StartDecrescendo(0, 1, BGM_CUE_LEVEL_DEFAULT, 0x10);
            SND_XAStartStream(0, 1);
            g_AreaScrollTargetX = TO_COORD(0xAC);
            g_AreaDrawFlags     = 0;
            g_AreaScrollTargetY = TO_COORD(0x21);
            Area_InitMapRenderer();
            g_ScenarioState.sub_step = 0x10;
            break;
        case 16:
            if (SND_XAIsIdle() == 0) {
                break;
            }
            SND_SeqStop(0, 1);
            SND_BGMPlay(0x30, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScriptVars[0]++;
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            UI_ModeSet(UI_MODE_FADE_IN);
            g_ScenarioState.sub_step = 0x11;
            break;
        case 17:
            if (g_ScriptVars[0] != 0x2B) {
                break;
            }
            g_ScenarioState.timer    = 10;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0x12;
            break;
        case 18: {
            u16* timer;

            timer = &g_ScenarioState.timer;
            if (*timer != 0) {
                *timer = *timer - 1;
                break;
            }
            g_ScriptVars[0] = 0;
            Game_RequestAreaChange(AREA_ID_MOMO_TOWER_OUTSIDE, TO_COORD(0x1E), TO_COORD(0x24), FACING_RIGHT);
            g_GamePrevSelection      = 0x54;
            g_GameEntryMode          = GAME_NONE;
            g_ScenarioState.sub_step = 0x13;
            break;
        }
        case 19:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            g_ScenarioState.timer    = 10;
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 0x14;
            g_GameFlags |= 0x80;
            break;
        case 20: {
            u16* timer;

            timer = &g_ScenarioState.timer;
            if (*timer != 0) {
                *timer = *timer - 1;
                break;
            }
            g_ScriptVars[1] = 0;
            g_ScriptVars[0] = 0;
            SYS_SetFlag(g_SceneFlags, 4);
            Game_RequestAreaChange(AREA_ID_MOMO_TOWER_FIRST_FLOOR, TO_COORD(0xAC), TO_COORD(0x21),
                                   AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
            g_GameEntryMode          = GAME_NONE;
            g_ScenarioState.sub_step = 0x15;
            break;
        }
        case 21: {
            u8* vars;

            vars = g_ScriptVars;
            if (vars[0] != 5) {
                break;
            }
            vars[0]         = 0;
            g_ScriptVars[1] = 1;
            Game_RequestAreaChange(AREA_ID_MOMO_TOWER_FIRST_FLOOR, TO_COORD(0x6C), TO_COORD(7), FACING_UP_LEFT);
            g_ScenarioState.sub_step = 0x16;
            break;
        }
        case 22:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            g_ScriptVars[0] = 0;
            g_ScriptVars[1] = 2;
            Game_RequestAreaChange(AREA_ID_MOMO_TOWER_FIRST_FLOOR, TO_COORD(0x42), TO_COORD(6), FACING_UP_LEFT);
            g_ScenarioState.sub_step = 0x17;
            break;
        case 23:
            if (g_ScriptVars[0] != 1) {
                break;
            }
            g_ScriptVars[1] = 0;
            g_ScriptVars[0] = 0;
            Game_RequestAreaChange(AREA_ID_MOMO_TOWER_FIRST_FLOOR, TO_COORD(0xAC), TO_COORD(0x21),
                                   AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
            g_ScenarioState.sub_step = 0x18;
            break;
        case 24:
            if (g_ScriptVars[0] != 9) {
                break;
            }
            SND_StartDecrescendo(0, 3, BGM_CUE_LEVEL_DEFAULT, 0x10);
            SND_XAStartStream(3, 1);
            g_ScenarioState.sub_step = 0x19;
            break;
        case 25:
            if (SND_XAIsIdle() == 0) {
                break;
            }
            g_ScenarioState.sub_step = 0x1B;
            g_ScriptVars[0]++;
            break;
        case 26:
            if (!EMI_IsReady()) {
                break;
            }
            g_ScenarioState.sub_step = 0x1B;
            g_ScriptVars[0]++;
            break;
        case 28:
            if (g_GameRequest == GAME_REQUEST_MESSAGE) {
                break;
            }
            g_MenuFontParam          = -2;
            g_ShopScreenType         = 1;
            g_GameMode               = GAME_MODE_SHOP;
            g_MenuStep.step          = 0;
            g_ShopStockParam         = 0;
            g_ScenarioState.sub_step = 0x1D;
            break;
        case 29:
            if (g_GameMode != GAME_MODE_FIELD) {
                break;
            }
        case 30:
            SND_BGMPlay(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            g_ScriptVars[0] = 0;
            Game_ClearScriptActive();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6C80[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* D_801FA180 */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] = {Scene_InitLaserBox,   Scene_ExpandLaserBox,
                                                               Scene_HoldLaserBox,   Scene_FadeLaserBox,
                                                               Scene_LingerLaserBox, Scene_ClearActor};

/* D_801FA198 */
PORT(const)
Callback g_SceneActorModeHandlers[SCENE_ACTOR_MODE_HANDLER_COUNT] = {Scene_InitPlumePath, Scene_PathSpawnParticles,
                                                                     Scene_ClearPlumePath};

/* D_801FA1A4 */
s32 g_ScenePlumeOffsetsX[SCENA04_PLUME_OFFSETS_X_COUNT] = {65536, -65536, 0, 0, 65536, -65536, 65536, -65536};
/* D_801FA1C4 */
s32 g_ScenePlumeOffsetsY[SCENA04_PLUME_OFFSETS_Y_COUNT] = {0, 0, 65536, -65536, 65536, 65536, -65536, -65536};

/* D_801FA1E4 */
PORT(const)
Callback g_SceneSmokeHandlers[SCENA04_SMOKE_HANDLERS_COUNT] = {Scene_InitRocketSmoke, Scene_EmitRocketSmoke,
                                                               Scene_BurstRocketSmoke};

/* D_801FA1F0 */
ScenarioHandlers g_Scenario04Handlers = {
    Scene_RunFrame, Scene_DispatchActor, Scene_CheckTowerStep, Scene_CheckNever, Scene_DispatchByPosition,
};

/* scena04: scenario triggers. */

static s32  Scene_ShowMessage(s32 message_index);
static void Scene_ShakeRocketCamera(void);

/* Spawns one actor of type 0x13 at the camera angle (angle_x, angle_y, angle_z) on layer_id. */
#define SCENE_SPAWN_AT(angle_x, angle_y, angle_z, layer_id)                       \
    g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();                        \
    if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {                               \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = 1;          \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;       \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = (angle_x);  \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = (angle_y);  \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = (angle_z);  \
        g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = (layer_id); \
    }

/* The scena04 opening: the map flyover, the camera actors and the area change that follows it. */
/* func_801F8F98 */
MATCH void Scene_RunRocketLaunch(void) {
    switch (g_ScenarioState.sub_step) {
        case 0:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScriptVars[0] = 0;
            Scene_SetupParty(4);
            g_ScenarioState.sub_step = 1;
            break;
        case 1:
            if (g_ScriptVars[0] != 0xC) {
                break;
            }
            SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            g_ScenarioState.sub_step = 2;
            break;
        case 2:
            if (g_ScriptVars[0] != 0xF) {
                break;
            }
            g_AreaSceneMode          = 1;
            g_ScenarioState.timer    = 96;
            g_ScenarioState.sub_step = 3;
            break;
        case 3:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 4;
            break;
        case 4:
            g_AreaScrollTargetX = TO_COORD(78);
            g_AreaScrollTargetY = TO_COORD(40);
            Area_InitMapRenderer();
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 5;
            break;
        case 5:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 6;
            break;
        case 6:
            if (g_ScriptVars[0] != 0x11) {
                break;
            }
            g_AreaDrawFlags          = 0;
            g_ScenarioState.sub_step = 7;
            break;
        case 7:
            g_AreaScrollTargetX = TO_COORD(133);
            g_AreaScrollTargetY = TO_COORD(10);
            Area_InitMapRenderer();
            SND_BGMRequest(0x41);
            g_ScenarioState.sub_step = 30;
            break;
        case 30:
            if (!EMI_IsReady()) {
                break;
            }
            g_ScenarioState.timer    = 4;
            g_ScenarioState.sub_step = 8;
            break;
        case 8:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_AreaDrawFlags      = AREA_DRAW_ALL_FLAGS;
            g_AreaCameraAngle.vx = -0x35A;
            g_AreaCameraAngle.vz = 0x74;
            g_AreaCameraOffsetZ  = 0x400;
            Area_ScrollAdvance(0x100);
            g_ScriptVars[0]++;
            SND_BGMStart(0x41, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
            Scene_SetupParty(5);
            SCENE_SPAWN_AT(g_AreaCameraAngle.vx, g_AreaCameraAngle.vy, 0x192, 0x3C);
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 9;
            break;
        case 9:
            if (--g_ScenarioState.timer != 0) {
                g_AreaCameraOffsetZ -= 0x22;
                CLAMP_MIN(g_AreaCameraOffsetZ, 0);
                break;
            }
            g_AreaCameraOffsetZ   = 0;
            g_ScenarioState.timer = 30;
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 10;
            break;
        case 10:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            SCENE_SPAWN_AT(-0x2D6, g_AreaCameraAngle.vy, 0x2B0, 0x3C);
            g_ScenarioState.timer    = 15;
            g_ScenarioState.sub_step = 11;
            break;
        case 11:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScenarioState.timer = 15;
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 12;
            break;
        case 12:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            g_ScenarioState.timer = 30;
            g_ScriptVars[0]++;
            g_ScenarioState.sub_step = 13;
            break;
        case 13:
            if (g_ScenarioState.timer != 0) {
                g_ScenarioState.timer--;
                break;
            }
            Area_ScrollAdvance(0x180);
            g_ScenarioState.sub_step = 14;
            break;
        case 14:
            if (g_ScriptVars[0] != 0x22) {
                break;
            }
            g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
            if (g_ScratchPad.cells.bytes[0] == GAME_NONE) {
                break;
            }
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = ACTOR_FLAG_IN_USE;
            g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type         = 0x2C;
            g_ScenarioState.sub_step                                  = 15;
            break;
        case 15:
            if (g_ScriptVars[0] != 0x23) {
                break;
            }
            SCENE_SPAWN_AT(-0x3B2, g_AreaCameraAngle.vy, g_AreaCameraAngle.vz, 0x1E);
            g_ScenarioState.timer    = 160;
            g_ScenarioState.sub_step = 16;
            break;
        case 16:
            if (g_ScenarioState.timer != 0) {
                g_AreaCameraOffsetZ += 9;
                if (g_AreaCameraOffsetZ > 0x400) {
                    g_AreaCameraOffsetZ = 0x400;
                }
                g_ScenarioState.timer--;
                break;
            }
            g_GameFlags |= 0x80;
            Game_RequestAreaChange(AREA_ID_MOMO_TOWER_WORLD_MAP, TO_COORD(46), TO_COORD(33), FACING_UP);
            g_GameRequestType = GAME_NONE;
            SYS_SetFlag(g_SceneFlags, 7);
            g_ScenarioState.sub_step = 17;
            break;
        case 17:
            if (g_ScriptVars[0] != 2) {
                break;
            }
            SND_StartDecrescendo(0, 1, 0x6E, 0x10);
            g_ScenarioState.timer    = 31;
            g_ScenarioState.sub_step = 18;
            break;
        case 18:
            if (--g_ScenarioState.timer != 12) {
                break;
            }
            SCENE_SPAWN_AT(-0x58, g_AreaCameraAngle.vy, g_AreaCameraAngle.vz, 0xA);
            g_ScenarioState.sub_step = 19;
            break;
        case 19:
            if (--g_ScenarioState.timer != 0) {
                break;
            }
            SCENE_SPAWN_AT(g_AreaCameraAngle.vx, g_AreaCameraAngle.vy, -0x262, 0x20);
            g_ScenarioState.sub_step = 20;
            break;
        case 20:
            if (g_ScriptVars[0] != 3) {
                break;
            }
            g_ScenarioState.timer    = 30;
            g_ScenarioState.sub_step = 21;
            break;
        case 21:
            if (--g_ScenarioState.timer >= 19) {
                Scene_ShakeRocketCamera();
            }
            if (g_ScenarioState.timer != 0) {
                break;
            }
            g_GameFlags &= ~0x80;
            Game_RequestAreaChange(AREA_ID_ROCKET_LANDING, TO_COORD(14), TO_COORD(16), AREA_ENTRY_MAP_LOADING);
            g_GameEntryMode          = UI_MODE_FADE_OUT;
            g_ScenarioState.sub_step = 22;
            break;
        case 22:
            if (g_ScriptVars[0] != 0x11) {
                break;
            }
            Game_ClearScriptActive();
            g_ScriptVars[0] = 0;
            SYS_SetFlag(g_SceneFlags, 0xC);
            Scene_RequestChapterAdvance();
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            break;
    }
    if (g_ScenarioState.sub_step >= 2 && g_ScenarioState.sub_step <= 12) {
        Scene_ShakeRocketCamera();
    }
}

/* func_801F9CFC */
MATCH static void Scene_ShakeRocketCamera(void) {
    s32 offset = g_SceneRocketTremors[(g_FrameCount >> 1) & 0x3];

    g_AreaCameraRefreshCount = 2;
    g_AreaCameraHeight += offset * 4;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_DispatchActor.inc.c"

static s8 Scene_CheckTowerFloor(s32 x, s32 y);

/* func_801F9D88 */
MATCH s32 Scene_MarkTowerIntro(void* entity, void* flags) {
    SYS_SetFlag(flags, 0);
    return 0;
}

/* func_801F9DAC */
MATCH s8 Scene_CheckNever(s32 x, s32 y) {
    return 0;
}

/* func_801F9DB4 */
MATCH s8 Scene_CheckTowerStep(s32 x, s32 y) {
    if (g_GameArea.area_id == AREA_ID_MOMO_TOWER_FIRST_FLOOR) {
        return Scene_CheckTowerFloor(x, y);
    }
    return 0;
}

/* Momo Tower first floor: start the scripted event for the cell the party steps on, from its facing and the scene flags. */
/* func_801F9DF4 */
MATCH static s8 Scene_CheckTowerFloor(s32 x, s32 y) {
    if (SYS_TestFlag(g_SceneFlags, 2) == 0) {
        if ((FIX_INT(x) - 0x57) < 4U && (FIX_INT(y) - 0x13) < 3U) {
            g_ScratchPad.cells.bytes[0] = g_Game.members[0].facing;
            if ((u8)(g_ScratchPad.cells.bytes[0] - 5) >= 2U && g_ScratchPad.cells.bytes[0] != 4) {
                Game_SetScriptActive();
                SYS_SetFlag(g_SceneFlags, 2);
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
                g_ScenarioState.timer    = 30;
                g_ScenarioState.step     = 1;
                g_ScenarioState.sub_step = 1;
                return 1;
            }
        }
        return 0;
    }
    if (SYS_TestFlag(g_SceneFlags, 3) == 0) {
        if ((FIX_INT(x) - 0x57) < 4U && (FIX_INT(y) - 0xB) < 6U) {
            g_ScratchPad.cells.bytes[0] = g_Game.members[0].facing;
            if ((u8)(g_ScratchPad.cells.bytes[0] - 5) >= 2U && g_ScratchPad.cells.bytes[0] != 4) {
                g_ScenarioState.step     = 1;
                g_ScenarioState.sub_step = 0;
                return Scene_ShowMessage(MSG_SCENA04_002);
            }
        }
        if ((FIX_INT(y) - 0x18) < 2U && x == TO_COORD_HALF(77)) {
            g_ScenarioState.step     = 1;
            g_ScenarioState.sub_step = 0;
            return Scene_ShowMessage(MSG_SCENA04_003);
        }
        return 0;
    }
    if (SYS_TestFlag(g_SceneFlags, 7) == 0 && (FIX_INT(x) - 0x1F) < 3U && y == TO_COORD_HALF(36)) {
        g_ScenarioState.step     = 1;
        g_ScenarioState.sub_step = 0;
        return Scene_ShowMessage(MSG_SCENA04_038);
    }
    return 0;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_ShowMessage.inc.c"

#include "overlays/scenario/shared/Scene_DispatchByPosition.inc.c"

/* func_801FA074 */
MATCH void Scene_BeginRocketLaunch(void) {
    Game_SetScriptActive();
    g_ScenarioState.timer    = 10;
    g_ScenarioState.step     = 2;
    g_ScenarioState.sub_step = 0;
}

/* func_801FA0B4 */
MATCH void Party_ResetToRyuNinaYoung(void) {
    EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, CHAR_ID_NINA_YOUNG, CHAR_ID_MOMO, EMI_FAMILY_PL);
    g_SaveData.party.order[PARTY_ORDER_FIELD][0]  = GAME_NONE;
    g_PartyFieldOrderSlot1                        = 255;
    g_PartyFieldOrderSlot2                        = 255;
    g_SaveData.party.order[PARTY_ORDER_BATTLE][0] = GAME_NONE;
    g_PartyBattleOrderSlot1                       = 255;
    g_PartyBattleOrderSlot2                       = 255;
    g_Game.party_size                             = 0;
    Party_MemberJoin(CHAR_ID_RYU_YOUNG);
    Party_MemberJoin(CHAR_ID_NINA_YOUNG);
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SetPartyRyuYoungNinaYoungMomo.inc.c"

/* func_801FA178 */
MATCH void Scene_DispatchIdle(void) {
}

/* D_801FA204 */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_InitTowerChapter, Scene_MomoTowerHandOver,
                                                            Scene_ModeRun};

/* D_801FA210 */
PORT(const)
Callback g_SceneStateHandlers[SCENE_STATE_HANDLER_COUNT] = {Scene_ModeIdle, Scene_RunTowerVisit, Scene_RunRocketLaunch};

/* D_801FA21C */
s8 g_SceneBlastTremors[SCENA04_BLAST_TREMORS_COUNT]   = {0, 1, 0, -1};
/* D_801FA220 */
s8 g_SceneRocketTremors[SCENA04_ROCKET_TREMORS_COUNT] = {0, 1, 0, -1};

/* D_801FA224 */
SceneActorCallback g_SceneActorDispatch[SCENE_ACTOR_DISPATCH_COUNT] ALIGNED(4) = {
    (SceneActorCallback)(void (*)(void))Scene_MarkTowerIntro};
/* D_801FA228 */
u8       g_ScenePositions[SCENA04_POSITIONS_COUNT] ALIGNED(4) = {0x30, 0x83, 0x06, 0x05, 0x02, 0x00, 0x00, 0x00};
/* D_801FA230 */
Callback g_ScenePositionDispatch[SCENA04_POSITION_DISPATCH_COUNT] ALIGNED(4) = {
    (Callback)Scene_BeginRocketLaunch,
};

/* D_801FA234 */
PORT(const)
Callback g_Scenario04RunHandlers[SCENARIO_04_RUN_HANDLER_COUNT] = {
    Party_ResetToRyuNinaYoung,
    Scene_SetPartyRyuYoungNinaYoungMomo,
};

/* D_801FA23C */
PORT(const)
Callback g_Scenario04DispatchHandlers[SCENARIO_04_DISPATCH_HANDLER_COUNT] = {
    Scene_DispatchIdle,
};
/* D_801FA240 */
ScenePathPoint g_SceneLaserCorners[SCENA04_LASER_CORNERS_COUNT] ALIGNED(4) = {{0}};
/* D_801FA2C0 */
SceneLaserRay  g_SceneLaserRays[SCENE_LASER_RAY_COUNT] ALIGNED(4)          = {{0}};
