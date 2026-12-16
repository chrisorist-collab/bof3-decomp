/* area082: one source file; the bytes show no boundary inside this image. */
#include "hooks/viewport.h"
#include "area082_13.h"

#define AREA082_FROM_COUNT   2
#define AREA082_TO_COUNT     2
#define AREA082_POS_COUNT    3
#define AREA082_POINT_COUNT  3
#define AREA082_CAMERA_BYTES 48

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
