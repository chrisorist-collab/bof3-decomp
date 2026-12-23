#include "area098_13.h"

/* area098: the overlay's own code, ahead of the first recurring or proven edge. */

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
        COORD3_COPY(actor->pos, g_Game.members[SELF(Actor)->option_flags].pos);
        actor->screen_x   = g_DeisRoomCaptureRects[g_DeisRoomDissolvePartySlot].box.x;
        actor->screen_y   = g_DeisRoomCaptureRects[g_DeisRoomDissolvePartySlot].box.y;
        actor->sheet_page = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 0x340, 0x100);
        actor->sheet_row  = 0x80;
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

/* area098: code that recurs in other area overlays. */

#include "shared/GFX_DrawColorFan.inc.c"

/* area098: code that recurs in other area overlays. */

#include "overlays/area/shared/Area_DrawYellowLine.inc.c"

#include "shared/GFX_DrawProjectedDisc.inc.c"

/* func_801F4BC0 */
MATCH static void Area_DeisDrawMote(FallingSpark* slot) {
    GFX_DRAW_PROJECTED_DISC(&slot->pos.vx, slot->header.shade, 0x18, 2);
}

/* func_801F4D44 */
MATCH void Area_DeisClearMotes(void) {
    u8* p;
    u8  i;

    p = (u8*)AREA_FALLING_SPARKS;
    i = 0;
    do {
        p[0] = 0;
        i++;
        p += 0x1C;
    } while (i < 16);
    g_DeisRoomMoteHoldLatched = 0;
    g_DeisRoomMoteFallLatched = 0;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FindFreeWorkRow.inc.c"

/* func_801F4DBC */
MATCH void Area_DeisInitMote(FallingSpark* slot) {
    slot->header.active = 1;
    slot->header.life   = 8;
    slot->header.type   = 0;
    slot->header.shade  = 0;
    slot->speed         = 0;
    slot->life_reload   = 0x20;
    slot->pos.vx        = SELF(Actor)->pos.x.fixed + ((RANDOM_MASK(BYTE_MASK)) << 10) - 0x20000;
    slot->pos.vy        = SELF(Actor)->pos.y.fixed;
    slot->pos.vz        = SELF(Actor)->pos.z.fixed + TO_COORD(RANDOM_MOD(0x300));
}

/* func_801F4E7C */
MATCH s32 Area_DeisStepMotes(void) {
    u8            i;
    s32           live;
    FallingSpark* slot;
    u8            buffer[AREA098_CAMERA_SCRATCH_BYTES];

    live = 0;
    GFX_AddDitheredDrawMode(GFX_LAYER_EFFECT_FRONT,
                            GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    Camera_SetMatrix(buffer);
    slot = AREA_FALLING_SPARKS;
    for (i = 0; i < 16; i += 1, slot++) {
        if (slot->header.active != 0) {
            g_DeisRoomMoteTypeHandlers[slot->header.type](slot);
            live = 1;
            Area_DeisDrawMote(slot);
        }
    }
    return live;
}

/* func_801F4F60 */
MATCH void Area_DeisMoteFadeIn(Actor* actor) {
    u8 state;

    actor->vars[0] += 0x10;
    state              = actor->header.step - 1;
    actor->header.step = state;
    if (state == 0) {
        actor->header.step = actor->vars[1];
        actor->header.mode++;
        if (g_DeisRoomMoteHoldLatched == 0) {
            g_DeisRoomMoteHoldLatched = 1;
        }
    }
}

/* Step a countdown byte: decrement it, and when it reaches zero reload it and
 * advance the step byte. */
/* func_801F4FB8 */
MATCH void Area_DeisMoteHold(u8* p) {
    p[2]--;
    if (p[2] == 0) {
        p[2] = 0x10;
        p[1]++;
    }
}

/* func_801F4FEC */
MATCH void Area_DeisMoteFall(FallingSpark* slot) {
    u8 life;

    if (g_DeisRoomMoteFallLatched == 0) {
        g_DeisRoomMoteFallLatched = 1;
    }
    life              = slot->header.life - 1;
    slot->header.life = life;
    slot->speed += 0x400;
    slot->pos.vy += slot->speed;
    slot->header.shade -= 8;
    if (life == 0) {
        slot->header.active = 0;
    }
}

/* func_801F5050 */
MATCH void Area_DeisDrawWall(u8 shade) {
    DVECTOR  screen0;
    DVECTOR  screen1;
    s32      point[VEC3_AXIS_COUNT];
    u8       scratch[AREA098_WALL_SCRATCH_BYTES];
    POLY_F4* packet;
    u8       i;

    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_EFFECT_FRONT,
                               GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK);
    Camera_SetMatrix(scratch);
    point[0] = SELF(Actor)->pos.x.fixed - TO_COORD(2);
    point[1] = SELF(Actor)->pos.y.fixed;
    point[2] = TO_COORD(512);
    Camera_ProjectPoint(point, &screen0);
    point[2] = TO_COORD(1280);
    Camera_ProjectPoint(point, &screen1);
    for (i = 0; i < 4;) {
        point[0] += TO_COORD(1);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0,
                    GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK, NULL);
        Area_CellAddPrim(point[0], point[1], 0, sizeof(DR_MODE));
        packet = GFX_CURSOR(POLY_F4);
        SetPolyF4(packet);
        PSX_SET_SEMI_TRANSPARENT(packet);
        /* setXY2 written out: the step sits between its first two stores. */
        packet->x0 = screen0.vx;
        i++;
        /* FAKE: holds the counter step in the first corner load delay as retail; best pure C 2 rows. */
        FAKE_ORDER_FENCE();
        packet->y0 = screen0.vy;
        packet->x1 = screen1.vx;
        packet->y1 = screen1.vy;
        point[2]   = TO_COORD(512);
        Camera_ProjectPoint(point, &screen0);
        point[2] = TO_COORD(1280);
        Camera_ProjectPoint(point, &screen1);
        packet->x2 = screen0.vx;
        packet->y2 = screen0.vy;
        packet->x3 = screen1.vx;
        packet->y3 = screen1.vy;
        setRGB0(packet, shade, shade, shade);
        Area_CellAddPrim(point[0], point[1], 0, sizeof(POLY_F4));
    }
}

#include "shared/Area_ClearWorkColumn.inc.c"

#include "overlays/area/shared/Area_SpawnSlots.inc.c"

/* area098: code that recurs in other area overlays. */

#include "shared/Area_DrawSpawnSlot.inc.c"

/* area098: code that recurs in other area overlays. */

#include "overlays/area/shared/Area_DrawSpinTriangle.inc.c"

/* func_801F5580 */
MATCH static void Area_DrawSpinTriangle(const SpinEffect* spin) {
    Area_DrawSpinTriangleOn(spin, 2);
}

/* Shared code, placed here for link order. */
#include "shared/Area_InitSpin.inc.c"

#include "overlays/area/shared/Area_DrawSlotRecords.inc.c"

/* func_801F5940 */
MATCH void Area_DeisBurstDrawShards(void) {
    AREA_DRAW_SLOT_RECORDS(Area_DrawSpinTriangle);
}

/* func_801F59F4 */
MATCH void Area_AnswerSetFlag9(void) {
    MESSAGE_REQUEST_CLEAR();
    SYS_SetFlag(g_MastersMet, 9);
    if (MENU_SELECTION_IDLE()) {
        g_ScriptVars[1] = 0;
    } else {
        SYS_SetFlag(g_SceneFlags, 26);
        g_ScriptVars[1] = 1;
    }
}

/* Area_AnswerMasterSubStep3 */
/* func_801F5A68 */
MATCH void Area_AnswerMasterSubStep3(void) {
    WORLD_END_ANSWER_MESSAGE(3);
}

/* Area_AnswerMasterSubStep5 */
/* func_801F5A98 */
MATCH void Area_AnswerMasterSubStep5(void) {
    WORLD_END_ANSWER_MESSAGE(5);
}

/* func_801F5AC8 */
MATCH void Area_AnswerDeisComeBackSometime(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA098_COME_BACK_SOMETIME);
}

/* func_801F5B0C */
MATCH void Area_AnswerComeBackSometime(void) {
    WORLD_ARM_ANSWER_MESSAGE(MSG_AREA098_COME_BACK_SOMETIME);
}

/* func_801F5B50 */
MATCH void Area_StartEvent2D(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Scene_StartEvent(0x2D, 0);
    }
}

/* func_801F5BA0 */
MATCH void Area_DeisSpawnType37(void) {
    SELF(Actor)->param.actor_slot = Actor_FindFreeSpawned();
    if (SELF(Actor)->param.actor_slot == GAME_NONE) {
        return;
    }
    g_SpawnedActors[SELF(Actor)->param.actor_slot].header.flags = ACTOR_FLAG_IN_USE;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].type         = 0x37;
    COORD3_COPY(g_SpawnedActors[SELF(Actor)->param.actor_slot].pos, SELF(Actor)->pos);
    g_SpawnedActors[SELF(Actor)->param.actor_slot].script_section = 0x11D;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].area_slot      = 0;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].owner_slot     = 0;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].draw_layer     = 2;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].layer          = 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
}

/* func_801F5DD0 */
MATCH void Area_DeisInitCells(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        Area_CellSetCode(i + 4, 5, 0x50);
    }
}

/* func_801F5E1C */
MATCH void Area_ChangeAreaEvent(void) {
    s8* flag;

    flag = &g_SaveData.scene_event.step;
    if (*flag == 0 && g_GameRequest != GAME_REQUEST_MESSAGE) {
        g_SaveData.return_point.x       = g_Game.members[0].pos.x.fixed;
        g_SaveData.return_point.y       = g_Game.members[0].pos.y.fixed;
        g_SaveData.return_point.area_id = g_GameArea.area_id;
        Game_RequestAreaChange(AREA_ID_DEIS_ROOM, TO_COORD(56), TO_COORD(44), FACING_UP);
        Game_ClearScriptActive();
        g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
        *flag                       = 0;
    }
}

/* func_801F5EBC */
MATCH s32 Area_DeisStartMasterEvent(void) {
    AREA_START_SCRIPT_MASTER_EVENT(9);
}

/* D_801F5F58 */
RectU16 g_DeisRoomCaptureRects[AREA098_CAPTURE_RECT_COUNT] ALIGNED(4) = {
    {{16, 40, 32, 48}},
    {{31, 50, 64, 64}},
};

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

void (*g_DeisRoomMoteTypeHandlers[AREA098_MOTE_TYPE_COUNT])(void* slot)
    ALIGNED(4) = {(void (*)(void* slot))Area_DeisMoteFadeIn, (void (*)(void* slot))Area_DeisMoteHold,
                  (void (*)(void* slot))Area_DeisMoteFall};
/* D_801F5FC8 */
u8        g_DeisRoomExits[AREA098_EXIT_BYTES] ALIGNED(4)            = {0x04, 0x15, 0xFF, 0xFF, 0x00, 0x00,
                                                                       0x00, 0x3B, 0x00, 0x04, 0x05, 0x00};
static u8 s_DeisRoomExitList0[AREA098_EXIT_LIST0_BYTES] ALIGNED(4)  = {0xC3, 0x00, 0x80, 0x23, 0x00, 0x3B, 0x08,
                                                                       0x00, 0x05, 0x00, 0x61, 0x00, 0x80, 0x23,
                                                                       0x00, 0x3B, 0x00, 0x00, 0x05, 0x00};
static u8 s_DeisRoomExitCounts[AREA098_EXIT_COUNT_BYTES] ALIGNED(4) = {0x01, 0x00, 0x00, 0x00};
/* D_801F5FEC */
void*     g_DeisRoomExitLists[AREA098_EXIT_LIST_COUNT] ALIGNED(4)   = {(void*)s_DeisRoomExitList0};
/* D_801F5FF0 */
u8        g_DeisRoomTileRuns[AREA098_TILE_RUN_BYTES] ALIGNED(4)     = {0x04, 0x05, 0x01, 0x04, 0x00, 0x80, 0x02, 0x00};
static u8 s_DeisRoomSetupStream[AREA098_SETUP_STREAM_BYTES] ALIGNED(4) = {
    0xF0, 0x00, 0x0A, 0xF0, 0x08, 0x00, 0xF1, 0x02, 0x08, 0x05, 0x01, 0xE9, 0x00, 0x01, 0x01, 0x00,
    0x38, 0x00, 0x18, 0x04, 0x02, 0x00, 0x00, 0x00, 0x00, 0x01, 0xFE, 0xFE, 0xFE, 0xF9, 0x0A, 0xF0,
    0x02, 0x08, 0xF0, 0x02, 0x1A, 0x35, 0x01, 0xE9, 0x00, 0x03, 0x03, 0x00, 0x38, 0x00, 0x24, 0x06,
    0x00, 0x00, 0x00, 0xC0, 0x01, 0x00, 0x02, 0xFD, 0x35, 0x01, 0xE9, 0x00, 0x03, 0x03, 0x00, 0x38,
    0x00, 0x24, 0x06, 0x00, 0x00, 0x00, 0x80, 0x02, 0x00, 0x02, 0xFE, 0xFE, 0xFF, 0x00, 0x00, 0x00};
static u8 s_DeisRoomScript0[AREA098_SCRIPT0_BYTES] ALIGNED(4) = {0xFF, 0x00, 0x00, 0x00};
static u8 s_DeisRoomScript1[AREA098_SCRIPT1_BYTES] ALIGNED(4) = {
    0xA1, 0x02, 0xE3, 0x08, 0xF2, 0x05, 0x10, 0xE3, 0x09, 0xA2, 0xA1, 0x04, 0x3C, 0xE9, 0x00, 0x02, 0x00, 0x40, 0xF8,
    0x00, 0xFF, 0x00, 0x3A, 0x58, 0xA2, 0xA1, 0x06, 0x04, 0x00, 0x04, 0x40, 0x00, 0x40, 0x01, 0x0A, 0x00, 0x0E, 0x07,
    0x01, 0x00, 0xFD, 0xE4, 0x54, 0x0E, 0x08, 0x01, 0x00, 0xFD, 0xE4, 0x54, 0xE3, 0x0B, 0x01, 0x40, 0x02, 0x0A, 0x01,
    0x0E, 0x09, 0x01, 0x00, 0xFD, 0xE3, 0x0C, 0xA2, 0xA1, 0x08, 0x0A, 0x02, 0xE4, 0xA0, 0x0A, 0xA4, 0x00, 0x0E, 0x08,
    0x01, 0x00, 0xFD, 0xA1, 0x0C, 0xE4, 0xC8, 0x07, 0x82, 0x0E, 0x10, 0x01, 0x00, 0xFD, 0xE3, 0x0F, 0xE4, 0xA2, 0xA1,
    0x0E, 0xC8, 0x05, 0x02, 0x58, 0xE3, 0x11, 0x5F, 0xA2, 0xA1, 0x10, 0x0E, 0x0A, 0x01, 0x01, 0xE3, 0x12, 0xA1, 0x11,
    0xDE, 0x00, 0x9F, 0x0E, 0x0B, 0x01, 0x01, 0xA2, 0xA1, 0x15, 0xE4, 0xA1, 0x19, 0xC8, 0x07, 0x82, 0xE3, 0x15, 0x5F,
    0xA2, 0xA1, 0x1D, 0x0E, 0x0E, 0x01, 0x00, 0xFD, 0xE4, 0x54, 0x0E, 0x0F, 0x01, 0x00, 0xFD, 0xE4, 0x54, 0x02, 0xF2,
    0x01, 0xE3, 0x17, 0xA2, 0xC8, 0x05, 0x02, 0xA1, 0x23, 0x5F, 0x5F, 0x0E, 0x0C, 0x01, 0x00, 0xFD, 0xE3, 0x1B, 0x5F,
    0x0E, 0x0D, 0x01, 0x00, 0xFD, 0x5F, 0xA2, 0xE3, 0x1C, 0xFF, 0x00, 0x00, 0x00};
/* D_801F6104 */
void* g_DeisRoomScripts[AREA098_SCRIPT_COUNT] ALIGNED(4) = {(void*)s_DeisRoomScript0, (void*)s_DeisRoomScript1};
/* D_801F610C */
u8    g_DeisRoomScripts14Stream[AREA098_SCRIPTS14_STREAM_BYTES] ALIGNED(4) = {
    0x23, 0x07, 0x80, 0x80, 0x00, 0x01, 0x01, 0x00, 0x33, 0x07, 0x02, 0x80, 0x02, 0x03, 0x04, 0x00, 0x03, 0x07, 0x02,
    0x08, 0x05, 0x06, 0x07, 0x00, 0xA0, 0x00, 0x0E, 0x51, 0x00, 0x00, 0xFD, 0xA1, 0x01, 0x95, 0x00, 0x28, 0x9F, 0xA2,
    0xA1, 0x05, 0xC0, 0x00, 0x00, 0x00, 0x01, 0xC1, 0x01, 0x01, 0x01, 0x50, 0x02, 0xFB, 0x1D, 0xFA, 0x01, 0x02, 0x02,
    0x00, 0xEB, 0xA2, 0xFF, 0x00, 0x00, 0x00, 0xA1, 0x02, 0xC8, 0x01, 0x02, 0x8C, 0x91, 0x9F, 0xA2, 0xA1, 0x06, 0x8C,
    0x94, 0x9F, 0xA2, 0xFF, 0xA0, 0x00, 0x0D, 0x38, 0x00, 0x28, 0x00, 0xEB, 0xA1, 0x01, 0xEB, 0x94, 0x05, 0x23, 0x9F,
    0x0E, 0x2D, 0x00, 0x00, 0x58, 0x0E, 0x01, 0x00, 0x00, 0x58, 0x0E, 0x25, 0x00, 0x00, 0x58, 0x0E, 0x01, 0x00, 0x00,
    0x58, 0x02, 0xEC, 0x01, 0xE4, 0xC8, 0x05, 0x02, 0x0E, 0x31, 0x00, 0x00, 0x58, 0x0E, 0x05, 0x00, 0x00, 0x58, 0x0E,
    0x29, 0x00, 0x00, 0x58, 0x0E, 0x05, 0x00, 0x00, 0x58, 0x02, 0xEC, 0x01, 0xE4, 0xA2, 0x91, 0x00, 0x23, 0x9F, 0xC8,
    0x01, 0x02, 0xA1, 0x03, 0x94, 0x05, 0x23, 0x9F, 0xA2, 0xA1, 0x05, 0xE3, 0x0A, 0x0E, 0x2D, 0x00, 0x00, 0x52, 0x0E,
    0x01, 0x00, 0x00, 0x52, 0x0E, 0x25, 0x00, 0x00, 0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0x02, 0xEC, 0x01, 0xE4, 0xA2,
    0x04, 0x00, 0x04, 0x40, 0x01, 0x40, 0x00, 0x0A, 0x00, 0xA1, 0x07, 0x94, 0x05, 0x23, 0x9F, 0xA2, 0x0A, 0x01, 0xA1,
    0x0A, 0x91, 0x00, 0x23, 0x9F, 0xC8, 0x00, 0x02, 0xA1, 0x0C, 0x91, 0x00, 0x23, 0xC8, 0x01, 0x82, 0xA1, 0x0F, 0x0E,
    0x1D, 0x00, 0x00, 0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0xE4, 0x1A, 0x5F, 0x5F, 0xA2, 0x52, 0x0E, 0x15, 0x00, 0x00,
    0x52, 0x94, 0x05, 0x23, 0x9F, 0xA1, 0x12, 0x91, 0x00, 0x23, 0x0E, 0x50, 0x00, 0x00, 0x9F, 0xA2, 0xA1, 0x14, 0x92,
    0x00, 0x23, 0x9F, 0xA2, 0xDE, 0x00, 0x9F, 0x91, 0x00, 0x23, 0xE4, 0x9F, 0xA2, 0x54, 0x94, 0x00, 0x23, 0x0E, 0x2D,
    0x00, 0x00, 0x58, 0x0E, 0x01, 0x00, 0x00, 0x58, 0x0E, 0x25, 0x00, 0x00, 0x58, 0x0E, 0x01, 0x00, 0x00, 0x58, 0x02,
    0xEC, 0x01, 0xE4, 0xC8, 0x03, 0x82, 0x0E, 0x2F, 0x00, 0x00, 0x58, 0x0E, 0x03, 0x00, 0x00, 0x58, 0x0E, 0x27, 0x00,
    0x00, 0x58, 0x0E, 0x03, 0x00, 0x00, 0x58, 0x02, 0xEC, 0x01, 0xE4, 0xA2, 0x5F, 0x0E, 0x17, 0x00, 0x00, 0x5F, 0x5F,
    0xE4, 0xC8, 0x07, 0x82, 0xE3, 0x14, 0xA2, 0xA1, 0x1C, 0xC8, 0x01, 0x82, 0xA2, 0xA1, 0x1E, 0x0E, 0x2D, 0x00, 0x00,
    0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0x0E, 0x25, 0x00, 0x00, 0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0x02, 0xEC, 0x01,
    0xE4, 0xA1, 0x1F, 0x0E, 0x1D, 0x00, 0x00, 0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0xA2, 0x5F, 0xEB, 0xFF, 0x00, 0x00,
    0x00, 0x0D, 0x33, 0x80, 0x24, 0x80, 0xEB, 0x28, 0xA1, 0x0B, 0xEB, 0x94, 0x05, 0x28, 0x0E, 0x2F, 0x00, 0x00, 0x52,
    0x0E, 0x03, 0x00, 0x00, 0x52, 0x0E, 0x27, 0x00, 0x00, 0x52, 0x0E, 0x03, 0x00, 0x00, 0x52, 0x02, 0xEC, 0x01, 0xE4,
    0xE3, 0x0D, 0x91, 0x00, 0x28, 0x9F, 0xE3, 0x0E, 0xA2, 0xA1, 0x0D, 0x92, 0x00, 0x28, 0x9F, 0xE3, 0x10, 0x93, 0x00,
    0x28, 0x9F, 0xA2, 0xA1, 0x13, 0x94, 0x05, 0x28, 0x9F, 0xA1, 0x17, 0x5F, 0x5F, 0x94, 0x05, 0x1E, 0x0E, 0x35, 0x00,
    0x00, 0xA1, 0x18, 0x91, 0x00, 0x1E, 0x9F, 0xE4, 0x52, 0xC8, 0x07, 0x82, 0xA2, 0xA1, 0x1A, 0xC8, 0x03, 0x82, 0xE3,
    0x16, 0x91, 0x00, 0x28, 0x9F, 0xA2, 0x5F, 0x5F, 0xB4, 0x7B, 0xA2, 0xA1, 0x1E, 0x34, 0xC8, 0x01, 0x02, 0xE3, 0x18,
    0xA2, 0xA1, 0x21, 0xE3, 0x19, 0x0E, 0x1D, 0x00, 0x00, 0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0xE3, 0x1A, 0xA2, 0x5F,
    0xEB, 0xFF, 0x00, 0x00, 0x0D, 0x00, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0xA0, 0x00, 0x0D, 0x06, 0x80, 0x07, 0x00,
    0x18, 0xC6, 0x78, 0x78, 0x78, 0xDA, 0xA2, 0xA1, 0x02, 0xC6, 0xFE, 0xFE, 0xFE, 0x02, 0xFC, 0x3B, 0x0E, 0x2D, 0x00,
    0x00, 0x58, 0x0E, 0x01, 0x00, 0x00, 0x58, 0x0E, 0x25, 0x00, 0x00, 0x58, 0x0E, 0x01, 0x00, 0x00, 0x58, 0x02, 0xEC,
    0x01, 0xE4, 0xA1, 0x03, 0xC8, 0x05, 0x02, 0xE3, 0x1E, 0xA2, 0xA1, 0x07, 0x0E, 0x29, 0x00, 0x00, 0xE3, 0x20, 0x0E,
    0x21, 0x00, 0x00, 0x52, 0x0E, 0x05, 0x00, 0x00, 0x52, 0xA2, 0xA1, 0x00, 0xD8, 0x00, 0x00, 0x00, 0x0D, 0x04, 0x80,
    0x06, 0x80, 0x18, 0xC6, 0x78, 0x78, 0x78, 0xA1, 0x01, 0xA1, 0x02, 0xC6, 0xFE, 0xFE, 0xFE, 0x02, 0xFC, 0x3B, 0x0E,
    0x2D, 0x00, 0x00, 0x58, 0x0E, 0x01, 0x00, 0x00, 0x58, 0x0E, 0x25, 0x00, 0x00, 0x58, 0x0E, 0x01, 0x00, 0x00, 0x58,
    0x02, 0xEC, 0x01, 0xE4, 0xC8, 0x05, 0x82, 0xA2, 0xA1, 0x04, 0x0E, 0x31, 0x00, 0x00, 0x52, 0x0E, 0x05, 0x00, 0x00,
    0x52, 0x0E, 0x29, 0x00, 0x00, 0x52, 0x0E, 0x05, 0x00, 0x00, 0x52, 0x02, 0xEC, 0x01, 0xE4, 0xE3, 0x1F, 0xA2, 0xA1,
    0x06, 0xC8, 0x03, 0x02, 0xA2, 0xA1, 0x00, 0xEF, 0x00, 0x0D, 0x05, 0x80, 0x09, 0x00, 0x18, 0xA1, 0x01, 0x91, 0x00,
    0x28, 0xE3, 0x1D, 0xA2, 0xA1, 0x05, 0x94, 0x05, 0x23, 0x9F, 0xA2, 0xA1, 0x00, 0xEF};
/* D_801F63EC */
u8* g_DeisRoomScripts14[AREA098_SCRIPTS14_COUNT] = {
    (u8*)g_DeisRoomScripts14Stream,         (u8*)g_DeisRoomScripts14Stream + 0x8,
    (u8*)g_DeisRoomScripts14Stream + 0x10,  (u8*)g_DeisRoomScripts14Stream + 0x18,
    (u8*)g_DeisRoomScripts14Stream + 0x40,  (u8*)g_DeisRoomScripts14Stream + 0x50,
    (u8*)g_DeisRoomScripts14Stream + 0x190, (u8*)g_DeisRoomScripts14Stream + 0x218,
    (u8*)g_DeisRoomScripts14Stream + 0x220, (u8*)g_DeisRoomScripts14Stream + 0x270,
    (u8*)g_DeisRoomScripts14Stream + 0x2C8};
/* D_801F6418 */
u8  g_DeisRoomCameraScript0[AREA098_CAMERA_SCRIPT0_BYTES] ALIGNED(4) = {0xA1, 0x24, 0xF4, 0x0C, 0x80, 0x80, 0xA2, 0xEF};
/* D_801F6420 */
u8* g_DeisRoomCameraScripts[AREA098_CAMERA_SCRIPT_COUNT]             = {(u8*)g_DeisRoomCameraScript0};
/* D_801F6424 */
u8  g_DeisRoomSetupChain[AREA098_SETUP_CHAIN_BYTES] ALIGNED(4)       = {
    0xF1, 0x0B, 0x07, 0xF1, 0x0B, 0x00, 0xD0, 0x00, 0x00, 0x02, 0xFD, 0xD0, 0x00, 0x00, 0x01, 0xFE, 0xFD, 0xF9, 0x0A,
    0xF1, 0x02, 0x06, 0xD0, 0x00, 0x00, 0x01, 0xFD, 0xF1, 0x02, 0x08, 0xD0, 0x00, 0xFF, 0xFF, 0xD0, 0x08, 0x80, 0x02,
    0xFD, 0xF0, 0x00, 0x0A, 0xD0, 0x00, 0x00, 0x22, 0xFD, 0xD0, 0x00, 0x00, 0x21, 0xFE, 0xFE, 0xFE, 0xFE, 0xFF, 0xD0,
    0x00, 0xFF, 0xFF, 0xD0, 0x08, 0x80, 0x2C, 0xFF, 0x00, 0x00, 0x00, 0xF4, 0x00, 0xF6, 0x0A, 0xF6, 0x0B, 0xF6, 0x0C,
    0xD0, 0x00, 0x00, 0x2E, 0xF8, 0xF6, 0x0D, 0xD0, 0x00, 0x00, 0x2D, 0xF8, 0xF6, 0x0E, 0xF1, 0x02, 0x0C, 0xD0, 0x00,
    0x00, 0x2C, 0xFD, 0xF1, 0x0C, 0x90, 0xD0, 0x00, 0x00, 0x2B, 0xFD, 0xD0, 0x00, 0x00, 0x2A, 0xFE, 0xFE, 0xF8, 0xF6,
    0x0F, 0xD0, 0x00, 0x00, 0x2A, 0xF8, 0xF7, 0xD0, 0x00, 0xFF, 0xFF, 0xF8, 0xF5, 0xFF};
/* D_801F64A4 */
u8* g_DeisRoomSetupLists[AREA098_SETUP_LIST_COUNT] = {(u8*)g_DeisRoomSetupChain, (u8*)g_DeisRoomSetupChain + 0x38,
                                                      (u8*)g_DeisRoomSetupChain + 0x44};
/* D_801F64B0 */
PORT(const)
Callback g_DeisRoomAreaScripts[AREA098_AREA_SCRIPT_COUNT] ALIGNED(4) = {(Callback)Area_DeisSpawnType37,
                                                                        (Callback)Area_AnswerSetFlag9,
                                                                        (Callback)Area_AnswerMasterSubStep3,
                                                                        (Callback)Area_AnswerMasterSubStep5,
                                                                        (Callback)Area_AnswerDeisComeBackSometime,
                                                                        (Callback)Area_AnswerComeBackSometime,
                                                                        (Callback)Area_StartEvent2D};
/* D_801F64CC */
AreaLoad g_AreaLoad                                                  = {
    s_DeisRoomSetupStream,
    g_DeisRoomSetupLists,
    g_DeisRoomAreaScripts,
    NULL,
    g_DeisRoomScripts,
    g_DeisRoomScripts14,
    &g_DeisRoomScripts14[3],
    g_DeisRoomCameraScripts,
    g_DeisRoomExits,
    (u8*)g_DeisRoomExitLists,
    s_DeisRoomExitCounts,
    g_DeisRoomTileRuns,
    0,
    0,
    0,
    0,
    &g_DeisRoomAreaScripts[1],
    NULL,
    g_DeisRoomAreaScripts,
    Area_DeisInitCells,
};
/* D_801F6510 */
u8 g_DeisRoomMoteHoldLatched     ALIGNED(4)            = 0x00;
/* D_801F6514 */
u8 g_DeisRoomMoteFallLatched     ALIGNED(4)            = 0x00;
static u32                       s_DeisRoomDissolvePad = 0;
/* D_801F651C */
u16 g_DeisRoomDissolvePixelCount ALIGNED(4)            = 0;
/* D_801F6520 */
u8 g_DeisRoomDissolvePartySlot   ALIGNED(4)            = 0;
