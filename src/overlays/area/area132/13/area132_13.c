/* area132: one source file; the bytes show no boundary inside this image. */
#include "hooks/viewport.h"
#include "area132_13.h"

#define AREA132_SIZE_COUNT    2
#define AREA132_SCRATCH_BYTES 32

/* func_801F37A4 */
static void Area_InitEffectSlot(u8* effect);
/* func_801F38B0 */
static u8   Area_UpdateEffectSlots(void);
static void Area_ZubloRingDrawColumn(void);

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunMode.inc.c"

static void Area_ClearEffectRows(void);

/* func_801F2C48 */
MATCH static void Area_EffectStart(void) {
    AREA_TARGET_START();
}

/* func_801F2C6C */
MATCH void Area_SpawnPeriodicEffect(void) {
    u8 actor_slot;

    actor_slot                  = Actor_FindFreeSpawned();
    g_ScratchPad.cells.bytes[0] = actor_slot;
    if (actor_slot == GAME_NONE) {
        return;
    }
    g_SpawnedActors[actor_slot].header.flags                    = ACTOR_FLAG_IN_USE;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].type           = 0x13;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.x = -902;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.y = g_AreaCameraAngle.vy;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].camera_angle.z = 226;
    g_SpawnedActors[g_ScratchPad.cells.bytes[0]].layer          = 0x1E;
}

/* func_801F2DA8 */
MATCH void Area_DoNothing(void) {
}

/* func_801F2DB0 */
MATCH static void Area_RunEffectMode(void) {
    SYS_DISPATCH_BYTE(g_AreaJunkBoatEffectModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2DF4 */
MATCH void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2E38 */
MATCH static void Area_EffectStreamStart(void) {
    Area_ClearEffectRows();
    SELF(Actor)->timer = 64;
    SELF(Actor)->header.step += 1;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 12));
}

/* func_801F2E88 */
MATCH void Area_EffectStreamStep(void) {
    u8* result;
    u8  count;

    if (!(SELF(Actor)->timer & 0x3)) {
        result = Area_FindFreeEffectRow();
        if (result != 0) {
            Area_InitEffectSlot(result);
        }
    }
    Area_UpdateEffectSlots();
    ACTOR_COUNT_DOWN(SELF(Actor), count, timer);
    if (count == 0) {
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F2F20 */
MATCH void Area_EffectStreamDrain(void) {
    if (!(Area_UpdateEffectSlots() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801F2F54 */
MATCH static void Area_RunEffectBurst(void) {
    SYS_DISPATCH_BYTE(g_AreaJunkBoatEffectBurstStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2F98 */
MATCH static void Area_EffectBurstStart(void) {
    u8             i;
    AreaSpawnSlot* effect;

    i = 0;
    if (SELF(Actor)->param.value != 0) {
        Area_ClearEffectRows();
    }
    do {
        effect = (AreaSpawnSlot*)Area_FindFreeEffectRow();
        if (effect != NULL) {
            Area_InitEffectSlot((u8*)effect);
            effect->radius    = 0x80;
            effect->rim_shade = i;
        }
        i++;
    } while (i < 0x10);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
    SELF(Actor)->header.step++;
}

/* func_801F3048 */
MATCH static void Area_EffectBurstDrain(void) {
    if (!(Area_UpdateEffectSlots() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* func_801F307C */
MATCH static void Area_RunZubloRing(void) {
    SYS_DISPATCH_BYTE(g_AreaJunkBoatRingModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F30C0 */
MATCH void Area_ZubloRingStart(void) {
    Actor* work = SELF(Actor);
    Actor* work2;
    s32    x = work->pos.x.fixed;
    s32    y = work->pos.y.fixed;
    s32    z = work->pos.z.fixed;

    work->timer = 64;
    work2       = SELF(Actor);
    /* FAKE: indexed stores across gravity and active_flags preserve the coordinate load order. */
    Area_InitZubloRingWork(work, 0x1000000);
    work->vel.x   = x;
    work->vel.y   = y;
    work->vel.z   = z;
    work->args[1] = z;
    work2->header.mode++;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 7));
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ZubloRingGrow.inc.c"

#include "overlays/area/shared/Area_ZubloRingFade.inc.c"

/* func_801F31EC */
MATCH void Area_ZubloRingFade(void) {
    AREA_ZUBLO_RING_FADE(Area_ZubloRingDrawColumn);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawRingColumn.inc.c"

/* func_801F3268 */
MATCH static void Area_ZubloRingDrawColumn(void) {
    AREA_DRAW_RING_COLUMN(128);
}

/* Draws the spawn slot's glow as a textured quad; its corner shades come from the slot's colour and shade flags. */
/* func_801F3560 */
MATCH void Area_DrawEffectSlot(AreaSpawnSlot* slot) {
    DVECTOR   screen;
    u16       size[AREA132_SIZE_COUNT];
    s32*      object;
    POLY_FT4* prim;
    u8        flags;
    u8        red;
    u8        green;
    u8        blue;

    GFX_SET_DRAW_MODE(GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
    {
        Coord cell_x = {slot->pos.x.fixed};
        Coord cell_y = {slot->pos.y.fixed};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 3, sizeof(DR_MODE));
    }

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);

    object = &slot->pos.x.fixed;
    Camera_ProjectPoint(object, &screen);
    size[0] = slot->radius;
    size[1] = slot->radius;
    Game_ProjectWorldPoint(object, size, size);

    setXYWH(prim, screen.vx - ((s16)size[0] >> 1), screen.vy - ((s16)size[1] >> 1), size[0], size[1]);
    setUV4(prim, 224, 48, 255, 48, 224, 79, 255, 79);
    prim->clut  = GetClut(160, STAGE_PALETTE_Y + 3);
    prim->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 704, 256);
    flags       = slot->core_shade;
    red         = 0;
    if ((flags & 4) != 0) {
        red = slot->shade;
    }
    green = 0;
    if ((flags & 2) != 0) {
        green = slot->shade;
    }
    blue = 0;
    if ((flags & 1) != 0) {
        blue = slot->shade;
    }
    setRGB0(prim, red, green, blue);
    {
        Coord cell_x = {slot->pos.x.fixed};
        Coord cell_y = {slot->pos.y.fixed};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 3, sizeof(POLY_FT4));
    }
}

/* func_801F37A4 */
MATCH static void Area_InitEffectSlot(u8* effect) {
    Actor*         work = SELF(Actor);
    AreaSpawnSlot* slot = (AreaSpawnSlot*)effect;

    slot->pos.x.fixed = work->pos.x.fixed;
    slot->pos.y.fixed = work->pos.y.fixed;
    slot->pos.z.fixed = work->pos.z.fixed;
    slot->active      = 1;
    slot->radius      = 128;
    slot->shade       = 64;
    slot->core_shade  = 7;
    slot->unk_01      = 0;
    slot->life        = 32;
}

/* func_801F3800 */
MATCH u8* Area_FindFreeEffectRow(void) {
    u8 i;

    g_AreaJunkBoatEffectSlotCursor = AREA_WORK_AS(u8);
    i                              = 0u;
    do {
        if (g_AreaJunkBoatEffectSlotCursor[0] != 0u) {
            g_AreaJunkBoatEffectSlotCursor += 0x18;
            i += 1u;
        } else {
            return g_AreaJunkBoatEffectSlotCursor;
        }
    } while (i < 32u);
    return 0;
}

/* func_801F385C */
MATCH static void Area_ClearEffectRows(void) {
    u8 i;

    g_AreaJunkBoatEffectSlotCursor = AREA_WORK_AS(u8);
    i                              = 0u;
    do {
        g_AreaJunkBoatEffectSlotCursor[0] = 0u;
        g_AreaJunkBoatEffectSlotCursor += 0x18;
        i += 1u;
    } while (i < 32u);
}

/* func_801F38B0 */
MATCH static u8 Area_UpdateEffectSlots(void) {
    u8 scratch[AREA132_SCRATCH_BYTES];
    u8 result;
    u8 index;

    Camera_SetMatrix(scratch);
    result                         = 0;
    g_AreaJunkBoatEffectSlotCursor = AREA_WORK_AS(u8);
    index                          = 0;
    do {
        if (g_AreaJunkBoatEffectSlotCursor[0] != 0u) {
            if (SELF(Actor)->header.mode == 0) {
                ((AreaSpawnSlot*)g_AreaJunkBoatEffectSlotCursor)->pos.x.fixed += 8192;
                ((AreaSpawnSlot*)g_AreaJunkBoatEffectSlotCursor)->radius += 8;
                g_AreaJunkBoatEffectSlotCursor[3] -= 2;
            } else {
                ((AreaSpawnSlot*)g_AreaJunkBoatEffectSlotCursor)->pos.x.fixed += 8192;
                ((AreaSpawnSlot*)g_AreaJunkBoatEffectSlotCursor)->pos.x.fixed +=
                    rcos(g_AreaJunkBoatEffectSlotCursor[0x17] << 8);
                ((AreaSpawnSlot*)g_AreaJunkBoatEffectSlotCursor)->pos.z.fixed +=
                    rsin(g_AreaJunkBoatEffectSlotCursor[0x17] << 8) << 8;
                g_AreaJunkBoatEffectSlotCursor[3] -= 2;
            }
            if (--g_AreaJunkBoatEffectSlotCursor[2] == 0) {
                g_AreaJunkBoatEffectSlotCursor[0] = 0;
            }
            Area_DrawEffectSlot((AreaSpawnSlot*)g_AreaJunkBoatEffectSlotCursor);
            result = 1;
        }
        index += 1;
        g_AreaJunkBoatEffectSlotCursor += 0x18;
    } while (index < 32u);
    return result;
}

/* func_801F3A24 */
MATCH void Area_PickAnimByDirection(void) {
    Script_Select((SELF(Actor)->direction & 0x4) ? 0x40 : 0x41);
}

/* func_801F3A64 */
MATCH void Area_SpawnType73(void) {
    SpawnedActor* actor;
    s32           slot;

    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        actor               = &g_SpawnedActors[slot];
        actor->header.flags = ACTOR_FLAG_IN_USE;
        actor->type         = 0x73;
        actor->pos.x.fixed  = TO_COORD(42);
        actor->header.mode  = 0;
        actor->pos.y.fixed  = TO_COORD(29);
        actor->pos.z.fixed  = Area_HeightSample(actor->pos.x.fixed, TO_COORD(29)) << 0x10;
    }
}

/* func_801F3AEC */
MATCH void Area_SpawnType73Pair(void) {
    SpawnedActor* actor;
    s32           slot;

    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        actor               = &g_SpawnedActors[slot];
        actor->header.flags = ACTOR_FLAG_IN_USE;
        actor->pos.x.fixed  = TO_COORD(46);
        actor->type         = 0x73;
        actor->header.mode  = 1;
        actor->link         = 1;
        actor->pos.y.fixed  = TO_COORD(28);
        actor->pos.z.fixed  = TO_COORD(Area_HeightSample(actor->pos.x.fixed, actor->pos.y.fixed)) + TO_COORD(512);
        actor->pos.x.fixed -= COORD_HALF;
    }

    slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (slot != GAME_NONE) {
        actor               = &g_SpawnedActors[slot];
        actor->header.flags = ACTOR_FLAG_IN_USE;
        actor->pos.x.fixed  = TO_COORD(47);
        actor->type         = 0x73;
        actor->header.mode  = 1;
        actor->link         = 0;
        actor->pos.y.fixed  = TO_COORD(28);
        actor->pos.z.fixed  = TO_COORD(Area_HeightSample(actor->pos.x.fixed, actor->pos.y.fixed)) + TO_COORD(512);
        actor->pos.x.fixed -= COORD_HALF;
    }
}

/* func_801F3C1C */
MATCH void Area_SpawnType74(void) {
    s32           actor_slot;
    SpawnedActor* slot;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot == GAME_NONE) {
        return;
    }
    slot               = &g_SpawnedActors[actor_slot];
    slot->header.flags = ACTOR_FLAG_IN_USE;
    slot->type         = 0x74;
    slot->pos.x.fixed  = TO_COORD(43);
    slot->pos.y.fixed  = TO_COORD(40);
    slot->pos.z.fixed  = TO_COORD(Area_HeightSample(slot->pos.x.fixed, TO_COORD(40)));
}

/* func_801F3CA0 */
MATCH void Area_JunkBoatDisableSceneMode(void) {
    g_AreaSceneMode = 0;
}

/* Draws the area's full-screen blue-green tint quad while the scene draws cell layers. */
/* Area_ColonyDrawGradient */
/* func_801F3CB0 */
MATCH static void Area_ColonyDrawGradient(void) {
    POLY_G4* prim;
    s32      tpage;

    if (g_AreaSceneMode == 0) {
        Actor_Clear();
    }
    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }
    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_BACKDROP, tpage);
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    SetSemiTrans(prim, 0);
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT(), 0, HOOK_VIEWPORT_LEFT(), 200, HOOK_VIEWPORT_RIGHT(),
           200);
    setRGB0(prim, prim->r1 = 0, prim->g1 = 200, prim->b1 = 255);
    setRGB2(prim, prim->r3 = 0, prim->g3 = 0, prim->b3 = 32);
    GFX_AddPrim(GFX_LAYER_BACKDROP, sizeof(POLY_G4));
}

/* D_801F3DD8 */
PORT(const)
Callback g_AreaModeHandlers[AREA132_MODE_HANDLERS_COUNT] = {Area_EffectStart, Area_SpawnPeriodicEffect, Area_DoNothing};
/* D_801F3DE4 */
PORT(const)
Callback g_AreaJunkBoatEffectModeHandlers[AREA132_JUNK_BOAT_EFFECT_MODE_HANDLERS_COUNT] = {Area_RunStep,
                                                                                           Area_RunEffectBurst};
/* D_801F3DEC */
PORT(const)
Callback g_AreaStepHandlers[AREA132_STEP_HANDLER_COUNT] = {Area_EffectStreamStart, Area_EffectStreamStep,
                                                           Area_EffectStreamDrain};
/* D_801F3DF8 */
PORT(const)
Callback g_AreaJunkBoatEffectBurstStepHandlers[AREA132_JUNK_BOAT_EFFECT_BURST_STEP_HANDLERS_COUNT] = {
    Area_EffectBurstStart, Area_EffectBurstDrain};
