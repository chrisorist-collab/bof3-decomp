/* area098: the overlay's own code, ahead of the first recurring or proven edge. */
#include "area098_13.h"

static void Area_DeisClearRays(void);
static void Area_DeisSpawnRay(s32 unused);
static u8   Area_DeisDrawRays(void);
static void Area_DeisDrawRing(WorldPos* pos, s32 orange_radius, s32 black_radius);

/* func_801F2C04 */
MATCH static void Area_DeisDissolveUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaDeisDissolveModeHandlers, SELF(Actor)->header.mode);
}

/* Spawns the capture probe actor from the party member the task points at. */
/* func_801F2C48 */
MATCH void Area_DeisDissolveStart(void) {
    u8            slot;
    u8            option_flags;
    SpawnedActor* spawned_actor;
    Actor*        actor;
    Actor*        parent;
    SpawnedActor* src;

    slot = Actor_FindFreeSpawned();
    if (slot != GAME_NONE) {
        g_DeisRoomDissolvePartySlot = g_Game.members[SELF(Actor)->option_flags].character_index != 0;
        spawned_actor               = &g_SpawnedActors[slot];
        GFX_ClearRect(0x340, 0x100, 0x80, 0x100);
        option_flags        = SELF(Actor)->option_flags;
        src                 = (SpawnedActor*)&g_Game.members[option_flags];
        *spawned_actor      = *src;
        actor               = (Actor*)spawned_actor;
        actor->header.flags = ACTOR_FLAG_IN_USE;
        actor->header.mode  = 2;
        actor->header.step  = 0;
        actor->vars[2]      = ACTOR_TYPE_FACING_CHECK;
        actor->pos.x.fixed  = g_Game.members[SELF(Actor)->option_flags].pos.x.fixed;
        actor->pos.y.fixed  = g_Game.members[SELF(Actor)->option_flags].pos.y.fixed;
        actor->pos.z.fixed  = g_Game.members[SELF(Actor)->option_flags].pos.z.fixed;
        actor->screen_x     = g_DeisRoomCaptureRects[g_DeisRoomDissolvePartySlot].box.x;
        actor->screen_y     = g_DeisRoomCaptureRects[g_DeisRoomDissolvePartySlot].box.y;
        actor->sheet_page   = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 0x340, 0x100);
        actor->sheet_row    = 0x80;
        actor->active_flags |= 0x88;
        parent = SELF(Actor);
        SELF_SET(actor);
        Script_Select(actor->direction);
        Area_AddGridActor();
        Actor_Clear();
        SELF_SET(parent);
        parent->timer = 2;
    }
    SELF(Actor)->header.mode += 1;
}

/* func_801F2E98 */
MATCH static void Area_DeisDissolveCopyImage(void) {
    Actor* actor = SELF(Actor);
    RECT   rect;

    actor->timer--;
    if (actor->timer == 0) {
        setRECT(&rect, 832, 256, g_DeisRoomCaptureRects[g_DeisRoomDissolvePartySlot].rect.w,
                g_DeisRoomCaptureRects[g_DeisRoomDissolvePartySlot].rect.h);
        StoreImage(&rect, (u32*)AREA_CAPTURE_IMAGE);
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2F38 */
MATCH static void Area_DeisDissolveScatter(void) {
    s32       point[VEC3_AXIS_COUNT];
    DVECTOR   screen;
    u8        scratch[AREA098_CAMERA_SCRATCH_BYTES];
    u16*      pixels;
    TrailDot* dot;
    u8        row;
    u8        col;

    Camera_SetMatrix(scratch);
    point[0] = g_Game.members[SELF(Actor)->option_flags].pos.x.fixed;
    point[1] = g_Game.members[SELF(Actor)->option_flags].pos.y.fixed;
    point[2] = g_Game.members[SELF(Actor)->option_flags].pos.z.fixed;
    Camera_ProjectPoint(point, &screen);
    g_DeisRoomDissolvePixelCount = 0;
    pixels                       = AREA_CAPTURE_IMAGE;
    dot                          = AREA_TRAIL_DOTS;
    for (row = 0; row < g_DeisRoomCaptureRects[g_DeisRoomDissolvePartySlot].rect.h; row++) {
        for (col = 0; col < g_DeisRoomCaptureRects[g_DeisRoomDissolvePartySlot].rect.w; col++) {
            if (*pixels != 0) {
                dot->color = *pixels;
                dot->x     = (screen.vx - g_DeisRoomCaptureRects[g_DeisRoomDissolvePartySlot].box.x) + col;
                dot->y     = (screen.vy - g_DeisRoomCaptureRects[g_DeisRoomDissolvePartySlot].box.y) + row;
                g_DeisRoomDissolvePixelCount++;
                dot++;
            }
            pixels++;
        }
    }
    SELF(Actor)->header.mode++;
}

/* func_801F3124 */
MATCH static void Area_DeisDissolveShuffle(void) {
    u8        order[AREA098_SHUFFLE_ORDER_COUNT];
    TrailDot* dot;
    u16       i;
    u16       j;
    u8        a;
    u8        b;
    u8        temp;

    for (i = 0; i < ARRAY_COUNT(order); i++) {
        order[i] = i & 1;
    }

    dot = AREA_TRAIL_DOTS;
    j   = 0;
    for (i = 0; i < g_DeisRoomDissolvePixelCount; i++) {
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
        dot->dx     = RANDOM_MASK(0x1F) - 16;
        dot->dy     = RANDOM_MASK(0x1F) - 16;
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
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
}

/* func_801F331C */
MATCH static void Area_DeisDissolveTwinkle(void) {
    TrailDot* dot;
    TILE_1*   tile;
    u16       i;
    u8        timer;

    dot = AREA_TRAIL_DOTS;
    for (i = 0; i < g_DeisRoomDissolvePixelCount; dot++, i++) {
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
    ACTOR_COUNT_DOWN(SELF(Actor), timer, timer);
    if (timer == 0) {
        Actor_Clear();
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F34FC */
MATCH static void Area_DeisRayUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaDeisRayModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F3540 */
MATCH static void Area_DeisRayStart(void) {
    Area_DeisClearRays();
    SELF(Actor)->timer   = 255;
    SELF(Actor)->counter = 0;
    SELF(Actor)->vars[3] = 16;
    SELF(Actor)->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
}

/* func_801F35B0 */
MATCH static void Area_DeisRayCharge(void) {
    Actor* task;
    s32    count;

    count = SELF(Actor)->counter;
    if (count == SELF(Actor)->vars[3]) {
        Area_DeisSpawnRay(count);
        if (SELF(Actor)->vars[3] != 0) {
            SELF(Actor)->vars[3] -= 2;
        }
        SELF(Actor)->counter = 0;
    } else {
        SELF(Actor)->counter = count + 1;
    }
    Area_DeisDrawRays();
    if (g_GameRequest != GAME_REQUEST_MESSAGE && g_UIMessageState.request == 0x12 && g_ScenarioState.sub_step == 0xC) {
        task          = SELF(Actor);
        task->timer   = 0;
        task->vel.x   = 40960;
        task->vel.y   = 45056;
        task->args[0] = 0;
        task->args[1] = 0;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F36A0 */
MATCH static void Area_DeisRayBlast(void) {
    Actor* work;

    if (SELF(Actor)->timer == 20) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x05));
    }
    if (SELF(Actor)->timer < 21U) {
        SELF(Actor)->timer += 1;
    }
    Area_DeisDrawRing(&SELF(Actor)->pos, SELF(Actor)->vel.x, SELF(Actor)->vel.y);
    work = SELF(Actor);
    work->args[0] += 128;
    work->args[1] += 140;
    work->vel.x -= work->args[0];
    work->vel.y -= work->args[1];
    if (work->vel.x < 0) {
        work->vel.x = 0;
    }
    if (SELF(Actor)->vel.y < 0) {
        SELF(Actor)->vel.y = 0;
    }
    if (Area_DeisDrawRays() == 0) {
        if ((SELF(Actor)->vel.x == 0) && (SELF(Actor)->vel.y == 0)) {
            Actor_Clear();
        }
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F37D0 */
MATCH static void Area_DeisBurstUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaDeisBurstModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F3814 */
MATCH static void Area_DeisBurstStart(void) {
    AREA_BURST_LAUNCH_START();
}

/* func_801F3878 */
MATCH static void Area_DeisBurstGrow(void) {
    u16 scroll;
    u8  remaining;

    scroll                = SELF(Actor)->screen_x + 0x20;
    SELF(Actor)->screen_x = scroll;
    GFX_DrawColorFan(&SELF(Actor)->angle.x, (s16)scroll, 6);
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = 128;
        SELF(Actor)->header.mode += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x09));
    }
}

/* func_801F3910 */
MATCH static void Area_DeisGlowHold(void) {
    u8 remaining;

    GFX_DrawColorFan(&SELF(Actor)->angle.x, (s16)SELF(Actor)->screen_x, 6);
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = 32;
        SELF(Actor)->header.mode += 1;
    }
}

#include "overlays/area/shared/Area_BurstRiseStep.inc.c"

/* func_801F3994 */
MATCH static void Area_DeisBurstRise(void) {
    Area_BurstRiseStep(EMI_SE_ID(SND_BANK_AREA, 0x7));
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SpawnUpdate.inc.c"

/* func_801F3B5C */
MATCH static void Area_DeisBurstLaunch(void) {
    AREA_SPAWN_SLOT_STEP(Area_DeisBurstDrawShards);
}

/* func_801F3BD4 */
MATCH static void Area_DeisBurstFly(void) {
    Actor* task;
    u8     frame;
    u8     remaining;

    frame                = SELF(Actor)->vars[3];
    SELF(Actor)->vars[3] = frame + 1;
    if (!(frame & 3)) {
        Area_ClaimSpawnSlot();
    }
    Area_UpdateSpawnSlots();
    Area_DeisBurstDrawShards();
    Area_DrawYellowLine(&SELF(Actor)->args[0], &SELF(Actor)->pos.x.fixed, 0x40);
    task = SELF(Actor);
    task->vel.x -= 0x800;
    task->vel.y -= 0x200;
    task->args[0] += task->vel.x;
    task->vars[0] -= 4;
    task->args[1] += task->vel.y;
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = 128;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F3CDC */
MATCH static void Area_DeisBurstFlyWait(void) {
    u8 tick;

    tick                 = SELF(Actor)->vars[3];
    SELF(Actor)->vars[3] = tick + 1;
    if (!(tick & 0x3)) {
        Area_ClaimSpawnSlot();
    }
    Area_UpdateSpawnSlots();
    Area_DeisBurstDrawShards();
    Area_DrawYellowLine(&SELF(Actor)->args[0], &SELF(Actor)->pos.x.fixed, 0x40);
    if (*g_ScriptVars == 0x18) {
        SELF(Actor)->vars[0] = 0x80;
        SELF(Actor)->timer   = 8;
        SELF(Actor)->header.mode += 1;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
    }
}

/* func_801F3D98 */
MATCH static void Area_DeisBurstFade(void) {
    u8 remaining;

    SELF(Actor)->screen_x -= 0x10;
    SELF(Actor)->vars[0] -= 8;
    Area_UpdateSpawnSlots();
    Area_DrawYellowLine(&SELF(Actor)->args[0], &SELF(Actor)->pos.x.fixed, SELF(Actor)->vars[0]);
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3E20 */
MATCH static void Area_DeisMoteUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaDeisMoteModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F3E64 */
MATCH static void Area_DeisMoteStart(void) {
    Actor* work;

    Area_DeisClearMotes();
    work           = SELF(Actor);
    work->screen_x = 64;
    work->screen_y = 0;
    work->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
}

/* func_801F3EB0 */
MATCH static void Area_DeisMoteRise(void) {
    FallingSpark* effect;
    s16           timer;

    SELF(Actor)->screen_y = SELF(Actor)->screen_y + 1;
    if ((SELF(Actor)->screen_x & 0x3) == 0) {
        effect = (FallingSpark*)Area_FindFreeWorkRow();
        if (effect != NULL) {
            Area_DeisInitMote(effect);
        }
    }
    Area_DeisStepMotes();
    timer                 = SELF(Actor)->screen_x - 1;
    SELF(Actor)->screen_x = timer;
    if (timer == 0) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F3F50 */
MATCH static void Area_DeisMoteWall(void) {
    u16 level;
    s32 fade;

    if (SELF(Actor)->screen_y == 90) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
    }
    level                 = SELF(Actor)->screen_y;
    SELF(Actor)->screen_y = level + 1;
    if ((s16)(level + 1) >= 91) {
        fade = (level - 89) * 4;
        if ((s16)fade >= 256) {
            fade = 255;
        }
        Area_DeisDrawWall(fade & BYTE_MASK);
    }
    if ((Area_DeisStepMotes() & BYTE_MASK) == 0) {
        SELF(Actor)->screen_x = 90;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F400C */
MATCH static void Area_DeisMoteWallFade(void) {
    u16 level;
    s32 fade;

    level                 = SELF(Actor)->screen_y;
    SELF(Actor)->screen_y = level + 1;
    if ((s16)(level + 1) >= 0x5B) {
        fade = (level - 0x59) * 4;
        if ((s16)fade >= 0x100) {
            fade = 0xFF;
        }
        Area_DeisDrawWall(fade);
    }
    SELF(Actor)->screen_x -= 1;
    if ((s16)SELF(Actor)->screen_x == 0) {
        Actor_Clear();
    }
}

/* func_801F40A4 */
MATCH static void Area_DeisClearRays(void) {
    u8* p;
    u8  i;

    p = (u8*)AREA_DEIS_RAYS;
    i = 0;
    do {
        p[0] = 0;
        i++;
        p += 0x38;
    } while (i < 24);
}

/* func_801F40D0 */
MATCH static void Area_DeisSpawnRay(s32 unused) {
    AreaStreakSlot* slot;
    s32             speed;
    u16             angle;
    u8              i;
    u8              shade;

    slot = AREA_DEIS_RAYS;
    i    = 0;
    do {
        if (slot->active == 0) {
            slot->active     = 1;
            slot->type       = 0;
            slot->life       = 8;
            angle            = RANDOM_MASK(ANGLE_MASK);
            speed            = (RANDOM_MASK(0xFFF) << 5) + 0x10000;
            shade            = speed / 0x300;
            slot->tail_shade = shade;
            slot->head_shade = shade;
            slot->tail.vx    = SELF(Actor)->pos.x.fixed + FIXED_MUL(speed, rcos(angle));
            slot->head.vx    = slot->tail.vx;
            slot->tail.vy    = SELF(Actor)->pos.y.fixed + FIXED_MUL(speed, rsin(angle));
            slot->head.vy    = slot->tail.vy;
            slot->tail.vz    = SELF(Actor)->pos.z.fixed;
            slot->head.vz    = slot->tail.vz;
            slot->vel[0]     = (-rcos(angle)) << 1;
            slot->vel[1]     = (-rsin(angle)) << 1;
            slot->vel[2]     = 0;
            return;
        }
        i++;
        slot++;
    } while ((u8)i < 0x18);
}

/* func_801F4220 */
MATCH static void Area_DeisDrawRay(AreaStreakSlot* slot) {
    LINE_G2* prim;
    DVECTOR  xy;

    prim = GFX_CURSOR(LINE_G2);
    SetLineG2(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    Camera_ProjectPoint(&slot->head.vx, &xy);
    setXY0(prim, xy.vx, xy.vy);
    Camera_ProjectPoint(&slot->tail.vx, &xy);
    prim->x1 = xy.vx;
    prim->y1 = xy.vy;
    setRGB0(prim, slot->head_shade, slot->head_shade >> 1, 0);
    setRGB1(prim, slot->tail_shade, slot->tail_shade >> 1, 0);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(LINE_G2));
}

/* func_801F42E8 */
MATCH static u8 Area_DeisDrawRays(void) {
    MATRIX          matrix;
    AreaStreakSlot* slot;
    u8              i;
    u8              drawn;

    Camera_SetMatrix(&matrix);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_EFFECT_FRONT, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256));
    drawn = 0;
    slot  = AREA_DEIS_RAYS;
    for (i = 0; i < 24; slot++, i++) {
        if (slot->active != 0) {
            drawn = 1;
            Area_DeisDrawRay(slot);
            switch (slot->type) {
                case 0:
                    slot->head.vx += slot->vel[0];
                    slot->head.vy += slot->vel[1];
                    slot->head.vz += slot->vel[2];
                    slot->head_shade -= 10;
                    if (--slot->life == 0) {
                        slot->life = 8;
                        slot->type++;
                    }
                    break;
                case 1:
                    slot->tail.vx += slot->vel[0];
                    slot->tail.vy += slot->vel[1];
                    slot->tail.vz += slot->vel[2];
                    slot->tail_shade -= 10;
                    if (--slot->life == 0) {
                        slot->active = 0;
                    }
                    break;
            }
        }
    }
    return drawn;
}

/* Draws the ring of light around pos: 32 gradient quads on the second ordering
 * layer, the inner edge at orange_radius and the outer at black_radius. */
/* func_801F4490 */
MATCH static void Area_DeisDrawRing(WorldPos* pos, s32 orange_radius, s32 black_radius) {
    /* kept: sce15ef1 func_801D36BC has the same body over an s32[3]; this entry point passes a WorldPos. */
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
    setVector(&vertex, pos->x.fixed + (orange_radius << 4), pos->y.fixed, pos->z.fixed);
    Camera_ProjectPoint(&vertex.vx, &inner);
    vertex.vx = pos->x.fixed + (black_radius << 4);
    Camera_ProjectPoint(&vertex.vx, &outer);
    turn = 0;
    i    = 0;
    do {
        prim = GFX_BeginPolyG4(1);
        setXY2(prim, inner.vx, inner.vy, outer.vx, outer.vy);
        turn += 0x80;
        angle     = turn;
        vertex.vx = pos->x.fixed + ((orange_radius * rcos(angle)) >> 8);
        vertex.vy = pos->y.fixed + ((orange_radius * rsin(angle)) >> 8);
        Camera_ProjectPoint(&vertex.vx, &inner);
        vertex.vx = pos->x.fixed + ((black_radius * rcos(angle)) >> 8);
        vertex.vy = pos->y.fixed + ((black_radius * rsin(angle)) >> 8);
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

/* D_801F5F68 */
PORT(const)
Callback g_AreaDeisDissolveModeHandlers[AREA098_DISSOLVE_MODE_COUNT] = {
    Area_DeisDissolveStart, Area_DeisDissolveCopyImage, Area_DeisDissolveScatter, Area_DeisDissolveShuffle,
    Area_DeisDissolveTwinkle};
/* D_801F5F7C */
PORT(const)
Callback g_AreaDeisRayModeHandlers[AREA098_RAY_MODE_COUNT] = {Area_DeisRayStart, Area_DeisRayCharge, Area_DeisRayBlast};
/* D_801F5F88 */
PORT(const)
Callback g_AreaDeisBurstModeHandlers[AREA098_BURST_MODE_COUNT] = {
    Area_DeisBurstStart,  Area_DeisBurstGrow, Area_DeisGlowHold,     Area_DeisBurstRise, Area_UpdateSpawn,
    Area_DeisBurstLaunch, Area_DeisBurstFly,  Area_DeisBurstFlyWait, Area_DeisBurstFade};
/* D_801F5FAC */
PORT(const)
Callback g_AreaDeisMoteModeHandlers[AREA098_MOTE_MODE_COUNT] = {Area_DeisMoteStart, Area_DeisMoteRise,
                                                                Area_DeisMoteWall, Area_DeisMoteWallFade};
