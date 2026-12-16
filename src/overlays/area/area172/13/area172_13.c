/* area172: one source file; the bytes show no boundary inside this image. */
#include "hooks/viewport.h"
#include "area172_13.h"

#define AREA172_POS_COUNT             3
#define AREA172_SIZE_COUNT            2
#define AREA172_SCALE_COUNT           2
#define AREA172_POINT_COUNT           3
#define AREA172_EXITS_BYTES           12
#define AREA172_UNK_2_C_BYTES         8
#define AREA172_SETUP_STREAM_BYTES    420
#define AREA172_SCRIPT_0_BYTES        4
#define AREA172_SCRIPT_1_BYTES        20
#define AREA172_SCRIPT_2_BYTES        20
#define AREA172_SCRIPT_3_BYTES        16
#define AREA172_SCRIPT_4_BYTES        16
#define AREA172_SCRIPT_5_BYTES        68
#define AREA172_SCRIPT_6_BYTES        28
#define AREA172_SCRIPT_7_BYTES        40
#define AREA172_SCRIPT_8_BYTES        24
#define AREA172_SCRIPT_9_BYTES        92
#define AREA172_SCRIPT_10_BYTES       140
#define AREA172_SCRIPT_11_BYTES       156
#define AREA172_SCRIPT_12_BYTES       20
#define AREA172_SCRIPT_13_BYTES       20
#define AREA172_SCRIPT_14_BYTES       20
#define AREA172_SCRIPT_15_BYTES       20
#define AREA172_SCRIPT_16_BYTES       24
#define AREA172_SCRIPT_17_BYTES       40
#define AREA172_SCRIPT_18_BYTES       12
#define AREA172_SCRIPT_19_BYTES       8
#define AREA172_SCRIPT_20_BYTES       44
#define AREA172_SCRIPTS_COUNT         21
#define AREA172_SCRIPT_14_0_BYTES     4
#define AREA172_SCRIPT_14_1_BYTES     4
#define AREA172_SCRIPT_14_2_BYTES     4
#define AREA172_SCRIPT_14_3_BYTES     4
#define AREA172_SCRIPT_14_4_BYTES     8
#define AREA172_SCRIPT_14_5_BYTES     8
#define AREA172_SCRIPT_14_6_BYTES     8
#define AREA172_SCRIPT_14_7_BYTES     8
#define AREA172_SCRIPT_14_8_BYTES     8
#define AREA172_SCRIPT_14_9_BYTES     4
#define AREA172_SCRIPT_14_10_BYTES    8
#define AREA172_SCRIPT_14_11_BYTES    8
#define AREA172_SCRIPT_14_12_BYTES    4
#define AREA172_SCRIPT_14_13_BYTES    16
#define AREA172_SCRIPT_14_14_BYTES    12
#define AREA172_SCRIPT_14_15_BYTES    12
#define AREA172_SCRIPT_14_16_BYTES    16
#define AREA172_SCRIPT_14_17_BYTES    24
#define AREA172_SCRIPT_14_18_BYTES    20
#define AREA172_SCRIPT_14_19_BYTES    20
#define AREA172_SCRIPT_14_20_BYTES    24
#define AREA172_SCRIPT_14_21_BYTES    20
#define AREA172_SCRIPT_14_22_BYTES    20
#define AREA172_SCRIPT_14_23_BYTES    76
#define AREA172_SCRIPT_14_24_BYTES    60
#define AREA172_SCRIPT_14_25_BYTES    60
#define AREA172_SCRIPT_14_26_BYTES    12
#define AREA172_SCRIPT_14_27_BYTES    4
#define AREA172_SCRIPT_14_28_BYTES    116
#define AREA172_SCRIPT_14_29_BYTES    72
#define AREA172_SCRIPT_14_30_BYTES    20
#define AREA172_SCRIPT_14_31_BYTES    20
#define AREA172_SCRIPT_14_32_BYTES    124
#define AREA172_SCRIPT_14_33_BYTES    52
#define AREA172_SCRIPT_14_34_BYTES    20
#define AREA172_SCRIPT_14_35_BYTES    96
#define AREA172_SCRIPT_14_36_BYTES    4
#define AREA172_SCRIPT_14_37_BYTES    4
#define AREA172_SCRIPT_14_38_BYTES    108
#define AREA172_SCRIPT_14_39_BYTES    96
#define AREA172_SCRIPT_14_40_BYTES    44
#define AREA172_SCRIPT_14_41_BYTES    24
#define AREA172_SCRIPTS_14_COUNT      42
#define AREA172_CAMERA_SCRIPT_0_BYTES 40
#define AREA172_CAMERA_SCRIPT_1_BYTES 8
#define AREA172_CAMERA_SCRIPT_2_BYTES 8
#define AREA172_CAMERA_SCRIPTS_COUNT  3
#define AREA172_SETUP_CHAIN_0_BYTES   12
#define AREA172_SETUP_LISTS_COUNT     1
#define AREA172_DEF_TARGET_0_COUNT    70
#define AREA172_DEF_ROWS_COUNT        1
#define AREA172_ROUTE_POINTS_BYTES    20
#define AREA172_STEPS_COUNT           9

/* D_801F2C00 */
const EMIModuleId g_AreaModuleId = AREA_MODULE_ID(172);

static void Area_TeepoRedrawSprites(void);

static void Area_TeepoDrawScreenTint(s32 blend_mode);
static void Area_TeepoDrawRing(void* position, s32 radius, s32 colors);
static void Area_TeepoDrawDebris(void);
static void Area_TeepoDrawFlash(s16 level);
static void Area_TeepoDrawBurst(s16 centre_x, s16 centre_y, s16 radius, s16 centre_shade, s16 arc_shade);
static void Area_TeepoSlideFadeTint(void);
static void Area_TeepoFightDrawPanel(s16 x, s16 y);
static void Area_TeepoDrawShade(s32 x, s32 y);

/* func_801F2C04 */
MATCH static void Area_TeepoFlashUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaTeepoFlashModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_TeepoFlashStart(void) {
    Actor* first;
    Actor* second;
    Actor* third;

    first             = SELF(Actor);
    first->tint.rgb.b = 0;
    first->tint.rgb.g = 0;
    first->tint.rgb.r = 0;

    second        = SELF(Actor);
    second->timer = 90;

    third              = SELF(Actor);
    third->header.mode = 1;
}

/* func_801F2C84 */
MATCH static void Area_TeepoFlashIn(void) {
    Actor* work;
    u8     shade;
    u8     step;

    SELF(Actor)->timer -= 1;
    work = SELF(Actor);
    step = work->timer;
    if (step != 0) {
        shade            = ~(step * 255 / 90);
        work->tint.rgb.b = shade;
        work->tint.rgb.g = shade;
        work->tint.rgb.r = shade;
    } else {
        work->header.mode = 2;
    }
    Area_TeepoDrawScreenTint(2);
    Area_TeepoRedrawSprites();
}

/* func_801F2D20 */
MATCH static void Area_TeepoFlashHold(void) {
    Area_TeepoDrawScreenTint(2);
    Area_TeepoRedrawSprites();
}

/* func_801F2D48 */
MATCH void Area_TeepoFlashFadeInit(void) {
    Actor* work        = SELF(Actor);
    work->tint.delta.b = -1;
    work->tint.delta.g = -1;
    work->tint.delta.r = -1;
    Area_TeepoDrawScreenTint(1);
    SELF(Actor)->timer       = 4;
    SELF(Actor)->header.mode = 4;
}

/* func_801F2D98 */
MATCH static void Area_TeepoFlashOut(void) {
    PartyMember* work;

    work            = SELF(PartyMember);
    work->arg.count = work->arg.count - 1;
    if (SELF(Actor)->timer == 0) {
        Actor_Clear();
    }
    Area_TeepoDrawScreenTint(1);
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawScreenTint.inc.c"

/* func_801F2DF4 */
MATCH static void Area_TeepoDrawScreenTint(s32 blend_mode) {
    GFX_DrawTintLayer(GFX_LAYER_SCENE_BACK,
                      GetTPage(TPAGE_DEPTH_4BIT, blend_mode & BYTE_MASK, FONT_TPAGE_X, FONT_TPAGE_Y));
}

/* func_801F2ED8 */
MATCH static void Area_TeepoRedrawSprites(void) {
    Actor* saved;
    u8     i;

    saved = SELF(Actor);
    for (i = 0; i < 6; i++) {
        SELF_SET(&g_Actors[i]);
        SELF(Actor)->draw_layer = 2;
        Area_AddGridActor();
    }
    for (i = 0; i < g_PartySize; i++) {
        if (g_Game.members[i].chr.character_id == CHAR_ID_RYU_ADULT) {
            SELF_SET(&g_Game.members[i]);
            SELF(Actor)->draw_layer = 2;
            Area_AddGridActor();
        }
    }
    SELF_SET(saved);
}

/* func_801F2FF0 */
MATCH static void Area_TeepoRingUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaTeepoRingModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F3034 */
MATCH static void Area_TeepoRingStart(void) {
    Actor* work;

    work           = SELF(Actor);
    work->timer    = 8;
    work->screen_x = 0;
    SELF(Actor)->header.mode++;
}

/* func_801F3064 */
MATCH static void Area_TeepoRingGrow(void) {
    u16 screen_x;
    u8  mode;

    screen_x              = SELF(Actor)->screen_x + 0x18;
    SELF(Actor)->screen_x = screen_x;
    Area_TeepoDrawRing(&SELF(Actor)->pos.x, (s16)screen_x, 7);
    ACTOR_COUNT_DOWN(SELF(Actor), mode, timer);
    if (!(mode & BYTE_MASK)) {
        SELF(Actor)->timer = 64;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F30F8 */
MATCH static void Area_TeepoRingWaitCue(void) {
    s32         i;
    SpinEffect* value;

    Area_TeepoDrawRing(&SELF(Actor)->pos.x, (s16)SELF(Actor)->screen_x, 7);
    if (*g_ScriptVars == 0xA) {
        Area_ClearWorkColumn();
        value = AREA_BURST_WORK->spins;
        PushMatrix();
        i = 0;
        do {
            Area_InitSpin(value);
            i += 1;
            value++;
        } while ((i & BYTE_MASK) < 0x20U);
        PopMatrix();
        SELF(Actor)->vars[3]    = 0;
        SELF(Actor)->tint.rgb.r = 8;
        SELF(Actor)->timer      = 120;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F31D0 */
MATCH static void Area_TeepoRingBurst(void) {
    SpinEffect* spin;
    u8          i;

    if ((SELF(Actor)->vars[3]++ & 3) == 0) {
        Area_ClaimSpawnSlot();
    }
    Area_TeepoDrawRing(&SELF(Actor)->pos.x, (s16)SELF(Actor)->screen_x, 7);
    Area_TeepoDrawDebris();
    Area_UpdateSpawnSlots();
    if (SELF(Actor)->tint.delta.r < 64) {
        SELF(Actor)->tint.delta.r++;
    }
    spin = AREA_BURST_WORK->spins;
    for (i = 0; i < 32; i++) {
        spin->fade = (s8)SELF(Actor)->tint.rgb.r >> 1;
        spin++;
    }
    if (--SELF(Actor)->timer == 0) {
        UI_ModeSet(UI_MODE_WHITE_OUT);
        SELF(Actor)->header.mode++;
    }
}

/* func_801F32E8 */
MATCH static void Area_TeepoRingFade(void) {
    u8 phase = SELF(Actor)->vars[3];

    SELF(Actor)->vars[3] = phase + 1;
    if ((phase & 0x3) == 0) {
        Area_ClaimSpawnSlot();
    }
    Area_TeepoDrawDebris();
    Area_UpdateSpawnSlots();
    if (WINDOW_EFFECT_IDLE()) {
        UI_ModeSet(UI_MODE_WHITE_IN);
        g_AreaDrawFlags = 0;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F3374 */
MATCH static void Area_TeepoRingEnd(void) {
    if (WINDOW_EFFECT_IDLE()) {
        g_ScenarioState.sub_step = 0x14;
        Actor_Clear();
    }
}

/* func_801F33AC */
MATCH static void Area_TeepoBurstUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaTeepoBurstModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F33F0 */
MATCH static void Area_TeepoBurstStart(void) {
    Actor* work;
    Actor* actor;

    work        = SELF(Actor);
    work->timer = 32;
    actor       = SELF(Actor);
    work->vel.x = 0;
    actor->header.mode++;
    g_AreaDrawFlags = 0;
}

/* func_801F342C */
MATCH static void Area_TeepoBurstFlash(void) {
    Actor* cell_1;
    Actor* cell_2;
    Actor* scratch;
    Actor* check;

    scratch = SELF(Actor);
    scratch->vel.x += 8;
    Area_TeepoDrawFlash(scratch->vel.x);
    /* FAKE: retail splits each re-read across a cell copy so the row stays
     * in one register. */
    cell_1  = SELF(Actor);
    scratch = cell_1;
    scratch->timer--;
    if (scratch->timer != 0) {
        return;
    }
    cell_2            = SELF(Actor);
    scratch           = cell_2;
    scratch->sort_key = 0x140;
    scratch->timer    = 16;
    check             = SELF(Actor);
    scratch->vel.x    = 256;
    scratch->vel.y    = 256;
    check->header.mode++;
    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
}

/* func_801F34D8 */
MATCH static void Area_TeepoBurstRise(void) {
    s32     pos[AREA172_POS_COUNT];
    DVECTOR screen;
    MATRIX  camera;
    Actor*  work;
    u8      remaining;

    PushMatrix();
    Camera_SetMatrix(&camera);
    pos[0] = SELF(Actor)->pos.x.fixed;
    pos[1] = SELF(Actor)->pos.y.fixed;
    pos[2] = SELF(Actor)->pos.z.fixed;
    Camera_ProjectPoint(pos, &screen);
    PopMatrix();
    work           = SELF(Actor);
    work->screen_x = screen.vx;
    work->screen_y = screen.vy;
    work->vel.y -= 16;
    Area_TeepoDrawBurst((s16)work->screen_x, work->screen_y, (s16)work->sort_key, (s16)work->vel.x, (s16)work->vel.y);
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        SELF(Actor)->timer = 16;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F35D8 */
MATCH static void Area_TeepoBurstFall(void) {
    s32     pos[AREA172_POS_COUNT];
    DVECTOR screen;
    MATRIX  camera;
    Actor*  work;
    u8      remaining;

    PushMatrix();
    Camera_SetMatrix(&camera);
    pos[0] = SELF(Actor)->pos.x.fixed;
    pos[1] = SELF(Actor)->pos.y.fixed;
    pos[2] = SELF(Actor)->pos.z.fixed;
    Camera_ProjectPoint(pos, &screen);
    PopMatrix();
    work           = SELF(Actor);
    work->screen_x = screen.vx;
    work->screen_y = screen.vy;
    work->vel.x -= 16;
    work->sort_key -= 20;
    Area_TeepoDrawBurst((s16)work->screen_x, work->screen_y, (s16)work->sort_key, (s16)work->vel.x, (s16)work->vel.y);
    ACTOR_COUNT_DOWN(SELF(Actor), remaining, timer);
    if (!(remaining & BYTE_MASK)) {
        Actor_Clear();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_DrawRadialLight.inc.c"

/* func_801F36C0 */
MATCH static void Area_TeepoDrawRing(void* position, s32 radius, s32 colors) {
    Area_DrawRadialLight(position, radius, colors, 4);
}

/* Shared code, placed here for link order. */
#include "shared/Area_ClearWorkColumn.inc.c"

#include "overlays/area/shared/Area_SpawnSlots.inc.c"

/* The grey variant of the shared spawn slot fan: grey corner shades, and it joins order list 1. */
/* func_801F3A38 */
MATCH void Area_DrawSpawnSlot(AreaSpawnSlot* slot) {
    u16      size[AREA172_SIZE_COUNT];
    u16      scale[AREA172_SCALE_COUNT];
    DVECTOR  screen;
    POLY_G3* prim;
    s16      radius;
    u16      angle;
    u8       core;
    u8       rim;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y));
    size[0] = slot->radius;
    Game_ProjectWorldPoint(&slot->pos, size, scale);
    Camera_ProjectPoint(&slot->pos.x.fixed, &screen);
    radius = scale[0] + (g_FrameCount & 1);
    angle  = 0;
    do {
        prim = GFX_BeginPolyG3(1);
        setXY2(prim, screen.vx, screen.vy, screen.vx + FIXED_MUL(radius, rcos((u16)angle)),
               screen.vy + FIXED_MUL(radius, rsin((u16)angle)));
        angle += 128;
        prim->x2 = screen.vx + FIXED_MUL(radius, rcos((u16)angle));
        prim->y2 = screen.vy + FIXED_MUL(radius, rsin((u16)angle));
        core     = slot->core_shade;
        prim->b0 = core;
        prim->g0 = core;
        prim->r0 = core;
        rim      = slot->rim_shade;
        prim->b2 = rim;
        prim->g2 = rim;
        prim->r2 = rim;
        prim->b1 = rim;
        prim->g1 = rim;
        prim->r1 = rim;
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
    } while ((u16)angle < ONE);
}

/* func_801F3BFC */
MATCH static void Area_TeepoDrawDebrisPiece(const SpinEffect* spin) {
    SpinEffect* work;
    POLY_G3*    prim;
    s32         point[AREA172_POINT_COUNT];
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

    setRGB0(prim, shade, shade, shade);
    setRGB1(prim, 0, 0, 0);
    setRGB2(prim, 0, 0, 0);

    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
}

/* Shared code, placed here for link order. */
#include "shared/Area_InitSpin.inc.c"

/* func_801F3FAC */
MATCH static void Area_TeepoDrawDebris(void) {
    MATRIX      matrix;
    SpinEffect* spin;
    u16*        angle;
    s32         i;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    Camera_SetMatrix(&matrix);
    spin  = AREA_BURST_WORK->spins;
    i     = 0;
    angle = &AREA_BURST_WORK->spins[0].spin_angle;
    do {
        Area_TeepoDrawDebrisPiece(spin);
        spin++;
        *angle += 0x10;
        i += 1;
        angle += sizeof(SpinEffect) / sizeof(u16);
    } while ((i & BYTE_MASK) < 0x20U);
}

/* func_801F4060 */
MATCH static void Area_TeepoDrawFlash(s16 level) {
    TILE* tile;
    u8    shade;

    if (level < 0) {
        shade = 0;
    } else if (level >= 256) {
        shade = 0xFF;
    } else {
        shade = level;
    }
    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    tile = GFX_CURSOR(TILE);
    SetTile(tile);
    PSX_SET_SEMI_TRANSPARENT(tile);
    tile->w = HOOK_VIEWPORT_WIDTH();
    setXY0(tile, HOOK_VIEWPORT_LEFT(), 0);
    tile->h = SCREEN_HEIGHT;
    setRGB0(tile, shade, shade, shade);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(TILE));
}

/* func_801F4138 */
MATCH static void Area_TeepoDrawBurst(s16 centre_x, s16 centre_y, s16 radius, s16 centre_shade, s16 arc_shade) {
    POLY_G3* prim;
    s32      phase;
    u8       centre_color;
    u8       arc_color;
    u8       i;

    if (centre_shade < 0) {
        centre_color = 0;
    } else {
        centre_color = centre_shade;
        if (centre_shade >= 0x100) {
            centre_color = 0xFF;
        }
    }
    if (arc_shade < 0) {
        arc_color = 0;
    } else {
        arc_color = arc_shade;
        if (arc_shade >= 0x100) {
            arc_color = 0xFF;
        }
    }
    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    phase = 0;
    i     = 0;
    do {
        prim = GFX_CURSOR(POLY_G3);
        SetPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY2(prim, centre_x, centre_y, centre_x + FIXED_MUL(radius, rcos((u16)phase)),
               centre_y + FIXED_MUL(radius, rsin((u16)phase)));
        phase += 0x80;
        prim->x2 = centre_x + FIXED_MUL(radius, rcos((u16)phase));
        prim->y2 = centre_y + FIXED_MUL(radius, rsin((u16)phase));
        setRGB0(prim, centre_color, centre_color, centre_color);
        setRGB1(prim, arc_color, arc_color, arc_color);
        setRGB2(prim, arc_color, arc_color, arc_color);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
        i += 1;
    } while (i < 0x20);
}

/* func_801F4324 */
MATCH static void Area_TeepoFightClearEventFlag78(void) {
    SYS_ClearFlag(g_SaveData.scene_event_flags, 78);
}

/* func_801F434C */
MATCH static void Area_TeepoFightSkipScriptIfReiPresent(void) {
    u8 size;
    u8 i;

    size = g_Game.party_size;
    i    = 0;
    if (size != 0) {
        do {
            if (g_Game.members[i].chr.character_id == CHAR_ID_REI) {
                g_ScriptState->cursor += 3;
                return;
            }
            i += 1;
        } while (i < size);
    }
}

/* func_801F43C8 */
MATCH static void Area_TeepoFightUpdateFall(void) {
    SYS_DISPATCH_BYTE(g_AreaTeepoFightFallStepHandlers, SELF(Actor)->vars[1]);
}

/* func_801F440C */
MATCH static void Area_TeepoFightFallStart(void) {
    Actor* actor;

    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(Actor)->tint.rgb.flags = 1;
    SELF(Actor)->tint.delta.r   = -0x80;
    SELF(Actor)->tint.delta.g   = -0x80;
    SELF(Actor)->tint.delta.b   = -0x80;
    actor                       = SELF(Actor);
    actor->vars[1]              = 1;
    actor->vel.x                = 0;
    actor->vel.y                = 0;
    actor->vel.z                = 0;
    actor->gravity              = -8;
    g_ScriptState->cursor -= 2;
}

/* func_801F44C4 */
MATCH static void Area_TeepoFightFallStep(void) {
    s16 height;

    SELF(Actor)->vel.z += SELF(Actor)->gravity;
    Actor_MovementUpdate();
    /* The s16 prototype shifts a1 instead of the returned v0 at +0x50. */
    height = FAKE_CALL_WORD2(Area_HeightRead)(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (COORD_INT(SELF(Actor)->pos.z) < height) {
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(Actor)->tint.rgb.flags   = 0;
        SELF(Actor)->tint.rgb.r       = 0;
        SELF(Actor)->tint.rgb.g       = 0;
        SELF(Actor)->tint.rgb.b       = 0;
        COORD_INT(SELF(Actor)->pos.z) = height;
        SELF(Actor)->vel.z            = 0;
        SELF(Actor)->gravity          = 0;
        SELF(Actor)->vars[1]          = 2;
        Script_Select(0x39);
        g_ScriptState->wait_timer = 4;
    } else {
        g_ScriptState->cursor -= 2;
    }
    g_PaletteFades[g_GameState->palette_fade].offset.r -= 2;
    g_PaletteFades[g_GameState->palette_fade].offset.g -= 2;
    g_PaletteFades[g_GameState->palette_fade].offset.b -= 2;
    if (SELF(Actor)->tint.delta.r != 0x40) {
        SELF(Actor)->tint.delta.r += 4;
        SELF(Actor)->tint.rgb.g += 4;
        SELF(Actor)->tint.rgb.b += 4;
    }
    g_PartyPos.z.fixed = SELF(Actor)->pos.z.fixed;
    Area_ScrollAdvance(COORD_INT(SELF(Actor)->pos.z));
}

/* func_801F471C */
MATCH static void Area_TeepoFightUpdateSlide(void) {
    SYS_DISPATCH_BYTE(g_AreaTeepoSlideStepHandlers, SELF(Actor)->vars[1]);
}

/* func_801F4760 */
MATCH static void Area_TeepoSlideStart(void) {
    Actor* work;

    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    SELF(Actor)->tint.delta.flags = 1;
    work                          = SELF(Actor);
    work->tint.delta.b            = -0x80;
    work->tint.delta.g            = -0x80;
    work->tint.delta.r            = -0x80;
    Area_TeepoSlideFadeTint();
    SELF(Actor)->vars[1] = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FadeActorTint.inc.c"

/* func_801F47F0 */
MATCH static void Area_TeepoSlideFadeTint(void) {
    AREA_FADE_ACTOR_TINT_BODY(2);
}

/* func_801F491C */
MATCH static void Area_TeepoDrift(void) {
    Actor* work;
    Actor* other;

    if (g_ScriptVars[0] < 7) {
        work = SELF(Actor);
        work->pos.x.fixed += g_AreaTeepoShakeOffsets[work->counter & 0xF] << 11;
        work->pos.y.fixed -= g_AreaTeepoShakeOffsets[work->counter & 0xF] << 11;
        work->counter--;
        g_GameState->u.field.slide_counter -= 2;
    } else {
        other = SELF(Actor);
        other->pos.x.fixed &= ~0x7FFF;
        other->pos.y.fixed &= ~0x7FFF;
    }
}

/* func_801F49DC */
MATCH static void Area_TeepoFightSpawnEffect92(void) {
    s32 actor_index;

    actor_index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_index != GAME_NONE) {
        g_SpawnedActors[actor_index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[actor_index].type         = 0x92;
        g_SpawnedActors[actor_index].draw_layer   = 4;
        g_SpawnedActors[actor_index].screen_x     = 0;
        g_SpawnedActors[actor_index].screen_y     = 0;
        g_SpawnedActors[actor_index].link         = g_CurrentActor - g_Actors;
    }
}

/* func_801F4AAC */
MATCH static void Area_TeepoFightTintOn(void) {
    Actor* work;
    SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(Actor)->tint.rgb.flags = 1;
    work                        = SELF(Actor);
    work->tint.delta.b          = -0x40;
    work->tint.delta.g          = -0x40;
    work->tint.delta.r          = -0x40;
}

/* func_801F4AF4 */
MATCH static void Area_TeepoFightTintOff(void) {
    Actor* work;
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(Actor)->tint.rgb.flags = 0;
    work                        = SELF(Actor);
    work->tint.rgb.b            = 0;
    work->tint.rgb.g            = 0;
    work->tint.rgb.r            = 0;
}

/* func_801F4B3C */
MATCH static void Area_TeepoFightConfirmWarp(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        Game_SetScriptActive();
        if (SYS_TestFlag(g_SaveData.scene_flag_rows[SCENARIO_DESERT_OF_DEATH], 18)) {
            g_SaveData.scene_event.mode = 0x23;
            g_SaveData.scene_event.step = 5;
        } else {
            g_ScenarioState.step     = 6;
            g_ScenarioState.sub_step = 0;
        }
    }
}

/* func_801F4BC0 */
MATCH void Area_TeepoFightEvent(void) {
    s8* state;

    state = &g_SaveData.scene_event.step;
    switch (*state) {
        case 0:
            Scene_SetupParty(1);
            *state = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x14) {
                SYS_SetFlag(state + 0x63C, 0x4E);
                Game_RequestAreaChange(AREA_ID_EDEN_TEEPO_FIGHT, TO_COORD(10), TO_COORD(5),
                                       AREA_ENTRY_MAP_LOADING | FACING_RIGHT);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                *state                      = 0;
            }
            break;
        case 5:
            Scene_SetupParty(0);
            *state = 6;
            break;
        case 6:
            if (g_ScriptVars[3] == 0x14) {
                SYS_SetFlag(state + 0x63C, 0x4E);
                Game_RequestAreaChange(AREA_ID_EDEN_TEEPO_FIGHT, TO_COORD(38), TO_COORD(54),
                                       AREA_ENTRY_MAP_LOADING | FACING_UP_RIGHT);
                g_SaveData.scene_event.mode = SCENE_EVENT_NONE;
                *state                      = 0;
            }
            break;
    }
}

/* Script condition: with g_GameCellType clear, x is exactly 0x248000, y falls in the
 * 0x35..0x37 block and g_Game.members[0].facing is 0, 6 or 7; the match starts the script and
 * queues g_SceneEventState.mode = 0x23. */
/* func_801F4CC4 */
MATCH s32 Area_TeepoStepHook(s32 x, s32 y) {
    if (g_GameArea.cell_type == 0) {
        if (x == TO_COORD(36) + COORD_HALF && (FIX_INT(y) - 53) < 3U &&
            ((g_Game.members[0].facing - 6) < 2U || g_Game.members[0].facing == FACING_UP_LEFT)) {
            Scene_StartEvent(0x23, 0);
            return 1;
        }
    }
    return 0;
}

/* func_801F4D58 */
MATCH static void Area_TeepoInitCell(void) {
    Area_CellSetCode(9, 3, 0x50);
}

/* func_801F4D80 */
MATCH static void Area_TeepoPanelUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaTeepoPanelModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F4DC4 */
MATCH static void Area_TeepoPanelStart(void) {
    Actor* work;

    work              = SELF(Actor);
    work->screen_x    = 0;
    work->vel.x       = 0;
    work->header.mode = 1;
}

/* func_801F4DE0 */
MATCH static void Area_TeepoPanelGrow(void) {
    Actor* work;
    u16    screen_x;
    u8*    counter;

    work           = SELF(Actor);
    screen_x       = work->screen_x + 0xA;
    work->screen_x = screen_x;
    if ((s16)screen_x >= 0x191) {
        counter = &g_ScenarioState.sub_step;
        *counter += 1;
        work->header.mode = 2;
    }
    Area_TeepoFightDrawPanel(220, 200);
    Area_TeepoDrawShade((s16)SELF(Actor)->screen_x, 0xC8);
}

/* func_801F4E68 */
MATCH static void Area_TeepoPanelHold(void) {
    Area_TeepoFightDrawPanel(220, 200);
}

/* Draws the 64x32 textured panel with its top left corner at (x, y). */
/* func_801F4E8C */
MATCH static void Area_TeepoFightDrawPanel(s16 x, s16 y) {
    POLY_FT4* prim;

    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    setXYWH(prim, x, y, 0x40, 0x20);
    setUVWH(prim, 0, 0, 0x40, 0x20);
    prim->clut  = GetClut(0, 0x1EB);
    prim->tpage = GetTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 0x300, 0x100);
    PSX_SET_NEUTRAL_RGB(prim);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_FT4));
}

/* func_801F4F70 */
MATCH static void Area_TeepoDrawShade(s32 x, s32 y) {
    POLY_G4* poly;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, FONT_TPAGE_X, FONT_TPAGE_Y));
    poly = GFX_CURSOR(POLY_G4);
    SetPolyG4(poly);
    poly->x0 = x - 64;
    poly->y2 = poly->y3 = y + 48;
    poly->x1 = poly->x3 = HOOK_VIEWPORT_RIGHT();
    poly->x2            = x;
    poly->y0 = poly->y1 = y;
    setRGB0(poly, 0, 0, 0);
    setRGB1(poly, 0xFF, 0xFF, 0xFF);
    setRGB2(poly, 0x40, 0x40, 0x40);
    setRGB3(poly, 0xFF, 0xFF, 0xFF);
    PSX_SET_SEMI_TRANSPARENT(poly);
    SetShadeTex(poly, 0);
    GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
}

/* D_801F507C */
Callback g_AreaTeepoFlashModeHandlers[AREA172_TEEPO_FLASH_MODE_HANDLERS_COUNT] = {
    Area_TeepoFlashStart, Area_TeepoFlashIn, Area_TeepoFlashHold, Area_TeepoFlashFadeInit, Area_TeepoFlashOut};

/* D_801F5090 */
Callback g_AreaTeepoRingModeHandlers[AREA172_TEEPO_RING_MODE_HANDLERS_COUNT] = {
    Area_TeepoRingStart, Area_TeepoRingGrow, Area_TeepoRingWaitCue,
    Area_TeepoRingBurst, Area_TeepoRingFade, Area_TeepoRingEnd};

/* D_801F50A8 */
Callback g_AreaTeepoBurstModeHandlers[AREA172_TEEPO_BURST_MODE_HANDLERS_COUNT] = {
    Area_TeepoBurstStart, Area_TeepoBurstFlash, Area_TeepoBurstRise, Area_TeepoBurstFall};

u8 g_AreaExits[AREA172_EXITS_BYTES] = {33, 5, 171, 0, 0, 2, 128, 75, 1, 2, 3, 0};

u8 g_AreaUnk2C[AREA172_UNK_2_C_BYTES] = {9, 3, 7, 1, 1, 128, 1, 0};

u8 g_AreaSetupStream[AREA172_SETUP_STREAM_BYTES] = {
    240, 0,   14,  240, 8,   0,   241, 2,   19,  1,   2,   113, 0,   1,   1,   5,   6,   5,   44,  4,   2,   0,   64,
    255, 255, 5,   0,   2,   113, 0,   1,   1,   0,   6,   0,   44,  4,   2,   0,   201, 255, 255, 6,   0,   2,   113,
    0,   1,   1,   5,   6,   0,   44,  4,   2,   0,   201, 255, 255, 7,   0,   2,   113, 0,   1,   1,   0,   7,   0,
    44,  4,   2,   0,   201, 255, 255, 8,   4,   0,   70,  0,   1,   1,   0,   7,   0,   62,  4,   2,   0,   136, 255,
    255, 9,   253, 241, 2,   20,  1,   2,   113, 0,   1,   1,   5,   6,   5,   44,  4,   2,   0,   64,  255, 255, 10,
    253, 241, 2,   31,  115, 2,   113, 1,   1,   0,   24,  5,   38,  4,   2,   0,   65,  255, 255, 11,  0,   1,   2,
    113, 129, 1,   1,   5,   30,  5,   38,  4,   2,   0,   201, 255, 255, 12,  1,   2,   113, 129, 1,   1,   5,   30,
    5,   38,  4,   2,   0,   201, 255, 255, 13,  1,   2,   113, 129, 1,   1,   5,   30,  5,   38,  4,   2,   0,   201,
    255, 255, 14,  1,   2,   113, 129, 1,   1,   5,   30,  5,   38,  4,   2,   0,   201, 255, 255, 15,  253, 241, 2,
    48,  3,   2,   113, 0,   1,   1,   5,   28,  5,   38,  4,   2,   0,   64,  255, 255, 16,  1,   2,   215, 1,   1,
    1,   5,   27,  5,   37,  4,   2,   0,   73,  255, 255, 17,  0,   2,   187, 1,   1,   1,   5,   27,  5,   38,  4,
    2,   0,   73,  128, 0,   18,  253, 241, 2,   49,  0,   2,   187, 1,   1,   1,   5,   28,  5,   38,  4,   2,   0,
    72,  128, 0,   19,  254, 254, 254, 254, 254, 254, 254, 240, 0,   15,  240, 2,   18,  5,   0,   70,  0,   1,   1,
    0,   23,  0,   37,  4,   2,   0,   136, 255, 255, 20,  254, 254, 240, 8,   0,   241, 12,  78,  179, 0,   35,  0,
    54,  4,   2,   0,   0,   0,   2,   0,   255, 255, 253, 179, 0,   35,  0,   54,  4,   2,   0,   0,   0,   4,   0,
    255, 255, 254, 254, 240, 8,   1,   241, 12,  78,  179, 0,   7,   0,   5,   4,   2,   0,   0,   0,   1,   0,   255,
    255, 253, 179, 0,   7,   0,   5,   4,   2,   0,   0,   0,   3,   0,   255, 255, 254, 254, 249, 15,  241, 2,   18,
    144, 0,   75,  0,   0,   52,  0,   64,  138, 27,  2,   0,   0,   144, 0,   75,  0,   0,   25,  0,   35,  139, 24,
    3,   0,   0,   254, 250, 255};

u8 g_AreaScript0[AREA172_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA172_SCRIPT_1_BYTES] = {244, 0,  192, 0,  173, 16, 178, 2,  244, 1,
                                            192, 16, 172, 20, 244, 3,  192, 16, 255, 0};

u8 g_AreaScript2[AREA172_SCRIPT_2_BYTES] = {244, 1,  192, 0,  173, 16,  178, 2,  244, 0,
                                            192, 16, 172, 20, 244, 255, 192, 16, 255, 0};

u8 g_AreaScript3[AREA172_SCRIPT_3_BYTES] = {244, 2, 192, 0, 244, 0, 192, 32, 178, 3, 172, 24, 222, 0, 134, 1};

u8 g_AreaScript4[AREA172_SCRIPT_4_BYTES] = {244, 255, 192, 0, 244, 1, 192, 32, 178, 3, 172, 24, 222, 0, 134, 2};

u8 g_AreaScript5[AREA172_SCRIPT_5_BYTES] = {
    14,  13,  0,   0,  161, 19, 14,  18, 0,   0,   145, 0,   40, 159, 161, 21, 227, 10,  14,  19, 0,  0,  253,
    162, 161, 24,  32, 228, 81, 200, 5,  130, 227, 12,  162, 3,  1,   1,   64, 0,   161, 28,  14, 21, 1,  0,
    161, 31,  228, 82, 161, 32, 14,  8,  1,   0,   253, 227, 16, 162, 14,  9,  1,   0,   253, 10, 0,  255};

u8 g_AreaScript6[AREA172_SCRIPT_6_BYTES] = {14, 16, 0,   1, 244, 2, 0, 0,  161, 19, 235, 243, 1, 12,
                                            4,  0,  243, 1, 12,  1, 0, 14, 24,  0,  0,   255, 0, 0};

u8 g_AreaScript7[AREA172_SCRIPT_7_BYTES] = {14, 17, 0,   1,  244, 1, 128, 0,  161, 19, 235, 243, 1, 8,
                                            1,  0,  14,  23, 0,   0, 88,  14, 17,  0,  1,   243, 1, 10,
                                            3,  0,  243, 1,  10,  1, 0,   14, 23,  0,  0,   255};

u8 g_AreaScript8[AREA172_SCRIPT_8_BYTES] = {14,  15, 0,  1, 161, 19, 235, 243, 2, 10,  3, 0,
                                            243, 2,  10, 1, 0,   14, 22,  0,   0, 255, 0, 0};

u8 g_AreaScript9[AREA172_SCRIPT_9_BYTES] = {
    161, 15,  145, 0,   15, 159, 162, 178, 5,   14, 0,  0,   1, 243, 1,   19,  4,   0,   243, 1,   19,  1,   0,
    162, 14,  2,   0,   0,  83,  14,  3,   1,   0,  83, 14,  3, 0,   0,   83,  161, 19,  178, 6,   14,  0,   0,
    1,   243, 1,   16,  4,  0,   243, 1,   1,   4,  32, 243, 1, 1,   3,   224, 2,   246, 9,   178, 7,   149, 0,
    10,  232, 3,   243, 5,  2,   2,   0,   232, 2,  14, 1,   1, 1,   243, 4,   20,  4,   0,   162, 230, 0,   0};

u8 g_AreaScript10[AREA172_SCRIPT_10_BYTES] = {
    200, 5,   130, 218, 14,  21,  1,   0,  82,  14,  1,  1,   0,   82, 14,  20,  1,   0,  82,  14, 1,   1,   0,   82,
    2,   236, 1,   227, 20,  162, 200, 1,  2,   95,  95, 227, 21,  95, 95,  162, 161, 4,  145, 0,  40,  159, 200, 5,
    130, 227, 23,  162, 161, 6,   14,  21, 1,   0,   95, 162, 161, 9,  228, 82,  95,  95, 227, 25, 162, 161, 13,  14,
    21,  1,   0,   82,  14,  1,   1,   0,  82,  14,  20, 1,   0,   82, 14,  1,   1,   0,  82,  2,  236, 1,   227, 26,
    162, 161, 15,  14,  21,  1,   0,   82, 14,  1,   1,  0,   82,  14, 20,  1,   0,   82, 14,  1,  1,   0,   82,  227,
    27,  162, 161, 19,  14,  7,   1,   0,  253, 227, 28, 162, 161, 21, 80,  235, 255, 0,  0,   0};

u8 g_AreaScript11[AREA172_SCRIPT_11_BYTES] = {
    192, 0,  0,   0,   1,  161, 2,   14,  5,   0,   1,   41, 222, 3,  242, 3,   8,   228, 95,  95,  14,  21,  0,
    0,   82, 14,  1,   0,  0,   82,  14,  20,  0,   0,   82, 14,  1,  0,   0,   82,  227, 30,  162, 161, 4,   149,
    0,   40, 159, 161, 5,  95,  95,  14,  21,  0,   0,   82, 14,  1,  0,   0,   82,  14,  20,  0,   0,   82,  14,
    1,   0,  0,   82,  2,  236, 1,   227, 32,  162, 14,  1,  0,   0,  76,  40,  161, 8,   14,  21,  0,   0,   82,
    14,  1,  0,   0,   82, 14,  20,  0,   0,   82,  14,  1,  0,   0,  82,  2,   236, 1,   187, 0,   3,   100, 32,
    227, 33, 185, 0,   3,  162, 95,  95,  162, 14,  21,  0,  0,   82, 14,  1,   0,   0,   82,  14,  20,  0,   0,
    82,  14, 1,   0,   0,  82,  161, 11,  218, 82,  203, 2,  195, 0,  0,   222, 5,   255};

u8 g_AreaScript12[AREA172_SCRIPT_12_BYTES] = {192, 0,  0,   0,  1,   198, 240, 240, 240, 161,
                                              6,   87, 235, 76, 235, 205, 230, 0,   0,   0};

u8 g_AreaScript13[AREA172_SCRIPT_13_BYTES] = {192, 0,  0,   0,  1,   198, 208, 208, 208, 161,
                                              6,   95, 235, 76, 235, 205, 230, 0,   0,   0};

u8 g_AreaScript14[AREA172_SCRIPT_14_BYTES] = {192, 0,  0,  0,   1,  198, 176, 176, 176, 161,
                                              6,   95, 87, 235, 76, 235, 205, 230, 0,   0};

u8 g_AreaScript15[AREA172_SCRIPT_15_BYTES] = {192, 0,  0,  0,   1,  198, 144, 144, 144, 161,
                                              6,   95, 95, 235, 76, 162, 235, 205, 230, 0};

u8 g_AreaScript16[AREA172_SCRIPT_16_BYTES] = {14, 10,  0,   0,   192, 0, 0,   0,  1,   161, 5, 222,
                                              6,  198, 255, 255, 255, 2, 252, 63, 230, 0,   0, 0};

u8 g_AreaScript17[AREA172_SCRIPT_17_BYTES] = {192, 0,   0,   0,   1,   197, 129, 198, 128, 128, 128, 201, 1,   161,
                                              5,   235, 198, 1,   1,   1,   2,   252, 63,  222, 7,   162, 161, 10,
                                              222, 6,   198, 255, 255, 255, 2,   252, 63,  162, 230, 0};

u8 g_AreaScript18[AREA172_SCRIPT_18_BYTES] = {161, 10, 235, 255, 161, 1, 160, 0, 230, 0, 0, 0};

u8 g_AreaScript19[AREA172_SCRIPT_19_BYTES] = {255, 161, 1, 160, 0, 230, 0, 0};

u8 g_AreaScript20[AREA172_SCRIPT_20_BYTES] = {14,  3, 0,  0,  161, 1,   218, 178, 5, 14,  3,   1,   1, 84, 14,
                                              2,   0, 1,  88, 178, 5,   14,  3,   1, 1,   80,  14,  1, 1,  1,
                                              243, 3, 12, 3,  128, 250, 3,   8,   3, 128, 162, 230, 0, 0};

u8* g_AreaScripts[AREA172_SCRIPTS_COUNT] = {
    g_AreaScript0,  g_AreaScript1,  g_AreaScript2,  g_AreaScript3,  g_AreaScript4,  g_AreaScript5,  g_AreaScript6,
    g_AreaScript7,  g_AreaScript8,  g_AreaScript9,  g_AreaScript10, g_AreaScript11, g_AreaScript12, g_AreaScript13,
    g_AreaScript14, g_AreaScript15, g_AreaScript16, g_AreaScript17, g_AreaScript18, g_AreaScript19, g_AreaScript20};

u8 g_AreaScript14_0[AREA172_SCRIPT_14_0_BYTES] = {195, 0, 1, 2};

u8 g_AreaScript14_1[AREA172_SCRIPT_14_1_BYTES] = {195, 3, 1, 2};

u8 g_AreaScript14_2[AREA172_SCRIPT_14_2_BYTES] = {227, 4, 5, 6};

u8 g_AreaScript14_3[AREA172_SCRIPT_14_3_BYTES] = {227, 7, 8, 9};

u8 g_AreaScript14_4[AREA172_SCRIPT_14_4_BYTES] = {35, 7, 128, 128, 10, 11, 12, 0};

u8 g_AreaScript14_5[AREA172_SCRIPT_14_5_BYTES] = {243, 13, 14, 14, 0, 0, 0, 0};

u8 g_AreaScript14_6[AREA172_SCRIPT_14_6_BYTES] = {3, 7, 4, 128, 15, 16, 17, 0};

u8 g_AreaScript14_7[AREA172_SCRIPT_14_7_BYTES] = {3, 7, 128, 128, 15, 18, 17, 0};

u8 g_AreaScript14_8[AREA172_SCRIPT_14_8_BYTES] = {3, 7, 4, 128, 19, 20, 21, 0};

u8 g_AreaScript14_9[AREA172_SCRIPT_14_9_BYTES] = {49, 7, 22, 1};

u8 g_AreaScript14_10[AREA172_SCRIPT_14_10_BYTES] = {3, 7, 128, 128, 23, 24, 24, 0};

u8 g_AreaScript14_11[AREA172_SCRIPT_14_11_BYTES] = {51, 7, 4, 128, 25, 26, 27, 2};

u8 g_AreaScript14_12[AREA172_SCRIPT_14_12_BYTES] = {1, 7, 28, 0};

u8 g_AreaScript14_13[AREA172_SCRIPT_14_13_BYTES] = {60, 72, 248, 7, 0, 0, 16, 40, 172, 8, 95, 95, 172, 16, 255, 0};

u8 g_AreaScript14_14[AREA172_SCRIPT_14_14_BYTES] = {130, 248, 7, 0, 1, 16, 40, 173, 8, 131, 255, 0};

u8 g_AreaScript14_15[AREA172_SCRIPT_14_15_BYTES] = {130, 248, 7, 0, 2, 16, 40, 173, 8, 131, 255, 0};

u8 g_AreaScript14_16[AREA172_SCRIPT_14_16_BYTES] = {248, 7, 0, 0, 16, 40, 172, 8, 95, 95, 172, 16, 255, 0, 0, 0};

u8 g_AreaScript14_17[AREA172_SCRIPT_14_17_BYTES] = {248, 7,  0, 0,  1, 40, 173, 24, 248, 4,   247, 37,
                                                    0,   54, 0, 16, 3, 42, 172, 0,  133, 219, 240, 216};

u8 g_AreaScript14_18[AREA172_SCRIPT_14_18_BYTES] = {248, 7,  0, 1,  1, 40, 173, 24, 248, 4,
                                                    247, 37, 0, 54, 0, 16, 3,   42, 219, 239};

u8 g_AreaScript14_19[AREA172_SCRIPT_14_19_BYTES] = {248, 7,  0, 2,  1, 40, 173, 24, 248, 4,
                                                    247, 37, 0, 54, 0, 16, 3,   42, 219, 239};

u8 g_AreaScript14_20[AREA172_SCRIPT_14_20_BYTES] = {248, 7, 0, 0,  1, 40,  173, 24,  248, 4,   247, 10,
                                                    0,   5, 0, 32, 3, 172, 0,   133, 219, 240, 216, 0};

u8 g_AreaScript14_21[AREA172_SCRIPT_14_21_BYTES] = {248, 7,  0, 1, 1, 40, 173, 24,  248, 4,
                                                    247, 10, 0, 5, 0, 32, 3,   219, 239, 0};

u8 g_AreaScript14_22[AREA172_SCRIPT_14_22_BYTES] = {248, 7,  0, 2, 1, 40, 173, 24,  248, 4,
                                                    247, 10, 0, 5, 0, 32, 3,   219, 239, 0};

u8 g_AreaScript14_23[AREA172_SCRIPT_14_23_BYTES] = {
    160, 0,   164, 0,   210, 210, 248, 7,   0,   0,  1,  40,  173, 24,  248, 4,   247, 37,  0,
    54,  0,   16,  3,   42,  172, 0,   219, 10,  0,  88, 6,   10,  3,   64,  1,   64,  2,   10,
    1,   200, 7,   6,   200, 3,   6,   1,   64,  0,  10, 2,   200, 3,   2,   165, 2,   164, 0,
    162, 161, 12,  210, 161, 13,  98,  82,  228, 82, 2,  252, 1,   160, 0,   216, 0,   0,   0};

u8 g_AreaScript14_24[AREA172_SCRIPT_14_24_BYTES] = {
    248, 7,  0,  1,  1,  40, 210, 210, 173, 24,  248, 4,  247, 37, 0,   54,  0, 16,  3,   42,
    219, 51, 40, 10, 0,  94, 6,   10,  3,   64,  1,   64, 2,   10, 1,   200, 2, 6,   200, 6,
    134, 1,  64, 0,  10, 2,  166, 161, 11,  200, 7,   2,  161, 12, 210, 161, 0, 239, 0,   0};

u8 g_AreaScript14_25[AREA172_SCRIPT_14_25_BYTES] = {
    248, 7,   0,  2,  1,  40, 210, 210, 173, 24, 248, 4, 247, 37,  0,  54,  0,   16, 3,   42,
    219, 33,  42, 32, 10, 0,  95,  6,   10,  3,  64,  1, 64,  2,   10, 1,   200, 2,  134, 200,
    6,   134, 1,  64, 0,  10, 2,   166, 161, 11, 200, 7, 2,   161, 12, 210, 161, 0,  239, 0};

u8 g_AreaScript14_26[AREA172_SCRIPT_14_26_BYTES] = {161, 16, 200, 1, 130, 162, 140, 146, 159, 255, 0, 0};

u8 g_AreaScript14_27[AREA172_SCRIPT_14_27_BYTES] = {239, 0, 0, 0};

u8 g_AreaScript14_28[AREA172_SCRIPT_14_28_BYTES] = {
    13,  6,   128, 55,  0,   24,  242, 1,   13,  161, 22,  148, 5,   35,  159, 227, 11,  162, 149, 0,
    37,  159, 95,  162, 161, 25,  3,   1,   1,   64,  0,   148, 5,   35,  159, 99,  82,  228, 82,  100,
    82,  228, 82,  2,   248, 1,   162, 161, 27,  149, 0,   37,  159, 162, 200, 3,   130, 162, 161, 30,
    200, 1,   2,   227, 14,  162, 149, 0,   37,  159, 161, 33,  147, 0,   35,  159, 161, 34,  10,  0,
    160, 34,  227, 17,  145, 0,   40,  159, 99,  82,  228, 82,  100, 82,  228, 82,  2,   248, 1,   95,
    95,  227, 18,  162, 161, 36,  227, 19,  160, 0,   149, 0,   37,  159, 255, 0};

u8 g_AreaScript14_29[AREA172_SCRIPT_14_29_BYTES] = {
    13, 6,   128, 56, 0,  24,  242, 1,  11,  36,  24,  161, 23,  145, 0,  45,  159, 161, 26,  145, 0,   45,  159, 227,
    13, 162, 161, 29, 98, 82,  228, 82, 88,  162, 161, 31,  149, 0,   45, 159, 232, 2,   27,  14,  107, 0,   0,   227,
    15, 162, 145, 0,  45, 159, 161, 33, 228, 99,  82,  228, 82,  100, 82, 228, 82,  2,   248, 1,   162, 255, 0,   0};

u8 g_AreaScript14_30[AREA172_SCRIPT_14_30_BYTES] = {13, 6,   128, 57, 0,   24,  242, 1,   13, 20,
                                                    24, 162, 161, 23, 140, 145, 159, 255, 0,  0};

u8 g_AreaScript14_31[AREA172_SCRIPT_14_31_BYTES] = {13, 6,   128, 56,  0, 24, 242, 1,   11, 36,
                                                    24, 161, 23,  145, 0, 45, 159, 255, 0,  0};

u8 g_AreaScript14_32[AREA172_SCRIPT_14_32_BYTES] = {
    160, 0,   13,  6,   128, 48, 128, 24,  161, 1,   99,  82,  228, 82,  100, 82,  228, 82,  161, 3,  145,
    0,   35,  159, 162, 200, 3,  130, 161, 8,   200, 1,   2,   227, 24,  162, 161, 12,  148, 5,   35, 159,
    162, 161, 14,  145, 0,   35, 159, 99,  82,  228, 82,  100, 82,  228, 82,  88,  99,  82,  228, 82, 100,
    82,  228, 82,  2,   248, 1,  162, 161, 18,  99,  82,  228, 82,  100, 82,  228, 82,  162, 161, 20, 84,
    145, 0,   35,  159, 200, 7,  2,   88,  200, 3,   130, 88,  200, 1,   2,   162, 84,  149, 0,   37, 159,
    187, 0,   0,   100, 8,   95, 95,  185, 0,   0,   162, 84,  95,  95,  160, 0,   255, 0,   0};

u8 g_AreaScript14_33[AREA172_SCRIPT_14_33_BYTES] = {13,  8,   128, 47,  128, 24,  161, 2,   14,  108, 0,   0,   253,
                                                    14,  107, 0,   0,   253, 227, 22,  228, 162, 161, 5,   14,  107,
                                                    0,   0,   253, 82,  162, 161, 7,   228, 84,  95,  162, 161, 11,
                                                    200, 7,   2,   162, 161, 17,  200, 0,   130, 162, 255, 0,   0};

u8 g_AreaScript14_34[AREA172_SCRIPT_14_34_BYTES] = {13,  4,   128, 48, 128, 24, 161, 10,  200, 3,
                                                    130, 162, 161, 16, 200, 1,  2,   162, 255, 0};

u8 g_AreaScript14_35[AREA172_SCRIPT_14_35_BYTES] = {
    235, 13,  32,  128, 38,  128, 14, 59,  0,   1,  244, 4,   128, 0,   192, 31,  31,  31,  1,   95, 95,  222, 2,   162,
    205, 95,  95,  95,  95,  145, 0,  25,  227, 29, 180, 159, 56,  228, 200, 7,   130, 162, 161, 3,  99,  82,  228, 82,
    100, 82,  228, 82,  2,   248, 1,  95,  95,  99, 82,  228, 82,  100, 82,  228, 82,  2,   248, 1,  162, 14,  73,  0,
    0,   253, 227, 31,  162, 222, 4,  145, 0,   40, 159, 162, 161, 10,  228, 161, 11,  14,  74,  0,  0,   255, 0,   0};

u8 g_AreaScript14_36[AREA172_SCRIPT_14_36_BYTES] = {72, 255, 0, 0};

u8 g_AreaScript14_37[AREA172_SCRIPT_14_37_BYTES] = {72, 255, 0, 0};

u8 g_AreaScript14_38[AREA172_SCRIPT_14_38_BYTES] = {
    160, 0,  13,  32,  128, 38,  128, 72,  232, 2,  218, 95, 95,  160, 2,   76,  95,  95,  227, 35,  99,  82,
    228, 82, 100, 82,  228, 82,  2,   248, 1,   14, 55,  0,  0,   95,  95,  227, 36,  162, 161, 4,   227, 37,
    161, 5,  145, 0,   35,  159, 228, 82,  14,  15, 0,   1,  44,  72,  228, 99,  82,  228, 82,  100, 82,  228,
    82,  2,  248, 1,   161, 7,   100, 82,  161, 9,  228, 82, 95,  95,  95,  95,  162, 227, 40,  161, 11,  145,
    0,   40, 159, 162, 161, 13,  95,  95,  98,  82, 228, 82, 133, 160, 0,   240, 216, 0,   0,   0};

u8 g_AreaScript14_39[AREA172_SCRIPT_14_39_BYTES] = {
    13,  33,  128, 40,  128, 72,  232, 2,  161, 3,   99,  82, 228, 82,  100, 82,  228, 82,  2,  248, 1,   95,  95,  162,
    242, 7,   10,  200, 1,   130, 14,  52, 0,   0,   217, 95, 95,  95,  95,  227, 38,  162, 80, 145, 0,   35,  159, 228,
    99,  82,  228, 82,  100, 82,  228, 82, 2,   248, 1,   98, 82,  161, 8,   228, 95,  95,  36, 40,  162, 161, 12,  200,
    7,   130, 95,  95,  99,  82,  228, 82, 100, 82,  228, 82, 2,   248, 1,   84,  97,  227, 41, 162, 161, 0,   239, 0};

u8 g_AreaScript14_40[AREA172_SCRIPT_14_40_BYTES] = {
    13,  33, 128, 36,  128, 72,  161, 5,  80, 145, 0,  35,  159, 200, 3,   2,   99,  82, 228, 82, 100, 82,
    228, 82, 2,   248, 1,   161, 6,   95, 95, 227, 39, 162, 200, 6,   130, 162, 161, 0,  239, 0,  0,   0};

u8 g_AreaScript14_41[AREA172_SCRIPT_14_41_BYTES] = {160, 0,  13, 22, 128, 35,  0,  14, 92,  0,  0,   161,
                                                    2,   14, 92, 0,  0,   162, 95, 95, 227, 44, 162, 255};

u8* g_AreaScripts14[AREA172_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,  g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17,
    g_AreaScript14_18, g_AreaScript14_19, g_AreaScript14_20, g_AreaScript14_21, g_AreaScript14_22, g_AreaScript14_23,
    g_AreaScript14_24, g_AreaScript14_25, g_AreaScript14_26, g_AreaScript14_27, g_AreaScript14_28, g_AreaScript14_29,
    g_AreaScript14_30, g_AreaScript14_31, g_AreaScript14_32, g_AreaScript14_33, g_AreaScript14_34, g_AreaScript14_35,
    g_AreaScript14_36, g_AreaScript14_37, g_AreaScript14_38, g_AreaScript14_39, g_AreaScript14_40, g_AreaScript14_41};

u8 g_AreaCameraScript0[AREA172_CAMERA_SCRIPT_0_BYTES] = {
    232, 2, 161, 17, 13, 11,  0,   44, 128, 131, 161, 18, 13,  6,  128, 44,  128, 131, 161, 19,
    13,  6, 128, 26, 0,  131, 232, 5,  161, 20,  13,  6,  128, 44, 128, 131, 232, 2,   162, 239};

u8 g_AreaCameraScript1[AREA172_CAMERA_SCRIPT_1_BYTES] = {244, 4, 128, 0, 239, 0, 0, 0};

u8 g_AreaCameraScript2[AREA172_CAMERA_SCRIPT_2_BYTES] = {232, 2, 161, 2, 76, 239, 0, 0};

u8* g_AreaCameraScripts[AREA172_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1, g_AreaCameraScript2};

u8 g_AreaSetupChain0[AREA172_SETUP_CHAIN_0_BYTES] = {208, 0, 255, 255, 208, 8, 128, 7, 255, 0, 0, 0};

u8* g_AreaSetupLists[AREA172_SETUP_LISTS_COUNT] = {g_AreaSetupChain0};

PanelPiece g_AreaDefTarget0[AREA172_DEF_TARGET_0_COUNT] = {
    {3,
     {{-32, -96, -416}, {-32, -144, -416}, {32, -96, -416}, {32, -144, -416}},
     {0, 0, -ONE},
     {0xAACC, 0xA5CC, 0xAAD4, 0xA5D4}                                                                                               },
    {3,
     {{-64, -176, -384}, {64, -176, -384}, {-32, -144, -416}, {32, -144, -416}},
     {0, -2120, -3504},
     {0xA0C7, 0xA0D8, 0xA5CC, 0xA5D4}                                                                                               },
    {3,
     {{-64, -64, -384}, {-64, -176, -384}, {-32, -96, -416}, {-32, -144, -416}},
     {-2285, 0, -3399},
     {0xB0C7, 0xA0C7, 0xAACC, 0xA5CC}                                                                                               },
    {3,
     {{64, -64, -384}, {32, -96, -416}, {64, -176, -384}, {32, -144, -416}},
     {2285, 0, -3399},
     {0xB0D8, 0xAAD4, 0xA0D8, 0xA5D4}                                                                                               },
    {3,
     {{64, -64, -384}, {-64, -64, -384}, {32, -96, -416}, {-32, -96, -416}},
     {0, 2120, -3504},
     {0xB0D8, 0xB0C7, 0xAAD4, 0xAACC}                                                                                               },
    {3,
     {{-176, -144, -128}, {-176, -176, -128}, {-176, -144, -240}, {-176, -176, -240}},
     {-ONE, 0, 0},
     {0xC7B0, 0xC7B7, 0xB3B0, 0xB3B7}                                                                                               },
    {3,
     {{-176, -144, -368}, {-176, -144, -240}, {-176, -176, -368}, {-176, -176, -240}},
     {-ONE, 0, 0},
     {0xA0B0, 0xB3B0, 0xA0B7, 0xB3B7}                                                                                               },
    {3,
     {{176, -144, -128}, {176, -144, -240}, {176, -176, -128}, {176, -176, -240}},
     {ONE, 0, 0},
     {0xC7B0, 0xB3B0, 0xC7B7, 0xB3B7}                                                                                               },
    {3,
     {{176, -144, -368}, {176, -176, -368}, {176, -144, -240}, {176, -176, -240}},
     {ONE, 0, 0},
     {0xA0B0, 0xA0B7, 0xB3B0, 0xB3B7}                                                                                               },
    {3,
     {{-144, -144, -128}, {-176, -144, -128}, {-144, -144, -240}, {-176, -144, -240}},
     {0, ONE, 0},
     {0xC7AF, 0xC7A8, 0xB2AF, 0xB2A8}                                                                                               },
    {3,
     {{-144, -144, -368}, {-144, -144, -240}, {-176, -144, -368}, {-176, -144, -240}},
     {0, ONE, 0},
     {0xA0AF, 0xB2AF, 0xA0A8, 0xB2A8}                                                                                               },
    {3,
     {{144, -144, -128}, {144, -144, -240}, {176, -144, -128}, {176, -144, -240}},
     {0, ONE, 0},
     {0xC7A8, 0xB2A8, 0xC7AF, 0xB2AF}                                                                                               },
    {3,
     {{144, -144, -368}, {176, -144, -368}, {144, -144, -240}, {176, -144, -240}},
     {0, ONE, 0},
     {0xA0A8, 0xA0AF, 0xB2A8, 0xB2AF}                                                                                               },
    {3,
     {{-144, -176, -128}, {-144, -144, -128}, {-144, -176, -240}, {-144, -144, -240}},
     {ONE, 0, 0},
     {0xC7B7, 0xC7B0, 0xB3B7, 0xB3B0}                                                                                               },
    {3,
     {{-144, -176, -368}, {-144, -176, -240}, {-144, -144, -368}, {-144, -144, -240}},
     {ONE, 0, 0},
     {0xA0B7, 0xB3B7, 0xA0B0, 0xB3B0}                                                                                               },
    {3,
     {{144, -176, -128}, {144, -176, -240}, {144, -144, -128}, {144, -144, -240}},
     {-ONE, 0, 0},
     {0xC7B7, 0xB3B7, 0xC7B0, 0xB3B0}                                                                                               },
    {3,
     {{144, -176, -368}, {144, -144, -368}, {144, -176, -240}, {144, -144, -240}},
     {-ONE, 0, 0},
     {0xA0B7, 0xA0B0, 0xB3B7, 0xB3B0}                                                                                               },
    {3,
     {{64, -176, -368}, {144, -176, -368}, {64, -176, -240}, {144, -176, -240}},
     {0, ONE, 0},
     {0xC8D6, 0xC8DF, 0xDBD6, 0xDBDF}                                                                                               },
    {3,
     {{-64, -176, -368}, {-64, -176, -240}, {-144, -176, -368}, {-144, -176, -240}},
     {0, ONE, 0},
     {0xC8C2, 0xDBC2, 0xC8B8, 0xDBB8}                                                                                               },
    {3,
     {{-64, -176, -368}, {64, -176, -368}, {-64, -176, -240}, {64, -176, -240}},
     {0, ONE, 0},
     {0xC8C2, 0xC8D6, 0xDBC2, 0xDBD6}                                                                                               },
    {3,
     {{144, -176, -128}, {144, -176, -32}, {64, -176, -128}, {64, -176, -32}},
     {0, ONE, 0},
     {0xEFDF, 0xFFDF, 0xEFD6, 0xFFD6}                                                                                               },
    {3,
     {{-64, -176, -128}, {64, -176, -128}, {-64, -176, -32}, {64, -176, -32}},
     {0, ONE, 0},
     {0xEFC2, 0xEFD6, 0xFFC2, 0xFFD6}                                                                                               },
    {3,
     {{-144, -176, -128}, {-64, -176, -128}, {-144, -176, -32}, {-64, -176, -32}},
     {0, ONE, 0},
     {0xEFB8, 0xEFC2, 0xFFB8, 0xFFC2}                                                                                               },
    {3,
     {{144, -176, -240}, {144, -176, -128}, {64, -176, -240}, {64, -176, -128}},
     {0, ONE, 0},
     {0xDBDF, 0xEFDF, 0xDBD6, 0xEFD6}                                                                                               },
    {3,
     {{-144, -176, -240}, {-64, -176, -240}, {-144, -176, -128}, {-64, -176, -128}},
     {0, ONE, 0},
     {0xDBB8, 0xDBC2, 0xEFB8, 0xEFC2}                                                                                               },
    {3,
     {{-64, -176, -240}, {64, -176, -240}, {-64, -176, -128}, {64, -176, -128}},
     {0, ONE, 0},
     {0xDBC2, 0xDBD6, 0xEFC2, 0xEFD6}                                                                                               },
    {3,
     {{64, 96, -384}, {64, -64, -384}, {176, 16, -384}, {176, -64, -384}},
     {0, 0, -ONE},
     {0xC7D9, 0xB1D9, 0xB9E7, 0xB1E7}                                                                                               },
    {3,
     {{64, -176, -384}, {176, -176, -384}, {64, -64, -384}, {176, -64, -384}},
     {0, 0, -ONE},
     {0xA0D9, 0xA0E7, 0xB0D9, 0xB0E7}                                                                                               },
    {3,
     {{-64, 96, -384}, {-176, 16, -384}, {-64, -64, -384}, {-176, -64, -384}},
     {0, 0, -ONE},
     {0xC7C6, 0xB9B8, 0xB1C6, 0xB1B8}                                                                                               },
    {3,
     {{-64, -176, -384}, {-64, -64, -384}, {-176, -176, -384}, {-176, -64, -384}},
     {0, 0, -ONE},
     {0xA0C6, 0xB0C6, 0xA0B8, 0xB0B8}                                                                                               },
    {3,
     {{-64, 96, -384}, {-64, -64, -384}, {64, 96, -384}, {64, -64, -384}},
     {0, 0, -ONE},
     {0xC7C7, 0xB1C7, 0xC7D8, 0xB1D8}                                                                                               },
    {3,
     {{176, 16, -368}, {64, 96, -368}, {176, 16, -384}, {64, 96, -384}},
     {2438, 3291, 0},
     {0xADFF, 0xADE8, 0xA8FF, 0xA8E8}                                                                                               },
    {3,
     {{-176, 16, -368}, {-176, 16, -384}, {-64, 96, -368}, {-64, 96, -384}},
     {-2438, 3291, 0},
     {0xADFF, 0xA8FF, 0xADE8, 0xA8E8}                                                                                               },
    {3,
     {{176, -64, -368}, {176, 16, -368}, {176, -64, -384}, {176, 16, -384}},
     {ONE, 0, 0},
     {0xB5F1, 0xB5E8, 0xB0F1, 0xB0E8}                                                                                               },
    {3,
     {{-176, -64, -368}, {-176, -64, -384}, {-176, 16, -368}, {-176, 16, -384}},
     {-ONE, 0, 0},
     {0xB5F1, 0xB0F1, 0xB5E8, 0xB0E8}                                                                                               },
    {3,
     {{-64, 96, -368}, {-64, 96, -384}, {64, 96, -368}, {64, 96, -384}},
     {0, ONE, 0},
     {0xA5E8, 0xA0E8, 0xA5FF, 0xA0FF}                                                                                               },
    {3,
     {{176, -176, -368}, {176, -64, -368}, {176, -176, -384}, {176, -64, -384}},
     {ONE, 0, 0},
     {0xB5FF, 0xB5F1, 0xB0FF, 0xB0F1}                                                                                               },
    {3,
     {{-176, -176, -368}, {-176, -176, -384}, {-176, -64, -368}, {-176, -64, -384}},
     {-ONE, 0, 0},
     {0xB5FF, 0xB0FF, 0xB5F1, 0xB0F1}                                                                                               },
    {3,
     {{-144, 64, -32}, {-176, 64, -32}, {-144, 64, -48}, {-176, 64, -48}},
     {0, ONE, 0},
     {0xC757, 0xC753, 0xC257, 0xC253}                                                                                               },
    {3,
     {{144, 64, -32}, {144, 64, -48}, {176, 64, -32}, {176, 64, -48}},
     {0, ONE, 0},
     {0xC753, 0xC253, 0xC757, 0xC257}                                                                                               },
    {3,
     {{-176, -64, -128}, {-144, -64, -128}, {-176, 64, -48}, {-144, 64, -48}},
     {0, 2120, -3504},
     {0xB367, 0xB767, 0xB353, 0xB753}                                                                                               },
    {3,
     {{-144, 64, -32}, {-144, 64, -48}, {-144, -64, -32}, {-144, -64, -128}},
     {ONE, 0, 0},
     {0xC778, 0xC278, 0xC787, 0xB887}                                                                                               },
    {3,
     {{176, -64, -128}, {176, 64, -48}, {144, -64, -128}, {144, 64, -48}},
     {0, 2120, -3504},
     {0xB767, 0xB753, 0xB367, 0xB353}                                                                                               },
    {3,
     {{144, 64, -32}, {144, -64, -32}, {144, 64, -48}, {144, -64, -128}},
     {-ONE, 0, 0},
     {0xC778, 0xC787, 0xC278, 0xB887}                                                                                               },
    {3,
     {{-176, -176, -128}, {-144, -176, -128}, {-176, -64, -128}, {-144, -64, -128}},
     {0, 0, -ONE},
     {0xB377, 0xB777, 0xB368, 0xB768}                                                                                               },
    {3,
     {{176, -176, -128}, {176, -64, -128}, {144, -176, -128}, {144, -64, -128}},
     {0, 0, -ONE},
     {0xB777, 0xB768, 0xB377, 0xB368}                                                                                               },
    {3,
     {{-176, 64, -32}, {-176, -64, -32}, {-176, 64, -48}, {-176, -64, -128}},
     {-ONE, 0, 0},
     {0xC758, 0xC767, 0xC258, 0xB867}                                                                                               },
    {3,
     {{176, 64, -32}, {176, 64, -48}, {176, -64, -32}, {176, -64, -128}},
     {ONE, 0, 0},
     {0xC758, 0xC258, 0xC767, 0xB867}                                                                                               },
    {3,
     {{-144, -176, -32}, {-144, -64, -32}, {-144, -176, -128}, {-144, -64, -128}},
     {ONE, 0, 0},
     {0xC797, 0xC788, 0xB897, 0xB888}                                                                                               },
    {3,
     {{144, -176, -32}, {144, -176, -128}, {144, -64, -32}, {144, -64, -128}},
     {-ONE, 0, 0},
     {0xC797, 0xB897, 0xC788, 0xB888}                                                                                               },
    {3,
     {{-176, -64, -32}, {-176, -176, -32}, {-176, -64, -128}, {-176, -176, -128}},
     {-ONE, 0, 0},
     {0xC768, 0xC777, 0xB868, 0xB877}                                                                                               },
    {3,
     {{176, -64, -32}, {176, -64, -128}, {176, -176, -32}, {176, -176, -128}},
     {ONE, 0, 0},
     {0xC768, 0xB868, 0xC777, 0xB877}                                                                                               },
    {3,
     {{176, -64, -32}, {64, -64, -32}, {176, -176, -32}, {64, -176, -32}},
     {0, 0, -ONE},
     {0xD8AF, 0xD8A0, 0xC8AF, 0xC8A0}                                                                                               },
    {3,
     {{-64, -64, -32}, {-64, -176, -32}, {64, -64, -32}, {64, -176, -32}},
     {0, 0, -ONE},
     {0xD88E, 0xC88E, 0xD8A0, 0xC8A0}                                                                                               },
    {3,
     {{-176, -64, -32}, {-176, -176, -32}, {-64, -64, -32}, {-64, -176, -32}},
     {0, 0, -ONE},
     {0xD880, 0xC880, 0xD88E, 0xC88E}                                                                                               },
    {3,
     {{176, 64, -32}, {64, 64, -32}, {176, -64, -32}, {64, -64, -32}},
     {0, 0, -ONE},
     {0xE7AF, 0xE7A0, 0xD8AF, 0xD8A0}                                                                                               },
    {3,
     {{-176, 64, -32}, {-176, -64, -32}, {-64, 64, -32}, {-64, -64, -32}},
     {0, 0, -ONE},
     {0xE780, 0xD880, 0xE78E, 0xD88E}                                                                                               },
    {3,
     {{176, -176, 0}, {176, -64, 0}, {176, -176, -32}, {176, -64, -32}},
     {ONE, 0, 0},
     {0xC8B5, 0xD8B5, 0xC8B0, 0xD8B0}                                                                                               },
    {3,
     {{-176, -176, 0}, {-176, -176, -32}, {-176, -64, 0}, {-176, -64, -32}},
     {-ONE, 0, 0},
     {0xC8B5, 0xC8B0, 0xD7B5, 0xD7B0}                                                                                               },
    {3,
     {{-64, 64, -32}, {-64, -64, -32}, {64, 64, -32}, {64, -64, -32}},
     {0, 0, -ONE},
     {0xE78E, 0xD88E, 0xE7A0, 0xD8A0}                                                                                               },
    {3,
     {{176, 176, -32}, {64, 176, -32}, {176, 64, -32}, {64, 64, -32}},
     {0, 0, -ONE},
     {0xF7AF, 0xF7A0, 0xE7AF, 0xE7A0}                                                                                               },
    {3,
     {{-176, 176, -32}, {-176, 64, -32}, {-64, 176, -32}, {-64, 64, -32}},
     {0, 0, -ONE},
     {0xF780, 0xE780, 0xF78E, 0xE78E}                                                                                               },
    {3, {{176, -64, 0}, {176, 64, 0}, {176, -64, -32}, {176, 64, -32}},                {ONE, 0, 0}, {0xD8B5, 0xE7B5, 0xD8B0, 0xE7B0}},
    {3,
     {{-176, -64, 0}, {-176, -64, -32}, {-176, 64, 0}, {-176, 64, -32}},
     {-ONE, 0, 0},
     {0xD7B5, 0xD7B0, 0xE6B5, 0xE6B0}                                                                                               },
    {3,
     {{-64, 176, -32}, {-64, 64, -32}, {64, 176, -32}, {64, 64, -32}},
     {0, 0, -ONE},
     {0xF78E, 0xE78E, 0xF7A0, 0xE7A0}                                                                                               },
    {3, {{176, 176, 0}, {176, 176, -32}, {176, 64, 0}, {176, 64, -32}},                {ONE, 0, 0}, {0xF7B5, 0xF7B0, 0xE7B5, 0xE7B0}},
    {3,
     {{-176, 176, 0}, {-176, 64, 0}, {-176, 176, -32}, {-176, 64, -32}},
     {-ONE, 0, 0},
     {0xF7B5, 0xE6B5, 0xF7B0, 0xE6B0}                                                                                               },
    {3, {{64, 176, 0}, {64, 176, -32}, {176, 176, 0}, {176, 176, -32}},                {0, ONE, 0}, {0xFDA0, 0xF8A0, 0xFDAF, 0xF8AF}},
    {3,
     {{-64, 176, 0}, {-176, 176, 0}, {-64, 176, -32}, {-176, 176, -32}},
     {0, ONE, 0},
     {0xFD8E, 0xFD80, 0xF88E, 0xF880}                                                                                               },
    {3, {{-64, 176, 0}, {-64, 176, -32}, {64, 176, 0}, {64, 176, -32}},                {0, ONE, 0}, {0xFD8E, 0xF88E, 0xFDA0, 0xF8A0}},
};

AreaDefRow g_AreaDefRows[AREA172_DEF_ROWS_COUNT] = {
    {{70, 0, 1, 8}, g_AreaDefTarget0}
};

u8 g_AreaRoutePoints[AREA172_ROUTE_POINTS_BYTES] = {0,   0,   192, 255, 224, 255, 176, 255, 96, 0,
                                                    224, 255, 80,  0,   96,  0,   224, 255, 0,  0};

Callback g_AreaSteps[AREA172_STEPS_COUNT] = {
    Area_TeepoFightConfirmWarp,   Area_TeepoFightClearEventFlag78, Area_TeepoFightSkipScriptIfReiPresent,
    Area_TeepoFightUpdateFall,    Area_TeepoFightUpdateSlide,      Area_TeepoDrift,
    Area_TeepoFightSpawnEffect92, Area_TeepoFightTintOn,           Area_TeepoFightTintOff};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       g_AreaRoutePoints,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[13],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       0,
                       0,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[1],
                       Area_TeepoInitCell};

/* D_801F6770 */
Callback g_AreaTeepoFightFallStepHandlers[AREA172_TEEPO_FIGHT_FALL_STEP_HANDLERS_COUNT] = {Area_TeepoFightFallStart,
                                                                                           Area_TeepoFightFallStep};

/* D_801F6778 */
Callback g_AreaTeepoSlideStepHandlers[AREA172_TEEPO_SLIDE_STEP_HANDLERS_COUNT] = {Area_TeepoSlideStart,
                                                                                  Area_TeepoSlideFadeTint};

/* D_801F6780 */
s8 g_AreaTeepoShakeOffsets[AREA172_TEEPO_SHAKE_OFFSETS_BYTES] = {-1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0, -1, 0, 1, 0};

/* D_801F6790 */
Callback g_AreaTeepoPanelModeHandlers[AREA172_TEEPO_PANEL_MODE_HANDLERS_COUNT] = {
    Area_TeepoPanelStart, Area_TeepoPanelGrow, Area_TeepoPanelHold};
