/* area119: one source file; the bytes show no boundary inside this image. */
#include "area119_13.h"

#define AREA119_EXITS_BYTES           96
#define AREA119_UNK_2_C_BYTES         16
#define AREA119_SETUP_STREAM_BYTES    460
#define AREA119_SCRIPT_0_BYTES        4
#define AREA119_SCRIPT_1_BYTES        84
#define AREA119_SCRIPT_2_BYTES        28
#define AREA119_SCRIPT_3_BYTES        28
#define AREA119_SCRIPT_4_BYTES        28
#define AREA119_SCRIPT_5_BYTES        28
#define AREA119_SCRIPT_6_BYTES        28
#define AREA119_SCRIPT_7_BYTES        28
#define AREA119_SCRIPT_8_BYTES        28
#define AREA119_SCRIPT_9_BYTES        28
#define AREA119_SCRIPT_10_BYTES       28
#define AREA119_SCRIPT_11_BYTES       28
#define AREA119_SCRIPT_12_BYTES       28
#define AREA119_SCRIPT_13_BYTES       28
#define AREA119_SCRIPT_14_BYTES       28
#define AREA119_SCRIPT_15_BYTES       28
#define AREA119_SCRIPT_16_BYTES       28
#define AREA119_SCRIPT_17_BYTES       28
#define AREA119_SCRIPT_18_BYTES       460
#define AREA119_SCRIPT_19_BYTES       184
#define AREA119_SCRIPTS_COUNT         20
#define AREA119_SCRIPT_14_0_BYTES     4
#define AREA119_SCRIPT_14_1_BYTES     4
#define AREA119_SCRIPT_14_2_BYTES     4
#define AREA119_SCRIPT_14_3_BYTES     4
#define AREA119_SCRIPT_14_4_BYTES     4
#define AREA119_SCRIPT_14_5_BYTES     4
#define AREA119_SCRIPT_14_6_BYTES     8
#define AREA119_SCRIPT_14_7_BYTES     8
#define AREA119_SCRIPT_14_8_BYTES     4
#define AREA119_SCRIPT_14_9_BYTES     4
#define AREA119_SCRIPT_14_10_BYTES    16
#define AREA119_SCRIPT_14_11_BYTES    4
#define AREA119_SCRIPT_14_12_BYTES    4
#define AREA119_SCRIPT_14_13_BYTES    4
#define AREA119_SCRIPT_14_14_BYTES    4
#define AREA119_SCRIPT_14_15_BYTES    4
#define AREA119_SCRIPT_14_16_BYTES    8
#define AREA119_SCRIPT_14_17_BYTES    16
#define AREA119_SCRIPT_14_18_BYTES    4
#define AREA119_SCRIPT_14_19_BYTES    20
#define AREA119_SCRIPT_14_20_BYTES    20
#define AREA119_SCRIPT_14_21_BYTES    24
#define AREA119_SCRIPT_14_22_BYTES    12
#define AREA119_SCRIPT_14_23_BYTES    4
#define AREA119_SCRIPT_14_24_BYTES    4
#define AREA119_SCRIPT_14_25_BYTES    12
#define AREA119_SCRIPT_14_26_BYTES    4
#define AREA119_SCRIPT_14_27_BYTES    4
#define AREA119_SCRIPT_14_28_BYTES    308
#define AREA119_SCRIPT_14_29_BYTES    100
#define AREA119_SCRIPT_14_30_BYTES    84
#define AREA119_SCRIPT_14_31_BYTES    136
#define AREA119_SCRIPT_14_32_BYTES    92
#define AREA119_SCRIPT_14_33_BYTES    96
#define AREA119_SCRIPT_14_34_BYTES    24
#define AREA119_SCRIPT_14_35_BYTES    4
#define AREA119_SCRIPT_14_36_BYTES    4
#define AREA119_SCRIPT_14_37_BYTES    4
#define AREA119_SCRIPT_14_38_BYTES    4
#define AREA119_SCRIPT_14_39_BYTES    4
#define AREA119_SCRIPTS_14_COUNT      40
#define AREA119_CAMERA_SCRIPT_0_BYTES 8
#define AREA119_CAMERA_SCRIPT_1_BYTES 20
#define AREA119_CAMERA_SCRIPTS_COUNT  2
#define AREA119_SETUP_CHAIN_0_BYTES   20
#define AREA119_SETUP_CHAIN_1_BYTES   64
#define AREA119_SETUP_CHAIN_2_BYTES   12
#define AREA119_SETUP_LISTS_COUNT     3
#define AREA119_STEPS_COUNT           13

static void Area_HugeSlugDrawRays(s32 level);

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(119);

static void Area_HugeSlugDrawSlide(void);
static void Area_HugeSlugDrawColumn(s32 steps);

/* func_801F2C04 */
MATCH static void Area_HugeSlugShakeUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaHugeSlugShakeModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH static void Area_PickRandomMode(void) {
    SELF(Actor)->timer       = 0;
    SELF(Actor)->header.mode = g_AreaHugeSlugRandomModes[RANDOM_MASK(7)];
}

/* func_801F2C88 */
MATCH static void Area_HugeSlugShakeNudgeY(void) {
    Actor* actor;
    Actor* work;
    s32    i;

    i    = 0;
    work = SELF(Actor);
    SELF_SET(&g_ActorSlot1);
    actor = &g_ActorSlot1;
    do {
        actor->pos.y.fixed += 0x400;
        i++;
    } while ((u8)i < 4);
    work->header.mode = 2;
    g_Self            = (struct Self*)work;
    work->timer       = 4;
}

/* func_801F2CE0 */
MATCH static void Area_HugeSlugShakeHoldY(void) {
    Actor* work;
    u8     timer;

    work        = SELF(Actor);
    timer       = work->timer;
    work->timer = timer + 0xFF;
    if (timer == 0) {
        SELF(Actor)->header.mode = 3;
    }
}

/* func_801F2D18 */
MATCH static void Area_HugeSlugShakeBackY(void) {
    Actor* actor;
    Actor* work;
    s32    i;

    i    = 0;
    work = SELF(Actor);
    SELF_SET(&g_ActorSlot1);
    actor = &g_ActorSlot1;
    do {
        actor->pos.y.fixed -= 0x400;
        i++;
    } while ((u8)i < 4);
    work->header.mode = 7;
    g_Self            = (struct Self*)work;
    work->timer       = 0;
}

/* func_801F2D6C */
MATCH static void Area_HugeSlugShakeNudgeX(void) {
    Actor* actor;
    Actor* work;
    s32    i;

    i    = 0;
    work = SELF(Actor);
    SELF_SET(&g_ActorSlot1);
    actor = &g_ActorSlot1;
    do {
        actor->pos.x.fixed += 0x400;
        i++;
    } while ((u8)i < 4);
    work->header.mode = 5;
    g_Self            = (struct Self*)work;
    work->timer       = 4;
}

/* func_801F2DC4 */
MATCH static void Area_HugeSlugShakeHoldX(void) {
    Actor* work;
    u8     timer;

    work        = SELF(Actor);
    timer       = work->timer;
    work->timer = timer + 0xFF;
    if (timer == 0) {
        SELF(Actor)->header.mode = 6;
    }
}

/* func_801F2DFC */
MATCH static void Area_HugeSlugShakeBackX(void) {
    Actor* actor;
    Actor* work;
    s32    i;

    i    = 0;
    work = SELF(Actor);
    SELF_SET(&g_ActorSlot1);
    actor = &g_ActorSlot1;
    do {
        actor->pos.x.fixed -= 0x400;
        i++;
    } while ((u8)i < 4);
    work->header.mode = 7;
    g_Self            = (struct Self*)work;
    work->timer       = 0;
}

/* func_801F2E50 */
MATCH static void Area_HugeSlugShakeRepeat(void) {
    if (g_ScriptVars[0] == 0x28) {
        Actor_Clear();
    } else {
        SELF(Actor)->header.mode = 0;
    }
}

/* func_801F2E98 */
MATCH static void Area_HugeSlugSlideUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaHugeSlugSlideStepHandlers, SELF(Actor)->header.step);
}

/* Clears the work halfword, routes the state by the overlay flag and the camera,
 * then draws. */
/* func_801F2EDC */
MATCH static void Area_HugeSlugSlideStart(void) {
    /* The map bundle's fixed address; its width is the cell row stride. */
    u8* bundle;
    s32 dx;
    s16 screen_y_offset;

    SELF(Actor)->screen_y = 0;
    if (SYS_TestFlag(g_Scenario9Flags, 0x0F) == 0) {
        bundle                                 = (u8*)AREA_MAP_BUNDLE;
        g_AreaCellCodes[bundle[0] * 62 + 0x41] = 0x52;
        g_AreaCellCodes[bundle[0] * 63 + 0x41] = 0x52;
        SELF(Actor)->header.step               = 5;
    } else {
        SELF(Actor)->header.step += 1;
        dx = g_Game.members[0].pos.x.fixed - 0x428000;
        if (ABS(dx) <= 0x8000 && (Area_DistanceTo(g_Game.members[0].pos.y.fixed, -0x3E0000) <= 0x10000 ||
                                  Area_DistanceTo(g_Game.members[0].pos.y.fixed, -0x3F0000) <= 0x10000)) {
            screen_y_offset          = -0x100;
            SELF(Actor)->screen_y    = screen_y_offset;
            SELF(Actor)->header.step = 3;
        }
    }
    Area_HugeSlugDrawSlide();
}

/* func_801F301C */
MATCH static void Area_HugeSlugSlideWait(void) {
    if (g_AreaSceneMode != 0) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        }
        SELF(Actor)->header.step = 2;
    }

    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD_HALF(0x42)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x3E)) <= TO_COORD(1) ||
            abs(g_Game.members[0].pos.y.fixed - TO_COORD(0x3F)) <= TO_COORD(1)) {
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
            }
            SELF(Actor)->header.step = 2;
        }
    }

    Area_HugeSlugDrawSlide();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ScreenSlideUpStep.inc.c"

/* func_801F3114 */
MATCH static void Area_HugeSlugSlideOut(void) {
    AREA_SCREEN_SLIDE_UP_STEP(Area_HugeSlugDrawSlide);
}

/* func_801F3170 */
MATCH static void Area_HugeSlugSlideHold(void) {
    if (g_AreaSceneMode != 0) {
        return;
    }
    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(66) + COORD_HALF)) > (TO_COORD(1) + COORD_HALF)) {
        SELF(Actor)->header.step = 4;
        return;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(62)) <= (TO_COORD(1) + COORD_HALF)) {
        return;
    }
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(63)) <= (TO_COORD(1) + COORD_HALF)) {
        return;
    }
    SELF(Actor)->header.step = 4;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ScreenSlideDownStep.inc.c"

/* func_801F3210 */
MATCH static void Area_HugeSlugSlideIn(void) {
    AREA_SCREEN_SLIDE_DOWN_STEP(Area_HugeSlugSlideWait, Area_HugeSlugDrawSlide);
}

/* func_801F3298 */
MATCH static void Area_HugeSlugSlideWaitFlag(void) {
    if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_HIDDEN_FACTORY], 15) != 0) {
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 0x3E + 0x41] = 0xA1;
        g_AreaCellCodes[AREA_MAP_BUNDLE->width * 0x3F + 0x41] = 0xA1;
        SELF(Actor)->header.step                              = 1;
    }
    Area_HugeSlugDrawSlide();
}

#include "overlays/area/shared/Area_DrawSlideGate.inc.c"

/* func_801F3324 */
MATCH static void Area_HugeSlugDrawSlide(void) {
    AREA_DRAW_SLIDE_GATE(-0x1F40, 0x2040, 0x2140, (0x2550 << 16) | 0x127);
}

/* func_801F358C */
MATCH static void Area_HugeSlugRaysUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaHugeSlugRaysStepHandlers, SELF(Actor)->header.step);
}

/* func_801F35D0 */
MATCH static void Area_HugeSlugRaysWait(void) {
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F3608 */
MATCH static void Area_HugeSlugRaysStep(void) {
    u8  frame = SELF(Actor)->timer;
    s32 level = 0x80;

    if (frame < 32) {
        level = frame * 4;
    }
    if (frame >= 89) {
        level = 0x80 - (frame - 0x58) * 4;
    }
    if (frame >= 120) {
        Actor_Clear();
    }
    Area_HugeSlugDrawRays(level);
    SELF(Actor)->timer++;
}

/* func_801F369C */
MATCH static void Area_HugeSlugDrawRays(s32 level) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       j;
    s32       phase;
    s32       row;
    s32       z;
    s32       size;
    s32       tilt;
    s32       x_lo;
    s32       x_hi;
    s32       y_lo;
    s32       y_hi;
    s32       band_y;
    s32       center_x;
    s32       half;
    s32       top_z;
    s32       glow_z;
    s32       inner;

    inner = 0x18;
    /* three bands of eight quads: the pillar steps down a band and back a row at a time */
    for (i = 0; i < 3; i++) {
        center_x = -0x1F40;
        top_z    = -0x190;
        glow_z   = -0x1C0;
        band_y   = i * 0x60 - 0x2120;
        phase    = g_FrameCount & 7;
        for (j = 0; j < 8; j++) {
            z    = top_z - phase * 8 - j * 0x40;
            row  = phase + j * 8;
            prim = (POLY_FT4*)g_GfxPrimCursor;
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            PSX_SET_SEMI_TRANSPARENT(prim);

            /* the row's quad widens as the phase advances and leans with the band */
            size = phase * 2 + (j * 16 + inner);
            tilt = rsin(row * 16) >> 5;
            x_lo = center_x - size + tilt;
            x_hi = center_x + size + tilt;
            y_lo = band_y - size + tilt * (i - 1);
            y_hi = band_y + size + tilt * (i - 1);
            setVector(&g_ScratchPadVectors[0], x_lo, y_lo, z);
            setVector(&g_ScratchPadVectors[1], x_hi, y_lo, z);
            setVector(&g_ScratchPadVectors[2], x_lo, y_hi, z);
            setVector(&g_ScratchPadVectors[3], x_hi, y_hi, z);
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);

            setUV4(prim, 0xE0, 0x30, 0xFF, 0x30, 0xE0, 0x4F, 0xFF, 0x4F);
            prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
            prim->clut  = getClut(160, 483);
            /* the band fades from its bottom row toward the top of the pillar */
            setRGB0(prim, (0x3F - row) * (level << 1) / 0x80, (0x3F - row) * level / 0x80,
                    (0x3F - row) * (level << 1) / 0x80);
            GFX_AddPrim(4, sizeof(POLY_FT4));
        }

        /* the band's own sprite, projected from one point behind the pillar */
        /* FAKE: the barrier and empty block keep the x load before the projection arguments. */
        FAKE_BARRIER();
        FAKE_ORDER_FENCE();
        setVector(&g_ScratchPadVectors[0], center_x, band_y, glow_z);
        RotTransPers(g_ScratchPadVectors, (s32*)g_ScratchPad.screen, &depth, &flag);

        half = abs(3 - ((g_FrameCount / 3 + i) & 7)) + 0x10;
        prim = (POLY_FT4*)g_GfxPrimCursor;
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        setXY4(prim, (u16)g_ScratchPad.screen[0] - half, (u16)g_ScratchPad.screen[1] - half,
               (u16)g_ScratchPad.screen[0] + half, (u16)g_ScratchPad.screen[1] - half,
               (u16)g_ScratchPad.screen[0] - half, (u16)g_ScratchPad.screen[1] + half,
               (u16)g_ScratchPad.screen[0] + half, (u16)g_ScratchPad.screen[1] + half);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setUV4(prim, 0xE0, 0x30, 0xFF, 0x30, 0xE0, 0x4F, 0xFF, 0x4F);
        prim->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
        prim->clut  = getClut(160, 483);
        setRGB0(prim, level * 0x60 / 0x80, level * 0x30 / 0x80, level * 0x60 / 0x80);
        {
            Coord cell_x = {TO_COORD(0x3F)};
            Coord cell_y = {TO_COORD(0x3D)};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 1, sizeof(POLY_FT4));
        }
    }
}

/* func_801F3AFC */
MATCH static void Area_HugeSlugSpawnUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaHugeSlugSpawnStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3B40 */
MATCH static void Area_HugeSlugSpawnStart(void) {
    if (g_AreaSceneMode != 0) {
        SELF(Actor)->timer       = 1;
        SELF(Actor)->param.value = 0;
        SELF(Actor)->header.step++;
    }
}

/* func_801F3B98 */
MATCH static void Area_HugeSlugSpawnStep(void) {
    u8 index;

    if (g_AreaSceneMode == 0) {
        Actor_Clear();
        return;
    }
    SELF(Actor)->timer -= 1;
    if (SELF(Actor)->timer != 0) {
        return;
    }
    index = Actor_FindFreeSpawned();
    if (index != GAME_NONE) {
        g_SpawnedActors[index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[index].type         = 0x18;
        g_SpawnedActors[index].header.mode  = 0x58;
        g_SpawnedActors[index].header.step  = 0;
        g_SpawnedActors[index].pos.x.fixed  = g_AreaHugeSlugSpawnCoords[SELF(Actor)->param.value].x << 12;
        g_SpawnedActors[index].pos.y.fixed  = g_AreaHugeSlugSpawnCoords[SELF(Actor)->param.value].y << 12;
        SELF(Actor)->timer                  = RANDOM_MASK(15) + 20;
        SELF(Actor)->param.value            = (SELF(Actor)->param.value + 1) & 0x7;
    }
}

/* func_801F3D08 */
MATCH static void Area_HugeSlugColumnUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaHugeSlugColumnStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3D4C */
MATCH static void Area_HugeSlugColumnStart(void) {
    SELF(Actor)->timer = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
    SELF(Actor)->header.step++;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_TimedDrawStep.inc.c"

/* Area_DrawTimedStep */
/* Area_DrawTimedStep */
/* func_801F3D90 */
MATCH static void Area_DrawTimedStep(void) {
    AREA_TIMED_DRAW_STEP(Area_HugeSlugDrawColumn);
}

/* func_801F3E18 */
MATCH static void Area_HugeSlugColumnHold(void) {
    Area_HugeSlugDrawColumn(7);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 31U) {
        SELF(Actor)->timer = 31;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F3E94 */
MATCH static void Area_HugeSlugColumnFade(void) {
    Area_HugeSlugDrawColumn(SELF(Actor)->timer >> 2);
    SELF(Actor)->timer--;
    if (SELF(Actor)->timer < 8) {
        Actor_Clear();
    }
}

/* func_801F3F04 */
MATCH static void Area_HugeSlugDrawColumn(s32 steps) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       phase;
    s32       step;
    s32       spread;
    s32       shade;
    s32       band;
    s32       x;
    s32       y;
    s32       top;

    phase = (g_FrameCount * 4) & 7;
    step  = phase * steps;
    x     = (SELF(Actor)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
    y     = (SELF(Actor)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
    top   = -0x80;
    i     = 0;
    do {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        setVector(&g_ScratchPadVectors[0], x, y, top - step - i * steps * 8);
        RotTransPers(g_ScratchPadVectors, (s32*)g_ScratchPad.screen, &depth, &flag);
        spread   = step / 16 + 4 + ((i < 4) ? i * steps / 2 : steps * 2);
        band     = ((7 - i) * 8 + (7 - phase)) << 17;
        shade    = 8 - steps;
        shade    = band / shade;
        prim->x0 = prim->x2 = (u16)g_ScratchPad.screen[0] - spread;
        prim->x1 = prim->x3 = (u16)g_ScratchPad.screen[0] + spread;
        prim->y0 = prim->y1 = (u16)g_ScratchPad.screen[1] - spread;
        prim->y2 = prim->y3 = (u16)g_ScratchPad.screen[1] + spread;
        Area_ApplyTileToQuad((shade & 0xF80000) | (0xBAu << 24) | 0x9124u, prim, 1);
        prim->g0 >>= 1;
        i++;
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));
    } while (i < 8);
}

/* Area_ClaimPartySlot0Type1 */
/* Area_ClaimPartySlot0Type1 */
/* func_801F4138 */
MATCH static void Area_ClaimPartySlot0Type1(void) {
    Area_ClaimPartyActor(0, g_AreaHugeSlugPartyActorSelections, 1);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_AddCameraOffsetY2.inc.c"

#include "overlays/area/shared/Area_SubCameraOffsetY2.inc.c"

#include "overlays/area/shared/Area_ResetCameraOffsetY.inc.c"

/* Area_ClaimPartySlot0Type4 */
/* Area_ClaimPartySlot0Type4 */
/* func_801F4224 */
MATCH static void Area_ClaimPartySlot0Type4(void) {
    Area_ClaimPartyActor(0, g_AreaHugeSlugPartyActorSelections, 4);
}

/* Area_ClaimSlot0Alt */
/* Area_ClaimSlot0Alt */
/* func_801F42A4 */
MATCH static void Area_ClaimSlot0Alt(void) {
    Area_ClaimPartyActor(0, g_AreaHugeSlugPartyActorSelections + 12, 1);
}

/* Area_ClaimPartySlot1Type1 */
/* Area_ClaimPartySlot1Type1 */
/* func_801F4324 */
MATCH static void Area_ClaimPartySlot1Type1(void) {
    Area_ClaimPartyActor(1, g_AreaHugeSlugPartyActorSelections + 12, 1);
}

/* Area_ClaimPartySlot2Type1 */
/* Area_ClaimPartySlot2Type1 */
/* func_801F43A4 */
MATCH static void Area_ClaimPartySlot2Type1(void) {
    Area_ClaimPartyActor(2, g_AreaHugeSlugPartyActorSelections + 12, 1);
}

/* Area_ClaimPartySlot2Type3 */
/* Area_ClaimPartySlot2Type3 */
/* func_801F4424 */
MATCH static void Area_ClaimPartySlot2Type3(void) {
    Area_ClaimPartyActor(2, g_AreaHugeSlugPartyActorSelections + 12, 3);
}

/* Area_ClaimPartySlot2Type4 */
/* Area_ClaimPartySlot2Type4 */
/* func_801F44A4 */
MATCH static void Area_ClaimPartySlot2Type4(void) {
    Area_ClaimPartyActor(2, g_AreaHugeSlugPartyActorSelections, 4);
}

/* func_801F4524 */
MATCH static void Area_HugeSlugSetSceneFlag60(void) {
    SYS_SetFlag(g_SceneFlags, 60);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
}

/* func_801F4554 */
MATCH static void Area_HugeSlugClearSceneFlag60(void) {
    SYS_ClearFlag(g_SceneFlags, 60);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
}

/* func_801F4584 */
MATCH static void Area_AnswerPickScript(void) {
    MESSAGE_REQUEST_CLEAR();
    switch (g_UIMessageChoice) {
        case 0:
            g_ScriptVars[0] = 0xA;
            break;
        case 1:
            g_ScriptVars[0] = 0x14;
            break;
    }
}

/* D_801F45C4 */
u8 g_AreaHugeSlugRandomModes[AREA119_HUGE_SLUG_RANDOM_MODES_BYTES] = {1, 4, 4, 1, 1, 4, 4, 1};

/* D_801F45CC */
PORT(const)
Callback g_AreaHugeSlugShakeModeHandlers[AREA119_HUGE_SLUG_SHAKE_MODE_HANDLERS_COUNT] = {
    Area_PickRandomMode,      Area_HugeSlugShakeNudgeY, Area_HugeSlugShakeHoldY, Area_HugeSlugShakeBackY,
    Area_HugeSlugShakeNudgeX, Area_HugeSlugShakeHoldX,  Area_HugeSlugShakeBackX, Area_HugeSlugShakeRepeat};

/* D_801F45EC */
PORT(const)
Callback g_AreaHugeSlugSlideStepHandlers[AREA119_HUGE_SLUG_SLIDE_STEP_HANDLERS_COUNT] = {
    Area_HugeSlugSlideStart, Area_HugeSlugSlideWait, Area_HugeSlugSlideOut,
    Area_HugeSlugSlideHold,  Area_HugeSlugSlideIn,   Area_HugeSlugSlideWaitFlag};

/* D_801F4604 */
PORT(const)
Callback g_AreaHugeSlugRaysStepHandlers[AREA119_HUGE_SLUG_RAYS_STEP_HANDLERS_COUNT] = {Area_HugeSlugRaysWait,
                                                                                       Area_HugeSlugRaysStep};

/* D_801F460C */
PORT(const)
Callback g_AreaHugeSlugSpawnStepHandlers[AREA119_HUGE_SLUG_SPAWN_STEP_HANDLERS_COUNT] = {Area_HugeSlugSpawnStart,
                                                                                         Area_HugeSlugSpawnStep};

/* D_801F4614 */
Vec2U16 g_AreaHugeSlugSpawnCoords[AREA119_HUGE_SLUG_SPAWN_COORDS_COUNT] = {
    {112, 864},
    {80,  832},
    {112, 816},
    {128, 848},
    {88,  856},
    {120, 856},
    {80,  816},
    {120, 832}
};

/* D_801F4634 */
PORT(const)
Callback g_AreaHugeSlugColumnStepHandlers[AREA119_HUGE_SLUG_COLUMN_STEP_HANDLERS_COUNT] = {
    Area_HugeSlugColumnStart, Area_DrawTimedStep, Area_HugeSlugColumnHold, Area_HugeSlugColumnFade};

/* D_801F4644 */
u8 g_AreaHugeSlugPartyActorSelections[AREA_SLUG_SELECTION_BYTES] = {0, 0, 44, 0, 42, 34, 18, 30, 30, 0, 0, 0,
                                                                    0, 0, 40, 0, 38, 40, 18, 38, 38, 0, 0, 0};

u8 g_AreaExits[AREA119_EXITS_BYTES] = {
    91, 74, 118, 0, 0, 4,  128, 12, 1, 2, 3, 0, 89, 69, 118, 0, 0,   7,  128, 7,  1, 2, 3, 0,
    89, 65, 118, 0, 0, 7,  128, 3,  1, 2, 3, 0, 81, 77, 118, 0, 128, 71, 0,   4,  0, 2, 5, 0,
    67, 45, 119, 0, 0, 6,  128, 2,  1, 2, 3, 0, 5,  2,  119, 0, 0,   66, 128, 45, 1, 2, 7, 0,
    65, 62, 119, 0, 0, 21, 128, 52, 1, 2, 7, 0, 22, 52, 119, 0, 0,   66, 128, 62, 1, 2, 3, 0};

u8 g_AreaUnk2C[AREA119_UNK_2_C_BYTES] = {3, 16, 135, 2, 77, 10, 255, 0, 65, 62, 135, 2, 14, 128, 1, 0};

u8 g_AreaSetupStream[AREA119_SETUP_STREAM_BYTES] = {
    240, 8,   0,   224, 24,  0,   65,  0,   62,  16,  224, 24,  0,   0,   0,   0,   86,  144, 0,   75,  0,   0,   59,
    0,   55,  83,  4,   3,   16,  0,   16,  0,   75,  0,   1,   1,   0,   70,  5,   74,  6,   0,   0,   73,  0,   32,
    240, 0,   9,   16,  0,   75,  0,   1,   1,   5,   59,  5,   71,  6,   0,   0,   73,  128, 0,   254, 244, 0,   246,
    10,  246, 11,  246, 12,  246, 13,  246, 14,  246, 15,  16,  0,   75,  0,   1,   1,   5,   59,  5,   71,  6,   0,
    0,   73,  0,   41,  248, 245, 254, 240, 0,   9,   240, 8,   1,   241, 2,   30,  1,   2,   211, 0,   1,   1,   5,
    10,  0,   11,  4,   2,   0,   192, 255, 255, 18,  113, 1,   211, 1,   1,   0,   8,   0,   14,  4,   2,   0,   201,
    255, 255, 19,  1,   254, 254, 254, 240, 0,   9,   240, 8,   2,   241, 2,   61,  253, 241, 2,   23,  113, 1,   215,
    1,   1,   5,   7,   0,   52,  4,   2,   0,   200, 255, 255, 1,   0,   1,   2,   217, 0,   1,   1,   0,   5,   0,
    51,  4,   2,   0,   200, 255, 255, 2,   1,   2,   217, 0,   1,   1,   0,   5,   0,   52,  4,   2,   0,   200, 255,
    255, 3,   1,   2,   217, 0,   1,   1,   0,   5,   0,   53,  4,   2,   0,   200, 255, 255, 4,   1,   2,   217, 0,
    1,   1,   0,   5,   0,   54,  4,   2,   0,   200, 255, 255, 5,   1,   2,   217, 0,   1,   1,   0,   6,   0,   51,
    4,   2,   0,   200, 255, 255, 6,   1,   2,   217, 0,   1,   1,   0,   6,   0,   52,  4,   2,   0,   200, 255, 255,
    7,   1,   2,   217, 0,   1,   1,   0,   6,   0,   53,  4,   2,   0,   200, 255, 255, 8,   1,   2,   217, 0,   1,
    1,   0,   6,   0,   54,  4,   2,   0,   200, 255, 255, 9,   1,   2,   217, 0,   1,   1,   0,   7,   0,   51,  4,
    2,   0,   200, 255, 255, 10,  1,   2,   217, 0,   1,   1,   0,   7,   0,   52,  4,   2,   0,   200, 255, 255, 11,
    1,   2,   217, 0,   1,   1,   0,   7,   0,   53,  4,   2,   0,   200, 255, 255, 12,  1,   2,   217, 0,   1,   1,
    0,   7,   0,   54,  4,   2,   0,   200, 255, 255, 13,  1,   2,   217, 0,   1,   1,   0,   8,   0,   51,  4,   2,
    0,   200, 255, 255, 14,  1,   2,   217, 0,   1,   1,   0,   8,   0,   52,  4,   2,   0,   200, 255, 255, 15,  1,
    2,   217, 0,   1,   1,   0,   8,   0,   53,  4,   2,   0,   200, 255, 255, 16,  1,   2,   217, 0,   1,   1,   0,
    8,   0,   54,  4,   2,   0,   200, 255, 255, 17,  224, 24,  0,   0,   0,   0,   87,  254, 254, 254, 254, 255, 0};

u8 g_AreaScript0[AREA119_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA119_SCRIPT_1_BYTES] = {
    196, 2,   0,  192, 0,   192, 161, 4,  95, 95,  195, 2,  0,   24, 0,   24, 162, 95,  95,  195, 2,
    0,   24,  0,  24,  95,  95,  195, 2,  0,  24,  0,   24, 95,  95, 195, 2,  0,   24,  0,   24,  95,
    95,  195, 2,  0,   24,  0,   24,  95, 95, 195, 2,   0,  24,  0,  24,  95, 95,  195, 2,   0,   24,
    0,   24,  95, 95,  195, 2,   0,   24, 0,  24,  95,  95, 161, 6,  162, 95, 95,  95,  160, 10,  255};

u8 g_AreaScript2[AREA119_SCRIPT_2_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 0, 52, 80, 13,  5,
                                            0,   51,  0,   4, 7, 3,   64, 30,  64, 0, 10, 30, 230, 0};

u8 g_AreaScript3[AREA119_SCRIPT_3_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 1, 44, 80, 13,  5,
                                            0,   52,  0,   4, 7, 3,   64, 31,  64, 1, 10, 31, 230, 0};

u8 g_AreaScript4[AREA119_SCRIPT_4_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 2, 44, 80, 13,  5,
                                            0,   53,  0,   4, 7, 3,   64, 32,  64, 2, 10, 32, 230, 0};

u8 g_AreaScript5[AREA119_SCRIPT_5_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 3, 36, 81, 13,  5,
                                            0,   54,  0,   4, 7, 3,   64, 33,  64, 3, 10, 33, 230, 0};

u8 g_AreaScript6[AREA119_SCRIPT_6_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 4, 58, 80, 13,  6,
                                            0,   51,  0,   4, 7, 3,   64, 34,  64, 4, 10, 34, 230, 0};

u8 g_AreaScript7[AREA119_SCRIPT_7_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 5, 50, 81, 13,  6,
                                            0,   52,  0,   4, 7, 3,   64, 35,  64, 5, 10, 35, 230, 0};

u8 g_AreaScript8[AREA119_SCRIPT_8_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 6, 26, 82, 13,  6,
                                            0,   53,  0,   4, 7, 3,   64, 36,  64, 6, 10, 36, 230, 0};

u8 g_AreaScript9[AREA119_SCRIPT_9_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 7, 34, 80, 13,  6,
                                            0,   54,  0,   4, 7, 3,   64, 37,  64, 7, 10, 37, 230, 0};

u8 g_AreaScript10[AREA119_SCRIPT_10_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 8, 60, 80, 13,  7,
                                              0,   51,  0,   4, 7, 3,   64, 38,  64, 8, 10, 38, 230, 0};

u8 g_AreaScript11[AREA119_SCRIPT_11_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 9, 58, 80, 13,  7,
                                              0,   52,  0,   4, 7, 3,   64, 39,  64, 9, 10, 39, 230, 0};

u8 g_AreaScript12[AREA119_SCRIPT_12_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 10, 26, 82, 13,  7,
                                              0,   53,  0,   4, 7, 3,   64, 40,  64, 10, 10, 40, 230, 0};

u8 g_AreaScript13[AREA119_SCRIPT_13_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 11, 28, 81, 13,  7,
                                              0,   54,  0,   4, 7, 3,   64, 41,  64, 11, 10, 41, 230, 0};

u8 g_AreaScript14[AREA119_SCRIPT_14_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 12, 68, 80, 13,  8,
                                              0,   51,  0,   4, 7, 3,   64, 42,  64, 12, 10, 42, 230, 0};

u8 g_AreaScript15[AREA119_SCRIPT_15_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 13, 74, 80, 13,  8,
                                              0,   52,  0,   4, 7, 3,   64, 43,  64, 13, 10, 43, 230, 0};

u8 g_AreaScript16[AREA119_SCRIPT_16_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 14, 18, 80, 13,  8,
                                              0,   53,  0,   4, 7, 3,   64, 44,  64, 14, 10, 44, 230, 0};

u8 g_AreaScript17[AREA119_SCRIPT_17_BYTES] = {197, 128, 196, 2, 0, 160, 0,  160, 10, 15, 18, 82, 13,  8,
                                              0,   54,  0,   4, 7, 3,   64, 45,  64, 15, 10, 45, 230, 0};

u8 g_AreaScript18[AREA119_SCRIPT_18_BYTES] = {
    161, 2,   45,  48,  56,  95,  227, 51,  14,  7,   1,   0,   222, 10,  253, 88,  14,  1,   1,   0,   253, 178, 12,
    222, 1,   222, 2,   2,   252, 8,   222, 3,   95,  95,  95,  95,  95,  95,  95,  95,  95,  95,  178, 13,  228, 77,
    16,  24,  227, 52,  16,  72,  64,  56,  14,  8,   1,   0,   84,  14,  1,   1,   0,   82,  14,  9,   1,   0,   84,
    14,  1,   1,   0,   82,  228, 162, 62,  227, 53,  162, 161, 5,   149, 0,   38,  159, 48,  40,  227, 54,  162, 161,
    7,   148, 0,   34,  159, 14,  5,   0,   1,   74,  238, 227, 56,  162, 161, 9,   147, 0,   44,  159, 227, 57,  162,
    161, 11,  149, 0,   36,  159, 14,  8,   0,   0,   84,  14,  1,   0,   0,   82,  14,  9,   0,   0,   84,  14,  1,
    0,   0,   82,  14,  8,   0,   0,   84,  14,  1,   0,   0,   82,  14,  9,   0,   0,   84,  14,  1,   0,   0,   82,
    227, 58,  162, 161, 13,  148, 0,   34,  159, 227, 59,  14,  8,   0,   0,   84,  14,  1,   0,   0,   82,  14,  9,
    0,   0,   84,  14,  1,   0,   0,   82,  14,  8,   0,   0,   84,  14,  1,   0,   0,   82,  14,  9,   0,   0,   84,
    14,  1,   0,   0,   82,  162, 161, 15,  14,  10,  0,   0,   253, 227, 60,  162, 161, 17,  14,  5,   0,   1,   74,
    238, 14,  8,   0,   0,   84,  14,  1,   0,   0,   82,  14,  9,   0,   0,   84,  14,  1,   0,   0,   82,  14,  8,
    0,   0,   84,  14,  1,   0,   0,   82,  14,  9,   0,   0,   84,  14,  1,   0,   0,   82,  227, 61,  162, 161, 19,
    14,  10,  0,   0,   253, 227, 62,  162, 161, 22,  14,  1,   0,   0,   253, 227, 64,  162, 161, 24,  14,  8,   0,
    0,   84,  14,  1,   0,   0,   82,  14,  9,   0,   0,   84,  14,  1,   0,   0,   82,  14,  8,   0,   0,   84,  14,
    1,   0,   0,   82,  14,  9,   0,   0,   84,  14,  1,   0,   0,   82,  227, 65,  162, 161, 26,  148, 0,   34,  238,
    14,  10,  0,   1,   227, 66,  14,  1,   0,   0,   253, 162, 161, 28,  14,  11,  0,   0,   253, 162, 161, 31,  178,
    9,   14,  12,  0,   0,   253, 162, 161, 33,  14,  1,   0,   0,   253, 227, 69,  14,  10,  0,   0,   253, 162, 161,
    34,  192, 0,   0,   0,   1,   193, 1,   1,   1,   82,  2,   251, 30,  162, 161, 37,  195, 2,   0,   16,  0,   16,
    88,  195, 2,   0,   16,  0,   16,  88,  195, 2,   0,   16,  0,   16,  88,  195, 2,   0,   16,  0,   16,  88,  195,
    2,   0,   16,  0,   16,  88,  195, 2,   0,   16,  0,   16,  88,  195, 2,   0,   16,  0,   16,  88,  230, 0,   0};

u8 g_AreaScript19[AREA119_SCRIPT_19_BYTES] = {
    201, 2,   196, 2,   0,   224, 0,   224, 192, 0,   0,   0,   1,   193, 31,  31,  31,  161, 37,  235, 82,  178, 11,
    195, 2,   0,   16,  0,   16,  194, 2,   2,   2,   82,  195, 2,   0,   16,  0,   16,  194, 2,   2,   2,   82,  195,
    2,   0,   16,  0,   16,  194, 2,   2,   2,   82,  195, 2,   0,   16,  0,   16,  194, 2,   2,   2,   82,  195, 2,
    0,   16,  0,   16,  194, 2,   2,   2,   82,  195, 2,   0,   16,  0,   16,  194, 2,   2,   2,   82,  195, 2,   0,
    16,  0,   16,  194, 2,   2,   2,   82,  195, 2,   0,   16,  0,   16,  194, 2,   2,   2,   82,  195, 2,   0,   16,
    0,   16,  194, 2,   2,   2,   82,  195, 2,   0,   16,  0,   16,  194, 2,   2,   2,   82,  195, 2,   0,   16,  0,
    16,  194, 2,   2,   2,   82,  195, 2,   0,   16,  0,   16,  194, 2,   2,   2,   82,  195, 2,   0,   16,  0,   16,
    194, 2,   2,   2,   82,  195, 2,   0,   16,  0,   16,  194, 2,   2,   2,   82,  160, 40,  205, 255, 0,   0,   0};

u8* g_AreaScripts[AREA119_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13,
    g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17, g_AreaScript18, g_AreaScript19};

u8 g_AreaScript14_0[AREA119_SCRIPT_14_0_BYTES] = {131, 0, 1, 2};

u8 g_AreaScript14_1[AREA119_SCRIPT_14_1_BYTES] = {131, 3, 4, 5};

u8 g_AreaScript14_2[AREA119_SCRIPT_14_2_BYTES] = {131, 6, 7, 8};

u8 g_AreaScript14_3[AREA119_SCRIPT_14_3_BYTES] = {131, 9, 10, 11};

u8 g_AreaScript14_4[AREA119_SCRIPT_14_4_BYTES] = {131, 12, 13, 14};

u8 g_AreaScript14_5[AREA119_SCRIPT_14_5_BYTES] = {131, 15, 16, 17};

u8 g_AreaScript14_6[AREA119_SCRIPT_14_6_BYTES] = {3, 5, 7, 128, 18, 19, 20, 0};

u8 g_AreaScript14_7[AREA119_SCRIPT_14_7_BYTES] = {3, 5, 7, 128, 21, 22, 23, 0};

u8 g_AreaScript14_8[AREA119_SCRIPT_14_8_BYTES] = {131, 24, 25, 26};

u8 g_AreaScript14_9[AREA119_SCRIPT_14_9_BYTES] = {131, 27, 28, 29};

u8 g_AreaScript14_10[AREA119_SCRIPT_14_10_BYTES] = {227, 41, 222, 5, 95, 95, 227, 42, 160, 1, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_11[AREA119_SCRIPT_14_11_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_12[AREA119_SCRIPT_14_12_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_13[AREA119_SCRIPT_14_13_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_14[AREA119_SCRIPT_14_14_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_15[AREA119_SCRIPT_14_15_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_16[AREA119_SCRIPT_14_16_BYTES] = {222, 4, 251, 161, 1, 239, 0, 0};

u8 g_AreaScript14_17[AREA119_SCRIPT_14_17_BYTES] = {222, 1, 222, 2, 2, 252, 30, 222, 3, 227, 43, 162, 161, 1, 239, 0};

u8 g_AreaScript14_18[AREA119_SCRIPT_14_18_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_19[AREA119_SCRIPT_14_19_BYTES] = {211, 13,  19, 0,   52, 0,   72, 161, 2, 78,
                                                    74,  161, 5,  222, 5,  161, 99, 239, 0, 0};

u8 g_AreaScript14_20[AREA119_SCRIPT_14_20_BYTES] = {211, 13,  19, 0,   53, 0,   72, 161, 2, 78,
                                                    74,  161, 5,  222, 6,  161, 99, 239, 0, 0};

u8 g_AreaScript14_21[AREA119_SCRIPT_14_21_BYTES] = {211, 13, 19,  0, 54, 0,  72,  161, 2,  78,  74, 162,
                                                    161, 5,  222, 7, 95, 95, 162, 161, 99, 239, 0,  0};

u8 g_AreaScript14_22[AREA119_SCRIPT_14_22_BYTES] = {95, 95, 227, 49, 160, 1, 161, 1, 239, 0, 0, 0};

u8 g_AreaScript14_23[AREA119_SCRIPT_14_23_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_24[AREA119_SCRIPT_14_24_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_25[AREA119_SCRIPT_14_25_BYTES] = {222, 5, 95, 95, 95, 162, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_26[AREA119_SCRIPT_14_26_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_27[AREA119_SCRIPT_14_27_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_28[AREA119_SCRIPT_14_28_BYTES] = {
    161, 2,   13, 15, 5,   3,   0,  161, 4,   63,  63,  63,  59,  64,  72,  161, 6,   74,  14,  35, 0,   0,  84,  14,
    7,   0,   0,  82, 14,  35,  0,  0,   84,  14,  7,   0,   0,   82,  227, 55,  162, 161, 8,   14, 51,  0,  0,   84,
    14,  7,   0,  0,  82,  14,  43, 0,   0,   84,  14,  7,   0,   0,   82,  14,  51,  0,   0,   84, 14,  7,  0,   0,
    82,  14,  43, 0,  0,   84,  14, 7,   0,   0,   82,  162, 161, 10,  228, 16,  24,  162, 161, 12, 16,  72, 162, 161,
    16,  147, 0,  40, 14,  19,  0,  0,   253, 162, 161, 18,  149, 0,   40,  159, 14,  7,   0,   0,  162, 14, 51,  0,
    0,   84,  14, 7,  0,   0,   82, 14,  43,  0,   0,   84,  14,  7,   0,   0,   82,  14,  51,  0,  0,   84, 14,  7,
    0,   0,   82, 14, 43,  0,   0,  84,  14,  7,   0,   0,   82,  161, 20,  217, 14,  51,  0,   0,  84,  14, 7,   0,
    0,   82,  14, 43, 0,   0,   84, 14,  7,   0,   0,   82,  14,  51,  0,   0,   84,  14,  7,   0,  0,   82, 14,  43,
    0,   0,   84, 14, 7,   0,   0,  82,  14,  51,  0,   0,   84,  14,  7,   0,   0,   82,  14,  43, 0,   0,  84,  14,
    7,   0,   0,  82, 162, 161, 23, 14,  35,  0,   0,   82,  162, 161, 25,  149, 0,   40,  159, 14, 7,   0,  0,   162,
    161, 27,  14, 51, 0,   0,   84, 14,  7,   0,   0,   82,  14,  43,  0,   0,   84,  14,  7,   0,  0,   82, 14,  51,
    0,   0,   84, 14, 7,   0,   0,  82,  14,  43,  0,   0,   84,  14,  7,   0,   0,   88,  14,  35, 0,   0,  82,  162,
    161, 34,  14, 7,  0,   0,   88, 162, 161, 36,  145, 0,   40,  159, 162, 161, 99,  239, 0,   0};

u8 g_AreaScript14_29[AREA119_SCRIPT_14_29_BYTES] = {
    161, 2,   13,  15,  5,  4,   0,   161, 4,   63,  63,  63,  60,  64, 72,  161, 13,  147, 0,   38,
    159, 161, 21,  147, 0,  38,  159, 227, 63,  162, 161, 29,  147, 0,  38,  159, 227, 67,  162, 148,
    0,   34,  159, 14,  51, 0,   0,   84,  14,  7,   0,   0,   82,  14, 43,  0,   0,   84,  14,  7,
    0,   0,   82,  14,  51, 0,   0,   84,  14,  7,   0,   0,   82,  14, 43,  0,   0,   84,  14,  7,
    0,   0,   82,  227, 68, 162, 161, 32,  145, 0,   38,  159, 95,  95, 162, 161, 99,  239, 0,   0};

u8 g_AreaScript14_30[AREA119_SCRIPT_14_30_BYTES] = {
    161, 2,  13,  15,  5,  2,   0,  161, 4,  63,  63, 63,  58, 64,  72, 162, 161, 14,  222, 8, 95,
    95,  95, 162, 161, 29, 222, 8,  161, 30, 222, 9,  95,  95, 14,  51, 0,   0,   84,  14,  7, 0,
    0,   82, 14,  43,  0,  0,   84, 14,  7,  0,   0,  82,  14, 51,  0,  0,   84,  14,  7,   0, 0,
    82,  14, 43,  0,   0,  84,  14, 7,   0,  0,   82, 161, 32, 222, 7,  161, 99,  239, 0,   0, 0};

u8 g_AreaScript14_31[AREA119_SCRIPT_14_31_BYTES] = {
    13,  10, 5,   11,  0,   24,  95, 95,  95,  95, 160, 1,  161, 2,  95,  95,  95,  95,  227, 70,  14,  21,  0,
    0,   82, 95,  95,  14,  45,  0,  0,   83,  14, 1,   0,  0,   81, 14,  37,  0,   0,   83,  14,  1,   0,   0,
    81,  14, 45,  0,   0,   83,  14, 1,   0,   0,  81,  14, 37,  0,  0,   83,  14,  1,   0,   0,   81,  227, 71,
    14,  29, 0,   0,   82,  95,  95, 162, 161, 6,  228, 32, 40,  48, 56,  162, 161, 8,   14,  79,  0,   0,   253,
    227, 72, 162, 161, 10,  14,  5,  0,   0,   88, 14,  33, 0,   0,  83,  14,  5,   0,   0,   81,  228, 48,  40,
    32,  24, 227, 73,  162, 161, 12, 228, 32,  40, 48,  56, 95,  95, 227, 74,  162, 161, 14,  239, 0};

u8 g_AreaScript14_32[AREA119_SCRIPT_14_32_BYTES] = {
    13, 11, 5,   12,  5,  24, 161, 3,   147, 0,  38, 159, 161, 4,  16, 72, 162, 161, 5,  14,  51,  0,  0,
    83, 14, 7,   0,   0,  81, 14,  43,  0,   0,  83, 14,  7,   0,  0,  81, 95,  95,  95, 162, 161, 7,  145,
    0,  38, 159, 228, 16, 24, 162, 161, 9,   14, 29, 0,   0,   83, 14, 1,  0,   0,   81, 162, 161, 11, 14,
    29, 0,  0,   83,  14, 1,  0,   0,   81,  14, 29, 0,   0,   83, 14, 1,  0,   0,   81, 162, 161, 14, 239};

u8 g_AreaScript14_33[AREA119_SCRIPT_14_33_BYTES] = {
    13, 9,  5,  12, 5,  24,  161, 3,   222, 8,  95, 162, 32,  40, 161, 5, 14,  47,  0,  0,   83, 14,  3,  0,
    0,  81, 14, 39, 0,  0,   83,  14,  3,   0,  0,  81,  161, 7,  222, 7, 228, 32,  24, 161, 9,  14,  29, 0,
    0,  83, 14, 1,  0,  0,   81,  161, 11,  14, 29, 0,   0,   83, 14,  1, 0,   0,   81, 14,  29, 0,   0,  83,
    14, 1,  0,  0,  81, 161, 13,  14,  29,  0,  0,  83,  14,  1,  0,   0, 81,  160, 14, 161, 14, 239, 0,  0};

u8 g_AreaScript14_34[AREA119_SCRIPT_14_34_BYTES] = {14,  18, 0,   0, 253, 222, 11,  222, 1,   222, 2,   2,
                                                    252, 30, 222, 3, 178, 13,  160, 25,  161, 25,  239, 0};

u8 g_AreaScript14_35[AREA119_SCRIPT_14_35_BYTES] = {161, 25, 239, 0};

u8 g_AreaScript14_36[AREA119_SCRIPT_14_36_BYTES] = {161, 25, 239, 0};

u8 g_AreaScript14_37[AREA119_SCRIPT_14_37_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_38[AREA119_SCRIPT_14_38_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_39[AREA119_SCRIPT_14_39_BYTES] = {161, 99, 239, 0};

u8* g_AreaScripts14[AREA119_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39};

u8 g_AreaCameraScript0[AREA119_CAMERA_SCRIPT_0_BYTES] = {232, 5, 79, 79, 77, 76, 162, 239};

u8 g_AreaCameraScript1[AREA119_CAMERA_SCRIPT_1_BYTES] = {161, 1,  13,  10,  5, 11, 0,   131, 95, 95,
                                                         227, 50, 162, 161, 4, 62, 239, 0,   0,  0};

u8* g_AreaCameraScripts[AREA119_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1};

u8 g_AreaSetupChain0[AREA119_SETUP_CHAIN_0_BYTES] = {241, 2,   61,  208, 0,   0,  40,  253, 208, 0,
                                                     255, 255, 208, 8,   128, 11, 254, 255, 0,   0};

u8 g_AreaSetupChain1[AREA119_SETUP_CHAIN_1_BYTES] = {
    241, 2,   61,  208, 0,   0,   33, 253, 241, 2,   24,  208, 0,   0,   33,  253, 241, 2,   25,  208, 0,  0,
    33,  253, 241, 2,   26,  208, 0,  0,   33,  253, 241, 2,   27,  208, 0,   0,   33,  253, 241, 2,   28, 208,
    0,   0,   33,  253, 208, 0,   0,  41,  208, 8,   128, 10,  254, 254, 254, 254, 254, 255, 0,   0};

u8 g_AreaSetupChain2[AREA119_SETUP_CHAIN_2_BYTES] = {208, 0, 0, 32, 208, 8, 128, 9, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA119_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2};

PORT(const)
Callback g_AreaSteps[AREA119_STEPS_COUNT] = {
    Area_AnswerPickScript,        Area_ClaimPartySlot0Type1, Area_AddCameraOffsetY2,    Area_SubCameraOffsetY2,
    Area_ResetCameraOffsetY,      Area_ClaimPartySlot0Type4, Area_ClaimSlot0Alt,        Area_ClaimPartySlot1Type1,
    Area_ClaimPartySlot2Type1,    Area_ClaimPartySlot2Type3, Area_ClaimPartySlot2Type4, Area_HugeSlugSetSceneFlag60,
    Area_HugeSlugClearSceneFlag60};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaSetupChain0,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[10],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       7,
                       1,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[1],
                       NULL};
