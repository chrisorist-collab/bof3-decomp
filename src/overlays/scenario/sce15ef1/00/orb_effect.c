#include "sce15ef1_00.h"
#include "overlays/scenario/shared/Scene_AppendTrailDots.h"

/* sce15ef1: orb effect. */

#include "overlays/scenario/shared/Scene_DispatchEntity.inc.c"

/* func_801D0C48 */
MATCH void Scene_Scenario15OrbStart(void) {
    Actor* work;

    work           = SELF(Actor);
    work->angle.x  = g_Game.members[0].pos.x.fixed;
    work->angle.y  = g_Game.members[0].pos.y.fixed;
    work->angle.z  = g_Game.members[0].pos.z.fixed + TO_COORD(128);
    work->timer    = 8;
    work->screen_x = 0;
    SELF(Actor)->header.mode += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 11));
}

/* func_801D0CC0 */
MATCH void Scene_Scenario15OrbGrow(void) {
    u16 screen_x;
    u8  mode;

    screen_x              = SELF(Actor)->screen_x + 0x20;
    SELF(Actor)->screen_x = screen_x;
    GFX_DrawColorFan(&SELF(Actor)->angle.x, (s16)screen_x, 6);
    mode               = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = mode;
    if (!(mode & BYTE_MASK)) {
        SELF(Actor)->timer = 64;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D0D54 */
MATCH void Scene_Scenario15OrbHold(void) {
    u8 mode;

    GFX_DrawColorFan(&SELF(Actor)->angle.x, (s16)SELF(Actor)->screen_x, 6);
    mode               = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = mode;
    if (!(mode & BYTE_MASK)) {
        SELF(Actor)->timer = 32;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D0DD8 */
MATCH void Scene_Scenario15OrbRise(void) {
    SpinEffect* spin;
    u8          timer;
    u8          i;

    SELF(Actor)->angle.z += TO_COORD(12);
    SELF(Actor)->screen_x -= 6;
    GFX_DrawColorFan(&SELF(Actor)->angle.x, (s16)SELF(Actor)->screen_x, 6);
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if ((timer & BYTE_MASK) == 0) {
        SELF(Actor)->timer   = 32;
        SELF(Actor)->vars[3] = 0;
        SELF(Actor)->header.mode++;
        Scene_Scenario15OrbClearSparks();
        SELF(Actor)->pos.x.fixed = SELF(Actor)->angle.x;
        SELF(Actor)->pos.y.fixed = SELF(Actor)->angle.y;
        SELF(Actor)->pos.z.fixed = SELF(Actor)->angle.z;
        spin                     = g_WorldSpins;
        i                        = 0;
        do {
            Area_InitSpin(spin);
            i++;
            spin++;
        } while (i < 16);
        while (i < 32) {
            spin->scale = 0;
            spin->fade  = 0;
            spin++;
            i++;
        }
    }
}

/* func_801D0F10 */
MATCH void Scene_Scenario15OrbSparkle(void) {
    s32 origin_x;
    s32 origin_y;
    s32 origin_z;
    u8  mode;

    if ((SELF(Actor)->vars[3]++ & 0x3) == 0) {
        Scene_Scenario15OrbSpawnSpark();
    }
    Scene_Scenario15OrbDrawShards();
    Scene_Scenario15OrbDrawSparks();
    if (g_ScriptVars[0] == 0x14) {
        origin_x                 = SELF(Actor)->angle.x;
        origin_y                 = SELF(Actor)->angle.y;
        origin_z                 = SELF(Actor)->angle.z;
        mode                     = SELF(Actor)->header.mode + 1;
        SELF(Actor)->vel.x       = 0;
        SELF(Actor)->vel.y       = 0;
        SELF(Actor)->vel.z       = 0;
        SELF(Actor)->args[0]     = origin_x;
        SELF(Actor)->args[1]     = origin_y;
        SELF(Actor)->gravity     = origin_z;
        SELF(Actor)->angle.x     = (0x2F8000 - SELF(Actor)->angle.x) >> 7;
        SELF(Actor)->angle.y     = (0x278000 - SELF(Actor)->angle.y) >> 7;
        SELF(Actor)->angle.z     = (TO_COORD(3840) - SELF(Actor)->angle.z) >> 7;
        SELF(Actor)->header.mode = mode;
    }
}

/* func_801D0FEC */
MATCH void Scene_Scenario15OrbLaunch(void) {
    if ((SELF(Actor)->vars[3]++ & 0x3) == 0) {
        Scene_Scenario15OrbSpawnSpark();
    }
    Scene_Scenario15OrbDrawShards();
    Scene_Scenario15OrbDrawSparks();
    SELF(Actor)->timer = 32;
    SELF(Actor)->header.mode += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x09));
}

/* func_801D106C */
MATCH void Scene_Scenario15OrbFly(void) {
    Actor*      work;
    SpinEffect* spin;
    u8          timer;
    u8          i;

    if ((SELF(Actor)->vars[3]++ & 0x3) == 0) {
        Scene_Scenario15OrbSpawnSpark();
    }
    Scene_Scenario15OrbDrawSparks();
    Scene_Scenario15OrbDrawShards();
    Scene_Scenario15OrbDrawTrail(&SELF(Actor)->args[0], &SELF(Actor)->pos.x.fixed, 0x40);

    work = SELF(Actor);
    work->vel.x += work->angle.x;
    work->vel.y += work->angle.y;
    work->vel.z += work->angle.z;
    work->args[0] += work->vel.x;
    work->args[1] += work->vel.y;
    work->gravity += work->vel.z;
    if (work->args[0] <= 0x2F7FFF) {
        work->args[0] = 0x2F8000;
        work->args[1] = 0x278000;
        work->gravity = TO_COORD(3840);
    }

    SELF(Actor)->vars[0] -= 4;
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        Scene_SwapWords(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->args[0]);
        Scene_SwapWords(&SELF(Actor)->pos.y.fixed, &SELF(Actor)->args[1]);
        Scene_SwapWords(&SELF(Actor)->pos.z.fixed, &SELF(Actor)->gravity);
        spin = &g_WorldSpins[16];
        i    = 16;
        do {
            Area_InitSpin(spin);
            i++;
            spin++;
        } while (i < 32);
        Scene_SwapWords(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->args[0]);
        Scene_SwapWords(&SELF(Actor)->pos.y.fixed, &SELF(Actor)->args[1]);
        Scene_SwapWords(&SELF(Actor)->pos.z.fixed, &SELF(Actor)->gravity);
        SELF(Actor)->timer = 128;
        SELF(Actor)->header.mode++;
    }
}

/* func_801D12A0 */
MATCH void Scene_Scenario15OrbFlyWait(void) {
    if ((SELF(Actor)->vars[3]++ & 0x3) == 0) {
        Scene_Scenario15OrbSpawnSpark();
        Scene_SwapWords(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->args[0]);
        Scene_SwapWords(&SELF(Actor)->pos.y.fixed, &SELF(Actor)->args[1]);
        Scene_SwapWords(&SELF(Actor)->pos.z.fixed, &SELF(Actor)->gravity);
        Scene_Scenario15OrbSpawnSpark();
        Scene_SwapWords(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->args[0]);
        Scene_SwapWords(&SELF(Actor)->pos.y.fixed, &SELF(Actor)->args[1]);
        Scene_SwapWords(&SELF(Actor)->pos.z.fixed, &SELF(Actor)->gravity);
    }
    Scene_Scenario15OrbDrawSparks();
    Scene_Scenario15OrbDrawShards();
    Scene_Scenario15OrbDrawTrail(&SELF(Actor)->args[0], &SELF(Actor)->pos.x.fixed, 0x40);
    if (g_ScriptVars[0] == 0x17) {
        SELF(Actor)->vars[0] = 0x80;
        SELF(Actor)->timer   = 8;
        SELF(Actor)->header.mode += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x0A));
    }
}

/* func_801D13F4 */
MATCH void Scene_Scenario15OrbFade(void) {
    u8 remaining;

    SELF(Actor)->screen_x -= 0x10;
    SELF(Actor)->vars[0] -= 8;
    Scene_Scenario15OrbDrawSparks();
    Scene_Scenario15OrbDrawTrail(&SELF(Actor)->args[0], &SELF(Actor)->pos.x.fixed, SELF(Actor)->vars[0]);
    remaining          = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = remaining;
    if (!(remaining & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* sce15ef1: shards and ring. */

/* func_801D147C */
#include "shared/GFX_DrawColorFan.inc.c"

/* func_801D1678 */
MATCH void Scene_Scenario15OrbDrawTrail(s32* from, s32* to, u8 intensity) {
    POLY_G4* prim;
    TILE_1*  segment;
    VECTOR   current;
    VECTOR   step;
    DVECTOR  projected;
    s32      phase;

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Camera_ProjectPoint(from, &projected);
    setXY2(prim, projected.vx + 1, projected.vy - 1, projected.vx, projected.vy);
    Camera_ProjectPoint(to, &projected);
    prim->x2 = projected.vx + 1;
    prim->y2 = projected.vy - 1;
    prim->x3 = projected.vx;
    prim->y3 = projected.vy;
    setRGB0(prim, 0, 0, 0);
    setRGB1(prim, intensity, intensity, 0);
    setRGB2(prim, 0, 0, 0);
    setRGB3(prim, intensity, intensity, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));

    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Camera_ProjectPoint(from, &projected);
    setXY2(prim, projected.vx, projected.vy, projected.vx - 1, projected.vy + 1);
    Camera_ProjectPoint(to, &projected);
    prim->x2 = projected.vx;
    prim->y2 = projected.vy;
    prim->x3 = projected.vx - 1;
    prim->y3 = projected.vy + 1;
    setRGB0(prim, intensity, intensity, 0);
    setRGB1(prim, 0, 0, 0);
    setRGB2(prim, intensity, intensity, 0);
    setRGB3(prim, 0, 0, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));

    setVector(&step, SELF(Actor)->angle.x, SELF(Actor)->angle.y, SELF(Actor)->angle.z);
    phase = g_FrameCount & 0xF;
    setVector(&current, to[0] + step.vx * phase, to[1] + step.vy * phase, to[2] + step.vz * phase);
    while (from[0] < current.vx) {
        Camera_ProjectPoint(&current.vx, &projected);
        segment = GFX_CURSOR(TILE_1);
        SetTile1(segment);
        PSX_SET_SEMI_TRANSPARENT(segment);
        setXY0(segment, projected.vx, projected.vy);
        setRGB0(segment, intensity, intensity, 0);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE_1));
        current.vx += SELF(Actor)->angle.x << 4;
        current.vy += SELF(Actor)->angle.y << 4;
        current.vz += SELF(Actor)->angle.z << 4;
    }
}

/* func_801D199C */
MATCH void Scene_Scenario15OrbClearSparks(void) {
    u8             i;
    AreaSpawnSlot* slot;

    slot = g_Scenario15EffectSlots;
    for (i = 0; i < EFFECT_SLOT_COUNT; i++, slot++) {
        slot->active = 0;
    }
}

/* func_801D19C8 */
MATCH void Scene_Scenario15OrbSpawnSpark(void) {
    u8             i;
    AreaSpawnSlot* slot;
    Actor*         actor;

    slot = g_Scenario15EffectSlots;
    for (i = 0; i < EFFECT_SLOT_COUNT; slot++, i++) {
        if (slot->active == 0) {
            slot->active = 1;
            slot->unk_01 = 0;
            slot->life   = 16;
            actor        = SELF(Actor);
            WorldPos_Copy(&slot->pos, &actor->pos);
            slot->radius     = 256;
            slot->core_shade = 96;
            slot->rim_shade  = 0;
            return;
        }
    }
}

/* func_801D1A60 */
MATCH s32 Scene_Scenario15OrbDrawSparks(void) {
    MATRIX         matrix;
    u8             i;
    s32            alive;
    AreaSpawnSlot* slot;

    alive = 0;
    Camera_SetMatrix(&matrix);
    slot = g_Scenario15EffectSlots;
    for (i = 0; i < EFFECT_SLOT_COUNT; slot++, i++) {
        if (slot->active != 0) {
            alive = 1;
            slot->radius -= 0x10;
            if (--slot->life == 0) {
                slot->active = 0;
            }
            Area_DrawSpawnSlot(slot);
        }
    }
    return alive;
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawSpawnSlot.inc.c"

/* func_801D1CD4 */
MATCH static void Scene_Scenario15OrbDrawShard(const SpinEffect* spin) {
    SpinEffect* work;
    POLY_G3*    prim;
    s32         point[VEC3_AXIS_COUNT];
    s16         fade;
    s16         temp;
    s16         shade;

    work = (SpinEffect*)spin;
    prim = GFX_CURSOR(POLY_G3);

    SetPolyG3(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Camera_ProjectPoint(&work->origin.x, POLY_XY(prim, 0));

    point[0] =
        ((rcos(work->spin_angle) * work->vertex_a.vx - rsin(work->spin_angle) * work->vertex_a.vy) >> 8) * work->scale;
    point[1] =
        ((rsin(work->spin_angle) * work->vertex_a.vx + rcos(work->spin_angle) * work->vertex_a.vy) >> 8) * work->scale;
    point[2] = (work->vertex_a.vz << 12) * work->scale;
    point[0] += work->origin.x;
    point[1] += work->origin.y;
    point[2] += work->origin.z;
    Camera_ProjectPoint(point, POLY_XY(prim, 1));

    point[0] =
        ((rcos(work->spin_angle) * work->vertex_b.vx - rsin(work->spin_angle) * work->vertex_b.vy) >> 8) * work->scale;
    point[1] =
        ((rsin(work->spin_angle) * work->vertex_b.vx + rcos(work->spin_angle) * work->vertex_b.vy) >> 8) * work->scale;
    point[2] = (work->vertex_b.vz << 12) * work->scale;
    point[0] += work->origin.x;
    point[1] += work->origin.y;
    point[2] += work->origin.z;
    Camera_ProjectPoint(point, POLY_XY(prim, 2));

    fade = work->fade;
    temp = fade;
    if (fade < 0) {
        shade = 0;
    } else {
        shade = temp;
        if (fade >= 256) {
            shade = 0xFF;
        }
    }

    setRGB0(prim, shade, shade, 0);
    setRGB1(prim, 0, 0, 0);
    setRGB2(prim, 0, 0, 0);

    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G3));
}

/* Shared code, placed here for link order. */
#include "shared/Area_InitSpin.inc.c"

static void Scene_Scenario15RingDrawRing(s32* point, s32 orange_radius, s32 black_radius);

/* func_801D2088 */
MATCH void Scene_Scenario15OrbDrawShards(void) {
    MATRIX      matrix;
    SpinEffect* spin;
    u16*        angle;
    s32         i;

    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT_FRONT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Camera_SetMatrix(&matrix);
    spin  = g_WorldSpins;
    i     = 0;
    angle = &spin->spin_angle;
    do {
        Scene_Scenario15OrbDrawShard(spin);
        spin += 1;
        *angle += 16;
        i += 1;
        angle += sizeof(SpinEffect) / sizeof(*angle);
    } while ((i & BYTE_MASK) < 0x20U);
}

/* func_801D2138 */
MATCH void Scene_SwapWords(s32* first, s32* second) {
    s32 folded;
    s32 swapped;

    folded  = *first ^ *second;
    *first  = folded;
    swapped = *second ^ folded;
    *second = swapped;
    *first ^= swapped;
}

/* func_801D2170 */
MATCH static void Scene_Scenario15DissolveUpdate(void) {
    SYS_DISPATCH_TASK(g_Scenario15DissolveModes, mode, g_Self);
}

/* Spawn an actor from the current one's record, start its script when it is drawn, and advance the mode. */
/* func_801D21B4 */
MATCH void Scene_Scenario15DissolveSpawnCopy(void) {
    u8            slot;
    SpawnedActor* spawned_actor;
    Actor*        actor;
    Actor*        parent;

    slot = Actor_FindFreeSpawned();
    if (slot != GAME_NONE) {
        g_Scenario15CaptureRectIndex = 1;
        spawned_actor                = &g_SpawnedActors[slot];
        GFX_ClearRect(0x340, 0x100, 0x80, 0x100);
        *spawned_actor      = *(SpawnedActor*)SELF(Actor)->sprite_section;
        actor               = (Actor*)spawned_actor;
        actor->header.flags = ACTOR_FLAG_IN_USE;
        actor->header.mode  = 2;
        actor->header.step  = 0;
        actor->vars[2]      = 0x3A;
        actor->screen_x     = g_Scenario15CaptureRects[g_Scenario15CaptureRectIndex].x;
        actor->screen_y     = g_Scenario15CaptureRects[g_Scenario15CaptureRectIndex].y;
        if (actor->active_flags & 1) {
            actor->sheet_page = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 0x340, 0x100);
            actor->sheet_row  = 0x80;
        }
        actor->active_flags |= 0x88;
        parent = SELF(Actor);
        SELF_SET(actor);
        if (actor->active_flags & 1) {
            if (actor->script_section == 0) {
                Script_Begin(0x4D, 0x1C);
                SELF(Actor)->mirror = 0;
            } else {
                Script_Begin(0x50, 0x24);
            }
        }
        Area_AddGridActor();
        Actor_Clear();
        SELF_SET(parent);
        parent->timer = 2;
    }
    SELF(Actor)->header.mode += 1;
}

static inline void Scene_Scenario15CaptureTrailImage(void) {
    u8     mode;
    RECT   rect;
    Actor* actor;

    actor        = SELF(Actor);
    mode         = actor->timer - 1;
    actor->timer = mode;
    if (!(mode & BYTE_MASK)) {
        setRECT(&rect, 832, 256, g_Scenario15CaptureRects[g_Scenario15CaptureRectIndex].w,
                g_Scenario15CaptureRects[g_Scenario15CaptureRectIndex].h);
        StoreImage(&rect, (u32*)AREA_CAPTURE_IMAGE);
        g_Scenario15CapturePixel   = AREA_CAPTURE_IMAGE;
        g_Scenario15TrailDotCursor = SCENE_DOT_TRAIL;
        g_Scenario15TrailDotCount  = 0;
        SELF(Actor)->timer         = 0;
        SELF(Actor)->header.mode++;
    }
}

/* func_801D23A0 */
MATCH void Scene_Scenario15DissolveCapture(void) {
    Scene_Scenario15CaptureTrailImage();
}

/* func_801D2474 */
MATCH void Scene_Scenario15DissolveSampleDots(void){SCENE_APPEND_TRAIL_DOTS()}

/* func_801D26BC */
MATCH void Scene_Scenario15DissolveScatterDots(void) {
    u8        order[SCE15EF1_SHARD_ORDER_COUNT];
    u16       i;
    u16       j;
    u8        a;
    u8        b;
    u8        temp;
    TrailDot* dot;

    for (i = 0; i < ARRAY_COUNT(order); i++) {
        order[i] = i & 1;
    }

    dot = SCENE_DOT_TRAIL;
    j   = 0;
    for (i = 0; i < g_Scenario15TrailDotCount; i++) {
        if ((i & 0xF) == 0) {
            j = 0;
            do {
                a = RANDOM_MASK(0xF);
                j++;
                b        = RANDOM_MASK(0xF);
                temp     = order[b];
                order[b] = order[a];
                order[a] = temp;
            } while (j < 16);
            j = 0;
        }

        dot->active = order[j++];
        if (SELF(Actor)->param.value == 0) {
            dot->dx = RANDOM_MASK(0x1F) - 16;
            dot->dy = RANDOM_MASK(0x1F) - 16;
        } else {
            dot->dx = RANDOM_MASK(0xF);
            dot->dy = RANDOM_MASK(0xF);
            if (dot->dx < dot->dy) {
                dot->dx ^= dot->dy;
                dot->dy ^= dot->dx;
                dot->dx ^= dot->dy;
            }
            dot->dy = -dot->dy;
        }
        if (SELF(Actor)->vars[3] == 0) {
            dot->life = (RANDOM_MASK(0x1E)) + 10;
            dot->x -= dot->dx * dot->life;
            dot->y -= dot->dy * dot->life;
        } else {
            dot->life = 40 - (RANDOM_MASK(0x1E));
        }
        dot++;
    }

    SELF(Actor)->timer = 80;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
}

/* func_801D2934 */
MATCH void Scene_Scenario15DissolveStepDots(void) {
    Actor*    actor;
    TrailDot* dot;
    TILE_1*   tile;
    u16       i;
    u8        timer;

    actor = (Actor*)SELF(Actor)->sprite_section;
    actor->header.flags |= ACTOR_FLAG_HIDDEN;
    dot = SCENE_DOT_TRAIL;
    for (i = 0; i < g_Scenario15TrailDotCount; dot++, i++) {
        if (dot->active != 0) {
            if (SELF(Actor)->vars[3] == 0) {
                if (dot->life != 0) {
                    dot->x += dot->dx;
                    dot->y += dot->dy;
                    dot->life--;
                }
            } else if (dot->life != 0) {
                dot->life--;
            } else {
                dot->x += dot->dx;
                dot->y += dot->dy;
            }
            tile = GFX_CURSOR(TILE_1);
            SetTile1(tile);
            setXY0(tile, dot->x, dot->y);
            setRGB0(tile, PSX_COLOR_R(dot->color) << 3, (dot->color & 0x3E0) >> 2, (dot->color & 0x7C00) >> 7);
            GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE_1));
        }
        dot->active ^= 1;
    }
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801D2B44 */
MATCH void Scene_ClearActor(void) {
    Actor_Clear();
}

/* func_801D2B64 */
MATCH static void Scene_Scenario15RingUpdate(void) {
    SYS_DISPATCH_TASK(g_Scenario15RingModes, mode, g_Self);
}

/* func_801D2BA8 */
MATCH void Scene_Scenario15RingStart(void) {
    Actor* work;

    work          = SELF(Actor);
    work->timer   = 20;
    work->vel.x   = 0;
    work->vel.y   = 0;
    work->args[0] = 0;
    work->args[1] = 0;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
}

/* func_801D2C00 */
MATCH void Scene_Scenario15RingGrow(void) {
    Actor* work;
    u8     timer;

    work = SELF(Actor);
    work->args[0] += 0x200;
    work->args[1] += 0x100;
    work->vel.x += work->args[0];
    work->vel.y += work->args[1];
    Scene_Scenario15RingDrawRing(&work->pos.x.fixed, work->vel.x, work->vel.y);
    timer              = SELF(Actor)->timer - 1;
    SELF(Actor)->timer = timer;
    if (timer == 0) {
        Actor_Clear();
    }
}

/* Runs the actor's speed up over 20 steps, then reverses the accumulated speed and hands over to the next mode. */
/* func_801D2C94 */
MATCH void Scene_Scenario15RingRewind(void) {
    Actor* work;
    Actor* actor;
    Actor* arm;
    Actor* state;
    s32*   pairs;
    u8     i;

    work          = SELF(Actor);
    work->vel.x   = 0;
    work->vel.y   = 0;
    work->args[0] = 0;
    work->args[1] = 0;
    actor         = work;
    for (i = 0; i < 20; i++) {
        actor->args[0] += 0x100;
        actor->args[1] += 0x200;
        actor->vel.x += actor->args[0];
        actor->vel.y += actor->args[1];
    }
    arm        = SELF(Actor);
    arm->timer = 20;
    pairs      = &arm->vel.x;
    pairs[0]   = -pairs[0];
    pairs[1]   = -pairs[1];
    state      = SELF(Actor);
    state->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 8));
}

/* func_801D2D5C */
MATCH void Scene_Scenario15RingShrink(void) {
    Actor* work;
    Actor* work2;
    u8     timer;

    work = SELF(Actor);
    Scene_Scenario15RingDrawRing(&work->pos.x.fixed, work->vel.x, work->vel.y);
    work2        = SELF(Actor);
    timer        = work2->timer - 1;
    work2->timer = timer;
    work2->vel.x += work2->args[0];
    work2->vel.y += work2->args[1];
    work2->args[0] -= 0x100;
    work2->args[1] -= 0x200;
    if (timer == 0) {
        Actor_Clear();
    }
}

/* func_801D2DEC */
MATCH static void Scene_Scenario15ReformUpdate(void) {
    SYS_DISPATCH_TASK(g_Scenario15ReformModes, mode, g_Self);
}

/* At script value 0x29 spawn an actor from the current one's record and run its script, then advance the mode. */
/* func_801D2E30 */
MATCH void Scene_Scenario15ReformSpawnCopy(void) {
    u8            slot;
    SpawnedActor* spawned_actor;
    Actor*        actor;
    Actor*        parent;

    if (g_ScriptVars[0] == 0x29) {
        slot = Actor_FindFreeSpawned();
        if (slot != GAME_NONE) {
            g_Scenario15CaptureRectIndex = 1;
            spawned_actor                = &g_SpawnedActors[slot];
            GFX_ClearRect(0x340, 0x100, 0x80, 0x100);
            *spawned_actor      = *(SpawnedActor*)SELF(Actor)->sprite_section;
            actor               = (Actor*)spawned_actor;
            actor->header.flags = ACTOR_FLAG_IN_USE;
            actor->header.mode  = 2;
            actor->header.step  = 0;
            actor->vars[2]      = 0x3A;
            actor->screen_x     = g_Scenario15CaptureRects[g_Scenario15CaptureRectIndex].x;
            actor->screen_y     = g_Scenario15CaptureRects[g_Scenario15CaptureRectIndex].y;
            actor->sheet_page   = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 0x340, 0x100);
            actor->sheet_row    = 0x80;
            actor->active_flags |= 0x88;
            parent = SELF(Actor);
            SELF_SET(actor);
            Script_Select(7);
            Area_AddGridActor();
            Actor_Clear();
            SELF_SET(parent);
            parent->timer = 2;
        }
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801D2FD8 */
MATCH void Scene_Scenario15ReformCapture(void) {
    Scene_Scenario15CaptureTrailImage();
}

/* func_801D30AC */
MATCH void Scene_Scenario15ReformSampleDots(void){SCENE_APPEND_TRAIL_DOTS()}

/* func_801D32F4 */
MATCH void Scene_Scenario15ReformScatterDots(void) {
    u8        order[SCE15EF1_SHARD_ORDER_COUNT];
    u16       i;
    u16       j;
    u8        a;
    u8        b;
    u8        temp;
    TrailDot* dot;

    for (i = 0; i < ARRAY_COUNT(order); i++) {
        order[i] = i & 1;
    }

    dot = SCENE_DOT_TRAIL;
    j   = 0;
    for (i = 0; i < g_Scenario15TrailDotCount; i++) {
        if ((i & 0xF) == 0) {
            j = 0;
            do {
                a = RANDOM_MASK(0xF);
                j++;
                b        = RANDOM_MASK(0xF);
                temp     = order[b];
                order[b] = order[a];
                order[a] = temp;
            } while (j < 16);
            j = 0;
        }

        dot->active = order[j++];
        dot->dx     = RANDOM_MASK(0xF);
        dot->dy     = RANDOM_MASK(0xF);
        if (dot->dx < dot->dy) {
            dot->dx ^= dot->dy;
            dot->dy ^= dot->dx;
            dot->dx ^= dot->dy;
        }
        dot->dy   = -dot->dy;
        dot->life = (RANDOM_MASK(0x1E)) + 10;
        dot->x += dot->dx * dot->life;
        dot->y += dot->dy * dot->life;
        dot++;
    }

    SELF(Actor)->timer = 80;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
}

/* Step the dot trail: move and draw each live dot, then advance when the countdown ends. */
/* func_801D34F0 */
MATCH void Scene_Scenario15ReformGatherDots(void) {
    TrailDot* dot;
    u16       i;
    TILE_1*   tile;

    ((Actor*)SELF(Actor)->sprite_section)->header.flags |= ACTOR_FLAG_HIDDEN;
    dot = SCENE_DOT_TRAIL;
    for (i = 0; i < g_Scenario15TrailDotCount; dot++, i++) {
        if (dot->active) {
            if (dot->life != 0) {
                dot->x -= dot->dx;
                dot->y -= dot->dy;
                dot->life--;
            }
            tile = GFX_CURSOR(TILE_1);
            SetTile1(tile);
            setXY0(tile, dot->x, dot->y);
            setRGB0(tile, PSX_COLOR_R(dot->color) << 3, (dot->color & 0x3E0) >> 2, (dot->color & 0x7C00) >> 7);
            GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(TILE_1));
        }
        dot->active ^= 1;
    }
    if (--SELF(Actor)->timer == 0) {
        g_ScriptVars[0] = 43;
        SELF(Actor)->header.mode++;
    }
}

/* func_801D369C */
MATCH void Scene_Scenario15ReformClear(void) {
    Actor_Clear();
}

/* func_801D36BC */
MATCH static void Scene_Scenario15RingDrawRing(s32* point, s32 orange_radius, s32 black_radius) {
    VECTOR   vertex;
    DVECTOR  inner;
    DVECTOR  outer;
    MATRIX   camera;
    POLY_G4* prim;
    u16      tpage;
    s32      turn;
    u16      angle;
    u8       i;

    tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x2C0, 0x100);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, tpage);
    Camera_SetMatrix(&camera);
    setVector(&vertex, point[0] + (orange_radius << 4), point[1], point[2]);
    Camera_ProjectPoint(&vertex.vx, &inner);
    vertex.vx = point[0] + (black_radius << 4);
    Camera_ProjectPoint(&vertex.vx, &outer);
    turn = 0;
    i    = 0;
    do {
        prim = GFX_BeginPolyG4(1);
        setXY2(prim, inner.vx, inner.vy, outer.vx, outer.vy);
        turn += 0x80;
        angle     = turn;
        vertex.vx = point[0] + ((orange_radius * rcos(angle)) >> 8);
        vertex.vy = point[1] + ((orange_radius * rsin(angle)) >> 8);
        Camera_ProjectPoint(&vertex.vx, &inner);
        vertex.vx = point[0] + ((black_radius * rcos(angle)) >> 8);
        vertex.vy = point[1] + ((black_radius * rsin(angle)) >> 8);
        Camera_ProjectPoint(&vertex.vx, &outer);
        prim->x2 = inner.vx;
        prim->y2 = inner.vy;
        prim->x3 = outer.vx;
        prim->y3 = outer.vy;
        setRGB0(prim, 0xFF, 0x7F, 0);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0xFF, 0x7F, 0);
        setRGB3(prim, 0, 0, 0);
        GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));
        i++;
    } while (i < 32);
}

/* D_801D3918 */
PORT(const)
Callback g_SceneEntityDispatch[SCENE_ENTITY_DISPATCH_COUNT] ALIGNED(4) = {
    (Callback)Scene_Scenario15OrbStart, (Callback)Scene_Scenario15OrbGrow,    (Callback)Scene_Scenario15OrbHold,
    (Callback)Scene_Scenario15OrbRise,  (Callback)Scene_Scenario15OrbSparkle, (Callback)Scene_Scenario15OrbLaunch,
    (Callback)Scene_Scenario15OrbFly,   (Callback)Scene_Scenario15OrbFlyWait, (Callback)Scene_Scenario15OrbFade};
/* D_801D393C */
RECT g_Scenario15CaptureRects[SCENARIO15_CAPTURE_RECT_COUNT] ALIGNED(4) = {
    {16, 40,  32, 48 },
    {48, 100, 96, 120},
    {31, 50,  64, 64 }
};

/* D_801D3954 */
PORT(const)
Callback g_Scenario15DissolveModes[SCE15EF1_SCENARIO15_DISSOLVE_MODES_COUNT] = {
    Scene_Scenario15DissolveSpawnCopy,   Scene_Scenario15DissolveCapture,  Scene_Scenario15DissolveSampleDots,
    Scene_Scenario15DissolveScatterDots, Scene_Scenario15DissolveStepDots, Scene_ClearActor};
/* D_801D396C */
PORT(const)
Callback g_Scenario15RingModes[SCE15EF1_SCENARIO15_RING_MODES_COUNT] = {
    Scene_Scenario15RingStart, Scene_Scenario15RingGrow, Scene_Scenario15RingRewind, Scene_Scenario15RingShrink};

/* D_801D397C */
PORT(const)
Callback g_Scenario15ReformModes[SCE15EF1_SCENARIO15_REFORM_MODES_COUNT] = {
    Scene_Scenario15DissolveSpawnCopy,   Scene_Scenario15DissolveCapture,  Scene_Scenario15DissolveSampleDots,
    Scene_Scenario15DissolveScatterDots, Scene_Scenario15DissolveStepDots, Scene_Scenario15ReformSpawnCopy,
    Scene_Scenario15ReformCapture,       Scene_Scenario15ReformSampleDots, Scene_Scenario15ReformScatterDots,
    Scene_Scenario15ReformGatherDots,    Scene_Scenario15ReformClear};

/* D_801D39A8 */
AreaSpawnSlot g_Scenario15EffectSlots[EFFECT_SLOT_COUNT] = {0};

/* D_801D3B28 */
SpinEffect                           g_WorldSpins[SCE15EF1_WORLD_SPINS_COUNT] ALIGNED(4) = {{0}};
/* D_801D40A8 */
u16 g_Scenario15TrailDotCount        ALIGNED(4)                                          = 0;
/* D_801D40AC */
u8 g_Scenario15CaptureRectIndex      ALIGNED(4)                                          = 0;
/* D_801D40B0 */
u16* g_Scenario15CapturePixel        ALIGNED(4)                                          = NULL;
/* D_801D40B4 */
TrailDot* g_Scenario15TrailDotCursor ALIGNED(4)                                          = NULL;
