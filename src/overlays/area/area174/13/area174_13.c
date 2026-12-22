#include "area174_13.h"
#include "overlays/area/area174/13/Actor_RunScriptRowStep.h"

#define AREA174_ENTRIES_COUNT                  2
#define AREA174_EXITS_BYTES                    36
#define AREA174_SETUP_STREAM_BYTES             564
#define AREA174_SCRIPT_0_BYTES                 4
#define AREA174_SCRIPT_1_BYTES                 36
#define AREA174_SCRIPT_2_BYTES                 160
#define AREA174_SCRIPT_3_BYTES                 4
#define AREA174_SCRIPT_4_BYTES                 12
#define AREA174_SCRIPT_5_BYTES                 12
#define AREA174_SCRIPT_6_BYTES                 36
#define AREA174_SCRIPT_7_BYTES                 36
#define AREA174_SCRIPT_8_BYTES                 16
#define AREA174_SCRIPT_9_BYTES                 32
#define AREA174_SCRIPT_10_BYTES                8
#define AREA174_SCRIPT_11_BYTES                116
#define AREA174_SCRIPT_12_BYTES                8
#define AREA174_SCRIPT_13_BYTES                76
#define AREA174_SCRIPT_14_BYTES                8
#define AREA174_SCRIPT_15_BYTES                60
#define AREA174_SCRIPT_16_BYTES                8
#define AREA174_SCRIPT_17_BYTES                368
#define AREA174_SCRIPT_18_BYTES                356
#define AREA174_SCRIPT_19_BYTES                140
#define AREA174_SCRIPT_20_BYTES                168
#define AREA174_SCRIPT_21_BYTES                108
#define AREA174_SCRIPT_22_BYTES                92
#define AREA174_SCRIPT_23_BYTES                28
#define AREA174_SCRIPT_24_BYTES                56
#define AREA174_SCRIPT_25_BYTES                68
#define AREA174_SCRIPT_26_BYTES                16
#define AREA174_SCRIPT_27_BYTES                32
#define AREA174_SCRIPT_28_BYTES                20
#define AREA174_SCRIPT_29_BYTES                16
#define AREA174_SCRIPT_30_BYTES                16
#define AREA174_SCRIPT_31_BYTES                4
#define AREA174_SCRIPT_32_BYTES                4
#define AREA174_SCRIPT_33_BYTES                12
#define AREA174_SCRIPT_34_BYTES                112
#define AREA174_SCRIPT_35_BYTES                164
#define AREA174_SCRIPT_36_BYTES                72
#define AREA174_SCRIPTS_COUNT                  37
#define AREA174_SCRIPT_14_0_BYTES              8
#define AREA174_SCRIPT_14_1_BYTES              4
#define AREA174_SCRIPT_14_2_BYTES              4
#define AREA174_SCRIPT_14_3_BYTES              4
#define AREA174_SCRIPT_14_4_BYTES              4
#define AREA174_SCRIPT_14_5_BYTES              4
#define AREA174_SCRIPT_14_6_BYTES              4
#define AREA174_SCRIPT_14_7_BYTES              8
#define AREA174_SCRIPT_14_8_BYTES              4
#define AREA174_SCRIPT_14_9_BYTES              4
#define AREA174_SCRIPT_14_10_BYTES             4
#define AREA174_SCRIPT_14_11_BYTES             4
#define AREA174_SCRIPT_14_12_BYTES             4
#define AREA174_SCRIPT_14_13_BYTES             4
#define AREA174_SCRIPT_14_14_BYTES             4
#define AREA174_SCRIPT_14_15_BYTES             4
#define AREA174_SCRIPT_14_16_BYTES             4
#define AREA174_SCRIPT_14_17_BYTES             4
#define AREA174_SCRIPT_14_18_BYTES             4
#define AREA174_SCRIPT_14_19_BYTES             8
#define AREA174_SCRIPT_14_20_BYTES             8
#define AREA174_SCRIPT_14_21_BYTES             32
#define AREA174_SCRIPT_14_22_BYTES             24
#define AREA174_SCRIPT_14_23_BYTES             24
#define AREA174_SCRIPT_14_24_BYTES             16
#define AREA174_SCRIPT_14_25_BYTES             8
#define AREA174_SCRIPT_14_26_BYTES             16
#define AREA174_SCRIPT_14_27_BYTES             12
#define AREA174_SCRIPT_14_28_BYTES             12
#define AREA174_SCRIPT_14_29_BYTES             16
#define AREA174_SCRIPT_14_30_BYTES             4
#define AREA174_SCRIPT_14_31_BYTES             4
#define AREA174_SCRIPT_14_32_BYTES             16
#define AREA174_SCRIPT_14_33_BYTES             16
#define AREA174_SCRIPT_14_34_BYTES             16
#define AREA174_SCRIPT_14_35_BYTES             20
#define AREA174_SCRIPT_14_36_BYTES             16
#define AREA174_SCRIPT_14_37_BYTES             16
#define AREA174_SCRIPT_14_38_BYTES             12
#define AREA174_SCRIPT_14_39_BYTES             16
#define AREA174_SCRIPT_14_40_BYTES             16
#define AREA174_SCRIPT_14_41_BYTES             28
#define AREA174_SCRIPT_14_42_BYTES             12
#define AREA174_SCRIPT_14_43_BYTES             180
#define AREA174_SCRIPT_14_44_BYTES             28
#define AREA174_SCRIPT_14_45_BYTES             24
#define AREA174_SCRIPT_14_46_BYTES             12
#define AREA174_SCRIPT_14_47_BYTES             12
#define AREA174_SCRIPT_14_48_BYTES             12
#define AREA174_SCRIPT_14_49_BYTES             32
#define AREA174_SCRIPT_14_50_BYTES             68
#define AREA174_SCRIPT_14_51_BYTES             156
#define AREA174_SCRIPT_14_52_BYTES             52
#define AREA174_SCRIPT_14_53_BYTES             92
#define AREA174_SCRIPT_14_54_BYTES             112
#define AREA174_SCRIPT_14_55_BYTES             20
#define AREA174_SCRIPT_14_56_BYTES             20
#define AREA174_SCRIPT_14_57_BYTES             16
#define AREA174_SCRIPTS_14_COUNT               58
#define AREA174_CAMERA_SCRIPT_0_BYTES          20
#define AREA174_CAMERA_SCRIPT_1_BYTES          56
#define AREA174_CAMERA_SCRIPT_2_BYTES          44
#define AREA174_CAMERA_SCRIPT_3_BYTES          16
#define AREA174_CAMERA_SCRIPT_4_BYTES          16
#define AREA174_CAMERA_SCRIPTS_COUNT           5
#define AREA174_SETUP_CHAIN_0_BYTES            20
#define AREA174_SETUP_CHAIN_1_BYTES            12
#define AREA174_SETUP_CHAIN_2_BYTES            12
#define AREA174_SETUP_CHAIN_3_BYTES            12
#define AREA174_SETUP_CHAIN_4_BYTES            12
#define AREA174_SETUP_CHAIN_5_BYTES            12
#define AREA174_SETUP_CHAIN_6_BYTES            12
#define AREA174_SETUP_LISTS_COUNT              7
#define AREA174_DEF_TARGET_0_COUNT             15
#define AREA174_DEF_ROWS_COUNT                 1
#define AREA174_ROUTE_POINTS_BYTES             20
#define AREA174_AREA_SCRIPTS_COUNT             21
#define AREA174_STEPS_COUNT                    1
#define AREA174_MYRIA_ROOM_PALETTE_STEPS_BYTES 40
#define AREA174_MYRIA_ROOM_POSE_PAIRS_BYTES    48

/* area174: the overlay's own code, ahead of the first recurring or proven edge. */

#define AREA174_ELLIPSE_COUNT                  2

static void      Area_MyriaRoomClearParticles(void);
static AreaShot* Area_MyriaRoomFindParticle(void);
static void      Area_MyriaRoomInitParticle(AreaShot* shot);
static u8        Area_UpdateShots(void);
static void Area_MyriaRoomDrawBurst(s32* pos, s16 radius_x, s16 radius_y, u16 rotation, u8 center_shade, u8 rim_shade);
static u16  Area_MyriaRoomScreenAngle(s32* from, s32* to);

/* func_801F2C04 */
MATCH static void Area_MyriaRoomParticlesUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaRoomParticleModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_MyriaRoomParticlesStop(void) {
    if (SELF(Actor)->vars[3] != 0) {
        Area_MyriaRoomClearParticles();
    }
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.mode += 1;
}

/* func_801F2CA8 */
MATCH void Area_MyriaRoomParticlesEmit(void) {
    AreaShot* result;

    if (!(SELF(Actor)->timer & 0x7)) {
        result = Area_MyriaRoomFindParticle();
        if (result != 0) {
            Area_MyriaRoomInitParticle(result);
        }
    }
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->vars[3] != 0) {
        Area_UpdateShots();
    }
    if (g_PartyActors[0].pos.x.fixed == TO_COORD(60) + COORD_HALF) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2D68 */
MATCH void Area_MyriaRoomParticlesEmitOn(void) {
    AreaShot* result;

    if (!(SELF(Actor)->timer & 0x7)) {
        result = Area_MyriaRoomFindParticle();
        if (result != 0) {
            Area_MyriaRoomInitParticle(result);
        }
    }
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->vars[3] != 0) {
        Area_UpdateShots();
    }
    if (g_PartyActors[0].pos.x.fixed == TO_COORD(64) + COORD_HALF) {
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2E28 */
MATCH void Area_MyriaRoomShotsRun(void) {
    if (!(Area_UpdateShots() & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* The area174 rows are 0x2C bytes apart; the byte this overlay clears is at
 * +0x03. The counter is 16-bit here, unlike the shared body's u8 member. */

/* func_801F2E5C */
MATCH static void Area_MyriaRoomClearParticles(void) {
    u8* p;
    u16 i;

    p = (u8*)AREA_SHOTS;
    i = 0;
    do {
        p[3] = 0;
        i++;
        p += 0x2C;
    } while (i < 32);
}

/* The first row of the area174 work window whose byte at +0x03 is clear, or
 * NULL. The counter is 16-bit here, unlike the shared body's u8 member. */

/* func_801F2E88 */
MATCH static AreaShot* Area_MyriaRoomFindParticle(void) {
    AreaShot* p;
    u16       i;

    p = AREA_SHOTS;
    for (i = 0; i < 32; i++) {
        if (p->active == 0) {
            return p;
        }
        p++;
    }
    return NULL;
}

/* func_801F2EC4 */
MATCH static u8 Area_UpdateShots(void) {
    MATRIX    camera;
    AreaShot* shot;
    Actor*    work;
    u8        active;
    u16       i;
    u8        life;

    active = 0;
    Camera_SetMatrix(&camera);
    shot = AREA_SHOTS;
    i    = 0;
    do {
        if (shot->active != 0) {
            active = 1;
            work   = SELF(Actor);
            shot->pos.x.fixed += shot->velocity.x;
            shot->pos.y.fixed += shot->velocity.y;
            shot->pos.z.fixed += shot->velocity.z;
            shot->angle = Area_MyriaRoomScreenAngle(&work->pos.x.fixed, &work->vel.x);
            life        = shot->timer - 1;
            shot->timer = life;
            if (life == 0 || shot->pos.x.fixed >= g_PartyActors[0].pos.x.fixed - TO_COORD(1)) {
                shot->active = 0;
            }
            Area_MyriaRoomDrawBurst(&shot->pos.x.fixed, shot->radius_x, shot->radius_y, shot->angle, 128, 0);
        }
        shot++;
        i++;
    } while (i < 32);
    return active;
}

/* Draws a shot's ground ring: sixteen Gouraud wedges around the projected point, each
 * corner on the ellipse the two radii span, rotated by the given angle. */
/* func_801F2FEC */
MATCH static void Area_MyriaRoomDrawBurst(s32* pos, s16 radius_x, s16 radius_y, u16 rotation, u8 center_shade,
                                          u8 rim_shade) {
    DVECTOR  screen;
    DVECTOR  size;
    DVECTOR  scale;
    POLY_G3* prim;
    u16      angle;
    s16      ellipse[AREA174_ELLIPSE_COUNT];
    u8       i;
    s32      rot;
    u16      tpage;

    tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    angle = 0;
    i     = 0;
    rot   = rotation;
    {
        Coord cell_x = {pos[0]};
        Coord cell_y = {pos[1]};

        Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(DR_MODE));
    }

    Camera_ProjectPoint(pos, &screen);
    size.vx = radius_x;
    size.vy = radius_y;
    Game_ProjectWorldPoint(pos, &size, &scale);
    scale.vx += g_FrameCount & 1;
    scale.vy += g_FrameCount & 1;

    do {
        prim = GFX_BeginPolyG3(1);
        setXY0(prim, screen.vx, screen.vy);
        ellipse[0] = FIXED_MUL(scale.vx, rcos(angle));
        ellipse[1] = FIXED_MUL(scale.vy, rsin(angle));
        prim->x1   = screen.vx + ((ellipse[0] * rcos(rot) - ellipse[1] * rsin(rot)) >> 12);
        prim->y1   = screen.vy + ((ellipse[0] * rsin(rot) + ellipse[1] * rcos(rot)) >> 12);
        angle += ONE / 16;
        ellipse[0] = FIXED_MUL(scale.vx, rcos(angle));
        ellipse[1] = FIXED_MUL(scale.vy, rsin(angle));
        prim->x2   = screen.vx + ((ellipse[0] * rcos(rot) - ellipse[1] * rsin(rot)) >> 12);
        prim->y2   = screen.vy + ((ellipse[0] * rsin(rot) + ellipse[1] * rcos(rot)) >> 12);
        setRGB0(prim, center_shade, center_shade, center_shade);
        setRGB1(prim, rim_shade, rim_shade, rim_shade);
        setRGB2(prim, rim_shade, rim_shade, rim_shade);
        {
            Coord cell_x = {pos[0]};
            Coord cell_y = {pos[1]};

            Area_CellAddPrim(cell_x.fixed, cell_y.fixed, 0, sizeof(POLY_G3));
        }
        i++;
    } while (i < 16);
}

/* func_801F3320 */
MATCH static u16 Area_MyriaRoomScreenAngle(s32* from, s32* to) {
    DVECTOR start;
    DVECTOR end;

    Camera_ProjectPoint(from, &start);
    Camera_ProjectPoint(to, &end);
    return ratan2(end.vy - start.vy, end.vx - start.vx);
}

/* func_801F3378 */
MATCH static void Area_MyriaRoomInitParticle(AreaShot* shot) {
    shot->active     = 1;
    shot->unk_04     = 0;
    shot->pos.x      = SELF(Actor)->pos.x;
    shot->pos.y      = SELF(Actor)->pos.y;
    shot->pos.z      = SELF(Actor)->pos.z;
    shot->velocity.x = (SELF(Actor)->vel.x - SELF(Actor)->pos.x.fixed) >> 5;
    shot->velocity.y = (SELF(Actor)->vel.y - SELF(Actor)->pos.y.fixed) >> 5;
    shot->velocity.z = (SELF(Actor)->vel.z - SELF(Actor)->pos.z.fixed) >> 5;
    shot->radius_x   = 0x40;
    shot->radius_y   = 0x20;
    shot->timer      = 32;
    shot->angle      = Area_MyriaRoomScreenAngle(&SELF(Actor)->pos.x.fixed, &SELF(Actor)->vel.x);
}

/* func_801F344C */
MATCH static void Area_MyriaRoomCellLiftUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaRoomCellLiftStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F3490 */
MATCH void Area_MyriaRoomCellLiftPlace(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;
    work                   = SELF(Actor);
    entry                  = COORD_INT(work->pos.x);
    pair                   = entry * 2;
    work->direction        = COORD_INT(work->pos.y) == 0;
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.x) = AREA_PAYLOAD_FIELD(g_AreaMyriaRoomCellLiftParams, u8, 0x10, pair);
    COORD_INT(cell->pos.y) = AREA_PAYLOAD_FIELD(g_AreaMyriaRoomCellLiftParams, u8, 0x11, pair);
    COORD_INT(cell->pos.z) = AREA_PAYLOAD_FIELD(g_AreaMyriaRoomCellLiftParams, u16, 0, pair);
    cell->gravity          = AREA_PAYLOAD_FIELD(g_AreaMyriaRoomCellLiftParams, s32, 8, entry * 4);
    cell->screen_x         = AREA_PAYLOAD_FIELD(g_AreaMyriaRoomCellLiftParams, u16, 4, pair);
    cell->header.step += 1;
    cell->screen_y = 0;
    AREA_ENTRY_CELL_AWAY_STEP(128, 1)
    Area_Update();
}

/* func_801F363C */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"

/* The screen slide and area update shared by the area overlays. */

#include "overlays/area/shared/Area_SlideScreenDown16.inc.c"

/* Draws the area174 floor quad twice, once per sprite row: each pass spreads the
 * corners by the row's screen scale, squashes them to the ground, and queues the
 * draw mode, its cell primitive and the quad. */
/* func_801F3958 */
MATCH void Area_Update(void) {
    POLY_FT4*    prim;
    s32          depth;
    s32          flag;
    s32          i;
    s32          edge_x;
    s32          edge_y;
    s16          product;
    s16          offset;
    s16          corner;
    s8           bias;
    volatile u8* scale;

    if (SELF(Actor)->direction != 0) {
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) | 0x40;
    } else {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) | 0x40;
    }

    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = (u16)COORD_INT(SELF(Actor)->pos.z) - SELF(Actor)->screen_x;
    g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = (u16)COORD_INT(SELF(Actor)->pos.z);

    scale = g_AreaMyriaRoomScreenScales;
    for (i = 0; i < 2; i++) {
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -1, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        if (SELF(Actor)->direction != 0) {
            bias                      = (s8)scale[i];
            product                   = SELF(Actor)->screen_y * bias;
            offset                    = product + 0x40;
            edge_x                    = i - 0x80;
            g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx =
                ((FIX_INT(SELF(Actor)->pos.x.fixed) + edge_x) << 7) - offset;
            bias                      = (s8)scale[i];
            product                   = SELF(Actor)->screen_y * bias;
            offset                    = product - 0x40;
            g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx =
                ((FIX_INT(SELF(Actor)->pos.x.fixed) + edge_x) << 7) - offset;
        } else {
            bias    = (s8)scale[i];
            product = SELF(Actor)->screen_y * bias;
            offset  = product + 0x40;
            edge_y  = i + 0x7F;
            corner  = ((FIX_INT(SELF(Actor)->pos.y.fixed) - edge_y) << 7);
            corner += offset;
            g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = corner;
            bias                                                  = (s8)scale[i];
            product                                               = SELF(Actor)->screen_y * bias;
            offset                                                = product - 0x40;
            corner                                                = ((FIX_INT(SELF(Actor)->pos.y.fixed) - edge_y) << 7);
            corner += offset;
            g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = corner;
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad((SELF(Actor)->direction << 21) | (SELF(Actor)->gravity + i), prim, 1);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -1, sizeof(POLY_FT4));
    }
}

/* area174: code that recurs in other area overlays. */

static void Area_MyriaRoomSetPose(u8* pairs, s32 facing);

/* func_801F3C8C */
MATCH static void Area_StartPaletteAnimation(void) {
    GFX_PaletteFreeSlotOwner(g_Self);
    GFX_PaletteStartAnimation(SELF(u8), (u8*)g_AreaMyriaRoomPaletteFrames);
    SELF(Actor)->mirror = 1;
    Script_Select(9);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_PaletteFreeOnChange.inc.c"

/* func_801F3D40 */
MATCH static void Area_MyriaRoomWaitWhileAreaChange(void) {
    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        g_ScriptState->cursor = (g_ScriptState->cursor - 2u);
    }
}

/* func_801F3D78 */
MATCH static void Area_MyriaRoomSpawnEffect9DVariant0(void) {
    u8  actor_slot;
    s32 link;

    actor_slot = Actor_FindFreeSpawned();
    if (actor_slot != GAME_NONE) {
        g_SpawnedActors[actor_slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[actor_slot].type         = 0x9D;
        g_SpawnedActors[actor_slot].area_slot    = 0;
        g_SpawnedActors[actor_slot].screen_y     = 0xA5;
        link                                     = g_CurrentActor - g_Actors;
        g_SpawnedActors[actor_slot].link         = link;
        g_SpawnedActors[actor_slot].screen_x     = (link & BYTE_MASK) * 24 + 12;
    }
    SELF(Actor)->param.actor_slot = actor_slot;
}

/* func_801F3E68 */
MATCH static void Area_MyriaRoomSpawnEffect9DVariant1(void) {
    u8  actor_slot;
    s32 link;

    actor_slot = Actor_FindFreeSpawned();
    if (actor_slot != GAME_NONE) {
        g_SpawnedActors[actor_slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[actor_slot].type         = 0x9D;
        g_SpawnedActors[actor_slot].area_slot    = 1;
        g_SpawnedActors[actor_slot].screen_y     = 0xA5;
        link                                     = g_CurrentActor - g_Actors;
        g_SpawnedActors[actor_slot].link         = link;
        g_SpawnedActors[actor_slot].screen_x     = (link & BYTE_MASK) * 24 + 12;
    }
}

/* func_801F3F4C */
MATCH static void Area_MyriaRoomSetLinkedTint(void) {
    g_SpawnedActors[SELF(Actor)->param.actor_slot].header.mode = 3;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].tint.rgb.r  = 0x70;
    g_SpawnedActors[SELF(Actor)->param.actor_slot].tint.rgb.g  = 0x30;
}

/* func_801F3FFC */
MATCH static void Area_MyriaRoomSinkAndBrighten(void) {
    s8     tint_a;
    s8     tint_b;
    s8     tint_c;
    Actor* work;
    Actor* scratch;

    work = SELF(Actor);
    COORD_INT(work->pos.z) -= 0x14;
    tint_a = work->tint.delta.r;
    if (tint_a < -0x40) {
        work->tint.delta.r = tint_a + 2;
    }
    scratch = SELF(Actor);
    tint_b  = scratch->tint.delta.g;
    if (tint_b < -0x40) {
        scratch->tint.delta.g = tint_b + 2;
        scratch               = SELF(Actor);
    }
    tint_c = scratch->tint.delta.b;
    if (tint_c < -0x40) {
        scratch->tint.delta.b = tint_c + 2;
    }
    if (COORD_INT(SELF(Actor)->pos.z) == 0xA00) {
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(Actor)->tint.rgb.flags = 0;
        {
            Actor* task      = SELF(Actor);
            task->tint.rgb.b = 0;
            task->tint.rgb.g = 0;
            task->tint.rgb.r = 0;
        }
    } else {
        g_CurrentActor->script_cursor -= 2;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Actor_BeginAreaScript.inc.c"

/* func_801F4278 */
MATCH static void Area_MyriaRoomSpawnAheadActor0(void) {
    AREA_SPAWN_AHEAD_ACTOR(0);
}

/* func_801F43FC */
MATCH static void Area_MyriaRoomSpawnLinkedActorA1(void) {
    AREA_SPAWN_LINKED_ACTOR(0xA1);
}

/* func_801F4594 */
MATCH static void Area_MyriaRoomStepByScript(void) {
    Actor* work;
    Actor* other;
    u8*    record;

    record = PSX_UNPACK_ADDR(u8, g_GameState->u.field.index);
    record += g_ScriptState->cursor;
    if (g_ScriptVars[0] < record[2]) {
        work = SELF(Actor);
        work->pos.x.fixed += g_AreaMyriaRoomShakeOffsets[work->counter & 0xF] << 11;
        work->pos.y.fixed -= g_AreaMyriaRoomShakeOffsets[work->counter & 0xF] << 11;
        work->counter--;
        g_GameState->u.field.slide_counter -= 2;
    } else {
        other = SELF(Actor);
        other->pos.x.fixed &= ~0x7FFF;
        other->pos.y.fixed &= ~0x7FFF;
        g_ScriptState->cursor++;
    }
}

/* func_801F4688 */
MATCH static void Area_MyriaRoomSpawnAheadActor2(void) {
    AREA_SPAWN_AHEAD_ACTOR(2);
}

/* func_801F4810 */
MATCH static void Area_MyriaRoomTurnRightStep(void) {
    AreaLoad* bank;
    u8*       table;
    u8*       row;

    ACTOR_RUN_SCRIPT_ROW_STEP(SELF(Actor)->direction + 1);
}

static void Area_MyriaRoomSetPose(u8* pairs, s32 facing);
static void Area_MyriaRoomFadeTintUp(void);
static void Area_MyriaRoomFadeTintDown(void);

/* func_801F48EC */
MATCH static void Area_MyriaRoomTurnLeftStep(void) {
    AreaLoad* bank;
    u8*       table;
    u8*       row;

    ACTOR_RUN_SCRIPT_ROW_STEP(SELF(Actor)->direction - 1);
}

/* func_801F49C8 */
MATCH static void Area_MyriaRoomFaceAwayFromLeader(void) {
    AreaLoad* bank;
    u8**      table;
    u8*       row;
    u8        step;

    bank  = g_AreaLoads[g_GameArea.area_id];
    table = bank->scripts;
    row   = table[g_ScriptState->script_index];
    row += g_ScriptState->cursor;
    step = row[2];
    Area_MyriaRoomSetPose(g_AreaMyriaRoomPoseScripts[step], g_Game.members[0].facing ^ 0x4);
    g_ScriptState->cursor++;
}

/* func_801F4A5C */
MATCH static void Area_MyriaRoomSetPose(u8* pairs, s32 facing) {
    u8 offset;

    offset                 = facing * 2;
    SELF(Actor)->direction = facing;
    Script_Select(pairs[offset]);
    SELF(Actor)->mirror = pairs[offset + 1];
}

/* func_801F4AB4 */
MATCH static void Area_MyriaRoomUpdateFade(void) {
    Callback table[AREA174_ENTRIES_COUNT] = {Area_MyriaRoomFadeTintUp, Area_MyriaRoomFadeTintDown};

    table[SELF(Actor)->vars[1]]();
}

/* func_801F4B0C */
MATCH static void Area_MyriaRoomFadeTintUp(void) {
    Actor* work;

    COORD_INT(SELF(Actor)->pos.z) += 8;
    if (g_PaletteFades[g_CurrentActor->fade_slot].offset.r < 30) {
        g_PaletteFades[g_CurrentActor->fade_slot].offset.r += 2;
        g_PaletteFades[g_CurrentActor->fade_slot].offset.g += 2;
        g_PaletteFades[g_CurrentActor->fade_slot].offset.b += 2;
    } else {
        SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(Actor)->tint.rgb.flags = 1;
        work                        = SELF(Actor);
        work->tint.delta.r = work->tint.delta.g = work->tint.delta.b = -0x40;
        SELF(Actor)->vars[1]                                         = 1;
    }
    g_ScriptState->cursor -= 2;
}

/* func_801F4C68 */
MATCH static void Area_MyriaRoomFadeTintDown(void) {
    Actor* work;
    s8     shade;

    work = SELF(Actor);
    COORD_INT(work->pos.z) += 8;
    shade = work->tint.delta.r;
    if (shade != -0x80) {
        work->tint.delta.r = shade - 4;
        SELF(Actor)->tint.rgb.g -= 4;
        SELF(Actor)->tint.rgb.b -= 4;
        g_ScriptState->cursor -= 2;
    } else {
        work->header.flags |= ACTOR_FLAG_HIDDEN;
        SELF(Actor)->vars[1] = 0;
    }
}

/* func_801F4D1C */
MATCH static void Area_PaletteFreeOnAreaChange(void) {
    if (g_GameRequest == GAME_REQUEST_AREA_CHANGE) {
        GFX_PaletteFreeSlotOwner(g_Self);
    }
}

/* func_801F4D54 */
MATCH static void Area_MyriaRoomLoadStagePalette(void) {
    GFX_PaletteLoad((SELF(Actor)->vars[2] << 6) + GAME_PALETTE_STAGE, 1);
}

/* func_801F4D90 */
MATCH static void Area_MyriaRoomSpawnLinkedActorA3(void) {
    AREA_SPAWN_LINKED_ACTOR(0xA3);
}

/* func_801F4F28 */
MATCH static void Area_WaitEMI(void) {
    if (!EMI_IsReady()) {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F4F6C */
MATCH static void Area_AnswerPickStep(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_ScenarioState.sub_step = 0x1E;
    } else {
        g_ScenarioState.sub_step = 0xA;
    }
}

/* func_801F4F9C */
MATCH static void Area_DoNothing(void) {
}

/* func_801F4FA4 */
MATCH s32 Area_ReturnZero(void) {
    return 0;
}

/* D_801F4FAC */
PORT(const)
Callback g_AreaMyriaRoomParticleModeHandlers[AREA174_MYRIA_ROOM_PARTICLE_MODE_HANDLERS_COUNT] = {
    Area_MyriaRoomParticlesStop, Area_MyriaRoomParticlesEmit, Area_MyriaRoomParticlesEmitOn, Area_MyriaRoomShotsRun};

/* D_801F4FBC */
PORT(const)
Callback g_AreaMyriaRoomCellLiftStepHandlers[AREA174_MYRIA_ROOM_CELL_LIFT_STEP_HANDLERS_COUNT] = {
    Area_MyriaRoomCellLiftPlace, Area_ActorAdvanceWhenPartyNear, Area_SlideScreenX, Area_ActorAdvanceWhenPartyAway,
    Area_SlideScreenDown16};

/* D_801F4FD0 */
u8 g_AreaMyriaRoomCellLiftParams[AREA174_MYRIA_ROOM_CELL_LIFT_PARAMS_BYTES] ALIGNED(4) = {
    128, 253, 128, 252, 0, 2, 128, 1, 29, 1, 128, 1, 9, 1, 96, 21, 51, 1, 15, 39};
/* D_801F4FE4 */
u8 g_AreaMyriaRoomScreenScales[AREA174_MYRIA_ROOM_SCREEN_SCALES_BYTES] ALIGNED(4) = {1, 255, 194, 206};

u8 g_AreaExits[AREA174_EXITS_BYTES] = {51,  1, 173, 0, 128, 17, 0,  96, 0,   2, 1, 0,  15,  39, 174, 0, 0, 13,
                                       128, 7, 1,   2, 7,   0,  14, 7,  174, 0, 0, 16, 128, 39, 1,   2, 3, 0};

u8 g_AreaSetupStream[AREA174_SETUP_STREAM_BYTES] = {
    240, 8,   0,   240, 0,   15,  241, 2,   9,   0,   2,   244, 0,   1,   1,   5,   48,  5,   4,   4,   2,   0,   88,
    0,   1,   3,   1,   2,   244, 0,   1,   1,   5,   79,  0,   28,  4,   2,   0,   88,  0,   5,   3,   241, 2,   5,
    0,   2,   244, 0,   1,   1,   0,   36,  0,   54,  4,   2,   0,   73,  0,   10,  4,   253, 241, 2,   6,   0,   2,
    244, 0,   1,   1,   0,   36,  0,   54,  4,   2,   0,   72,  0,   10,  5,   254, 254, 0,   2,   97,  0,   3,   3,
    5,   47,  5,   39,  4,   2,   0,   73,  255, 255, 2,   253, 241, 2,   10,  0,   2,   97,  0,   3,   3,   5,   47,
    5,   39,  4,   2,   0,   72,  255, 255, 11,  0,   3,   4,   0,   3,   3,   0,   50,  0,   41,  4,   2,   0,   72,
    255, 255, 12,  0,   3,   7,   0,   3,   3,   5,   51,  5,   41,  4,   2,   0,   72,  255, 255, 13,  0,   3,   8,
    0,   3,   3,   5,   53,  5,   40,  4,   2,   0,   88,  255, 255, 14,  103, 4,   3,   3,   5,   51,  5,   37,  4,
    2,   0,   64,  0,   0,   15,  1,   103, 2,   3,   3,   5,   51,  5,   39,  4,   2,   0,   64,  0,   0,   16,  2,
    253, 241, 2,   11,  0,   2,   97,  0,   3,   3,   5,   47,  5,   39,  4,   2,   0,   72,  255, 255, 17,  0,   3,
    4,   0,   3,   3,   0,   50,  0,   41,  4,   2,   0,   72,  255, 255, 18,  0,   3,   7,   0,   3,   3,   5,   51,
    5,   41,  4,   2,   0,   72,  255, 255, 19,  0,   3,   8,   0,   3,   3,   5,   53,  5,   40,  4,   2,   0,   216,
    255, 255, 20,  103, 4,   3,   3,   5,   51,  5,   37,  4,   2,   0,   64,  0,   0,   21,  1,   103, 2,   3,   3,
    5,   51,  5,   39,  4,   2,   0,   64,  0,   0,   22,  2,   253, 241, 2,   19,  0,   2,   97,  0,   3,   3,   5,
    47,  5,   39,  4,   2,   0,   72,  255, 255, 33,  241, 2,   13,  0,   3,   4,   0,   3,   3,   5,   52,  5,   41,
    4,   2,   0,   72,  128, 1,   24,  253, 0,   3,   4,   0,   3,   3,   5,   52,  5,   41,  4,   2,   0,   72,  128,
    6,   29,  254, 241, 2,   14,  0,   3,   7,   0,   3,   3,   5,   54,  5,   41,  4,   2,   0,   72,  128, 2,   25,
    253, 0,   3,   7,   0,   3,   3,   5,   54,  5,   41,  4,   2,   0,   72,  128, 6,   30,  254, 0,   3,   8,   0,
    3,   3,   0,   52,  0,   39,  4,   2,   0,   88,  128, 3,   26,  241, 2,   16,  103, 4,   3,   3,   5,   54,  5,
    37,  4,   2,   0,   64,  128, 4,   27,  1,   253, 103, 4,   3,   3,   5,   54,  5,   37,  4,   2,   0,   64,  0,
    74,  31,  1,   254, 241, 2,   15,  103, 2,   3,   3,   5,   54,  5,   39,  4,   2,   0,   66,  128, 5,   28,  2,
    253, 103, 2,   3,   3,   5,   54,  5,   39,  4,   2,   0,   66,  0,   71,  32,  2,   254, 253, 254, 254, 254, 254,
    183, 5,   64,  0,   35,  4,   2,   0,   128, 0,   1,   0,   255, 255, 254, 224, 24,  0,   0,   0,   0,   93,  224,
    24,  0,   1,   0,   1,   93,  254, 240, 8,   1,   240, 0,   15,  0,   2,   244, 0,   1,   1,   5,   8,   5,   7,
    4,   2,   0,   88,  128, 0,   3,   254, 254, 255, 0,   0};

u8 g_AreaScript0[AREA174_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA174_SCRIPT_1_BYTES] = {172, 0,  214, 10, 0,   244, 6,   0, 0, 173, 24, 178, 4,  243, 7,   8, 8, 0,
                                            172, 32, 173, 0,  178, 4,   243, 3, 8, 6,   0,  1,   64, 0,   255, 0, 0, 0};

u8 g_AreaScript2[AREA174_SCRIPT_2_BYTES] = {
    3,   0,   14,  0,   1,   1,   244, 15,  0,  0, 192, 0,   0,   0,   1,  197, 129, 198, 128, 128, 128, 218, 10,
    0,   222, 17,  4,   23,  3,   64,  1,   64, 0, 10,  1,   235, 222, 6,  95,  95,  95,  95,  3,   7,   2,   1,
    162, 161, 26,  3,   7,   0,   1,   3,   7,  1, 1,   162, 161, 29,  3,  7,   0,   1,   162, 161, 33,  3,   7,
    2,   1,   84,  3,   7,   0,   1,   84,  3,  7, 1,   1,   84,  3,   7,  0,   1,   84,  2,   236, 1,   227, 15,
    95,  95,  222, 8,   4,   1,   253, 3,   7,  5, 1,   238, 88,  227, 16, 95,  95,  222, 8,   11,  1,   253, 3,
    7,   0,   1,   238, 162, 161, 42,  3,   7,  2, 1,   82,  3,   7,   0,  1,   82,  3,   7,   1,   1,   82,  3,
    7,   0,   1,   82,  2,   236, 1,   227, 19, 3, 7,   3,   1,   82,  88, 227, 20,  162, 222, 1,   255, 0};

u8 g_AreaScript3[AREA174_SCRIPT_3_BYTES] = {3, 3, 255, 0};

u8 g_AreaScript4[AREA174_SCRIPT_4_BYTES] = {161, 10, 3, 4, 235, 95, 95, 162, 227, 7, 162, 255};

u8 g_AreaScript5[AREA174_SCRIPT_5_BYTES] = {3, 3, 218, 227, 8, 3, 5, 159, 160, 0, 230, 0};

u8 g_AreaScript6[AREA174_SCRIPT_6_BYTES] = {161, 25,  145, 0,   40,  227, 11, 162, 161, 33,  97,  82,
                                            162, 161, 40,  200, 5,   2,   14, 75,  0,   0,   253, 82,
                                            14,  76,  0,   0,   238, 95,  95, 227, 18,  162, 255, 0};

u8 g_AreaScript7[AREA174_SCRIPT_7_BYTES] = {161, 31, 98,  82,  228, 82,  161, 34,  97,  82, 162, 161,
                                            37,  99, 82,  228, 82,  100, 82,  228, 82,  2,  248, 1,
                                            227, 17, 162, 161, 39,  97,  82,  162, 255, 0,  0,   0};

u8 g_AreaScript8[AREA174_SCRIPT_8_BYTES] = {161, 28, 148, 5, 30, 227, 12, 162, 161, 36, 14, 4, 0, 0, 255, 0};

u8 g_AreaScript9[AREA174_SCRIPT_9_BYTES] = {161, 28, 148, 5,  35, 161, 35,  14, 2,  0, 0, 82, 162, 161, 38,  14,
                                            4,   0,  0,   82, 88, 162, 161, 41, 14, 2, 0, 0,  95,  95,  162, 255};

u8 g_AreaScript10[AREA174_SCRIPT_10_BYTES] = {161, 36, 14, 6, 1, 0, 255, 0};

u8 g_AreaScript11[AREA174_SCRIPT_11_BYTES] = {
    3,   0,   14, 3,   1,   1,   244, 10, 0, 0,  161, 2,   3,   7,   0,   1,   82,  88,  3,  7,   2,   1, 82, 227,
    23,  3,   7,  0,   1,   82,  222, 8,  4, 1,  253, 3,   7,   5,   1,   238, 162, 227, 24, 162, 222, 8, 11, 1,
    253, 3,   7,  0,   1,   238, 82,  3,  7, 1,  1,   162, 161, 6,   3,   7,   2,   1,   82, 3,   7,   0, 1,  82,
    3,   7,   1,  1,   82,  3,   7,   0,  1, 82, 2,   236, 1,   162, 227, 27,  162, 161, 9,  3,   7,   1, 1,  95,
    95,  227, 28, 162, 161, 12,  3,   7,  0, 1,  82,  227, 29,  162, 222, 1,   255, 0,   0,  0};

u8 g_AreaScript12[AREA174_SCRIPT_12_BYTES] = {14, 4, 0, 0, 255, 0, 0, 0};

u8 g_AreaScript13[AREA174_SCRIPT_13_BYTES] = {
    14, 2,   0,   0, 161, 1, 14, 4,   0,   0,   82, 162, 161, 3,  14,  0,  0,  0,  82, 161, 5,   145, 0, 40,  227, 25,
    95, 95,  14,  4, 0,   0, 82, 14,  0,   0,   0,  82,  14,  5,  0,   0,  82, 14, 0,  0,   0,   82,  2, 236, 1,   227,
    26, 162, 161, 8, 147, 0, 40, 159, 162, 161, 10, 149, 0,   40, 159, 14, 3,  0,  0,  82,  162, 255, 0, 0};

u8 g_AreaScript14[AREA174_SCRIPT_14_BYTES] = {14, 6, 1, 0, 255, 0, 0, 0};

u8 g_AreaScript15[AREA174_SCRIPT_15_BYTES] = {97,  218, 227, 21, 95,  95,  14,  90,  0,   0,   253, 14,  91,  0,   0,
                                              253, 14,  92,  0,  0,   253, 14,  78,  0,   0,   238, 227, 22,  162, 161,
                                              4,   148, 5,   40, 161, 7,   228, 82,  200, 5,   2,   161, 11,  99,  82,
                                              228, 82,  100, 82, 228, 82,  2,   248, 1,   200, 7,   130, 162, 255, 0};

u8 g_AreaScript16[AREA174_SCRIPT_16_BYTES] = {97, 161, 12, 97, 255, 0, 0, 0};

u8 g_AreaScript17[AREA174_SCRIPT_17_BYTES] = {
    3,   0,   14,  7,   1,   1,   244, 10,  0,   0,   161, 16,  222, 8,   12,  1,   253, 3,   7,   5,   1,   238, 95,
    95,  222, 8,   11,  1,   253, 3,   7,   0,   1,   238, 95,  95,  227, 42,  187, 0,   0,   100, 16,  162, 185, 0,
    0,   161, 19,  95,  95,  3,   7,   2,   1,   82,  3,   7,   0,   1,   82,  3,   7,   1,   1,   82,  3,   7,   0,
    1,   82,  2,   236, 1,   227, 43,  162, 161, 21,  162, 222, 9,   192, 32,  32,  32,  0,   82,  205, 159, 162, 161,
    27,  222, 9,   192, 32,  32,  32,  0,   82,  205, 159, 162, 161, 32,  3,   7,   2,   1,   82,  3,   7,   0,   1,
    82,  3,   7,   1,   1,   82,  3,   7,   0,   1,   82,  2,   236, 1,   161, 34,  222, 9,   192, 32,  32,  32,  0,
    82,  205, 159, 162, 161, 37,  3,   7,   2,   1,   82,  3,   7,   0,   1,   82,  3,   7,   1,   1,   82,  3,   7,
    0,   1,   82,  2,   236, 1,   227, 46,  222, 9,   192, 32,  32,  32,  0,   82,  205, 159, 162, 161, 54,  3,   7,
    2,   1,   82,  3,   7,   0,   1,   82,  3,   7,   1,   1,   82,  3,   7,   0,   1,   82,  2,   236, 1,   162, 161,
    61,  222, 8,   4,   1,   253, 3,   7,   5,   1,   238, 227, 51,  162, 161, 64,  222, 8,   11,  1,   253, 3,   7,
    0,   1,   238, 95,  95,  227, 53,  162, 161, 66,  3,   7,   2,   1,   82,  3,   7,   0,   1,   82,  3,   7,   1,
    1,   82,  3,   7,   0,   1,   82,  2,   236, 1,   227, 54,  162, 161, 68,  222, 8,   4,   1,   253, 3,   7,   5,
    1,   238, 88,  222, 8,   6,   1,   253, 3,   7,   7,   1,   238, 227, 55,  95,  222, 8,   12,  1,   253, 3,   7,
    5,   1,   238, 95,  227, 56,  222, 8,   11,  1,   253, 3,   7,   0,   1,   238, 95,  227, 57,  3,   7,   2,   1,
    82,  3,   7,   0,   1,   82,  3,   7,   1,   1,   82,  3,   7,   0,   1,   82,  2,   236, 1,   227, 58,  95,  95,
    162, 244, 9,   0,   32,  14,  8,   1,   0,   162, 227, 59,  88,  14,  9,   1,   0,   162, 161, 0,   134, 23,  255};

u8 g_AreaScript18[AREA174_SCRIPT_18_BYTES] = {
    14,  4,   0,   0,   161, 1,   95, 95,  95, 95,  227, 31, 95,  95,  14,  5,   0,   0,   82,  14,  0,   0,   0,
    82,  14,  6,   0,   0,   82,  14, 0,   0,  0,   82,  2,  236, 1,   227, 32,  162, 161, 4,   14,  5,   0,   0,
    82,  14,  0,   0,   0,   82,  14, 6,   0,  0,   82,  14, 0,   0,   0,   82,  2,   236, 1,   14,  7,   0,   0,
    253, 227, 34,  162, 161, 6,   14, 1,   0,  0,   82,  14, 0,   1,   0,   82,  236, 227, 35,  14,  5,   1,   0,
    82,  14,  0,   1,   0,   82,  14, 6,   1,  0,   82,  14, 0,   1,   0,   82,  2,   236, 1,   217, 236, 14,  1,
    0,   0,   82,  14,  0,   0,   0,  82,  14, 4,   0,   0,  82,  162, 161, 14,  14,  7,   0,   0,   253, 162, 227,
    41,  95,  95,  95,  95,  95,  95, 95,  95, 162, 161, 24, 14,  0,   0,   0,   82,  14,  1,   0,   0,   82,  14,
    0,   1,   0,   82,  14,  2,   1,  0,   82, 145, 0,   40, 159, 162, 161, 29,  14,  3,   1,   0,   82,  145, 0,
    40,  159, 161, 31,  14,  3,   1,  0,   82, 14,  3,   1,  0,   82,  14,  3,   1,   0,   82,  14,  3,   1,   0,
    82,  2,   236, 1,   162, 161, 33, 149, 0,  30,  14,  2,  1,   0,   82,  14,  0,   1,   0,   82,  14,  1,   0,
    0,   82,  14,  0,   0,   0,   82, 162, 14, 8,   0,   0,  253, 161, 35,  222, 10,  159, 162, 14,  0,   0,   0,
    13,  52,  128, 41,  128, 192, 32, 32,  32, 0,   161, 47, 235, 194, 1,   1,   1,   2,   252, 31,  205, 162, 161,
    49,  145, 0,   40,  159, 14,  1,  0,   0,  82,  14,  0,  1,   0,   82,  162, 161, 51,  14,  1,   0,   0,   82,
    14,  0,   0,   0,   82,  227, 47, 14,  1,  0,   0,   82, 14,  0,   1,   0,   82,  162, 148, 5,   40,  159, 162,
    161, 55,  14,  1,   0,   0,   82, 14,  0,  0,   0,   82, 14,  4,   0,   0,   82,  162, 161, 70,  14,  0,   0,
    0,   82,  161, 0,   226, 128, 1,  134, 24, 255, 0};

u8 g_AreaScript19[AREA174_SCRIPT_19_BYTES] = {
    14,  2,   0,  0,  161, 13,  14,  6,   0,   0,   253, 95,  95,  227, 40,  162, 161, 18,  148, 5,  35,  159, 162, 161,
    25,  14,  0,  0,  0,   82,  14,  1,   0,   0,   82,  14,  0,   1,   0,   82,  14,  4,   1,   0,  82,  14,  0,   1,
    0,   82,  14, 5,  1,   0,   82,  14,  0,   1,   0,   82,  162, 227, 44,  162, 161, 28,  149, 0,  40,  14,  1,   0,
    0,   82,  14, 0,  0,   0,   82,  162, 222, 10,  159, 162, 13,  54,  128, 41,  128, 192, 32,  32, 32,  0,   161, 47,
    235, 194, 1,  1,  1,   2,   252, 31,  205, 161, 49,  145, 0,   40,  159, 161, 52,  148, 5,   40, 159, 161, 57,  14,
    2,   0,   0,  82, 162, 161, 70,  14,  0,   0,   0,   82,  226, 128, 2,   161, 0,   134, 25,  255};

u8 g_AreaScript20[AREA174_SCRIPT_20_BYTES] = {
    14,  6,  1,  0,  161, 39, 14,  9,  0,   1,  19,  14,  2,   0,   0,   162, 192, 32,  32,  32,  0,   82,  205, 162,
    161, 42, 14, 3,  0,   0,  161, 46, 222, 12, 159, 162, 161, 53,  14,  2,   0,   0,   82,  14,  0,   0,   0,   82,
    14,  1,  0,  0,  82,  14, 0,   1,  0,   82, 227, 48,  162, 161, 60,  88,  227, 49,  222, 20,  180, 121, 14,  7,
    1,   0,  82, 14, 0,   1,  0,   82, 88,  14, 4,   1,   0,   82,  14,  0,   1,   0,   82,  14,  5,   1,   0,   82,
    14,  0,  1,  0,  82,  2,  236, 1,  227, 50, 95,  95,  162, 161, 62,  14,  4,   1,   0,   82,  14,  0,   1,   0,
    82,  14, 5,  1,  0,   82, 14,  0,  1,   0,  82,  2,   236, 1,   14,  8,   1,   0,   82,  227, 52,  162, 161, 65,
    14,  7,  1,  0,  82,  14, 0,   1,  0,   82, 95,  95,  162, 211, 226, 128, 3,   161, 0,   134, 26,  255, 0,   0};

u8 g_AreaScript21[AREA174_SCRIPT_21_BYTES] = {
    97,  161, 2,   100, 161, 8,   97,  84,  14,  90,  0,   0,   253, 14,  91,  0,   0,  253, 227, 36, 14,  92,
    0,   0,   253, 99,  82,  228, 82,  100, 82,  228, 82,  2,   248, 1,   162, 227, 37, 162, 14,  80, 0,   0,
    253, 161, 22,  149, 10,  30,  161, 23,  222, 10,  159, 162, 228, 13,  54,  128, 37, 128, 192, 32, 32,  32,
    0,   161, 47,  235, 194, 1,   1,   1,   2,   252, 31,  205, 161, 49,  145, 0,   40, 159, 161, 52, 148, 5,
    40,  159, 161, 59,  97,  82,  162, 161, 70,  228, 226, 128, 4,   161, 0,   134, 27, 255, 0,   0};

u8 g_AreaScript22[AREA174_SCRIPT_22_BYTES] = {
    97,  161, 2,  100, 161, 8,  97,  161, 11,  99,  82,  228, 82,  100, 82,  228, 82,  2,   248, 1,   161, 12,  14,
    82,  0,   0,  253, 161, 30, 147, 0,   45,  159, 162, 161, 38,  222, 19,  161, 41,  13,  54,  128, 39,  128, 72,
    228, 161, 43, 235, 95,  95, 160, 44,  161, 44,  153, 0,   40,  159, 161, 48,  148, 5,   45,  159, 162, 161, 52,
    148, 5,   40, 159, 161, 58, 97,  82,  162, 161, 70,  228, 226, 128, 5,   161, 0,   134, 28,  255, 0,   0,   0};

u8 g_AreaScript23[AREA174_SCRIPT_23_BYTES] = {10, 0,  80, 6,  20, 3,  64, 0,   64, 1,  10, 1,   4,  20,
                                              3,  64, 2,  64, 3,  10, 2,  134, 34, 10, 3,  134, 35, 0};

u8 g_AreaScript24[AREA174_SCRIPT_24_BYTES] = {255, 222, 15, 0,   227, 61, 162, 161, 2,   222, 14, 7,   0,  14,
                                              5,   0,   0,  82,  14,  0,  0,   0,   82,  14,  6,  0,   0,  82,
                                              14,  0,   0,  0,   82,  2,  236, 1,   222, 15,  0,  227, 63, 222,
                                              14,  7,   0,  226, 128, 6,  160, 0,   240, 134, 29, 0,   0,  0};

u8 g_AreaScript25[AREA174_SCRIPT_25_BYTES] = {
    255, 222, 15, 1, 227, 65, 162, 161, 2, 222, 13, 7,   1,   14,  4,   0,   0,   82,  14,  0,   0,   0,   82,
    14,  5,   0,  0, 82,  14, 0,   0,   0, 82,  2,  236, 1,   222, 15,  1,   227, 66,  162, 161, 4,   222, 13,
    7,   1,   14, 3, 0,   0,  82,  14,  0, 0,   0,  82,  227, 67,  226, 128, 6,   160, 0,   240, 134, 30};

u8 g_AreaScript26[AREA174_SCRIPT_26_BYTES] = {255, 222, 15, 2, 227, 60, 226, 128, 3, 14, 0, 1, 0, 72, 240, 11};

u8 g_AreaScript27[AREA174_SCRIPT_27_BYTES] = {255, 224, 72, 162, 161, 2,   99,  82, 228, 82,  100, 82, 228, 82, 2, 248,
                                              1,   227, 73, 200, 7,   130, 160, 0,  240, 226, 0,   74, 134, 31, 0, 0};

u8 g_AreaScript28[AREA174_SCRIPT_28_BYTES] = {255, 227, 69,  98,  82,  228, 82, 88,  227, 70,
                                              200, 7,   130, 162, 226, 0,   71, 134, 32,  0};

u8 g_AreaScript29[AREA174_SCRIPT_29_BYTES] = {255, 222, 15, 0, 227, 64, 14, 0, 0, 0, 72, 226, 128, 6, 240, 11};

u8 g_AreaScript30[AREA174_SCRIPT_30_BYTES] = {255, 222, 15, 1, 227, 68, 14, 0, 0, 0, 72, 226, 128, 6, 240, 11};

u8 g_AreaScript31[AREA174_SCRIPT_31_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript32[AREA174_SCRIPT_32_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript33[AREA174_SCRIPT_33_BYTES] = {3, 0, 218, 14, 9, 1, 0, 134, 23, 0, 0, 0};

u8 g_AreaScript34[AREA174_SCRIPT_34_BYTES] = {
    14,  8,   1,   0,   95,  95,  227, 81, 162, 161, 22, 192, 0,   0,  0,   1,   193, 1,   1,  1,   2,   252, 31,
    244, 9,   64,  8,   14,  0,   1,   1,  244, 10,  0,  24,  194, 1,  1,   1,   2,   252, 31, 162, 161, 24,  88,
    222, 8,   4,   1,   253, 3,   7,   5,  1,   238, 88, 222, 8,   6,  1,   253, 3,   7,   7,  1,   238, 95,  95,
    227, 83,  162, 161, 26,  222, 8,   12, 1,   253, 3,  7,   5,   1,  238, 222, 8,   11,  1,  253, 3,   7,   0,
    1,   238, 162, 161, 28,  3,   7,   3,  1,   227, 84, 162, 161, 30, 222, 16,  162, 222, 1,  230};

u8 g_AreaScript35[AREA174_SCRIPT_35_BYTES] = {
    14,  8,  1,   0,  227, 89,  162, 161, 32, 14,  9,  1,   0,   227, 90,  162, 95, 95,  227, 91,  162,
    136, 14, 0,   1,  1,   244, 10,  0,   0,  161, 35, 222, 20,  135, 184, 0,   0,  100, 16,  227, 92,
    95,  95, 3,   7,  2,   1,   82,  3,   7,  0,   1,  82,  3,   7,   1,   1,   82, 3,   7,   0,   1,
    82,  2,  236, 1,  227, 93,  162, 161, 37, 222, 8,  4,   1,   253, 3,   7,   5,  1,   238, 95,  95,
    227, 94, 222, 8,  11,  1,   253, 3,   7,  0,   1,  238, 162, 161, 39,  3,   7,  2,   1,   82,  3,
    7,   0,  1,   82, 3,   7,   1,   1,   82, 3,   7,  0,   1,   82,  2,   236, 1,  162, 227, 96,  162,
    161, 43, 145, 0,  48,  161, 44,  3,   7,  2,   1,  82,  3,   7,   0,   1,   82, 3,   7,   1,   1,
    82,  3,  7,   0,  1,   82,  2,   236, 1,  227, 98, 162, 222, 2,   222, 1,   255};

u8 g_AreaScript36[AREA174_SCRIPT_36_BYTES] = {
    13, 51, 128, 39, 128, 135, 162, 227, 97, 95,  95, 162, 161, 45, 14, 4,  1,  0,   82,  14, 0,   1,   0,  82,
    14, 5,  1,   0,  82,  14,  0,   1,   0,  82,  2,  236, 1,   14, 8,  1,  0,  82,  227, 99, 162, 161, 47, 14,
    0,  1,  0,   82, 95,  95,  187, 0,   0,  100, 16, 227, 100, 95, 95, 95, 95, 185, 0,   0,  162, 255, 0,  0};

u8* g_AreaScripts[AREA174_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13,
    g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17, g_AreaScript18, g_AreaScript19, g_AreaScript20,
    g_AreaScript21, g_AreaScript22, g_AreaScript23, g_AreaScript24, g_AreaScript25, g_AreaScript26, g_AreaScript27,
    g_AreaScript28, g_AreaScript29, g_AreaScript30, g_AreaScript31, g_AreaScript32, g_AreaScript33, g_AreaScript34,
    g_AreaScript35, g_AreaScript36};

u8 g_AreaScript14_0[AREA174_SCRIPT_14_0_BYTES] = {243, 0, 1, 2, 0, 0, 0, 0};

u8 g_AreaScript14_1[AREA174_SCRIPT_14_1_BYTES] = {195, 3, 4, 4};

u8 g_AreaScript14_2[AREA174_SCRIPT_14_2_BYTES] = {195, 5, 6, 7};

u8 g_AreaScript14_3[AREA174_SCRIPT_14_3_BYTES] = {195, 8, 9, 9};

u8 g_AreaScript14_4[AREA174_SCRIPT_14_4_BYTES] = {195, 10, 10, 10};

u8 g_AreaScript14_5[AREA174_SCRIPT_14_5_BYTES] = {195, 11, 12, 13};

u8 g_AreaScript14_6[AREA174_SCRIPT_14_6_BYTES] = {195, 14, 15, 16};

u8 g_AreaScript14_7[AREA174_SCRIPT_14_7_BYTES] = {3, 7, 128, 128, 17, 18, 19, 0};

u8 g_AreaScript14_8[AREA174_SCRIPT_14_8_BYTES] = {1, 7, 20, 0};

u8 g_AreaScript14_9[AREA174_SCRIPT_14_9_BYTES] = {1, 7, 21, 0};

u8 g_AreaScript14_10[AREA174_SCRIPT_14_10_BYTES] = {49, 7, 22, 2};

u8 g_AreaScript14_11[AREA174_SCRIPT_14_11_BYTES] = {1, 7, 23, 0};

u8 g_AreaScript14_12[AREA174_SCRIPT_14_12_BYTES] = {1, 7, 24, 0};

u8 g_AreaScript14_13[AREA174_SCRIPT_14_13_BYTES] = {1, 7, 25, 0};

u8 g_AreaScript14_14[AREA174_SCRIPT_14_14_BYTES] = {1, 7, 26, 0};

u8 g_AreaScript14_15[AREA174_SCRIPT_14_15_BYTES] = {1, 7, 27, 0};

u8 g_AreaScript14_16[AREA174_SCRIPT_14_16_BYTES] = {1, 7, 28, 0};

u8 g_AreaScript14_17[AREA174_SCRIPT_14_17_BYTES] = {1, 7, 29, 0};

u8 g_AreaScript14_18[AREA174_SCRIPT_14_18_BYTES] = {1, 7, 30, 0};

u8 g_AreaScript14_19[AREA174_SCRIPT_14_19_BYTES] = {51, 7, 8, 2, 31, 32, 33, 3};

u8 g_AreaScript14_20[AREA174_SCRIPT_14_20_BYTES] = {51, 7, 8, 2, 34, 35, 36, 4};

u8 g_AreaScript14_21[AREA174_SCRIPT_14_21_BYTES] = {72,  248, 7,   0,   0,   32, 72,  172, 8, 95, 95,
                                                    172, 16,  173, 32,  248, 4,  247, 58,  0, 35, 0,
                                                    32,  7,   133, 219, 172, 0,  216, 0,   0, 0};

u8 g_AreaScript14_22[AREA174_SCRIPT_14_22_BYTES] = {130, 248, 7,   0,  1, 1,  72, 173, 8, 131, 173, 32,
                                                    248, 4,   247, 58, 0, 35, 0,  32,  7, 219, 239, 0};

u8 g_AreaScript14_23[AREA174_SCRIPT_14_23_BYTES] = {130, 248, 7,   0,  2, 1,  72, 173, 8, 131, 173, 32,
                                                    248, 4,   247, 58, 0, 35, 0,  32,  7, 219, 239, 0};

u8 g_AreaScript14_24[AREA174_SCRIPT_14_24_BYTES] = {161, 1, 140, 145, 159, 162, 200, 2, 2, 227, 2, 162, 255, 0, 0, 0};

u8 g_AreaScript14_25[AREA174_SCRIPT_14_25_BYTES] = {161, 2, 200, 2, 2, 255, 0, 0};

u8 g_AreaScript14_26[AREA174_SCRIPT_14_26_BYTES] = {13, 68, 0, 3, 128, 32, 218, 227, 4, 162, 161, 0, 240, 216, 0, 0};

u8 g_AreaScript14_27[AREA174_SCRIPT_14_27_BYTES] = {13, 66, 128, 3, 128, 32, 161, 0, 239, 0, 0, 0};

u8 g_AreaScript14_28[AREA174_SCRIPT_14_28_BYTES] = {13, 64, 128, 3, 128, 32, 161, 0, 239, 0, 0, 0};

u8 g_AreaScript14_29[AREA174_SCRIPT_14_29_BYTES] = {162, 72, 95, 95, 227, 6, 95, 95, 162, 161, 0, 240, 239, 0, 0, 0};

u8 g_AreaScript14_30[AREA174_SCRIPT_14_30_BYTES] = {72, 161, 0, 239};

u8 g_AreaScript14_31[AREA174_SCRIPT_14_31_BYTES] = {161, 11, 24, 255};

u8 g_AreaScript14_32[AREA174_SCRIPT_14_32_BYTES] = {13, 0, 0, 0, 0, 24, 130, 13, 37, 0, 58, 0, 131, 161, 0, 216};

u8 g_AreaScript14_33[AREA174_SCRIPT_14_33_BYTES] = {13, 0, 0, 0, 0, 24, 130, 13, 36, 0, 60, 0, 131, 161, 0, 239};

u8 g_AreaScript14_34[AREA174_SCRIPT_14_34_BYTES] = {13, 0, 0, 0, 0, 24, 130, 13, 38, 0, 60, 0, 131, 161, 0, 239};

u8 g_AreaScript14_35[AREA174_SCRIPT_14_35_BYTES] = {13, 0,   0,   0,   0,  72,  130, 13,  10, 0,
                                                    7,  128, 131, 227, 10, 160, 0,   216, 0,  0};

u8 g_AreaScript14_36[AREA174_SCRIPT_14_36_BYTES] = {13, 0, 0, 0, 0, 72, 130, 13, 12, 0, 5, 0, 131, 161, 0, 239};

u8 g_AreaScript14_37[AREA174_SCRIPT_14_37_BYTES] = {13, 0, 0, 0, 0, 72, 130, 13, 12, 0, 9, 0, 131, 161, 0, 239};

u8 g_AreaScript14_38[AREA174_SCRIPT_14_38_BYTES] = {76, 160, 15, 95, 162, 161, 19, 97, 84, 162, 255, 0};

u8 g_AreaScript14_39[AREA174_SCRIPT_14_39_BYTES] = {33,  200, 7,   2,  161, 16, 140, 145,
                                                    159, 162, 161, 19, 97,  84, 255, 0};

u8 g_AreaScript14_40[AREA174_SCRIPT_14_40_BYTES] = {59,  200, 7,  130, 161, 16,  140, 145,
                                                    159, 161, 19, 97,  84,  255, 0,   0};

u8 g_AreaScript14_41[AREA174_SCRIPT_14_41_BYTES] = {13, 50,  0,   39, 0,   72, 161, 28, 200, 5,  2,  161, 31,  227,
                                                    13, 162, 200, 7,  130, 95, 95,  97, 227, 14, 95, 95,  162, 255};

u8 g_AreaScript14_42[AREA174_SCRIPT_14_42_BYTES] = {160, 0, 13, 50, 0, 39, 0, 72, 97, 255, 0, 0};

u8 g_AreaScript14_43[AREA174_SCRIPT_14_43_BYTES] = {
    13,  50,  0,   39,  0,   72,  97,  161, 3,   227, 33,  100, 82,  162, 161, 5,   145, 0,   38,  159, 228, 200, 5,
    2,   162, 161, 7,   99,  82,  228, 82,  100, 82,  228, 82,  2,   248, 1,   162, 161, 9,   200, 2,   2,   161, 10,
    145, 0,   38,  227, 38,  88,  162, 200, 7,   2,   227, 39,  162, 200, 3,   130, 145, 0,   38,  159, 162, 200, 4,
    130, 161, 15,  200, 7,   130, 161, 17,  148, 5,   30,  159, 162, 161, 24,  200, 3,   130, 145, 0,   40,  161, 29,
    145, 0,   40,  161, 32,  200, 7,   130, 14,  73,  0,   0,   227, 45,  162, 161, 36,  95,  95,  162, 222, 11,  41,
    228, 200, 3,   130, 162, 161, 45,  145, 0,   40,  159, 162, 161, 50,  99,  82,  228, 82,  100, 82,  228, 82,  2,
    248, 1,   162, 161, 52,  148, 5,   30,  159, 161, 56,  200, 7,   2,   97,  82,  162, 161, 67,  145, 0,   40,  159,
    162, 161, 69,  149, 0,   40,  161, 71,  148, 5,   35,  159, 133, 160, 0,   216, 0,   0,   0};

u8 g_AreaScript14_44[AREA174_SCRIPT_14_44_BYTES] = {161, 1,   148, 5,  35, 159, 99, 82,  228, 82, 100, 82, 228, 82,
                                                    2,   248, 1,   95, 95, 227, 62, 162, 161, 0,  239, 0,  0,   0};

u8 g_AreaScript14_45[AREA174_SCRIPT_14_45_BYTES] = {161, 1,   148, 5, 35,  159, 162, 161, 3,   146, 0, 40,
                                                    159, 162, 161, 0, 147, 0,   40,  159, 239, 0,   0, 0};

u8 g_AreaScript14_46[AREA174_SCRIPT_14_46_BYTES] = {161, 1, 147, 0, 40, 159, 160, 0, 240, 239, 0, 0};

u8 g_AreaScript14_47[AREA174_SCRIPT_14_47_BYTES] = {161, 1, 145, 0, 40, 159, 162, 161, 0, 239, 0, 0};

u8 g_AreaScript14_48[AREA174_SCRIPT_14_48_BYTES] = {227, 75, 14, 15, 0, 1, 42, 72, 228, 239, 0, 0};

u8 g_AreaScript14_49[AREA174_SCRIPT_14_49_BYTES] = {72, 187, 0,   1, 100, 16, 227, 76,  185, 0,   1,
                                                    14, 86,  0,   0, 253, 95, 95,  227, 77,  162, 161,
                                                    2,  228, 178, 7, 227, 78, 255, 0,   0,   0};

u8 g_AreaScript14_50[AREA174_SCRIPT_14_50_BYTES] = {
    178, 13, 95,  95,  99, 82,  228, 82,  100, 82,  228, 82,  2,  248, 1,  227, 79,  95, 95,  14,  96,  0,   2,
    12,  95, 95,  227, 80, 160, 20,  161, 23,  228, 82,  227, 82, 97,  82, 162, 161, 25, 98,  82,  162, 161, 27,
    97,  82, 162, 192, 0,  0,   0,   1,   161, 29,  162, 193, 2,  2,   2,  2,   252, 15, 130, 255, 0,   0};

u8 g_AreaScript14_51[AREA174_SCRIPT_14_51_BYTES] = {
    217, 98,  82, 228, 82,  95,  95,  227, 85,  99,  82,  228, 82,  100, 82,  228, 82,  2,   248, 1,   95,  95,  227,
    86,  14,  73, 0,   0,   253, 95,  95,  227, 87,  95,  95,  145, 0,   40,  227, 88,  95,  95,  160, 30,  161, 31,
    148, 5,   35, 159, 162, 161, 33,  222, 11,  34,  178, 13,  177, 2,   14,  69,  0,   0,   253, 145, 0,   40,  159,
    88,  97,  82, 162, 161, 36,  99,  82,  228, 82,  100, 82,  228, 82,  2,   248, 1,   162, 161, 38,  148, 5,   35,
    159, 227, 95, 162, 161, 40,  99,  82,  228, 82,  100, 82,  228, 82,  2,   248, 3,   161, 41,  14,  96,  0,   0,
    253, 95,  95, 162, 161, 43,  149, 0,   40,  159, 228, 200, 3,   130, 161, 46,  149, 0,   40,  159, 200, 7,   130,
    162, 161, 48, 99,  82,  228, 82,  100, 82,  228, 82,  2,   248, 1,   162, 255, 0,   0};

u8 g_AreaScript14_52[AREA174_SCRIPT_14_52_BYTES] = {
    160, 0, 13, 53, 128, 38,  0,  14,  58, 0,   1,   244, 11, 64, 0,  233, 0,  0,   0, 0,   248, 0,  255, 0,   14,  56,
    0,   0, 40, 95, 95,  228, 82, 200, 7,  130, 162, 161, 2,  98, 82, 228, 82, 161, 5, 145, 0,   40, 159, 162, 255, 0};

u8 g_AreaScript14_53[AREA174_SCRIPT_14_53_BYTES] = {
    13, 53, 128, 40,  0,  14,  58,  0,   1,   244, 11,  64,  0,  233, 0,  0,   0,  0,   248, 0,   255, 0, 14,
    56, 0,  0,   40,  95, 95,  228, 82,  200, 7,   2,   161, 2,  99,  82, 146, 0,  38,  159, 162, 161, 5, 145,
    0,  40, 159, 161, 7,  148, 5,   35,  159, 227, 105, 100, 82, 228, 82, 99,  82, 228, 82,  2,   248, 1, 14,
    15, 0,  1,   42,  72, 228, 227, 106, 162, 161, 10,  100, 82, 228, 82, 99,  82, 228, 82,  2,   248, 1, 255};

u8 g_AreaScript14_54[AREA174_SCRIPT_14_54_BYTES] = {
    13, 51,  128, 39,  128, 14,  58,  0,   1,   244, 11,  64,  0,   233, 0,   0,   0,   0,   248, 0,   255, 0,  14,
    56, 0,   0,   40,  95,  95,  228, 82,  161, 1,   14,  65,  0,   0,   253, 227, 102, 228, 99,  82,  228, 82, 100,
    82, 228, 82,  95,  95,  14,  79,  0,   0,   227, 103, 162, 161, 4,   149, 0,   48,  159, 162, 161, 6,   14, 104,
    0,  1,   227, 104, 162, 161, 8,   201, 2,   14,  105, 0,   0,   253, 162, 192, 0,   0,   0,   0,   193, 2,  2,
    2,  2,   252, 15,  178, 6,   222, 18,  162, 194, 1,   1,   1,   2,   252, 31,  162, 255, 0,   0};

u8 g_AreaScript14_55[AREA174_SCRIPT_14_55_BYTES] = {160, 0, 13, 63,  0, 5, 0,   72,  161, 1,
                                                    242, 7, 21, 200, 5, 2, 162, 255, 0,   0};

u8 g_AreaScript14_56[AREA174_SCRIPT_14_56_BYTES] = {13, 61,  0, 4,   0, 72, 161, 1,  79,  79,
                                                    26, 161, 2, 200, 5, 2,  95,  95, 162, 255};

u8 g_AreaScript14_57[AREA174_SCRIPT_14_57_BYTES] = {13, 51, 128, 39, 128, 14, 105, 0, 2, 10, 222, 18, 201, 2, 255, 0};

u8* g_AreaScripts14[AREA174_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41,
    g_AreaScript14_42, g_AreaScript14_43, g_AreaScript14_44, g_AreaScript14_45, g_AreaScript14_46, g_AreaScript14_47,
    g_AreaScript14_48, g_AreaScript14_49, g_AreaScript14_50, g_AreaScript14_51, g_AreaScript14_52, g_AreaScript14_53,
    g_AreaScript14_54, g_AreaScript14_55, g_AreaScript14_56, g_AreaScript14_57};

u8 g_AreaCameraScript0[AREA174_CAMERA_SCRIPT_0_BYTES] = {232, 2, 250, 7, 4,   7, 0, 173, 24, 243,
                                                         7,   8, 9,   0, 250, 7, 4, 9,   0,  239};

u8 g_AreaCameraScript1[AREA174_CAMERA_SCRIPT_1_BYTES] = {
    68, 69,  162, 243, 7,   8,   15,  0,   162, 161, 23, 244, 9,  0,   64,  232, 5,   161, 24,
    13, 51,  128, 37,  128, 131, 162, 161, 27,  13,  50, 0,   41, 0,   131, 162, 161, 30,  13,
    51, 128, 39,  128, 131, 162, 161, 32,  13,  50,  0,  39,  0,  131, 239, 0,   0,   0};

u8 g_AreaCameraScript2[AREA174_CAMERA_SCRIPT_2_BYTES] = {
    244, 10, 0,  0,  161, 2,   243, 3,  4,  9, 0,   162, 161, 26,  243, 7,  4, 10, 0,   161, 38,  95,
    95,  95, 95, 95, 84,  243, 3,   16, 11, 0, 162, 161, 43,  243, 7,   10, 9, 0,  161, 44,  162, 239};

u8 g_AreaCameraScript3[AREA174_CAMERA_SCRIPT_3_BYTES] = {244, 11, 64, 0, 233, 0, 0, 0, 0, 248, 0, 255, 0, 239, 0, 0};

u8 g_AreaCameraScript4[AREA174_CAMERA_SCRIPT_4_BYTES] = {244, 8, 192, 0, 232, 2, 250, 1, 66, 8, 192, 162, 239, 0, 0, 0};

u8* g_AreaCameraScripts[AREA174_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2,
                                                         g_AreaCameraScript3, g_AreaCameraScript4};

u8 g_AreaSetupChain0[AREA174_SETUP_CHAIN_0_BYTES] = {241, 2,   7,   208, 0, 0,  9,   208, 8, 128,
                                                     5,   253, 208, 0,   0, 10, 254, 255, 0, 0};

u8 g_AreaSetupChain1[AREA174_SETUP_CHAIN_1_BYTES] = {208, 0, 255, 255, 208, 8, 128, 6, 255, 0, 0, 0};

u8 g_AreaSetupChain2[AREA174_SETUP_CHAIN_2_BYTES] = {208, 0, 255, 255, 208, 8, 128, 7, 255, 0, 0, 0};

u8 g_AreaSetupChain3[AREA174_SETUP_CHAIN_3_BYTES] = {208, 0, 255, 255, 208, 8, 128, 8, 255, 0, 0, 0};

u8 g_AreaSetupChain4[AREA174_SETUP_CHAIN_4_BYTES] = {208, 0, 255, 255, 208, 8, 128, 9, 255, 0, 0, 0};

u8 g_AreaSetupChain5[AREA174_SETUP_CHAIN_5_BYTES] = {208, 0, 255, 255, 208, 8, 128, 10, 255, 0, 0, 0};

u8 g_AreaSetupChain6[AREA174_SETUP_CHAIN_6_BYTES] = {208, 0, 255, 255, 208, 8, 128, 11, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA174_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3, g_AreaSetupChain4, g_AreaSetupChain5,
                                                   g_AreaSetupChain6};

PanelPiece g_AreaDefTarget0[AREA174_DEF_TARGET_0_COUNT] = {
    {0,
     {{64, 0, -128}, {64, -128, -128}, {176, 0, -128}, {176, -128, -128}},
     {0, 0, -ONE},
     {0x6B13, 0x7F13, 0x6B00, 0x7F00}},
    {0,
     {{176, -128, 0}, {176, 0, -32}, {176, -128, -128}, {176, 0, -128}},
     {ONE, 0, 0},
     {0x5227, 0x4E13, 0x4027, 0x4013}},
    {0,
     {{176, 0, -256}, {176, -128, -256}, {176, 0, -128}, {176, -128, -128}},
     {ONE, 0, 0},
     {0x5854, 0x5867, 0x6B54, 0x6B67}},
    {0,
     {{-64, 0, -128}, {-176, 0, -128}, {-64, -128, -128}, {-176, -128, -128}},
     {0, 0, -ONE},
     {0x6B27, 0x6B3B, 0x7F27, 0x7F3B}},
    {0,
     {{-176, 0, -256}, {-176, -128, -256}, {-176, 0, -128}, {-176, -128, -128}},
     {ONE, 0, 0},
     {0x6C54, 0x6C67, 0x7F54, 0x7F67}},
    {0,
     {{64, 128, -128}, {64, 0, -128}, {176, 128, -128}, {176, 0, -128}},
     {0, 0, -ONE},
     {0x5813, 0x6B13, 0x5800, 0x6B00}},
    {0,
     {{-64, 128, -128}, {-176, 128, -128}, {-64, 0, -128}, {-176, 0, -128}},
     {0, 0, -ONE},
     {0x5827, 0x583B, 0x6B27, 0x6B3B}},
    {0,
     {{-64, -128, -128}, {64, -128, -128}, {-64, 0, -128}, {64, 0, -128}},
     {0, 0, -ONE},
     {0x7F27, 0x7F13, 0x6B27, 0x6B13}},
    {0,
     {{176, -128, 0}, {176, -128, -128}, {64, -128, 0}, {64, -128, -128}},
     {0, -ONE, 0},
     {0x532C, 0x402C, 0x5340, 0x4040}},
    {0,
     {{-176, -128, 0}, {-64, -128, 0}, {-176, -128, -128}, {-64, -128, -128}},
     {0, -ONE, 0},
     {0x5367, 0x5353, 0x4067, 0x4053}},
    {0,
     {{176, 0, -32}, {176, 128, -48}, {176, 0, -128}, {176, 128, -128}},
     {ONE, 0, 0},
     {0x4E13, 0x4B00, 0x4013, 0x4000}},
    {0,
     {{176, 128, -256}, {176, 0, -256}, {176, 128, -128}, {176, 0, -128}},
     {ONE, 0, 0},
     {0x5840, 0x5854, 0x6B40, 0x6B54}},
    {0,
     {{-176, 128, -256}, {-176, 0, -256}, {-176, 128, -128}, {-176, 0, -128}},
     {ONE, 0, 0},
     {0x6C40, 0x6C54, 0x7F40, 0x7F54}},
    {0,
     {{-64, 0, -128}, {64, 0, -128}, {-64, 128, -128}, {64, 128, -128}},
     {0, 0, -ONE},
     {0x6B27, 0x6B13, 0x5827, 0x5813}},
    {0,
     {{-64, -128, 0}, {64, -128, 0}, {-64, -128, -128}, {64, -128, -128}},
     {0, -ONE, 0},
     {0x5353, 0x5340, 0x4053, 0x4040}},
};

AreaDefRow g_AreaDefRows[AREA174_DEF_ROWS_COUNT] = {
    {{15, 255, 1, 128}, g_AreaDefTarget0}
};

u8 g_AreaRoutePoints[AREA174_ROUTE_POINTS_BYTES] = {0,   0,   64,  0,   128, 255, 80,  0,   192, 255,
                                                    128, 255, 160, 255, 192, 255, 128, 255, 0,   0};

PORT(const)
Callback g_AreaAreaScripts[AREA174_AREA_SCRIPTS_COUNT] = {Area_StartPaletteAnimation,
                                                          Area_PaletteFreeOnChange,
                                                          Area_MyriaRoomWaitWhileAreaChange,
                                                          Area_MyriaRoomSpawnEffect9DVariant0,
                                                          Area_MyriaRoomSpawnEffect9DVariant1,
                                                          Area_MyriaRoomSetLinkedTint,
                                                          Area_MyriaRoomSinkAndBrighten,
                                                          Area_ActorBeginScript,
                                                          Area_ActorBeginScriptAtStart,
                                                          Area_MyriaRoomSpawnAheadActor0,
                                                          Area_MyriaRoomSpawnLinkedActorA1,
                                                          Area_MyriaRoomStepByScript,
                                                          Area_MyriaRoomSpawnAheadActor2,
                                                          Area_MyriaRoomTurnRightStep,
                                                          Area_MyriaRoomTurnLeftStep,
                                                          Area_MyriaRoomFaceAwayFromLeader,
                                                          Area_MyriaRoomUpdateFade,
                                                          Area_PaletteFreeOnAreaChange,
                                                          Area_MyriaRoomLoadStagePalette,
                                                          Area_MyriaRoomSpawnLinkedActorA3,
                                                          Area_WaitEMI};

PORT(const) Callback g_AreaSteps[AREA174_STEPS_COUNT] = {Area_AnswerPickStep};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[21],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       NULL,
                       2,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F66AC */
u8 g_AreaMyriaRoomPaletteSteps[AREA174_MYRIA_ROOM_PALETTE_STEPS_BYTES] = {
    8, 32, 7, 4, 8, 39, 7, 4, 8, 46, 7, 4, 8, 53, 7, 4, 8,   60, 7, 4,
    8, 67, 7, 4, 8, 74, 7, 4, 8, 81, 7, 4, 8, 88, 7, 4, 255, 9,  0, 0};

/* D_801F66D4 */
u8* g_AreaMyriaRoomPaletteFrames[AREA174_MYRIA_ROOM_PALETTE_FRAMES_COUNT] = {
    g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps,
    g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps,
    g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps,
    g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps, g_AreaMyriaRoomPaletteSteps,
    g_AreaMyriaRoomPaletteSteps};

/* D_801F6718 */
u8 g_AreaMyriaRoomPosePairs[AREA174_MYRIA_ROOM_POSE_PAIRS_BYTES] = {1, 0, 0, 1, 2, 1, 3, 1, 11, 0, 3, 0, 2, 0, 0, 0,
                                                                    1, 0, 0, 1, 7, 1, 8, 1, 9,  0, 8, 0, 7, 0, 0, 0,
                                                                    1, 0, 0, 0, 2, 0, 3, 0, 10, 0, 3, 1, 2, 1, 0, 1};

/* D_801F6748 */
u8* g_AreaMyriaRoomPoseScripts[AREA174_MYRIA_ROOM_POSE_SCRIPTS_COUNT] = {
    g_AreaMyriaRoomPosePairs, &g_AreaMyriaRoomPosePairs[16], &g_AreaMyriaRoomPosePairs[32]};

/* D_801F6754 */
s8 g_AreaMyriaRoomShakeOffsets[AREA174_MYRIA_ROOM_SHAKE_OFFSETS_BYTES] = {-1, 0, 1, 0, -1, 0, 1, 0,
                                                                          -1, 0, 1, 0, -1, 0, 1, 0};
