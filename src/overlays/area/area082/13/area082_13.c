#include "area082_13.h"
#include "hooks/viewport.h"

#define AREA082_ANGEL_TOWER_OUTSIDE_SETUP_STREAM_BYTES         1060
#define AREA082_ANGEL_TOWER_OUTSIDE_SCRIPTS_COUNT              15
#define AREA082_ANGEL_TOWER_OUTSIDE_SCRIPTS_14_STREAM_BYTES    1256
#define AREA082_ANGEL_TOWER_OUTSIDE_SCRIPTS_14_COUNT           17
#define AREA082_ANGEL_TOWER_OUTSIDE_CAMERA_SCRIPT_STREAM_BYTES 88
#define AREA082_ANGEL_TOWER_OUTSIDE_CAMERA_SCRIPTS_COUNT       2
#define AREA082_ANGEL_TOWER_OUTSIDE_SETUP_CHAIN_BYTES          128
#define AREA082_ANGEL_TOWER_OUTSIDE_SETUP_LISTS_COUNT          7
#define AREA082_ANGEL_TOWER_OUTSIDE_AREA_SCRIPTS_COUNT         4

/* area082: one source file; the bytes show no boundary inside this image. */

#define AREA082_FROM_COUNT                                     2
#define AREA082_TO_COUNT                                       2
#define AREA082_POS_COUNT                                      3
#define AREA082_POINT_COUNT                                    3
#define AREA082_CAMERA_BYTES                                   48

static void Area_AngelTowerRingDraw(void);

static void Area_AngelTowerSparkDraw(void);
static void Area_AngelTowerSpinDrawImage(void);
static void Area_AngelTowerDrawTrail(s32 turn, s32 count, s32 angle, s32 height);
static void Area_AngelTowerShadePalette(s32 scale);
static void Area_DrawGradient(s32 colors);

/* func_801F2C04 */
MATCH static void Area_AngelTowerRingUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaAngelTowerRingModeHandlers, SELF(Actor)->header.mode);
    if (SELF(Actor)->header.mode != 0) {
        Area_AngelTowerRingDraw();
    }
}

/* func_801F2C6C */
MATCH static void Area_AngelTowerRingStart(void) {
    Actor* actor;

    actor                 = SELF(Actor);
    actor->script_section = 0x20;
    actor->angle.x        = 0;
    actor->angle.y        = 0;
    actor->angle.z        = 0;
    actor->header.mode    = actor->header.mode + 1;
}

/* func_801F2C9C */
MATCH static void Area_AngelTowerRingGrow(void) {
    u16 remaining;

    remaining                   = SELF(Actor)->script_section - 1;
    SELF(Actor)->script_section = remaining;
    SELF(Actor)->angle.x += 4;
    SELF(Actor)->angle.y += 4;
    if (!(remaining & HALF_MASK)) {
        SELF(Actor)->script_section = 0x10;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2CF0 */
MATCH static void Area_AngelTowerRingWait(void) {
    u16    timer;
    Actor* actor;

    actor                 = SELF(Actor);
    timer                 = actor->script_section - 1;
    actor->script_section = timer;
    if (!(timer & HALF_MASK)) {
        actor->script_section = 12;
        actor->header.mode    = actor->header.mode + 1;
    }
}

/* func_801F2D30 */
MATCH static void Area_AngelTowerRingRise(void) {
    Actor* work;
    u16    timer;

    work                 = SELF(Actor);
    work->script_section = timer = work->script_section - 1;
    work->pos.z.fixed += TO_COORD(64);
    work->angle.x -= 6;
    work->angle.y += 6;
    if (timer == 0) {
        work->script_section = 0x18;
        work->header.mode++;
    }
}

/* func_801F2D90 */
MATCH static void Area_AngelTowerRingShrink(void) {
    u16 remaining;

    remaining                   = SELF(Actor)->script_section - 1;
    SELF(Actor)->script_section = remaining;
    SELF(Actor)->angle.x += 3;
    SELF(Actor)->angle.y -= 3;
    if (!(remaining & HALF_MASK)) {
        SELF(Actor)->script_section = 0x10;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2DE4 */
MATCH static void Area_AngelTowerRingAim(void) {
    DVECTOR from[AREA082_FROM_COUNT];
    DVECTOR to[AREA082_TO_COUNT];
    s32     pos[AREA082_POS_COUNT];
    MATRIX  matrix;

    SELF(Actor)->script_section -= 1;
    if (SELF(Actor)->script_section == 0) {
        Camera_SetMatrix(&matrix);
        pos[0] = SELF(Actor)->pos.x.fixed;
        pos[1] = SELF(Actor)->pos.y.fixed;
        pos[2] = SELF(Actor)->pos.z.fixed;
        Camera_ProjectPoint(pos, from);
        pos[1] += COORD_ONE;
        Camera_ProjectPoint(pos, to);
        SELF(Actor)->angle.z        = ratan2(to[0].vy - from[0].vy, to[0].vx - from[0].vx) + ANGLE_90;
        SELF(Actor)->script_section = 30;
        SELF(Actor)->vel.y          = 0;
        SELF(Actor)->header.mode += 1;
    }
}

/* func_801F2EC8 */
MATCH static void Area_AngelTowerRingFall(void) {
    Actor* work = SELF(Actor);

    work->vel.y += 8192;
    work->pos.y.fixed += work->vel.y;
    work->angle.x -= 6;
    if (work->angle.x < 8) {
        work->angle.x = 8;
    }
    SELF(Actor)->angle.y += 6;
    if (--SELF(Actor)->script_section == 0) {
        Actor_Clear();
    }
}

#include "shared/GFX_DrawRingFan.inc.c"

/* func_801F2F50 */
MATCH static void Area_AngelTowerDrawRingFan(Vec3S32* pos, s16 radius_a, s16 radius_b, u16 angle_b, u8 shade_a,
                                             u8 shade_b) {
    GFX_DrawRingFan(pos, radius_a, radius_b, angle_b, shade_a, shade_b);
}

/* func_801F3264 */
MATCH static void Area_AngelTowerRingDraw(void) {
    Vec3S32 pos;
    s16     x;
    s16     y;
    u16     z;

    GFX_AddDitheredDrawMode(GFX_LAYER_UI, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 0x380, 0x100));
    pos.x = SELF(Actor)->pos.x.fixed;
    pos.y = SELF(Actor)->pos.y.fixed;
    pos.z = SELF(Actor)->pos.z.fixed;
    x     = SELF(Actor)->angle.x;
    y     = SELF(Actor)->angle.y;
    z     = SELF(Actor)->angle.z;
    Area_AngelTowerDrawRingFan(&pos, x, y, z, 0xC0, 0);
}

/* func_801F3304 */
MATCH static void Area_AngelTowerSparkUpdate(void) {
    g_AreaAngelTowerSparkModeHandlers[SELF(Actor)->header.mode]();
    if (SELF(Actor)->header.mode != 0) {
        Area_AngelTowerSparkDraw();
    }
}

/* func_801F336C */
MATCH static void Area_AngelTowerSparkStart(void) {
    Actor* actor;

    actor              = SELF(Actor);
    actor->screen_x    = 256;
    actor->screen_y    = 0;
    actor->sort_key    = 24;
    actor->header.mode = actor->header.mode + 1;
}

/* func_801F3398 */
MATCH static void Area_AngelTowerSparkRise(void) {
    s16 t;

    SELF(Actor)->screen_y += 0x80;
    t                     = SELF(Actor)->sort_key - 1;
    SELF(Actor)->sort_key = t;
    if (t == 0) {
        Area_ClearWorkColumn();
        SELF(Actor)->sort_key = 300;
        SELF(Actor)->header.mode++;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 9));
    }
}

/* func_801F3408 */
MATCH static void Area_AngelTowerSparkEmit(void) {
    if (g_FrameCount & 1) {
        Area_AddSpark();
    }
    Area_StepSparks();
    if (*g_ScriptVars == 0x29) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F3470 */
MATCH static void Area_AngelTowerSparkSettle(void) {
    if (Area_StepSparks() == 0) {
        SELF(Actor)->sort_key = 0x10;
        SELF(Actor)->header.mode++;
    }
}

/* func_801F34B8 */
MATCH static void Area_AngelTowerSparkShrink(void) {
    u16 scroll;
    u16 count;

    scroll                = SELF(Actor)->screen_x - 0x10;
    count                 = SELF(Actor)->sort_key - 1;
    SELF(Actor)->sort_key = count;
    SELF(Actor)->screen_x = scroll;
    scroll                = (count << 16) == 0;
    if (scroll) {
        Actor_Clear();
    }
}

/* Draws a pillar of light at the task's position: sixteen semi-transparent Gouraud quads between a ring at the
 * task's radius and the same ring raised by the task's screen_y, with a shade that alternates each frame and
 * steps by 4 per segment. */
/* func_801F3500 */
MATCH static void Area_AngelTowerSparkDraw(void) {
    DVECTOR  last_inner;
    DVECTOR  last_outer;
    DVECTOR  inner;
    DVECTOR  outer;
    s32      point[AREA082_POINT_COUNT];
    MATRIX   matrix;
    u8       camera[AREA082_CAMERA_BYTES];
    POLY_G4* prim;
    s32      angle;
    s32      shade;
    u8       i;

    /* The camera call ignores its argument, so camera stays unused. */
    Camera_SetMatrix(&matrix);
    angle    = 0;
    point[0] = SELF(Actor)->pos.x.fixed + (((s16)SELF(Actor)->screen_x * rcos(0)) >> 4);
    point[1] = SELF(Actor)->pos.y.fixed + (((s16)SELF(Actor)->screen_x * rsin(0)) >> 4);
    point[2] = SELF(Actor)->pos.z.fixed;
    Camera_ProjectPoint(point, &inner);
    point[2] = SELF(Actor)->pos.z.fixed + TO_COORD(SELF(Actor)->screen_y);
    Camera_ProjectPoint(point, &outer);
    shade = ((g_FrameCount & 1) << 2) | 0x20;
    for (i = 0; i < AREA_RING_POINTS; i++) {
        last_inner = inner;
        last_outer = outer;
        angle += AREA_RING_ANGLE_STEP;
        point[0] = SELF(Actor)->pos.x.fixed + (((s16)SELF(Actor)->screen_x * rcos((u16)angle)) >> 4);
        point[1] = SELF(Actor)->pos.y.fixed + (((s16)SELF(Actor)->screen_x * rsin((u16)angle)) >> 4);
        point[2] = SELF(Actor)->pos.z.fixed;
        Camera_ProjectPoint(point, &inner);
        point[2] = SELF(Actor)->pos.z.fixed + TO_COORD(SELF(Actor)->screen_y);
        Camera_ProjectPoint(point, &outer);

        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y),
                    NULL);
        Area_CellAddPrim(point[0], point[1], 0, sizeof(DR_MODE));
        prim = GFX_BeginPolyG4(1);
        setXY4(prim, last_inner.vx, last_inner.vy, last_outer.vx, last_outer.vy, inner.vx, inner.vy, outer.vx,
               outer.vy);
        setRGB0(prim, shade, shade, shade);
        setRGB1(prim, shade, shade, shade);
        if ((u8)(i - 4) >= 8) {
            shade += 4;
        } else {
            shade -= 4;
        }
        setRGB2(prim, shade, shade, shade);
        setRGB3(prim, shade, shade, shade);
        Area_CellAddPrim(point[0], point[1], 0, sizeof(POLY_G4));
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y),
                    NULL);
        Area_CellAddPrim(point[0], point[1], 0, sizeof(DR_MODE));
    }
}

/* Shared code, placed here for link order. */
#include "shared/Area_DrawSparkCell.inc.c"

/* func_801F3910 */
#include "shared/Area_ClearWorkColumn.inc.c"

/* func_801F393C */
#include "shared/Area_AddSpark.inc.c"

#include "shared/Area_StepSparks.inc.c"

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F3B5C */
MATCH static void Area_AngelTowerSpinUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaAngelTowerSpinStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3BA0 */
MATCH static void Area_AngelTowerSpinStart(void) {
    Actor* task;
    s32    vx;
    s32    vy;

    if (g_ScriptVars[0] != 5) {
        return;
    }
    SYS_SetFlag(g_Scenario2Flags + 0x40, 4);
    task               = SELF(Actor);
    vx                 = task->vel.x;
    vy                 = task->vel.y;
    task->pos.z.fixed  = 0x3A0;
    task->pos.x.fixed  = ((vx + 0x4B8000) >> 9) - AREA_CELL_ORIGIN;
    task->pos.y.fixed  = ((vy + 0x568000) >> 9) - AREA_CELL_ORIGIN;
    task->vel.z        = 340000;
    task->screen_y     = 128;
    task->sort_key     = 0;
    task->vel.y        = 0;
    task->vel.x        = 0;
    task->param.value  = 2;
    SELF(Actor)->timer = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
    SELF(Actor)->header.step++;
    Area_AngelTowerSpinDrawImage();
}

/* func_801F3C7C */
MATCH static void Area_AngelTowerSpinPulse1(void) {
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 17U) {
        SELF(Actor)->timer       = 0;
        SELF(Actor)->param.value = 1;
        SELF(Actor)->header.step += 1;
    }
    Area_AngelTowerSpinDrawImage();
}

/* func_801F3D04 */
MATCH static void Area_AngelTowerSpinPulse2(void) {
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 17U) {
        SELF(Actor)->timer       = 0;
        SELF(Actor)->param.value = 2;
        SELF(Actor)->header.step += 1;
    }
    Area_AngelTowerSpinDrawImage();
}

/* func_801F3D8C */
MATCH static void Area_AngelTowerSpinPulseEnd(void) {
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 17) {
        SELF(Actor)->timer = 0;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
        SELF(Actor)->header.step++;
    }
    Area_AngelTowerSpinDrawImage();
}

/* Emit the effect's four sprites, then its ring from the offset table, and advance the step. */
/* func_801F3E08 */
MATCH static void Area_AngelTowerSpinTrailsIn(void) {
    s32 i;
    s32 x;
    s32 y;

    setVector(&g_ScratchPadVectors[0], -0x1A40, -0x14C0, 0x160);
    g_ScratchPadVectors[1].vx = 0x620;
    g_ScratchPadVectors[1].vy = 0;

    i = 0;
    do {
        g_ScratchPadVectors[1].vz = (g_FrameCount << 5) + (i << 10);
        Area_AngelTowerDrawTrail(SELF(Actor)->timer << 2, 0x1F, 0xE00 + i * 0x400, 0x18);
        i++;
    } while (i < 4);

    if (SELF(Actor)->timer >= 3) {
        g_ScratchPadVectors[0].vz = 0x3A0;
        g_ScratchPadVectors[1].vx = 0x400;
        g_ScratchPadVectors[1].vy = 0;

        i = 0;
        do {
            x                         = g_AreaAngelTowerSpinCorners[i].x * 3;
            x                         = ((x << 16) + 0x4B8000) >> 9;
            g_ScratchPadVectors[0].vx = x - AREA_CELL_ORIGIN;
            y                         = g_AreaAngelTowerSpinCorners[i].y * 3;
            y                         = ((y << 16) + 0x568000) >> 9;
            g_ScratchPadVectors[0].vy = y - AREA_CELL_ORIGIN;
            g_ScratchPadVectors[1].vz = (g_FrameCount << 5) + (i << 10);
            Area_AngelTowerDrawTrail(0, 0x1E, i << 10, 0x10);
            i++;
        } while (i < 4);
    }

    Area_AngelTowerSpinDrawImage();
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 8) {
        SELF(Actor)->header.step++;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
    }
}

/* Emit the effect's four ring points from the offset table and step its timer. */
/* func_801F4008 */
MATCH static void Area_AngelTowerSpinTrailsOut(void) {
    s32 i;
    s32 x;
    s32 y;

    g_ScratchPadVectors[0].vz = 0x3A0;
    g_ScratchPadVectors[1].vx = 0x400;
    g_ScratchPadVectors[1].vy = 0;

    i = 0;
    do {
        x                         = g_AreaAngelTowerSpinCorners[i].x * 3;
        x                         = ((x << 16) + 0x4B8000) >> 9;
        g_ScratchPadVectors[0].vx = x - AREA_CELL_ORIGIN;

        y                         = g_AreaAngelTowerSpinCorners[i].y * 3;
        y                         = ((y << 16) + 0x568000) >> 9;
        g_ScratchPadVectors[0].vy = y - AREA_CELL_ORIGIN;
        g_ScratchPadVectors[1].vz = (g_FrameCount << 5) + (i << 10);

        Area_AngelTowerDrawTrail((SELF(Actor)->timer - 8) << 2, 0x1E, i << 10, 0x10);
        i++;
    } while (i < 4);

    Area_AngelTowerSpinDrawImage();
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 16) {
        g_ScriptVars[0]++;
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step++;
    }
}

/* func_801F4190 */
MATCH static void Area_AngelTowerSpinTurn(void) {
    Actor* work;
    Actor* band;
    Actor* actor;
    s32    value;
    s32    quotient;
    s32    roll;

    work     = SELF(Actor);
    value    = work->vel.z;
    quotient = value / 10000;
    value += quotient * (quotient - 10);
    work->sort_key = (work->sort_key - work->vel.z / 10000) & 0xFFD;
    work->vel.z    = value;
    if ((work->screen_x & 0x800) != (work->sort_key & 0x800)) {
        work->param.value = ((s16)work->sort_key >> 11) + 1;
    }
    band           = SELF(Actor);
    band->screen_x = band->sort_key;
    if ((u32)(band->vel.z - 680000) <= 340000u) {
        roll               = rand();
        SELF(Actor)->vel.x = roll & 0x1000;
        roll               = rand();
        SELF(Actor)->vel.y = roll & 0x1000;
    }
    if (SELF(Actor)->vel.z > 1019999) {
        roll               = rand();
        SELF(Actor)->vel.x = roll & 0x2000;
        roll               = rand();
        SELF(Actor)->vel.y = roll & 0x2000;
        if (g_ScriptVars[0] == 6) {
            g_ScriptVars[0]++;
        }
    }
    actor = SELF(Actor);
    if (actor->vel.z > 1369999) {
        actor->header.step++;
    }
    Area_AngelTowerSpinDrawImage();
}

/* func_801F4334 */
MATCH void Area_AngelTowerSpinFade(void) {
    Actor* task;
    u16    x;
    s16    y;

    task           = SELF(Actor);
    task->sort_key = (task->sort_key - (task->vel.z / 10000)) & 0xFFD;

    SELF(Actor)->vel.x = RANDOM_MASK(0x2000);
    SELF(Actor)->vel.y = RANDOM_MASK(0x2000);

    if ((SELF(Actor)->screen_x & 0x800) != (SELF(Actor)->sort_key & 0x800)) {
        if (SELF(Actor)->screen_y >= 0x41) {
            SELF(Actor)->param.facing = ((s16)SELF(Actor)->sort_key >> 11) + 1;
        }
    }

    y                     = SELF(Actor)->screen_y - 2;
    x                     = SELF(Actor)->sort_key;
    SELF(Actor)->screen_y = y;
    SELF(Actor)->screen_x = x;
    if (y == 0) {
        g_ScriptVars[0] += 1;
        Actor_Clear();
    }
    Area_AngelTowerSpinDrawImage();
}

/* Draws the four tiled sections of the actor's rotating ground ring. */
/* func_801F4430 */
MATCH static void Area_AngelTowerSpinDrawImage(void) {
    SVECTOR   rot;
    SVECTOR   pos;
    MATRIX    matrix;
    s32       flag;
    s32       depth;
    POLY_FT4* prim;
    SVECTOR*  quad;
    s32       i;
    s32       next;
    s16       screen_y;
    s32       y;
    u32       tile;

    setVector(&pos, SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->pos.z.fixed);
    rot.vy = 0;
    rot.vx = 0;
    rot.vz = SELF(Actor)->sort_key;

    PushMatrix();
    RotTransMatrix(&pos, matrix, &flag);
    RotMatrix(&rot, &matrix);
    MulMatrix2(&g_CameraMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    if (SELF(Actor)->param.value != 0) {
        tile = (1U << 28) | (3U << 24) | (1U << 15) | (TPAGE_ABR_ADD << 12) | 0x0F;
        SND_SEPlay(SELF(Actor)->param.value + 0x201);
        SELF(Actor)->param.value = 0;
    } else {
        tile = (1U << 28) | (3U << 24) | (1U << 15) | (TPAGE_ABR_ADD << 12) | (1U << 11) | 0x0C;
    }

    i    = 0;
    quad = g_ScratchPadVectors;
    do {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);

        quad[1].vy = 0;
        quad[0].vy = 0;
        quad[1].vx = 0;
        quad[0].vx = 0;
        quad[2].vx = (g_AreaAngelTowerSpinCorners[i].x * 3) << 7;
        quad[2].vy = (g_AreaAngelTowerSpinCorners[i].y * 3) << 7;
        next       = (i + 1) & 3;
        quad[3].vx = (g_AreaAngelTowerSpinCorners[next].x * 3) << 7;
        quad[3].vy = (g_AreaAngelTowerSpinCorners[next].y * 3) << 7;
        quad[1].vz = -0x240;
        quad[0].vz = -0x240;
        quad[3].vz = 0;
        quad[2].vz = 0;

        RotTransPers4(&quad[0], &quad[1], &quad[2], &quad[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                      (s32*)&prim->x3, &depth, &flag);

        screen_y = SELF(Actor)->screen_y;
        if (screen_y >= 0x41) {
            y = (rcos(SELF(Actor)->sort_key + (i << 10)) >> 7) + 0x20;
            y = SELF(Actor)->screen_y - y;
        } else {
            y = screen_y;
        }
        Area_ApplyTileToQuad(tile | ((u32)(y & -8) << 16), prim, 1);
        GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(POLY_FT4));
        i++;
    } while (i < 4);

    PopMatrix();
}

/* func_801F46C8 */
MATCH static void Area_AngelTowerDrawTrail(s32 turn, s32 count, s32 angle, s32 height) {
    MATRIX   matrix;
    POLY_G4* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      j;
    s32      side;
    s32      tpage;
    s32      ring_offset;

    PushMatrix();
    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_SCENE_BACK, tpage);

    RotTrans(&g_ScratchPadVectors[0], (VECTOR*)matrix.t, &flag);
    RotMatrix(&g_ScratchPadVectors[1], &matrix);
    RotMatrixZ(angle, &matrix);
    MulMatrix2(&g_CameraMatrix, &matrix);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);

    for (i = turn; i < count; i++) {
        g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx = 0;
        ring_offset                                           = (i + 1) * 2;
        g_ScratchPadVectors[2].vy                             = g_AreaAngelTowerTrailProfile[ring_offset - 1] * height;
        g_ScratchPadVectors[3].vy                             = g_AreaAngelTowerTrailProfile[ring_offset + 1] * height;
        g_ScratchPadVectors[2].vz                             = -g_AreaAngelTowerTrailProfile[ring_offset - 2] * 48;
        g_ScratchPadVectors[3].vz                             = -g_AreaAngelTowerTrailProfile[ring_offset] * 48;

        j    = 0;
        side = -1;
        do {
            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            RotTransPers3(&g_ScratchPadVectors[2], &g_ScratchPadVectors[3], &g_ScratchPadVectors[0], (s32*)&prim->x0,
                          (s32*)&prim->x1, (s32*)g_ScratchPad.screen, &depth, &flag);
            setRGB0(prim, 0xC8, 0xB4, 0x0A);
            setRGB1(prim, 0xC8, 0xB4, 0x0A);
            setRGB2(prim, 0, 0, 0);
            setRGB3(prim, 0, 0, 0);
            prim->x2 = prim->x0 - side;
            prim->x3 = prim->x1 - side;
            prim->y2 = prim->y0 - side;
            prim->y3 = prim->y1 - side;
            GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(POLY_G4));
            side += 2;
            j++;
        } while (j < 2);
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_SCENE_BACK, tpage);
    PopMatrix();
}

/* Dispatch the scratchpad state byte through the overlay's handler table. */
/* func_801F49D4 */
MATCH static void Area_AngelTowerSkyUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaAngelTowerSkyStepHandlers, SELF(Actor)->header.step);
}

/* func_801F4A18 */
MATCH void Area_AngelTowerSkyStart(void) {
    s32    x_offset = TO_COORD(35) + COORD_HALF;
    s32    y_offset = TO_COORD(27) + COORD_HALF;
    Actor* work     = SELF(Actor);
    s32    x;
    s32    y;
    u8     state;

    work->pos.z.fixed = -0x4C0;
    x                 = work->vel.x;
    y                 = work->vel.y;
    state             = work->header.step + 1;
    work->vel.z       = 340000;
    work->sort_key    = 0;
    work->screen_y    = 96;
    work->vel.y       = 0;
    work->vel.x       = 0;
    work->pos.x.fixed = ((x + x_offset) >> 9) - AREA_CELL_ORIGIN;
    work->pos.y.fixed = ((y + y_offset) >> 9) - AREA_CELL_ORIGIN;
    work->header.step = state;
}

/* func_801F4A90 */
MATCH void Area_AngelTowerSkyWaitDim(void) {
    if (*g_ScriptVars == 0x26) {
        Area_AngelTowerShadePalette(0x40);
        g_AreaBackdropFlags = 0;
        Area_DrawGradient(-1);
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step++;
    }
}

/* func_801F4AFC */
MATCH void Area_AngelTowerSkyUndim(void) {
    Actor* actor;

    Area_AngelTowerShadePalette(0x80);
    actor               = SELF(Actor);
    g_AreaBackdropFlags = 1;
    actor->header.step  = actor->header.step + 1;
}

/* func_801F4B3C */
MATCH void Area_AngelTowerSkyWarm(void) {
    Actor* draw_cell;
    Actor* inc_cell;
    Actor* gate_cell;
    Actor* reset_cell;
    s32    level;
    u32    color;

    draw_cell = SELF(Actor);
    level     = draw_cell->timer;
    color     = (u32)1 << 28 | ((u32)(0x1F - level * 27 / 100) << 10) | ((u32)(0x19 - level * 27 / 100) << 5) |
                (u32)(u8)((u32)level / 17);
    g_AreaBackdropFlags = 0;
    Area_DrawGradient((s32)color);
    inc_cell = SELF(Actor);
    inc_cell->timer++;
    gate_cell = SELF(Actor);
    if (gate_cell->timer >= 91) {
        gate_cell->timer = 0;
        reset_cell       = SELF(Actor);
        reset_cell->header.step++;
    }
}

/* func_801F4C34 */
MATCH void Area_DrawGradientWait(void) {
    g_AreaBackdropFlags = 0;
    Area_DrawGradient(0x10001805);
    if (g_ScriptVars[0] == 0x29) {
        SELF(Actor)->header.step++;
    }
}

/* Steps the screen ramp colour with the work timer and flags its end. */
/* func_801F4C90 */
MATCH void Area_AngelTowerSkyCool(void) {
    s32 level;
    u32 color;

    level = SELF(Actor)->timer;
    color = (u32)1 << 28 | ((u32)(level / 5 + 6) << 10) | ((u32)(level / 5) << 5) | (u32)(5 - (u8)((u32)level / 24));
    g_AreaBackdropFlags = 0;
    Area_DrawGradient((s32)color);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 121) {
        g_AreaBackdropFlags = 1;
        SELF(Actor)->header.step++;
    }
}

/* func_801F4D6C */
MATCH void Area_AngelTowerSkyWaitSound(void) {
    if (g_ScriptVars[0] == 0x32) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x08));
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step++;
    }
}

/* Advances the area fade: the blend colour and shade follow the timer, the
 * three offset bytes take the scroll nudge, and the step ends after 0x5B frames. */
/* func_801F4DC8 */
MATCH void Area_AngelTowerSkyDim(void) {
    Actor* color_cell;
    Actor* shade_cell;
    Actor* offset_cell;
    Actor* inc_cell;
    Actor* gate_cell;
    Actor* reset_cell;
    s32    level;
    s32    offset;
    u32    color;

    color_cell = SELF(Actor);
    level      = color_cell->timer;
    color      = (u32)1 << 28 | ((u32)(0x1F - level * 27 / 100) << 10) | ((u32)(0x19 - level * 27 / 100) << 5) |
                 (u32)(u8)((u32)level / 17);
    g_AreaBackdropFlags = 0;
    Area_DrawGradient((s32)color);
    shade_cell = SELF(Actor);
    Area_AngelTowerShadePalette(0x80 - (u8)((u32)shade_cell->timer / 3));
    offset_cell                  = SELF(Actor);
    offset                       = -(s32)offset_cell->timer / 3;
    g_Game.members[0].tint.rgb.b = offset;
    g_Game.members[0].tint.rgb.g = offset;
    g_Game.members[0].tint.rgb.r = offset;
    inc_cell                     = SELF(Actor);
    inc_cell->timer++;
    gate_cell = SELF(Actor);
    if (gate_cell->timer >= 91) {
        gate_cell->timer = 0;
        reset_cell       = SELF(Actor);
        reset_cell->header.step++;
    }
}

/* func_801F4F28 */
MATCH void Area_AngelTowerSkyWaitTrail(void) {
    g_AreaBackdropFlags = 0;
    Area_DrawGradient(0x10001805);
    if (g_ScriptVars[0] == 0x35) {
        SELF(Actor)->header.step++;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
    }
}

/* func_801F4F88 */
MATCH void Area_AngelTowerSkyTrail(void) {
    setVector(&g_ScratchPadVectors[0], -0x2E40, -0x3240, -0x3E0);
    setVector(&g_ScratchPadVectors[1], 0, 0, g_FrameCount << 5);
    Area_AngelTowerDrawTrail(SELF(Actor)->timer * 4, 0x1F, 0, 0x18);
    g_AreaBackdropFlags = 0;
    Area_DrawGradient(0x10001805);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 8) {
        SELF(Actor)->header.step++;
    }
}

/* func_801F5068 */
MATCH void Area_AngelTowerSkyWaitFlash(void) {
    g_AreaBackdropFlags = 0;
    Area_DrawGradient(0x10001805);
    if (g_ScriptVars[0] == 0x37) {
        SELF(Actor)->header.step++;
    }
}

/* func_801F50C4 */
MATCH void Area_AngelTowerSkyFlash(void) {
    g_AreaBackdropFlags = 0;
    Area_DrawGradient(-1);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
    SELF(Actor)->timer = 0;
    SELF(Actor)->header.step++;
}

/* func_801F5124 */
MATCH void Area_AngelTowerSkySpin(void) {
    g_AreaBackdropFlags = 0;
    Area_DrawGradient(0x10001805);
    SELF(Actor)->sort_key = (SELF(Actor)->sort_key - SELF(Actor)->vel.z / 10000) & 0xFFD;
    Area_AngelTowerSpinDrawImage();
    if (*g_ScriptVars == 0x3A) {
        SELF(Actor)->header.step++;
    }
}

/* func_801F51BC */
MATCH void Area_AngelTowerSkySpinFade(void) {
    g_AreaBackdropFlags = 0;
    Area_DrawGradient(0x10001805);
    SELF(Actor)->screen_y -= 6;
    SELF(Actor)->sort_key = (SELF(Actor)->sort_key - (SELF(Actor)->vel.z / 10000)) & 0xFFD;
    Area_AngelTowerSpinDrawImage();
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 16U) {
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F527C */
MATCH void Area_AngelTowerSkyWaitWhiteOut(void) {
    g_AreaBackdropFlags = 0;
    Area_DrawGradient(0x10001805);
    if (g_ScriptVars[0] == 0x3B) {
        SELF(Actor)->header.step++;
    }
}

/* func_801F52D8 */
MATCH void Area_AngelTowerSkyWhiteOut(void) {
    POLY_F4* poly = GFX_CURSOR(POLY_F4);

    SetPolyF4(poly);
    setXY4(poly, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT(), 0, HOOK_VIEWPORT_LEFT(), SCREEN_HEIGHT,
           HOOK_VIEWPORT_RIGHT(), SCREEN_HEIGHT);
    setRGB0(poly, 0xFF, 0xFF, 0xFF);
    GFX_AddPrim(GFX_LAYER_BATTLE_SCENE, sizeof(POLY_F4));
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 2));
    g_AreaBackdropFlags = 1;
    Area_AngelTowerShadePalette(0x80);
    g_PartyLeaderTint[2] = 0;
    g_PartyLeaderTint[1] = 0;
    g_PartyLeaderTint[0] = 0;
    Actor_Clear();
}

/* Scales the 0x100 colours of the palette source window by scale (0x80 is unity)
 * into the working copy, then flags the upload. */
/* func_801F5388 */
MATCH static void Area_AngelTowerShadePalette(s32 scale) {
    u16*       dest;
    const u16* src;
    u32        color;
    s32        red;
    s32        green;
    s32        blue;
    s32        i;

    i    = 0;
    dest = MEM_PTR(u16, AREA_PALETTE_WORK + 0x800);
    src  = MEM_PTR(const u16, AREA_PALETTE_ARENA + 0x800);
    do {
        color = *src++;
        red   = ((s32)(PSX_COLOR_R(color)) * scale) >> 7;
        green = ((s32)((color & HALF_MASK) >> 5 & 0x1F) * scale) >> 7;
        blue  = ((s32)((color & HALF_MASK) >> 10 & 0x1F) * scale) >> 7;
        *dest = (u16)((color & PSX_COLOR_STP_BIT) | (blue << 10) | (green << 5) | red);
        dest++;
        i++;
    } while (i < 0x100);
    g_GfxPalettePending = 1;
}

/* func_801F5428 */
MATCH static void Area_DrawGradient(s32 colors) {
    POLY_G4* polygon;
    s32      texture_page;
    u32      packed_colors = colors;
    u8       top_red, top_green, top_blue, bottom_red, bottom_green, bottom_blue;

    texture_page = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_FIELD_SCENE, texture_page);
    polygon = GFX_CURSOR(POLY_G4);
    SetPolyG4(polygon);
    top_red      = (packed_colors & 31) << 3;
    top_green    = (packed_colors >> 2) & 0xF8;
    top_blue     = (packed_colors >> 7) & 0xF8;
    bottom_red   = (packed_colors >> 13) & 0xF8;
    bottom_green = (packed_colors >> 18) & 0xF8;
    bottom_blue  = (packed_colors >> 23) & 0xF8;
    setXY4(polygon, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT(), 0, HOOK_VIEWPORT_LEFT(), SCREEN_HEIGHT,
           HOOK_VIEWPORT_RIGHT(), SCREEN_HEIGHT);
    setRGB0(polygon, polygon->r1 = top_red, polygon->g1 = top_green, polygon->b1 = top_blue);
    setRGB2(polygon, polygon->r3 = bottom_red, polygon->g3 = bottom_green, polygon->b3 = bottom_blue);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_G4));
    texture_page = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, texture_page);
}

/* func_801F5594 */
MATCH void Area_AngelTowerBranchByChar(void) {
    u8 slot;

    slot = g_Game.current->chr.character_id;
    if (slot != 8) {
        if (slot == 4) {
            g_ScriptState->cursor += 0xA;
        } else {
            g_ScriptState->cursor += 0x16;
        }
    }
}

/* func_801F55F4 */
MATCH void Area_AngelTowerSetVoiceFlags5(void) {
    SELF(Actor)->voice_flags.raw = 5;
}

/* func_801F5608 */
MATCH void Area_AngelTowerBranchPartyMember(void) {
    if (g_Game.current->chr.character_id == CHAR_ID_NINA_ADULT) {
        g_ScriptState->cursor = g_ScriptState->cursor;
    }
    if (g_Game.current->chr.character_id == CHAR_ID_MOMO) {
        g_ScriptState->cursor += 3;
    }
    if (g_Game.current->chr.character_id == CHAR_ID_REI) {
        g_ScriptState->cursor += 6;
    }
    if (g_Game.current->chr.character_id == CHAR_ID_PECO) {
        g_ScriptState->cursor += 9;
    }
}

/* func_801F56EC */
MATCH void Area_ShowEntryDenied(void) {
    UI_MessageStartArea(SYS_TestFlag(g_SceneFlags, 4) ? MSG_AREA082_ENTRY_DENIED_HOLY_GROUND
                                                      : MSG_AREA082_ENTRY_DENIED_PERMIT);
    g_GameRequest = GAME_REQUEST_MESSAGE;
}

/* D_801F5734 */
PORT(const)
Callback g_AreaAngelTowerRingModeHandlers[AREA082_ANGEL_TOWER_RING_MODE_HANDLERS_COUNT] = {
    Area_AngelTowerRingStart,  Area_AngelTowerRingGrow, Area_AngelTowerRingWait, Area_AngelTowerRingRise,
    Area_AngelTowerRingShrink, Area_AngelTowerRingAim,  Area_AngelTowerRingFall};
/* D_801F5750 */
PORT(const)
Callback g_AreaAngelTowerSparkModeHandlers[AREA082_ANGEL_TOWER_SPARK_MODE_HANDLERS_COUNT] = {
    Area_AngelTowerSparkStart, Area_AngelTowerSparkRise, Area_AngelTowerSparkEmit, Area_AngelTowerSparkSettle,
    Area_AngelTowerSparkShrink};

/* D_801F5764 */
Vec2S8 g_AreaAngelTowerSpinCorners[AREA082_ANGEL_TOWER_SPIN_CORNERS_COUNT] = {
    {-1, -1},
    {1,  -1},
    {1,  1 },
    {-1, 1 }
};

/* D_801F576C */
PORT(const)
Callback g_AreaAngelTowerSpinStepHandlers[AREA_ANGEL_TOWER_SPIN_STEP_COUNT] = {
    Area_AngelTowerSpinStart,    Area_AngelTowerSpinPulse1,    Area_AngelTowerSpinPulse2, Area_AngelTowerSpinPulseEnd,
    Area_AngelTowerSpinTrailsIn, Area_AngelTowerSpinTrailsOut, Area_AngelTowerSpinTurn,   Area_AngelTowerSpinFade};

/* D_801F578C */
s8 g_AreaAngelTowerTrailProfile[AREA082_ANGEL_TOWER_TRAIL_PROFILE_BYTES] ALIGNED(4) = {
    0,  0,  0,  1, 1,  0, 1,  -1, 1,  -2, 2,  -3, 2,  -1, 2,  0,  2,  1,  3,  3,  3,  2,  4,
    1,  5,  1,  6, 0,  7, -1, 8,  -1, 9,  0,  10, 1,  10, 0,  10, 0,  11, 0,  11, -1, 12, -1,
    12, -1, 12, 0, 12, 1, 13, 2,  13, 2,  14, 1,  15, 1,  16, 0,  17, 0,  18, 0,  19, 0};
/* D_801F57D0 */
PORT(const)
Callback g_AreaAngelTowerSkyStepHandlers[AREA082_ANGEL_TOWER_SKY_STEP_HANDLERS_COUNT] ALIGNED(4) = {
    (Callback)Area_AngelTowerSkyStart,        (Callback)Area_AngelTowerSkyWaitDim,
    (Callback)Area_AngelTowerSkyUndim,        (Callback)Area_AngelTowerSkyWarm,
    (Callback)Area_DrawGradientWait,          (Callback)Area_AngelTowerSkyCool,
    (Callback)Area_AngelTowerSkyWaitSound,    (Callback)Area_AngelTowerSkyDim,
    (Callback)Area_AngelTowerSkyWaitTrail,    (Callback)Area_AngelTowerSkyTrail,
    (Callback)Area_AngelTowerSkyWaitFlash,    (Callback)Area_AngelTowerSkyFlash,
    (Callback)Area_AngelTowerSkySpin,         (Callback)Area_AngelTowerSkySpinFade,
    (Callback)Area_AngelTowerSkyWaitWhiteOut, (Callback)Area_AngelTowerSkyWhiteOut};
/* D_801F5810 */
u8 g_AreaAngelTowerOutsideSetupStream[AREA082_ANGEL_TOWER_OUTSIDE_SETUP_STREAM_BYTES] ALIGNED(4) = {
    0x46, 0x23, 0x52, 0x00, 0x00, 0x45, 0x80, 0x56, 0x01, 0x02, 0x03, 0x00, 0x44, 0x56, 0x52, 0x00, 0x00, 0x45, 0x80,
    0x23, 0x01, 0x02, 0x07, 0x00, 0x27, 0x23, 0x54, 0x00, 0x00, 0x3F, 0x80, 0x5A, 0x01, 0x02, 0x07, 0x00, 0x22, 0x48,
    0x58, 0x00, 0x00, 0x3D, 0x00, 0x23, 0x00, 0x04, 0x04, 0x00, 0xF4, 0x00, 0xF6, 0x07, 0xF0, 0x08, 0x00, 0x05, 0x01,
    0x77, 0x00, 0x03, 0x03, 0x00, 0x21, 0x00, 0x41, 0x04, 0x02, 0x00, 0x00, 0x80, 0x00, 0x01, 0x05, 0x01, 0x78, 0x00,
    0x03, 0x03, 0x00, 0x26, 0x00, 0x41, 0x04, 0x02, 0x00, 0x00, 0x80, 0x01, 0x02, 0x13, 0x01, 0x78, 0x00, 0x03, 0x03,
    0x00, 0x2D, 0x00, 0x26, 0x06, 0x00, 0x00, 0x00, 0x00, 0x45, 0xFE, 0xF0, 0x08, 0x01, 0x00, 0x01, 0xF7, 0x00, 0x03,
    0x03, 0x05, 0x4B, 0x05, 0x56, 0x04, 0x02, 0x00, 0x58, 0x00, 0x3D, 0x07, 0xFE, 0xF8, 0xF6, 0x09, 0xF0, 0x08, 0x00,
    0xF1, 0x02, 0x20, 0x05, 0x01, 0x77, 0x00, 0x03, 0x03, 0x00, 0x21, 0x00, 0x41, 0x04, 0x02, 0x00, 0x00, 0x80, 0x03,
    0x08, 0x05, 0x01, 0x78, 0x00, 0x03, 0x03, 0x00, 0x26, 0x00, 0x41, 0x04, 0x02, 0x00, 0x00, 0x80, 0x04, 0x09, 0x00,
    0x02, 0x1F, 0x00, 0x03, 0x03, 0x05, 0x23, 0x05, 0x1B, 0x04, 0x02, 0x00, 0x49, 0xFF, 0xFF, 0x0A, 0xE0, 0x18, 0x00,
    0x00, 0x00, 0x00, 0x3F, 0xFD, 0xF1, 0x02, 0x21, 0x05, 0x01, 0x77, 0x00, 0x03, 0x03, 0x00, 0x21, 0x00, 0x41, 0x04,
    0x02, 0x00, 0x00, 0x00, 0x40, 0x0B, 0x05, 0x01, 0x78, 0x00, 0x03, 0x03, 0x00, 0x26, 0x00, 0x41, 0x04, 0x02, 0x00,
    0x00, 0x00, 0x41, 0x0C, 0xFD, 0x05, 0x01, 0x77, 0x00, 0x03, 0x03, 0x00, 0x21, 0x00, 0x41, 0x04, 0x02, 0x00, 0x00,
    0x00, 0x40, 0x0D, 0x05, 0x01, 0x78, 0x00, 0x03, 0x03, 0x00, 0x26, 0x00, 0x41, 0x04, 0x02, 0x00, 0x00, 0x00, 0x41,
    0x0E, 0xFE, 0xFE, 0xFE, 0xF0, 0x08, 0x01, 0x00, 0x01, 0xF7, 0x00, 0x03, 0x03, 0x05, 0x4B, 0x05, 0x56, 0x04, 0x02,
    0x00, 0x58, 0x00, 0x3D, 0x07, 0xFE, 0xF8, 0xF6, 0x0A, 0xF0, 0x08, 0x00, 0xF1, 0x02, 0x3D, 0x05, 0x01, 0x77, 0x00,
    0x03, 0x03, 0x00, 0x21, 0x00, 0x41, 0x04, 0x02, 0x00, 0x00, 0x00, 0x40, 0x0D, 0x05, 0x01, 0x78, 0x00, 0x03, 0x03,
    0x00, 0x26, 0x00, 0x41, 0x04, 0x02, 0x00, 0x00, 0x00, 0x41, 0x0E, 0xFD, 0x05, 0x01, 0x77, 0x00, 0x03, 0x03, 0x00,
    0x21, 0x00, 0x41, 0x04, 0x02, 0x00, 0x00, 0x80, 0x02, 0x03, 0x05, 0x01, 0x78, 0x00, 0x03, 0x03, 0x00, 0x26, 0x00,
    0x41, 0x04, 0x02, 0x00, 0x00, 0x80, 0x02, 0x04, 0xFE, 0xFE, 0xF0, 0x08, 0x01, 0xF1, 0x02, 0x3D, 0x00, 0x01, 0xF7,
    0x00, 0x03, 0x03, 0x05, 0x4B, 0x05, 0x56, 0x04, 0x02, 0x00, 0x58, 0x00, 0x3D, 0x07, 0xFD, 0xF1, 0x02, 0x04, 0x00,
    0x01, 0xF7, 0x00, 0x03, 0x03, 0x05, 0x4B, 0x05, 0x56, 0x04, 0x02, 0x00, 0x58, 0x80, 0x02, 0x05, 0xE0, 0x18, 0x00,
    0x00, 0x00, 0x00, 0x24, 0xFD, 0xF1, 0x02, 0x06, 0x04, 0x01, 0xF7, 0x00, 0x03, 0x03, 0x00, 0x47, 0x00, 0x58, 0x04,
    0x02, 0x00, 0x58, 0x80, 0x02, 0x06, 0xFE, 0xFE, 0xFE, 0xFE, 0xF8, 0xF6, 0x0B, 0xF6, 0x0C, 0xF6, 0x0D, 0xF6, 0x0E,
    0xF6, 0x0F, 0xF0, 0x08, 0x00, 0x05, 0x01, 0x77, 0x00, 0x03, 0x03, 0x00, 0x21, 0x00, 0x41, 0x04, 0x02, 0x00, 0x00,
    0x80, 0x05, 0x00, 0x05, 0x01, 0x78, 0x00, 0x03, 0x03, 0x00, 0x26, 0x00, 0x41, 0x04, 0x02, 0x00, 0x00, 0x80, 0x06,
    0x00, 0xFE, 0xF8, 0xF5, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x37, 0x00, 0x38, 0x3C, 0x07, 0x00, 0x10, 0x00, 0x90, 0x00,
    0x4B, 0x00, 0x00, 0x28, 0x00, 0x30, 0x9D, 0x21, 0x00, 0x10, 0x00, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
    0xA1, 0x10, 0xC8, 0x03, 0x02, 0xDE, 0x03, 0xD9, 0xA2, 0xC8, 0x05, 0x82, 0xE2, 0x80, 0x00, 0x0B, 0xA1, 0x10, 0xC8,
    0x07, 0x82, 0xA1, 0x11, 0xC8, 0x05, 0x02, 0xA0, 0x00, 0xF0, 0x0B, 0x00, 0x00, 0xA1, 0x10, 0xC8, 0x03, 0x02, 0xE3,
    0x08, 0xA2, 0xC8, 0x05, 0x82, 0xE2, 0x80, 0x02, 0x0B, 0x00, 0xA1, 0x10, 0xC8, 0x07, 0x82, 0xA1, 0x11, 0xC8, 0x05,
    0x02, 0xA0, 0x00, 0xF0, 0x0B, 0x00, 0x00, 0xA1, 0x07, 0x0E, 0x01, 0x01, 0x00, 0xA2, 0xA1, 0x09, 0x5F, 0x5F, 0x5F,
    0x5F, 0x5F, 0x5F, 0x0E, 0x02, 0x01, 0x00, 0xFD, 0x5F, 0x5F, 0xA2, 0xE3, 0x0A, 0xA1, 0x0B, 0x0E, 0x03, 0x01, 0x00,
    0xEE, 0x54, 0xB2, 0x05, 0xA2, 0x5F, 0xB2, 0x05, 0xA2, 0x5F, 0xB2, 0x06, 0xA2, 0xA1, 0x10, 0x0E, 0x04, 0x01, 0x00,
    0xE3, 0x0B, 0xA2, 0xA1, 0x12, 0xE3, 0x0C, 0xA2, 0xA1, 0x14, 0x0E, 0x03, 0x01, 0x00, 0x56, 0xB2, 0x05, 0xA2, 0x51,
    0xEE, 0xA1, 0x16, 0x0E, 0x04, 0x01, 0x00, 0xFD, 0x0E, 0x05, 0x01, 0x00, 0xFD, 0xA2, 0xFF, 0xDA, 0xE3, 0x0F, 0x0E,
    0x05, 0x01, 0x00, 0xFD, 0x0E, 0x04, 0x01, 0x02, 0x0A, 0x54, 0x0E, 0x06, 0x01, 0x00, 0xFD, 0x0E, 0x04, 0x01, 0x02,
    0x0A, 0x54, 0x58, 0xE3, 0x10, 0x5F, 0x5F, 0xA2, 0xA1, 0x03, 0x91, 0x00, 0x28, 0x9F, 0x0E, 0x04, 0x00, 0x02, 0x0A,
    0x0E, 0x07, 0x00, 0x00, 0xFD, 0xE3, 0x12, 0x0E, 0x04, 0x00, 0x02, 0x0A, 0xA2, 0xA1, 0x06, 0x0E, 0x04, 0x01, 0x02,
    0x0A, 0xA2, 0xA1, 0x08, 0xB2, 0x07, 0xC0, 0x00, 0x00, 0x00, 0x01, 0xA2, 0xC1, 0x01, 0x01, 0x01, 0x02, 0xFC, 0x1D,
    0x5F, 0xA2, 0xA1, 0x0A, 0xEB, 0x5F, 0x5F, 0xA2, 0x5F, 0x5F, 0xA2, 0xE6, 0xDE, 0x01, 0xFF, 0x00, 0xA0, 0x00, 0x0A,
    0x00, 0x50, 0x06, 0x10, 0x03, 0x40, 0x00, 0x40, 0x01, 0x0A, 0x01, 0x04, 0x10, 0x03, 0x40, 0x02, 0x40, 0x03, 0x0A,
    0x02, 0xC8, 0x03, 0x02, 0xE3, 0x1A, 0xA2, 0xC8, 0x05, 0x82, 0xE2, 0x80, 0x03, 0x0B, 0x0A, 0x03, 0xA1, 0x23, 0x91,
    0x00, 0x23, 0x9F, 0xC8, 0x03, 0x02, 0xA2, 0xE3, 0x1F, 0xA1, 0x00, 0x38, 0x86, 0x0B, 0x00, 0x0A, 0x00, 0x50, 0x06,
    0x10, 0x03, 0x40, 0x00, 0x40, 0x01, 0x0A, 0x01, 0x04, 0x10, 0x03, 0x40, 0x02, 0x40, 0x03, 0x0A, 0x02, 0xA1, 0x10,
    0xC8, 0x07, 0x82, 0xA1, 0x11, 0xC8, 0x05, 0x02, 0xA1, 0x00, 0xF0, 0x0B, 0x0A, 0x03, 0xC8, 0x07, 0x82, 0xA2, 0xA1,
    0x23, 0x91, 0x00, 0x23, 0x9F, 0xA1, 0x00, 0x38, 0x86, 0x0C, 0xF4, 0x09, 0x80, 0x01, 0xC0, 0xD0, 0x00, 0x00, 0x01,
    0xC5, 0x81, 0xC6, 0x80, 0x80, 0x80, 0xA1, 0x38, 0xEB, 0xC6, 0x06, 0x06, 0x06, 0x02, 0xFC, 0x0F, 0xA2, 0xA1, 0x3B,
    0xC6, 0xFA, 0xFA, 0xFA, 0x02, 0xFC, 0x0F, 0xE6, 0xA1, 0x20, 0xC8, 0x02, 0x02, 0xA2, 0xA1, 0x22, 0x92, 0x00, 0x23,
    0x9F, 0xA2, 0xA1, 0x24, 0xC8, 0x05, 0x82, 0xA0, 0x00, 0x86, 0x0D, 0x00, 0x00, 0xA1, 0x20, 0xC8, 0x00, 0x82, 0xA1,
    0x22, 0x92, 0x00, 0x23, 0x9F, 0xA1, 0x24, 0xC8, 0x05, 0x02, 0x86, 0x0E, 0x00, 0x00, 0xA0, 0x00, 0x0A, 0x00, 0x50,
    0x06, 0x10, 0x03, 0x40, 0x00, 0x40, 0x01, 0x0A, 0x01, 0x04, 0x10, 0x03, 0x40, 0x02, 0x40, 0x03, 0x0A, 0x02, 0xC8,
    0x03, 0x02, 0xE3, 0x1A, 0xA2, 0xC8, 0x05, 0x82, 0xE2, 0x80, 0x03, 0x0B, 0x0A, 0x03, 0xC8, 0x03, 0x02, 0xE3, 0x42,
    0xA2, 0xE2, 0x00, 0x40, 0xA1, 0x00, 0xC8, 0x05, 0x82, 0x0B, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x50, 0x06, 0x10, 0x03,
    0x40, 0x00, 0x40, 0x01, 0x0A, 0x01, 0x04, 0x10, 0x03, 0x40, 0x02, 0x40, 0x03, 0x0A, 0x02, 0xA1, 0x10, 0xC8, 0x07,
    0x82, 0xA1, 0x11, 0xC8, 0x05, 0x02, 0xA1, 0x00, 0xF0, 0x0B, 0x0A, 0x03, 0xF0, 0x0B, 0x00};
/* D_801F5C34 */
void* g_AreaAngelTowerOutsideScripts[AREA082_ANGEL_TOWER_OUTSIDE_SCRIPTS_COUNT] ALIGNED(4) = {
    (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x210), (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x214),
    (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x224), (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x234),
    (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x244), (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x254),
    (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x2A8), (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x304),
    (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x308), (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x340),
    (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x374), (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x398),
    (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x3B0), (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x3C4),
    (void*)((u8*)g_AreaAngelTowerOutsideSetupStream + 0x3FC)};
/* D_801F5C70 */
u8 g_AreaAngelTowerOutsideScripts14Stream[AREA082_ANGEL_TOWER_OUTSIDE_SCRIPTS_14_STREAM_BYTES] ALIGNED(4) = {
    0x33, 0x02, 0x07, 0x80, 0x00, 0x01, 0x02, 0x00, 0x03, 0x07, 0x02, 0x80, 0x03, 0x04, 0x05, 0x00, 0x33, 0x07, 0x02,
    0x80, 0x06, 0x07, 0x08, 0x01, 0xC3, 0x09, 0x0B, 0x0B, 0x03, 0x02, 0x80, 0x80, 0x0A, 0x0B, 0x0B, 0x00, 0xA0, 0x00,
    0x0D, 0x00, 0x00, 0x00, 0x00, 0x82, 0xE8, 0x02, 0xA1, 0x01, 0x0D, 0x42, 0x80, 0x56, 0x80, 0x83, 0x0E, 0x0C, 0x00,
    0x01, 0x2C, 0xA2, 0x2E, 0x30, 0xE4, 0xA1, 0x04, 0xE3, 0x09, 0xA2, 0x52, 0x91, 0x00, 0x30, 0x9F, 0xA1, 0x06, 0x94,
    0x05, 0x2D, 0x9F, 0x0E, 0x0B, 0x00, 0x01, 0x4A, 0x28, 0xE4, 0xA1, 0x08, 0x91, 0x00, 0x30, 0x9F, 0xA1, 0x0A, 0x91,
    0x00, 0x30, 0x9F, 0xD9, 0x28, 0xE4, 0x2C, 0x2C, 0xA2, 0xA1, 0x0C, 0x0E, 0x54, 0x00, 0x00, 0xFD, 0xE4, 0xA1, 0x0D,
    0x0E, 0x55, 0x00, 0x00, 0xFD, 0xE4, 0xE8, 0x04, 0xA1, 0x0E, 0x0E, 0x56, 0x00, 0x00, 0xFD, 0x0E, 0x57, 0x00, 0x00,
    0xEE, 0x4C, 0xA2, 0x0E, 0x58, 0x00, 0x00, 0xFD, 0x0E, 0x59, 0x00, 0x00, 0xFD, 0xA1, 0x13, 0x5F, 0x28, 0xE4, 0x5F,
    0xE8, 0x02, 0x2C, 0x0E, 0x1F, 0x00, 0x00, 0x54, 0xE4, 0x54, 0xA2, 0x54, 0x0E, 0x54, 0x00, 0x00, 0xA1, 0x16, 0xE4,
    0xA1, 0x18, 0xC8, 0x05, 0x82, 0x0E, 0x29, 0x00, 0x00, 0x5F, 0xA2, 0xFF, 0x00, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x82,
    0xE8, 0x02, 0xA1, 0x02, 0x0D, 0x42, 0x80, 0x56, 0x80, 0x83, 0x0E, 0x0C, 0x00, 0x01, 0x2E, 0xA2, 0x34, 0xE4, 0xA1,
    0x05, 0x52, 0x91, 0x00, 0x2B, 0x9F, 0xA1, 0x06, 0x94, 0x05, 0x2B, 0x9F, 0x0E, 0x0B, 0x00, 0x01, 0x4A, 0x28, 0xE4,
    0xA1, 0x08, 0x91, 0x00, 0x2B, 0x9F, 0xA1, 0x0F, 0x9C, 0x05, 0x2B, 0x9F, 0xB4, 0x7A, 0xA2, 0x52, 0x9B, 0x00, 0x2B,
    0x9F, 0xA1, 0x11, 0x0E, 0x52, 0x00, 0x00, 0xFD, 0xA2, 0xA1, 0x15, 0x94, 0x05, 0x2B, 0x0E, 0x2F, 0x00, 0x00, 0xE3,
    0x0D, 0xA2, 0xA1, 0x17, 0x94, 0x05, 0x2B, 0x9F, 0xEE, 0x0E, 0x52, 0x00, 0x00, 0xE3, 0x0E, 0xA2, 0xFF, 0x00, 0x0D,
    0x00, 0x00, 0x00, 0x00, 0x82, 0xE8, 0x02, 0xA1, 0x03, 0x0D, 0x42, 0x80, 0x56, 0x80, 0x83, 0x0E, 0x0C, 0x00, 0x01,
    0x2E, 0x24, 0x30, 0xE4, 0xA2, 0xA1, 0x05, 0x52, 0x8C, 0x91, 0x9F, 0xA1, 0x06, 0x8C, 0x94, 0x9F, 0x0E, 0x0B, 0x00,
    0x01, 0x4A, 0x28, 0xE4, 0xA1, 0x08, 0x8C, 0x91, 0x9F, 0xA1, 0x0F, 0x8C, 0x94, 0x9F, 0xA1, 0x10, 0x8C, 0x93, 0x9F,
    0xA1, 0x15, 0x94, 0x05, 0x2B, 0x9F, 0xFF, 0x00, 0x00, 0x00, 0xA0, 0x00, 0x0D, 0x46, 0x00, 0x58, 0x00, 0x28, 0x0E,
    0x52, 0x00, 0x00, 0xA1, 0x01, 0xE4, 0x94, 0x05, 0x28, 0x9F, 0xA2, 0x0E, 0x52, 0x00, 0x00, 0xA1, 0x05, 0xE4, 0xE3,
    0x13, 0xA2, 0xA1, 0x07, 0x94, 0x05, 0x28, 0x9F, 0xE3, 0x14, 0x58, 0x0E, 0x1F, 0x00, 0x00, 0x52, 0x0E, 0x03, 0x00,
    0x00, 0x52, 0xA2, 0xA1, 0x0A, 0x91, 0x00, 0x28, 0x9F, 0xA1, 0x0B, 0xE4, 0xC8, 0x05, 0x82, 0xA1, 0x0D, 0xE3, 0x15,
    0xC8, 0x01, 0x02, 0xA2, 0x0E, 0x1D, 0x00, 0x00, 0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0xA1, 0x00, 0x85, 0xD8, 0x0D,
    0x49, 0x00, 0x56, 0x80, 0x38, 0xA1, 0x02, 0xC8, 0x07, 0x82, 0x4B, 0xC8, 0x05, 0x02, 0xE3, 0x11, 0xA2, 0xA1, 0x04,
    0x92, 0x00, 0x30, 0x9F, 0xA2, 0xA1, 0x09, 0x91, 0x00, 0x30, 0x9F, 0xA1, 0x0C, 0x5F, 0x5F, 0xA2, 0xC8, 0x07, 0x82,
    0xA1, 0x00, 0xEF, 0x00, 0x00, 0x0D, 0x46, 0x00, 0x55, 0x00, 0x38, 0xA1, 0x09, 0x8C, 0x91, 0x9F, 0xA1, 0x0E, 0x62,
    0x52, 0xE4, 0x52, 0xDE, 0x00, 0x0E, 0x58, 0x00, 0x00, 0xFD, 0xE3, 0x16, 0x01, 0x40, 0x00, 0x0E, 0x62, 0x00, 0x00,
    0xFD, 0xE3, 0x17, 0x0A, 0x00, 0x8C, 0x94, 0x9F, 0x0A, 0x01, 0xA0, 0x00, 0xEF, 0x00, 0x00, 0xA1, 0x21, 0xC8, 0x01,
    0x82, 0xA2, 0xA1, 0x2B, 0x0D, 0x23, 0x80, 0x2D, 0x00, 0x18, 0xE8, 0x02, 0xA1, 0x2C, 0xF2, 0x01, 0x10, 0x5F, 0x5F,
    0xE3, 0x27, 0x0E, 0x1D, 0x00, 0x00, 0x52, 0xE4, 0x52, 0xA2, 0xA1, 0x2E, 0x91, 0x00, 0x28, 0x9F, 0x5F, 0x5F, 0xA2,
    0xA1, 0x31, 0x0E, 0x10, 0x00, 0x00, 0x54, 0xE3, 0x2A, 0xE4, 0xB4, 0x79, 0x5F, 0x5F, 0x5F, 0x5F, 0xA2, 0xA1, 0x33,
    0x94, 0x05, 0x26, 0x9F, 0x0E, 0x2D, 0x00, 0x00, 0x56, 0x0E, 0x01, 0x00, 0x00, 0x56, 0x0E, 0x25, 0x00, 0x00, 0x56,
    0x0E, 0x01, 0x00, 0x00, 0x56, 0x02, 0xEC, 0x01, 0x0E, 0x15, 0x00, 0x00, 0x52, 0xA2, 0xA1, 0x3D, 0x0E, 0x2D, 0x00,
    0x00, 0xA2, 0xA1, 0x3F, 0x0E, 0x01, 0x00, 0x00, 0x8C, 0x93, 0x9F, 0xA2, 0xA1, 0x41, 0x0E, 0x2D, 0x00, 0x00, 0xA1,
    0x42, 0x92, 0x00, 0x28, 0x9F, 0xA2, 0xE4, 0xA1, 0x46, 0x93, 0x00, 0x28, 0x9F, 0xA2, 0xA1, 0x48, 0x91, 0x00, 0x28,
    0x9F, 0x0E, 0x2D, 0x00, 0x00, 0x57, 0x0E, 0x2D, 0x00, 0x00, 0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0x0E, 0x25, 0x00,
    0x00, 0x52, 0x0E, 0x01, 0x00, 0x00, 0x52, 0x02, 0xEC, 0x01, 0xA2, 0xE4, 0xC8, 0x01, 0x82, 0xA1, 0x4B, 0x8C, 0x93,
    0x9F, 0xA0, 0x00, 0xD8, 0x00, 0xA1, 0x22, 0xE3, 0x1D, 0xC8, 0x03, 0x82, 0x0E, 0x1F, 0x00, 0x00, 0x52, 0xE4, 0x52,
    0xE3, 0x1E, 0xA2, 0xA1, 0x24, 0xC8, 0x07, 0x82, 0xD9, 0x0E, 0x23, 0x00, 0x00, 0x52, 0xE4, 0x52, 0xC8, 0x01, 0x82,
    0x5F, 0x5F, 0x1A, 0xE3, 0x20, 0x0E, 0x1D, 0x00, 0x00, 0x52, 0xE4, 0x52, 0x0E, 0x15, 0x00, 0x00, 0xA2, 0xA1, 0x2A,
    0x0D, 0x23, 0x80, 0x2D, 0x00, 0x18, 0xE4, 0xE8, 0x02, 0xA1, 0x2B, 0xF2, 0x01, 0x14, 0xC8, 0x05, 0x82, 0xE3, 0x26,
    0xA2, 0xA1, 0x2D, 0x58, 0x0E, 0x21, 0x00, 0x00, 0x52, 0xE4, 0x52, 0xE3, 0x28, 0xA2, 0xA1, 0x2F, 0x0E, 0x29, 0x00,
    0x00, 0x52, 0xE4, 0x52, 0x0E, 0x31, 0x00, 0x00, 0x52, 0xE4, 0x52, 0x02, 0xF2, 0x01, 0xC8, 0x01, 0x82, 0xA2, 0x1A,
    0xBB, 0x00, 0x00, 0x64, 0x20, 0xE3, 0x29, 0x0E, 0x64, 0x00, 0x00, 0xFD, 0xA2, 0xB9, 0x00, 0x00, 0xA1, 0x35, 0x91,
    0x00, 0x28, 0x9F, 0x0E, 0x65, 0x00, 0x00, 0xFD, 0xA1, 0x36, 0xE3, 0x2C, 0x5F, 0x5F, 0xE4, 0xBB, 0x00, 0x01, 0x64,
    0x10, 0xE3, 0x2D, 0xB9, 0x00, 0x01, 0xA2, 0x50, 0x0E, 0x62, 0x00, 0x00, 0x5F, 0x5F, 0x5F, 0x5F, 0x95, 0x00, 0x2D,
    0x9F, 0xE4, 0x52, 0x1A, 0xA2, 0x0E, 0x15, 0x00, 0x00, 0x52, 0xA1, 0x39, 0xE3, 0x2E, 0x5F, 0x5F, 0x0E, 0x25, 0x00,
    0x00, 0x52, 0xE4, 0x52, 0x0E, 0x2D, 0x00, 0x00, 0x52, 0xE4, 0x52, 0x02, 0xF2, 0x01, 0x0E, 0x15, 0x00, 0x00, 0x52,
    0xE3, 0x2F, 0x5F, 0x5F, 0x5F, 0x5F, 0x94, 0x05, 0x2D, 0xE3, 0x30, 0xA2, 0x5F, 0x91, 0x00, 0x28, 0x9F, 0xA2, 0x9C,
    0x05, 0x2D, 0xE4, 0x1A, 0xA2, 0xA1, 0x3E, 0xE4, 0x54, 0x95, 0x00, 0x2D, 0xE3, 0x31, 0xA2, 0xB4, 0x3E, 0xA1, 0x40,
    0x0E, 0x25, 0x00, 0x00, 0x52, 0xE4, 0x52, 0x0E, 0x2D, 0x00, 0x00, 0x52, 0xE4, 0x52, 0x5F, 0x5F, 0xA2, 0x0E, 0x25,
    0x00, 0x00, 0x52, 0xE4, 0x52, 0x0E, 0x2D, 0x00, 0x00, 0x52, 0xE4, 0x52, 0x02, 0xF2, 0x01, 0xA2, 0xA1, 0x44, 0x95,
    0x00, 0x2D, 0x9F, 0xC8, 0x05, 0x82, 0x5F, 0x5F, 0x0E, 0x29, 0x00, 0x00, 0x52, 0xE4, 0x52, 0x0E, 0x31, 0x00, 0x00,
    0x52, 0xE4, 0x52, 0xA2, 0xA1, 0x47, 0x0E, 0x21, 0x00, 0x00, 0x52, 0xE4, 0x52, 0xE3, 0x37, 0xA2, 0xA1, 0x4A, 0x0E,
    0x29, 0x00, 0x00, 0x52, 0xE4, 0x52, 0x0E, 0x31, 0x00, 0x00, 0x52, 0xE4, 0x52, 0x02, 0xF2, 0x01, 0xE3, 0x3C, 0xA2,
    0xA1, 0x00, 0xEF, 0xA1, 0x21, 0xC8, 0x01, 0x82, 0xA1, 0x3C, 0xE8, 0x02, 0x0D, 0x22, 0x80, 0x2D, 0x00, 0x18, 0xF2,
    0x01, 0x10, 0xA2, 0xA1, 0x3F, 0x8C, 0x93, 0xA1, 0x41, 0x0E, 0x25, 0x00, 0x00, 0xA1, 0x43, 0xE4, 0xDE, 0x02, 0x01,
    0x40, 0x00, 0x01, 0x40, 0x01, 0x01, 0x40, 0x02, 0x01, 0x40, 0x03, 0x0A, 0x00, 0xE3, 0x32, 0x01, 0x40, 0x04, 0x0A,
    0x01, 0xE3, 0x33, 0x01, 0x40, 0x04, 0x0A, 0x02, 0xE3, 0x34, 0x01, 0x40, 0x04, 0x0A, 0x03, 0xE3, 0x35, 0x0A, 0x04,
    0xA2, 0xA1, 0x45, 0x8C, 0x92, 0x9F, 0xE3, 0x36, 0x5F, 0x5F, 0x5F, 0x5F, 0xA2, 0xA1, 0x48, 0x8C, 0x91, 0x9F, 0x0E,
    0x25, 0x00, 0x00, 0xA1, 0x49, 0xE4, 0xC8, 0x01, 0x82, 0xDE, 0x02, 0x01, 0x40, 0x05, 0x01, 0x40, 0x06, 0x01, 0x40,
    0x07, 0x01, 0x40, 0x08, 0x0A, 0x05, 0xE3, 0x38, 0x01, 0x40, 0x09, 0x0A, 0x06, 0xE3, 0x39, 0x01, 0x40, 0x09, 0x0A,
    0x07, 0xE3, 0x3A, 0x01, 0x40, 0x09, 0x0A, 0x08, 0xE3, 0x3B, 0x0A, 0x09, 0xA2, 0xA1, 0x4B, 0x8C, 0x93, 0x9F, 0xEF,
    0x00, 0x00, 0x00, 0x38, 0xA1, 0x21, 0xE3, 0x3E, 0x8C, 0x93, 0x9F, 0x0E, 0x31, 0x00, 0x00, 0x52, 0x0E, 0x05, 0x00,
    0x00, 0x52, 0x0E, 0x29, 0x00, 0x00, 0x52, 0x0E, 0x05, 0x00, 0x00, 0x52, 0x02, 0xEC, 0x01, 0xA2, 0xA1, 0x23, 0xE3,
    0x3F, 0xA2, 0xA1, 0x00, 0xEF, 0xA1, 0x21, 0x93, 0x00, 0x2D, 0x9F, 0xA0, 0x00, 0xEF, 0x00, 0x00, 0x00, 0xEF, 0x00,
    0x00, 0x00};
/* D_801F6158 */
u8* g_AreaAngelTowerOutsideScripts14[AREA082_ANGEL_TOWER_OUTSIDE_SCRIPTS_14_COUNT] = {
    (u8*)g_AreaAngelTowerOutsideScripts14Stream,         (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x8,
    (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x10,  (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x18,
    (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x1C,  (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x24,
    (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0xB8,  (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x11C,
    (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x160, (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x1B4,
    (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x1E0, (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x210,
    (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x2C4, (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x418,
    (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x4B0, (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x4D8,
    (u8*)g_AreaAngelTowerOutsideScripts14Stream + 0x4E4};
/* D_801F619C */
u8 g_AreaAngelTowerOutsideCameraScriptStream[AREA082_ANGEL_TOWER_OUTSIDE_CAMERA_SCRIPT_STREAM_BYTES] ALIGNED(4) = {
    0xE8, 0x01, 0x2C, 0xA1, 0x0E, 0x2E, 0xEF, 0x00, 0xA1, 0x25, 0x0D, 0x23, 0x80, 0x3F, 0x00, 0x83, 0xF4, 0xFF,
    0x00, 0x20, 0xE3, 0x21, 0xE8, 0x02, 0xF3, 0x01, 0x36, 0x0A, 0x80, 0xF4, 0x0A, 0x80, 0x00, 0x5F, 0xE3, 0x22,
    0x5F, 0x5F, 0xA2, 0x5F, 0xE3, 0x23, 0xA1, 0x27, 0xF4, 0x0C, 0x80, 0x20, 0xA2, 0xF4, 0x0F, 0x00, 0x28, 0xA2,
    0xE3, 0x24, 0xA1, 0x2A, 0xF4, 0x07, 0x40, 0x7C, 0xA2, 0xE3, 0x25, 0xA1, 0x30, 0x0D, 0x23, 0x80, 0x22, 0x00,
    0x83, 0xA1, 0x34, 0xF3, 0x01, 0x03, 0x0A, 0x80, 0x5F, 0x5F, 0x5F, 0x5F, 0xE3, 0x2B, 0xA2, 0xEF};
/* D_801F61F4 */
u8* g_AreaAngelTowerOutsideCameraScripts[AREA082_ANGEL_TOWER_OUTSIDE_CAMERA_SCRIPTS_COUNT] = {
    (u8*)g_AreaAngelTowerOutsideCameraScriptStream, (u8*)g_AreaAngelTowerOutsideCameraScriptStream + 0x8};
/* D_801F61FC */
u8 g_AreaAngelTowerOutsideSetupChain[AREA082_ANGEL_TOWER_OUTSIDE_SETUP_CHAIN_BYTES] ALIGNED(4) = {
    0xF0, 0x0B, 0x02, 0xF1, 0x02, 0x04, 0xD0, 0x00, 0x00, 0x04, 0xFD, 0xD0, 0x00, 0x00, 0x06, 0xFE, 0xFD, 0xD0, 0x00,
    0x00, 0x01, 0xFE, 0xFF, 0x00, 0xF0, 0x0B, 0x02, 0xF1, 0x02, 0x04, 0xD0, 0x00, 0x00, 0x05, 0xFD, 0xD0, 0x00, 0x00,
    0x07, 0xFE, 0xFD, 0xD0, 0x00, 0x00, 0x02, 0xFE, 0xFF, 0x00, 0xF0, 0x0B, 0x02, 0xD0, 0x00, 0x00, 0x07, 0xFD, 0xD0,
    0x00, 0x00, 0x08, 0xFE, 0xFF, 0x00, 0x00, 0xF0, 0x0B, 0x02, 0xD0, 0x00, 0x00, 0x1B, 0xFD, 0xD0, 0x00, 0x00, 0x18,
    0xFE, 0xFF, 0x00, 0x00, 0xF0, 0x0B, 0x02, 0xD0, 0x00, 0x00, 0x1C, 0xFD, 0xD0, 0x00, 0x00, 0x19, 0xFE, 0xFF, 0x00,
    0x00, 0xF0, 0x0B, 0x02, 0xD0, 0x00, 0x00, 0x1B, 0xFD, 0xD0, 0x00, 0x00, 0x43, 0xFE, 0xFF, 0x00, 0x00, 0xF0, 0x0B,
    0x02, 0xD0, 0x00, 0x00, 0x1C, 0xFD, 0xD0, 0x00, 0x00, 0x44, 0xFE, 0xFF, 0x00, 0x00};
/* D_801F627C */
u8* g_AreaAngelTowerOutsideSetupLists[AREA082_ANGEL_TOWER_OUTSIDE_SETUP_LISTS_COUNT] = {
    (u8*)g_AreaAngelTowerOutsideSetupChain,        (u8*)g_AreaAngelTowerOutsideSetupChain + 0x18,
    (u8*)g_AreaAngelTowerOutsideSetupChain + 0x30, (u8*)g_AreaAngelTowerOutsideSetupChain + 0x40,
    (u8*)g_AreaAngelTowerOutsideSetupChain + 0x50, (u8*)g_AreaAngelTowerOutsideSetupChain + 0x60,
    (u8*)g_AreaAngelTowerOutsideSetupChain + 0x70};
/* D_801F6298 */
PORT(const)
Callback g_AreaAngelTowerOutsideAreaScripts[AREA082_ANGEL_TOWER_OUTSIDE_AREA_SCRIPTS_COUNT] ALIGNED(4) = {
    (Callback)Area_AngelTowerBranchByChar, (Callback)Area_AngelTowerSetVoiceFlags5,
    (Callback)Area_AngelTowerBranchPartyMember, (Callback)Area_ShowEntryDenied};
/* D_801F62A8 */
AreaLoad g_AreaLoad = {
    g_AreaAngelTowerOutsideSetupStream + 0x30,
    g_AreaAngelTowerOutsideSetupLists,
    g_AreaAngelTowerOutsideAreaScripts,
    NULL,
    g_AreaAngelTowerOutsideScripts,
    g_AreaAngelTowerOutsideScripts14,
    &g_AreaAngelTowerOutsideScripts14[5],
    g_AreaAngelTowerOutsideCameraScripts,
    g_AreaAngelTowerOutsideSetupStream,
    NULL,
    NULL,
    NULL,
    3,
    0,
    0,
    0,
    NULL,
    NULL,
    g_AreaAngelTowerOutsideAreaScripts,
    NULL,
};
