/* scena07: scene modes. */
#include "hooks/viewport.h"
#include "scena07_00.h"
#include "menu/save_data.h"

static void Scene_RunActorEvent(void);

static void          Scene_InitSpark(FallingSpark* spark);
static FallingSpark* Scene_SparkFindFree(void);
static u8            Scene_SparksUpdate(void);
static void          Scene_EffectRowsClear(void);
static u8*           Scene_EffectRowFindFree(void);
static u8            Scene_EffectRowsRun(void);
static void          Scene_DrawBurstColumn(Scena07Burst* burst);
static void          Scene_InitBurstRings(Scena07BurstBuffer* buffer);
static void          Scene_SparkStart(FallingSpark* spark);
static void          Scene_BuildSphereMesh(void);
static void          Scene_DrawLightSphere(void);

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

/* func_801F6E10 */
#include "overlays/scenario/shared/Scene_RunActorStep.inc.c"

/* func_801F6E54 */
MATCH void Scene_SparkEmitterInit(void) {
    Actor* work;

    Scene_RunActorEvent();
    work              = SELF(Actor);
    work->vel.x       = 0x40;
    work->header.step = work->header.step + 1;
}

/* func_801F6E90 */
MATCH void Scene_SparkEmitterRun(void) {
    FallingSpark* spark;

    if ((SELF(Actor)->vel.x & 0x7) == 0) {
        spark = Scene_SparkFindFree();
        if (spark != NULL) {
            Scene_InitSpark(spark);
        }
    }
    Scene_SparksUpdate();
    if (--SELF(Actor)->vel.x == 0) {
        SELF(Actor)->header.step++;
    }
}

/* func_801F6F14 */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_SparkEmitterEnd.inc.c"

static void Scene_EffectRowStart(u8* effect);

/* func_801F6F48 */
MATCH void Scene_StepAreaTint(void) {
    SYS_DISPATCH_TASK(g_SceneAreaTintSteps, step, g_Self);
}

/* func_801F6F8C */
MATCH void Scene_InitAreaTint(void) {
    Actor* work;

    work              = SELF(Actor);
    work->vel.y       = -8;
    work->header.step = work->header.step + 1;
}

/* func_801F6FB0 */
MATCH void Scene_FadeAreaTint(void) {
    Area_AngelTowerGarrFightFadePalette(SELF(Actor)->vel.y);
    SELF(Actor)->vel.y += (g_FrameCount & 0xF) == 0;
    if (SELF(Actor)->vel.y == 0) {
        Actor_Clear();
    }
}

/* func_801F700C */
MATCH void Scene_UpdateDropTrail(void) {
    SYS_DISPATCH_TASK(g_SceneDropTrailSteps, step, g_Self);
}

/* func_801F7050 */
MATCH void Scene_InitDropTrail(void) {
    Actor* work;
    Actor* actor;
    u8     i;

    /* FAKE: the second pointer reproduces retail's copy of the scratch pointer (move into a2). */
    work              = SELF(Actor);
    g_SceneTrailWidth = 0xC0;
    actor             = work;
    actor->vel.z      = 0;
    for (i = 0; i < 16; i++) {
        actor->vel.z += 8388608;
        actor->pos.x.fixed += TO_COORD(1);
        FAKE(actor->pos.y.fixed += 0); /* FAKE: retail reloads and stores y with no change. */
        actor->pos.z.fixed += actor->vel.z;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
    SELF(Actor)->vel.z = -SELF(Actor)->vel.z;
    SELF(Actor)->header.step++;
}

/* func_801F70F8 */
MATCH void Scene_TrailDropStep(void) {
    Area_TrailUpdate(SCENA07_TRAIL);
    Area_TrailDraw(SCENA07_TRAIL);
    SELF(Actor)->pos.x.fixed -= TO_COORD(1);
    FAKE(SELF(Actor)->pos.y.fixed += 0); /* FAKE: retail reloads and stores y with no change. */
    SELF(Actor)->pos.z.fixed += SELF(Actor)->vel.z;
    if (SELF(Actor)->vel.z != 0) {
        SELF(Actor)->vel.z += TO_COORD(128);
    }
    if (SELF(Actor)->pos.x.fixed == SELF(Actor)->vel.x && SELF(Actor)->pos.y.fixed == SELF(Actor)->vel.y) {
        SELF(Actor)->timer = 47;
        SELF(Actor)->header.step++;
    }
}

/* func_801F71C0 */
MATCH void Scene_TrailWaitSound(void) {
    Area_TrailUpdate(SCENA07_TRAIL);
    Area_TrailDraw(SCENA07_TRAIL);
    if (--SELF(Actor)->timer == 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
        SELF(Actor)->timer = 32;
        SELF(Actor)->header.step++;
    }
}

/* func_801F724C */
MATCH void Scene_PanelBrightenStep(void) {
    SCENA07_PANEL_BRIGHTEN_STEP();
}

/* func_801F72E0 */
MATCH void Scene_PanelFadeStep(void) {
    SCENA07_PANEL_FADE_STEP();
}

/* func_801F7364 */
MATCH void Scene_HoldDropPanel(void) {
    Scene_AdvanceActorStep();
}

/* func_801F7384 */
MATCH void Scene_EndDropPanel(void) {
    Scene_AdvanceActorStep();
}

/* func_801F73A4 */
MATCH void Scene_ClearActor(void) {
    Actor_Clear();
}

/* func_801F73C4 */
MATCH void Scene_UpdateStreak(void) {
    SYS_DISPATCH_TASK(g_SceneStreakSteps, step, g_Self);
}

/* func_801F7408 */
MATCH void Scene_EffectEmitterInit(void) {
    {
        Coord sample_x = {SELF(Actor)->pos.x.fixed};
        Coord sample_y = {SELF(Actor)->pos.y.fixed};

        SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(sample_x.fixed, sample_y.fixed));
    }
    Scene_EffectRowsClear();
    SELF(Actor)->timer = 0;
    SELF(Actor)->vel.x = 95;
    SELF(Actor)->header.step++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
}

/* func_801F7480 */
MATCH void Scene_EffectEmitterRun(void) {
    u8  i;
    u8* effect;

    if ((SELF(Actor)->vel.x & g_SceneStreakMasks[SELF(Actor)->timer]) == 0) {
        g_SceneBurstRecord->shade += g_SceneStreakCounts[SELF(Actor)->timer];
        for (i = 0; i < g_SceneStreakCounts[SELF(Actor)->timer]; i++) {
            effect = Scene_EffectRowFindFree();
            if (effect != NULL) {
                Scene_EffectRowStart(effect);
            }
        }
    }
    if ((SELF(Actor)->vel.x & 0xF) == 0) {
        SELF(Actor)->timer++;
    }
    Scene_EffectRowsRun();
    if (--SELF(Actor)->vel.x == 0) {
        SELF(Actor)->header.step++;
    }
}

/* func_801F75C0 */
MATCH void Scene_EffectEmitterEnd(void) {
    if (!(Scene_EffectRowsRun() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801F75F4 */
MATCH void Scene_UpdateColumn(void) {
    SYS_DISPATCH_TASK(g_SceneColumnSteps, step, g_Self);
}

/* func_801F7638 */
MATCH void Scene_BurstColumnStart(void) {
    Scena07Burst* burst;

    {
        Coord sample_x = {SELF(Actor)->pos.x.fixed};
        Coord sample_y = {SELF(Actor)->pos.y.fixed};

        SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(sample_x.fixed, sample_y.fixed));
    }
    burst              = SCENA07_BURST_RECORD;
    burst->pos.vx      = SELF(Actor)->pos.x.fixed;
    g_SceneBurstRecord = burst;
    burst->pos.vy      = SELF(Actor)->pos.y.fixed;
    burst->pos.vz      = SELF(Actor)->pos.z.fixed;
    burst->shade       = 0;
    SELF(Actor)->timer = 0;
    SELF(Actor)->vel.x = 95;
    SELF(Actor)->header.step++;
}

/* func_801F76D0 */
MATCH void Scene_BurstColumnRise(void) {
    if ((SELF(Actor)->vel.x & g_SceneColumnMasks[SELF(Actor)->timer]) == 0) {
        g_SceneBurstRecord->shade += g_SceneColumnDeltas[SELF(Actor)->timer];
    }
    if ((SELF(Actor)->vel.x & 0xF) == 0) {
        SELF(Actor)->timer++;
    }
    Scene_DrawBurstColumn(g_SceneBurstRecord);
    if (--SELF(Actor)->vel.x == 0) {
        SELF(Actor)->vel.x = 0x10;
        SELF(Actor)->header.step++;
    }
}

/* func_801F77AC */
MATCH void Scene_BurstColumnGrow(void) {
    g_SceneBurstRecord->shade += 4;
    Scene_DrawBurstColumn(g_SceneBurstRecord);
    if (--SELF(Actor)->vel.x == 0) {
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F7810 */
MATCH void Scene_BurstColumnLift(void) {
    g_SceneBurstRecord->pos.vz += 0x1000000;
    Scene_DrawBurstColumn(g_SceneBurstRecord);
    if (g_SceneBurstRecord->pos.vz > 0xFFFFFFF) {
        Actor_Clear();
    }
}

/* func_801F786C */
MATCH void Scene_UpdateRightRing(void) {
    SYS_DISPATCH_TASK(g_SceneRightRingSteps, step, g_Self);
}

/* func_801F78B0 */
MATCH void Scene_BurstRingsStart(void) {
    Scena07BurstBuffer* buffer;
    Coord               x = {SELF(Actor)->pos.x.fixed};
    Coord               y = {SELF(Actor)->pos.y.fixed};

    SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(x.fixed, y.fixed));
    buffer                   = &SCENE_SPHERE_WORK->burst_buffer;
    g_SceneBurstBuffer       = buffer;
    buffer->pos.vx           = SELF(Actor)->pos.x.fixed;
    buffer->pos.vy           = SELF(Actor)->pos.y.fixed;
    buffer->pos.vz           = SELF(Actor)->pos.z.fixed + TO_COORD(0x200);
    buffer->angle            = 0;
    Scene_InitBurstRings(&SCENE_SPHERE_WORK->burst_buffer);
    SELF(Actor)->vel.x = 0x28;
    SELF(Actor)->header.step++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
}

/* func_801F7960 */
MATCH void Scene_TurnBurstRight(void) {
    Scene_TurnBurst(64);
}

/* func_801F79EC */
MATCH void Scene_UpdateRingSpark(void) {
    SYS_DISPATCH_TASK(g_SceneRingSparkSteps, step, g_Self);
}

/* func_801F7A30 */
MATCH void Scene_InitRingSparks(void) {
    Actor* actor;

    Scene_PlaceAtLead();
    Scene_RunActorEvent();
    actor          = SELF(Actor);
    actor->vars[3] = 1;
    actor->vel.x   = 40;
    SELF(Actor)->header.step += 1;
}

/* func_801F7AB0 */
MATCH void Scene_BurstRingsRun(void) {
    FallingSpark* spark;

    Scene_DrawBurstRings(g_SceneBurstBuffer);
    if (SELF(Actor)->vel.x >= 9) {
        spark = Scene_SparkFindFree();
        if (((SELF(Actor)->vel.x & 3) == 0) && (spark != NULL)) {
            Scene_SparkStart(spark);
        }
    }
    Scene_SparksUpdate();
    if (--SELF(Actor)->vel.x == 0) {
        SELF(Actor)->header.step++;
    }
}

/* Scene_RunSparksThenClear */
/* func_801F7B68 */
MATCH void Scene_RunSparksThenClear(void) {
    if (!(Scene_SparksUpdate() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801F7B9C */
MATCH void Scene_UpdateLeftRing(void) {
    SYS_DISPATCH_TASK(g_SceneLeftRingSteps, step, g_Self);
}

/* func_801F7BE0 */
MATCH void Scene_BurstRingsStartAtLead(void) {
    Scena07BurstBuffer* buffer;

    SELF(Actor)->pos.x.fixed = g_Game.members[0].pos.x.fixed;
    SELF(Actor)->pos.y.fixed = g_Game.members[0].pos.y.fixed;
    {
        Coord x = {SELF(Actor)->pos.x.fixed};
        Coord y = {SELF(Actor)->pos.y.fixed};

        SELF(Actor)->pos.z.fixed = TO_COORD(Area_HeightSample(x.fixed, y.fixed));
    }
    buffer             = &SCENE_SPHERE_WORK->burst_buffer;
    buffer->pos.vx     = SELF(Actor)->pos.x.fixed;
    g_SceneBurstBuffer = buffer;
    buffer->pos.vy     = SELF(Actor)->pos.y.fixed;
    buffer->pos.vz     = SELF(Actor)->pos.z.fixed + TO_COORD(0x200);
    buffer->angle      = ANGLE_180;
    Scene_InitBurstRings(&SCENE_SPHERE_WORK->burst_buffer);
    SELF(Actor)->vel.x = 0x28;
    SELF(Actor)->header.step++;
}

/* func_801F7C9C */
MATCH void Scene_TurnBurstLeft(void) {
    Scene_TurnBurst(-64);
}

/* func_801F7D28 */
MATCH void Scene_UpdateSphere(void) {
    SYS_DISPATCH_TASK(g_SceneSphereSteps, step, g_Self);
}

/* func_801F7D6C */
MATCH void Scene_InitLightSphere(void) {
    Scene_PlaceAtLead();
    Scene_BuildSphereMesh();
    SELF(Actor)->vel.x = 120;
    SELF(Actor)->header.step += 1;
}

/* func_801F7DDC */
MATCH void Scene_StepLightSphere(void) {
    Scene_DrawLightSphere();
    SELF(Actor)->vel.x = SELF(Actor)->vel.x - 1;
    if (SELF(Actor)->vel.x == 0) {
        Actor_Clear();
    }
}

/* func_801F7E24 */
MATCH void Scene_UpdateGlideTrail(void) {
    SYS_DISPATCH_TASK(g_SceneGlideTrailSteps, step, g_Self);
}

/* func_801F7E68 */
MATCH void Scene_TrailPrime(void) {
    u8 i;

    g_SceneTrailWidth = 0xC0;
    for (i = 0; i < 32; i++) {
        Area_TrailUpdate(SCENA07_TRAIL);
    }
    if (SELF(Actor)->vars[3] != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
    SELF(Actor)->header.step++;
}

/* func_801F7EF8 */
MATCH void Scene_TrailGlideStep(void) {
    Area_TrailUpdate(SCENA07_TRAIL);
    Area_TrailDraw(SCENA07_TRAIL);
    SELF(Actor)->pos.x.fixed += SELF(Actor)->vel.x;
    SELF(Actor)->pos.y.fixed += SELF(Actor)->vel.y;
    SELF(Actor)->pos.z.fixed += SELF(Actor)->vel.z;
    if (SELF(Actor)->pos.x.fixed == SELF(Actor)->args[0] && SELF(Actor)->pos.y.fixed == SELF(Actor)->args[1]) {
        SELF(Actor)->timer = 47;
        SELF(Actor)->header.step++;
    }
}

/* func_801F7FA4 */
MATCH void Scene_HoldGlideTrail(void) {
    Area_TrailUpdate(SCENA07_TRAIL);
    Area_TrailDraw(SCENA07_TRAIL);
    if (--SELF(Actor)->timer == 0) {
        if (SELF(Actor)->vars[3] == 0) {
            Actor_Clear();
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
            SELF(Actor)->timer = 32;
            SELF(Actor)->header.step++;
        }
    }
}

/* func_801F805C */
MATCH void Scene_BrightenGlidePanel(void) {
    SCENA07_PANEL_BRIGHTEN_STEP();
}

/* func_801F80F0 */
MATCH void Scene_FadeGlidePanel(void) {
    SCENA07_PANEL_FADE_STEP();
}

/* func_801F8174 */
MATCH void Scene_HoldGlidePanel(void) {
    Scene_AdvanceActorStep();
}

/* func_801F8194 */
MATCH void Scene_EndGlidePanel(void) {
    Scene_AdvanceActorStep();
}

/* func_801F81B4 */
MATCH void Scene_ClearGlidePanel(void) {
    Actor_Clear();
}

/* Shared code, placed here for link order. */
#include "shared/GFX_DrawProjectedDisc.inc.c"

/* func_801F81D4 */
MATCH void Scene_SparkDraw(FallingSpark* spark) {
    GFX_DRAW_PROJECTED_DISC(&spark->pos.vx, spark->header.shade, 0x20, 1);
}

/* func_801F8358 */
MATCH static void Scene_RunActorEvent(void) {
    FallingSpark* spark;
    u8            i;

    spark = SCENE_SPHERE_WORK->sparks;
    i     = 0;
    do {
        spark->header.active = 0;
        i++;
        spark++;
    } while (i < 8);
    g_SceneSparkGlowPlayed = 0;
    g_SceneSparkRisePlayed = 0;
}

/* func_801F8394 */
MATCH static FallingSpark* Scene_SparkFindFree(void) {
    FallingSpark* spark;
    u8            i;

    spark = SCENE_SPHERE_WORK->sparks;
    for (i = 0; i < 8; i++) {
        if (spark->header.active == 0) {
            return spark;
        }
        spark++;
    }
    return NULL;
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_InitSpark.inc.c"

/* Starts a spark row at a random point of a sphere around the actor, raised 512 units. */
/* func_801F8478 */
MATCH static void Scene_SparkStart(FallingSpark* spark) {
    u16 yaw;
    u16 pitch;
    s16 radius;

    spark->header.active = 1;
    spark->header.type   = 0;
    spark->header.life   = 8;
    spark->header.shade  = 0;
    spark->speed         = 0;
    spark->life_reload   = 1;
    yaw                  = RANDOM_MASK(0x7FF);
    pitch                = RANDOM_MASK(0xFFF);
    radius               = (RANDOM_MOD(2) << 12) | RANDOM_MASK(0xFFF);
    spark->pos.vx        = SELF(Actor)->pos.x.fixed + ((radius * FIXED_MUL(rsin(yaw), rcos(pitch))) >> 8);
    spark->pos.vy        = SELF(Actor)->pos.y.fixed + ((radius * FIXED_MUL(rsin(yaw), rsin(pitch))) >> 8);
    spark->pos.vz        = SELF(Actor)->pos.z.fixed + radius * rcos(yaw) + TO_COORD(512);
}

/* func_801F85D8 */
MATCH static u8 Scene_SparksUpdate(void) {
    u8            active;
    FallingSpark* spark;
    s32           i;
    MATRIX        matrix;

    active = 0;
    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Camera_SetMatrix(&matrix);
    spark = SCENE_SPHERE_WORK->sparks;
    i     = 0;
    do {
        if (spark->header.active != 0) {
            g_SceneSparkCallbacks[spark->header.type](spark);
            active = 1;
            Scene_SparkDraw(spark);
        }
        i++;
        spark++;
    } while ((u32)(i & BYTE_MASK) < 8);
    return active;
}

/* func_801F86BC */
MATCH void Scene_SparkStepGlow(FallingSpark* spark) {
    u8 next;

    spark->header.shade += 6;
    if (--spark->header.life == 0) {
        next               = spark->header.type + 1;
        spark->header.life = spark->life_reload;
        spark->header.type = next;
        if (g_SceneSparkGlowPlayed == 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
            g_SceneSparkGlowPlayed = 1;
        }
    }
}

/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Actor_Wait.inc.c"

/* func_801F8764 */
MATCH void Scene_RiseSpark(FallingSpark* spark) {
    u8  life;
    s32 speed;

    if (g_SceneSparkRisePlayed == 0) {
        if (SELF(Actor)->vars[3] == 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        g_SceneSparkRisePlayed = 1;
    }
    life               = spark->header.life - 1;
    spark->header.life = life;
    speed              = spark->speed + TO_COORD(4);
    spark->speed       = speed;
    spark->pos.vz += speed;
    spark->header.shade += 6;
    if (life == 0) {
        spark->header.active = 0;
    }
}

/* func_801F8804 */
MATCH static void Scene_DrawScreenDarken(u8 shade) {
    TILE* tile;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    setXY0(tile, HOOK_VIEWPORT_LEFT(), 0);
    setWH(tile, HOOK_VIEWPORT_WIDTH(), SCREEN_HEIGHT);
    setRGB0(tile, shade, shade, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* Shared code, placed here for link order. */
#include "shared/Trail_Run.inc.c"

/* func_801F90F4 */
MATCH static void Scene_InitBurstRings(Scena07BurstBuffer* buffer) {
    s32    dir[VEC3_AXIS_COUNT];
    s32    pos[VEC3_AXIS_COUNT];
    MATRIX camera;
    u16    phase;
    s8     i;
    s8     row;
    s32    light;

    Camera_SetMatrix(&camera);
    buffer->light_dir.vx = 0;
    buffer->light_dir.vy = ONE;
    buffer->light_dir.vz = ONE;
    VectorNormal(&buffer->light_dir, &buffer->light_dir);
    phase = 0;
    for (i = 0; i < 32; i++) {
        dir[0] = FIXED_MUL(rsin(buffer->angle), rcos(phase));
        dir[1] = FIXED_MUL(rsin(buffer->angle), rsin(phase));
        dir[2] = rcos(buffer->angle);
        light  = buffer->light_dir.vx * dir[0] + buffer->light_dir.vy * dir[1] + buffer->light_dir.vz * dir[2];
        if (light <= 0) {
            buffer->shade[0][i] = 0x70;
        } else {
            light = SquareRoot0(light);
            if (light >= ONE) {
                light = 0xFFF;
            }
            buffer->shade[0][i] = ((light & 0xF00) >> 5) + 7;
        }
        pos[0] = buffer->pos.vx + (dir[0] << 5);
        pos[1] = buffer->pos.vy + (dir[1] << 5);
        pos[2] = buffer->pos.vz + (dir[2] << 13);
        Camera_ProjectPoint(pos, &buffer->points[0][i]);
        for (row = 1; row < 8; row++) {
            buffer->points[row][i] = buffer->points[0][i];
            buffer->shade[row][i]  = buffer->shade[0][i];
        }
        phase += 0x80;
    }
}

/* Shifts the burst rings back one row, relights and reprojects the front ring, and draws the rings as a mesh that fades by row. */
/* func_801F9330 */
MATCH void Scene_DrawBurstRings(Scena07BurstBuffer* buffer) {
    s32      dir[VEC3_AXIS_COUNT];
    s32      pos[VEC3_AXIS_COUNT];
    MATRIX   camera;
    u16      phase;
    POLY_G4* prim;
    s8       i;
    s8       row;
    s32      light;
    u8       shade;
    s8       next;

    for (row = 6; row >= 0; row--) {
        for (i = 0; i < 32; i++) {
            buffer->points[row + 1][i] = buffer->points[row][i];
        }
    }

    Camera_SetMatrix(&camera);
    phase = 0;
    for (row = 0; row < 32; row++) {
        dir[0] = FIXED_MUL(rsin(buffer->angle), rcos(phase));
        dir[1] = FIXED_MUL(rsin(buffer->angle), rsin(phase));
        dir[2] = rcos(buffer->angle);
        light  = buffer->light_dir.vx * dir[0] + buffer->light_dir.vy * dir[1] + buffer->light_dir.vz * dir[2];
        if (light <= 0) {
            buffer->shade[0][row] = 7;
        } else {
            light = SquareRoot0(light);
            if (light >= ONE) {
                light = 0xFFF;
            }
            buffer->shade[0][row] = ((light & 0xF00) >> 5) + 7;
        }
        pos[0] = buffer->pos.vx + (dir[0] << 5);
        pos[1] = buffer->pos.vy + (dir[1] << 5);
        pos[2] = buffer->pos.vz + (dir[2] << 13);
        Camera_ProjectPoint(pos, &buffer->points[0][row]);
        phase += 0x80;
    }

    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));

    for (row = 0; row < 7; row++) {
        for (i = 0; i < 32; i++) {
            next = (i + 1) & 0x1F;
            prim = GFX_BeginPolyG4(1);
            setXY0(prim, buffer->points[row][i].vx, buffer->points[row][i].vy);
            prim->x1 = buffer->points[row][next].vx;
            prim->y1 = buffer->points[row][next].vy;
            shade    = (buffer->shade[row][i] * (7 - row)) / 7;
            setRGB0(prim, shade, shade, shade);
            shade = (buffer->shade[row][next] * (7 - row)) / 7;
            setRGB1(prim, shade, shade, shade);
            prim->x2 = buffer->points[row + 1][i].vx;
            prim->y2 = buffer->points[row + 1][i].vy;
            prim->x3 = buffer->points[row + 1][next].vx;
            prim->y3 = buffer->points[row + 1][next].vy;
            shade    = (buffer->shade[row + 1][i] * (6 - row)) / 7;
            setRGB2(prim, shade, shade, shade);
            shade = (buffer->shade[row + 1][i] * (6 - row)) / 7;
            setRGB3(prim, shade, shade, shade);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
        }
    }
}

/* Draws the burst: 32 semi-transparent Gouraud quads between a ring of radius 32 at its position and the ring 0x700 units higher, shaded by its size. */
/* func_801F97E0 */
MATCH static void Scene_DrawBurstColumn(Scena07Burst* burst) {
    DVECTOR  low;
    DVECTOR  high;
    VECTOR   point;
    MATRIX   unused;
    POLY_G4* prim;
    s32      angle;
    u8       shade;
    u32      level;
    s8       i;

    angle = 0;
    setVector(&point, burst->pos.vx + (rcos(0) << 5), burst->pos.vy + (rsin(0) << 5), burst->pos.vz);
    Camera_ProjectPoint(&point.vx, &low);
    point.vz = burst->pos.vz + TO_COORD(0x700);
    Camera_ProjectPoint(&point.vx, &high);
    level = burst->shade;
    shade = 0x80;
    if (level >= 0x100) {
        level = 0xFF;
    }
    for (i = 0; i < 32; i++) {
        angle += 0x80;
        setVector(&point, burst->pos.vx + (rcos((u16)angle) << 5), burst->pos.vy + (rsin((u16)angle) << 5),
                  burst->pos.vz);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y),
                    NULL);
        Area_CellAddPrim(point.vx, point.vy, 0, sizeof(DR_MODE));
        prim = GFX_BeginPolyG4(1);
        setXY2(prim, low.vx, low.vy, high.vx, high.vy);
        setRGB0(prim, level, level, level);
        setRGB1(prim, level, level, level);
        Camera_ProjectPoint(&point.vx, &low);
        point.vz = burst->pos.vz + TO_COORD(0x700);
        Camera_ProjectPoint(&point.vx, &high);
        prim->x2 = low.vx;
        prim->y2 = low.vy;
        prim->x3 = high.vx;
        prim->y3 = high.vy;
        if ((u8)(i - 4) >= 16) {
            shade += 4;
        } else {
            shade -= 4;
        }
        level = (u16)(shade * burst->shade) >> 7;
        if (level >= 0x100) {
            level = 0xFF;
        }
        setRGB2(prim, level, level, level);
        setRGB3(prim, level, level, level);
        Area_CellAddPrim(point.vx, point.vy, 0, sizeof(POLY_G4));
    }
}

/* func_801F9A80 */
MATCH static s32 Scene_DrawLightStreak(SceneEffectRow* effect) {
    POLY_F4* poly;
    s32      point[VEC3_AXIS_COUNT];
    DVECTOR  screen;
    s32      landed;

    poly = GFX_CURSOR(POLY_F4);
    SetPolyF4(poly);
    PSX_SET_SEMI_TRANSPARENT(poly);
    point[0] = effect->x;
    point[1] = effect->y;
    point[2] = effect->z + (effect->half_height << 8);
    Camera_ProjectPoint(point, &screen);
    setXY2(poly, screen.vx - 1, screen.vy, screen.vx + 1, screen.vy);
    point[0] = effect->x;
    point[1] = effect->y;
    point[2] = effect->z - (effect->half_height << 8);
    landed   = 0;
    if (point[2] < effect->floor_z) {
        point[2] = effect->floor_z;
        landed   = 1;
    }
    Camera_ProjectPoint(point, &screen);
    poly->x2 = screen.vx - 1;
    poly->y2 = screen.vy;
    poly->x3 = screen.vx + 1;
    poly->y3 = screen.vy;
    setRGB0(poly, 0x40, 0x40, 0x40);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F4));
    return landed;
}

/* Draw a ring of 16 translucent triangles around the effect, on the ground below it. */
/* func_801F9BDC */
MATCH static void Scene_DrawGroundRing(SceneEffectRow* effect) {
    DVECTOR  center;
    DVECTOR  edge;
    s32      pos[VEC3_AXIS_COUNT];
    POLY_G3* prim;
    u8       i;
    u16      angle;

    pos[0] = effect->x;
    pos[1] = effect->y;
    pos[2] = TO_COORD(Area_HeightSample(effect->x, effect->y));
    Camera_ProjectPoint(pos, &center);
    angle  = 0;
    i      = 0;
    pos[0] = effect->x + (rcos(0) << 2);
    pos[1] = effect->y + (rsin(0) << 2);
    pos[2] = TO_COORD(Area_HeightSample(effect->x, effect->y));
    Camera_ProjectPoint(pos, &edge);
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, center.vx, center.vy);
        angle += 256;
        prim->x1 = edge.vx;
        prim->y1 = edge.vy;
        pos[0]   = effect->x + (rcos(angle) << 2);
        pos[1]   = effect->y + (rsin(angle) << 2);
        i++;
        pos[2] = TO_COORD(Area_HeightSample(effect->x, effect->y));
        Camera_ProjectPoint(pos, &edge);
        prim->x2 = edge.vx;
        prim->y2 = edge.vy;
        setRGB0(prim, 64, 64, 64);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
    } while (i < 16);
}

/* func_801F9DA8 */
MATCH static void Scene_EffectRowsClear(void) {
    s32 index;
    s8* effect;

    effect = (s8*)SCENE_SPHERE_WORK->effects;
    index  = 0;
    do {
        *effect = 0;
        index += 1;
        effect += 32;
    } while ((index & BYTE_MASK) < 0x40U);
}

/* func_801F9DD4 */
MATCH static u8* Scene_EffectRowFindFree(void) {
    u8* effect;
    u8  i;

    effect = (u8*)SCENE_SPHERE_WORK->effects;
    for (i = 0; i < 64; i++) {
        if (effect[0] == 0) {
            return effect;
        }
        effect += 32;
    }
    return NULL;
}

/* Starts a burst at a random distance and angle around the actor, on the ground. */
/* func_801F9E10 */
MATCH static void Scene_EffectRowStart(u8* effect) {
    s32  radius;
    u32  angle;
    s32* cell;

    cell      = (s32*)effect;
    effect[0] = 1;
    effect[1] = 0;
    effect[2] = 16;
    cell[6]   = 0;
    cell[5]   = 0;
    radius    = (RANDOM_MOD(2) << 16) | ((RANDOM_MASK(BYTE_MASK)) << 8);
    angle     = RANDOM_MASK(0xFC0);
    cell[1]   = SELF(Actor)->pos.x.fixed + FIXED_MUL(radius, rcos(angle));
    cell[2]   = SELF(Actor)->pos.y.fixed + FIXED_MUL(radius, rsin(angle));
    {
        Coord sample_x = {cell[1]};
        Coord sample_y = {cell[2]};

        cell[7] = TO_COORD(Area_HeightSample(sample_x.fixed, sample_y.fixed));
    }
    cell[3] = cell[7];
}

/* Advances the active effects: project, update and retire each. */
/* func_801F9EFC */
MATCH static u8 Scene_EffectRowsRun(void) {
    SceneEffectRow* effect;
    MATRIX          matrix;
    s32             tpage;
    u8              i;
    u8              ran = 0;

    tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, tpage & HALF_MASK);
    Camera_SetMatrix(&matrix);
    effect = SCENE_SPHERE_WORK->effects;
    for (i = 0; i < 64; effect++, i++) {
        if (effect->active != 0) {
            if (Scene_DrawLightStreak(effect) & BYTE_MASK) {
                Scene_DrawGroundRing(effect);
            }
            effect->half_height += 0x2000;
            effect->vz += 0x100000;
            effect->z += effect->vz;
            if (--effect->life == 0) {
                effect->active = 0;
            }
            ran = 1;
        }
    }
    return ran;
}

/* func_801FA01C */
MATCH static void Scene_BuildSphereMesh(void) {
    SVECTOR* vertex;
    u16*     quad;
    u8*      shade;
    u16      ring;
    u16      col;
    u16      phase;
    s32      angle;
    u16      next;
    s32      dot;

    vertex = SCENE_SPHERE_WORK->vertices;
    setVector(vertex, 0, 0, ONE);
    vertex++;
    angle = 0;
    for (ring = 0; ring < 15; ring++) {
        angle += 0x80;
        for (phase = 0, col = 0; col < 32; phase += 0x80, col++) {
            setVector(vertex, FIXED_MUL(rsin((u16)angle), rcos(phase)), FIXED_MUL(rsin((u16)angle), rsin(phase)),
                      rcos((u16)angle));
            vertex++;
        }
    }
    angle -= 0x80;
    quad = &SCENE_SPHERE_WORK->quads[0][0];
    setVector(vertex, 0, 0, -ONE);
    for (col = 0; col < 32; col++) {
        if (col + 1 < 32) {
            next = col + 1;
        } else {
            next = 0;
        }
        quad[1] = 0;
        quad[0] = 0;
        quad[2] = col + 1;
        quad[3] = next + 1;
        quad += 4;
    }
    for (ring = 0; ring < 14; ring++) {
        for (col = 0; col < 32; col++) {
            if (col + 1 < 32) {
                next = col + 1;
            } else {
                next = 0;
            }
            quad[0] = col + ring * 32 + 1;
            quad[1] = next + ring * 32 + 1;
            quad[2] = col + (ring + 1) * 32 + 1;
            quad[3] = next + (ring + 1) * 32 + 1;
            quad += 4;
        }
    }
    for (col = 0; col < 32; col++) {
        if (col + 1 < 32) {
            next = col + 1;
        } else {
            next = 0;
        }
        quad[0] = col + ring * 32 + 1;
        quad[1] = next + ring * 32 + 1;
        quad[2] = quad[3] = 0x1E1;
        quad += 4;
    }
    g_SceneSphereLightX = 0;
    g_SceneSphereLightY = ONE;
    g_SceneSphereLightZ = ONE;
    VectorNormal(&SCENE_SPHERE_WORK->normal, &SCENE_SPHERE_WORK->normal);
    shade  = SCENE_SPHERE_WORK->shade;
    vertex = SCENE_SPHERE_WORK->vertices;
    for (col = 0; col < 482; col++) {
        dot = g_SceneSphereLightX * vertex->vx + g_SceneSphereLightY * vertex->vy + g_SceneSphereLightZ * vertex->vz;
        if (dot <= 0) {
            *shade = 0;
        } else {
            dot = SquareRoot0(dot);
            if (dot >= ONE) {
                dot = 0xFFF;
            }
            *shade = dot >> 7;
        }
        vertex++;
        shade++;
    }
}

/* func_801FA38C */
MATCH static void Scene_DrawLightSphere(void) {
    s32      pos[VEC3_AXIS_COUNT];
    MATRIX   camera;
    u16      i;
    u8       tone;
    POLY_G4* poly;
    u8*      shade;
    u16*     quad;
    DVECTOR* screen;
    s16*     vertex;
    s16*     depth;

    Camera_SetMatrix(&camera);
    screen = SCENE_SPHERE_WORK->screen;
    vertex = &SCENE_SPHERE_WORK->vertices[0].vx;
    for (i = 0, depth = &SCENE_SPHERE_WORK->vertices[0].vz; i < 482; i++) {
        pos[0] = SELF(Actor)->pos.x.fixed + (vertex[0] << 5);
        pos[1] = SELF(Actor)->pos.y.fixed + (depth[-1] << 5);
        pos[2] = SELF(Actor)->pos.z.fixed + (depth[0] << 13) + TO_COORD(0x200);
        Camera_ProjectPoint(pos, screen);
        vertex += 4;
        depth += 4;
        screen++;
    }
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    quad   = (u16*)SCENE_SPHERE_WORK->quads;
    shade  = SCENE_SPHERE_WORK->shade;
    screen = SCENE_SPHERE_WORK->screen;
    for (i = 0; i < 512; i++) {
        poly = GFX_CURSOR(POLY_G4);
        SetPolyG4(poly);
        PSX_SET_SEMI_TRANSPARENT(poly);
        setXY4(poly, screen[quad[0]].vx, screen[quad[0]].vy, screen[quad[1]].vx, screen[quad[1]].vy, screen[quad[2]].vx,
               screen[quad[2]].vy, screen[quad[3]].vx, screen[quad[3]].vy);
        tone     = shade[quad[0]];
        poly->r0 = poly->g0 = poly->b0 = tone;
        tone                           = shade[quad[1]];
        poly->r1 = poly->g1 = poly->b1 = tone;
        tone                           = shade[quad[2]];
        poly->r2 = poly->g2 = poly->b2 = tone;
        tone                           = shade[quad[3]];
        poly->r3 = poly->g3 = poly->b3 = tone;
        quad += 4;
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    }
}

/* func_801FA65C */
/* Shared code, placed here for link order. */
#include "overlays/scenario/shared/Scene_RunFrame.inc.c"

/* func_801FA698 */
MATCH void Scene_InitAngelChapter(void) {
    g_SaveData.scene_flag_rows[SCENARIO_ANGEL_TOWER][0] = 0;
    g_ScenarioMode                                      = 1;
}

/* Sets up the scena07 areas on entry: scroll, tiles and the scene script each area starts with. */
/* func_801FA6B4 */
MATCH void Scene_ModeEnterArea(void) {
    u8* bgm;

    if (g_GameAreaId == AREA_ID_CAMP_BEFORE_ANGEL_TOWER && !SYS_TestFlag(g_SceneFlags, 7)) {
        Scene_RunScenario(1);
        Scene_SetupParty(2);
        COORD_INT(g_PartyPos.z) = 0xD80;
        Area_ScrollAdvance(0xD80);
    }
    if (g_GameAreaId == AREA_ID_URKAN_TAPA) {
        if (g_GameCellType == 1 && !SYS_TestFlag(g_SceneFlags, 4)) {
            SYS_SetFlag(g_SceneFlags, 4);
            g_AreaScrollTargetX = 0x5B8000;
            g_AreaScrollTargetY = 0x98000;
            Area_InitMapRenderer();
            Scene_SetupParty(0);
            bgm = &g_SaveData.snd_bgm_id;
            SND_StartDecrescendo(g_BGMTracks[*bgm].sep_slot, g_BGMTracks[*bgm].sequence, BGM_CUE_LEVEL_DEFAULT, 0x20);
            *bgm = 1;
        }
    } else if (!SYS_TestFlag(g_SceneFlags, 4)) {
        SYS_ClearFlag(g_SceneFlags, 5);
        SYS_ClearFlag(g_SceneFlags, 6);
    }
    if (g_GameAreaId == AREA_ID_ANGEL_TOWER_GARR_FIGHT) {
        if (!SYS_TestFlag(g_SceneFlags, 8)) {
            Game_SetScriptActive();
            g_ScriptVars[0] = 0;
            Scene_SetupParty(0);
            g_ScenarioState.step     = 6;
            g_ScenarioState.sub_step = 0;
        }
        if (!SYS_TestFlag(g_SceneFlags, 9)) {
            Area_CellSetCode(0x25, 0x3D, 0x51);
            Area_CellSetCode(0x26, 0x3D, 0x51);
        } else {
            EMI_ArchiveLoad(0x254);
            while (!EMI_IsReady()) {
                SYS_ThreadWait(1);
            }
            Area_CellSetCode(0x25, 0x3D, 0x50);
            Area_CellSetCode(0x26, 0x3D, 0x50);
        }
    }
    if (g_GameAreaId == AREA_ID_TIDAL_CAVES_OUTSIDE) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 0x4F);
    }
    if (g_GameAreaId == AREA_ID_FAIRY_VILLAGE_DOLPHIN && g_GameCellType == 1) {
        if (!SYS_TestFlag(g_SceneFlags, 0)) {
            Game_SetScriptActive();
            g_ScriptVars[0] = 0;
            Scene_RunScenario(0);
            Scene_SetupParty(0);
            g_AreaDrawFlags          = 0;
            g_ScenarioState.step     = 1;
            g_ScenarioState.sub_step = 0;
        } else if (!SYS_TestFlag(g_SceneFlags, 2) && SYS_TestFlag(g_SceneFlags, 1)) {
            Game_SetScriptActive();
            g_AreaScrollTargetX = 0x2D8000;
            g_AreaScrollTargetY = 0x5D0000;
            Area_InitMapRenderer();
            Scene_SetupParty(2);
            g_ScenarioState.step     = 3;
            g_ScenarioState.sub_step = 0;
            g_GameFlags |= 8;
        }
    }
    g_ScenarioMode = 2;
}

/* func_801FAA2C */
MATCH void Scene_ModeRun(void) {
    SYS_DISPATCH_BYTE(g_SceneStateHandlers, g_ScenarioState.step);
}

/* func_801FAA68 */
MATCH void Scene_ModeIdle(void) {
}

/* func_801FAA70 */
MATCH void Scene_RunDolphinIntro(void) {
    u8* step = &g_ScenarioState.sub_step;

    switch (*step) {
        case 0:
            if (WINDOW_EFFECT_IDLE()) {
                MESSAGE_START_WAIT(MSG_SCENA07_001);
                *step = 1;
            }
            break;
        case 1:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaScrollTargetX = 0x2D8000;
                g_AreaScrollTargetY = 0x5D0000;
                Area_InitMapRenderer();
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                *step           = 2;
            }
            break;
        case 2:
            if (WINDOW_EFFECT_IDLE()) {
                *g_ScriptVars = 1;
                *step         = 3;
            }
            break;
        case 3:
            if (*g_ScriptVars == 0x15) {
                Game_ClearScriptActive();
                SYS_SetFlag(g_SceneFlags, 0);
                *g_ScriptVars        = 0;
                g_ScenarioState.step = 0;
                *step                = 0;
            }
            break;
    }
}

/* func_801FABD8 */
MATCH void Scene_RunDolphinBattle(void) {
    u16 flags;

    switch (g_ScenarioState.sub_step) {
        case 0:
            UI_MessageStartArea(MSG_SCENA07_017);
            g_GameRequest            = GAME_REQUEST_MESSAGE;
            g_ScenarioState.sub_step = 1;
            break;
        case 2:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                Game_ClearScriptActive();
                g_ScenarioState.step     = 0;
                g_ScenarioState.sub_step = 0;
            }
            break;
        case 3:
            if (g_GameRequest != GAME_REQUEST_MESSAGE) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                if (g_SaveData.snd_bgm_id != BGM_NONE) {
                    SND_BGMFadeOut(g_SaveData.snd_bgm_id, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                }
                g_ScenarioState.sub_step = 4;
            }
            break;
        case 4:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 30;
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 5;
            }
            break;
        case 5:
            if (--g_ScenarioState.timer == 0) {
                g_ScenarioState.flags_01 |= 1;
                Scene_RunScenario(0);
                Game_RequestAreaChange(AREA_ID_FAIRY_VILLAGE_DOLPHIN, 0x240000, 0x1E0000,
                                       AREA_ENTRY_MAP_LOADING | FACING_UP);
                g_GameArea.entry_mode    = GAME_NONE;
                g_GameArea.request_type  = GAME_NONE;
                g_ScenarioState.sub_step = 6;
            }
            break;
        case 6:
            if (WINDOW_EFFECT_IDLE()) {
                g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 7;
            }
            break;
        case 7:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.timer    = 30;
                g_ScenarioState.sub_step = 8;
            }
            break;
        case 8:
            if (--g_ScenarioState.timer == 0) {
                g_ScriptVars[0]          = 1;
                g_ScenarioState.sub_step = 9;
            }
            break;
        case 9:
            if (g_ScriptVars[0] == 3) {
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x31E;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0xE0;
                    g_ScenarioState.sub_step                                    = 0xA;
                }
            }
            break;
        case 10:
            if (g_ScriptVars[0] == 4 && g_GameRequest != GAME_REQUEST_MESSAGE) {
                SND_BGMPlay(0x60, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.sub_step = 0xB;
            }
            break;
        case 11:
            if (g_ScriptVars[0] == 5) {
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = ANGLE_45;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x70;
                    g_ScenarioState.sub_step                                    = 0xC;
                }
            }
            break;
        case 12:
            if (g_ScriptVars[0] == 0xA) {
                SND_BGMFadeOut(0x60, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                SND_BGMPlay(0x63, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_ScenarioState.sub_step = 0xD;
            }
            break;
        case 13:
            if (g_ScriptVars[0] == 0xB) {
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -0x35A;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 0x48;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x30;
                    g_ScenarioState.timer                                       = 48;
                    g_ScenarioState.sub_step                                    = 0xE;
                }
            }
            break;
        case 14:
            if (g_ScriptVars[0] == 0xC) {
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags   = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x31;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = g_AreaCameraAngle.vx;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = g_AreaCameraAngle.vz;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].vx             = -0x380;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x40;
                    g_ScenarioState.sub_step                                    = 0xF;
                }
            }
            break;
        case 15:
            if (g_ScriptVars[0] == 0xD) {
                UI_ModeSet(UI_MODE_FADE_OUT);
                g_ScenarioState.sub_step = 0x10;
            }
            break;
        case 16:
            if (WINDOW_EFFECT_IDLE()) {
                SND_BGMFadeOut(0x63, BGM_CUE_LEVEL_DEFAULT, BGM_CUE_SHAPE_DEFAULT);
                g_AreaDrawFlags          = 0;
                g_ScenarioState.sub_step = 0x11;
            }
            break;
        case 17:
            if (g_ScriptVars[0] == 0x12) {
                UI_ModeSet(UI_MODE_FADE_IN);
                g_AreaDrawFlags          = AREA_DRAW_ALL_FLAGS;
                g_AreaCameraAngle.vx     = -0x2AA;
                g_AreaCameraAngle.vz     = ANGLE_45;
                g_AreaCameraRefreshCount = 2;
                g_AreaCameraAngle.vy     = 0;
                g_AreaCameraOffsetZ      = 0;
                g_ScenarioState.sub_step = 0x12;
            }
            break;
        case 18:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScenarioState.sub_step = 0x13;
                g_ScriptVars[0]++;
            }
            break;
        case 19:
            if (g_ScriptVars[0] == 0x22) {
                g_ScratchPad.cells.bytes[0] = Actor_FindFreeSpawned();
                if (g_ScratchPad.cells.bytes[0] != GAME_NONE) {
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].header.flags = ACTOR_FLAG_IN_USE;
                    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type         = 0x38;
                    g_ScenarioState.sub_step                                  = 0x14;
                }
            }
            break;
        case 21:
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_ScenarioState.sub_step = 0x16;
            break;
        case 22:
            if (WINDOW_EFFECT_IDLE()) {
                g_ScriptVars[0]++;
                UI_ModeSet(UI_MODE_FADE_IN);
                g_ScenarioState.sub_step = 0x19;
            }
            break;
        case 25:
            if (g_ScriptVars[0] == 0x45) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
                Game_BattleStartEncounter(0x240000, 0x1C8000, 0x1D);
                g_ScenarioState.sub_step = 0x1A;
            }
            break;
        case 26:
            if (g_ScriptVars[0] == 0x46) {
                Game_BattleStartScripted(BATTLE_ENC_DOLPHIN);
                SYS_SetFlag(g_SceneFlags, 1);
                g_ScenarioState.sub_step = 0x1B;
            }
            break;
        case 28:
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
            Game_ClearScriptActive();
            g_ScriptVars[0]          = 0;
            g_ScenarioState.step     = 0;
            g_ScenarioState.sub_step = 0;
            g_GameFlags &= ~GAME_FLAG_SCROLL_LOCK;
            break;
    }
}

/* The 4-byte zero the retail row places after the jump tables. */
const u8 D_801F6C78[SCENE_RODATA_FILL_BYTES] = {0x00, 0x00, 0x00, 0x00};

/* D_801FDE10 */
PORT(const)
Callback g_SceneFrameHandlers[SCENE_FRAME_HANDLER_COUNT] = {Scene_InitAngelChapter, Scene_ModeEnterArea, Scene_ModeRun};
