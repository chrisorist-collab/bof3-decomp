#include "area/effects.h"

void GFX_DrawFan(Pos2* point, s16 radius, u16 angle, u8 color);

u32 MATH_AverageAngle(u16 a, u16 b);

/* Link headings follow the points; the shifted offset keeps the trail pointer first in the add. */
#define TRAIL_HEADING(trail, i) (*(u16*)((u8*)(trail) + ((i) << 1) + sizeof((trail)->point)))

/* Area_TrailUpdate (func_801F88B8 in scena07, func_801F8D98 in scena08, func_801F2F28 in area088): shifts the trail history, puts the task position first, projects every point to the screen and sets the point angles from the headings to their neighbours. Every change must verify every member. */
/* func_801F88B8 (scena07), func_801F8D98 (scena08), func_801F2F28 (area088) */
MATCH void Area_TrailUpdate(Trail* trail) {
    s8     i;
    s8     j;
    s32    prev;
    u16    size[VEC2_AXIS_COUNT];
    u16    scale[VEC2_AXIS_COUNT];
    MATRIX camera;

    for (i = 30; i >= 0; i--) {
        trail->point[i + 1] = trail->point[i];
    }
    setVector(&trail->point[0].pos, SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->pos.z.fixed);
    Camera_SetMatrix(&camera);
    for (i = 0; i < 32; i++) {
        Camera_ProjectPoint(&trail->point[i].pos.vx, &trail->point[i].screen);
        size[0] = size[1] = trail->width;
        Game_ProjectWorldPoint(&trail->point[i], size, scale);
        trail->point[i].width = scale[0];
    }
    for (i = 0; i < 31; i++) {
        scale[0] = trail->point[i].screen.vx - trail->point[i + 1].screen.vx;
        scale[1] = trail->point[i].screen.vy - trail->point[i + 1].screen.vy;
        if ((s16)scale[0] != 0 || (s16)scale[1] != 0) {
            TRAIL_HEADING(trail, i) = ratan2((s16)scale[1], (s16)scale[0]);
        } else {
            TRAIL_HEADING(trail, i) = TRAIL_HEADING_UNSET;
        }
    }
    for (i = 0; i < 31; i++) {
        if (TRAIL_HEADING(trail, i) != TRAIL_HEADING_UNSET) {
            continue;
        }
        for (j = i + 1; j < 31; j++) {
            if (TRAIL_HEADING(trail, j) != TRAIL_HEADING_UNSET) {
                TRAIL_HEADING(trail, i) = TRAIL_HEADING(trail, j);
                goto next;
            }
        }
        for (j = 0; j < i; j++) {
            if (TRAIL_HEADING(trail, j) != TRAIL_HEADING_UNSET) {
                TRAIL_HEADING(trail, i) = TRAIL_HEADING(trail, j);
                goto next;
            }
        }
        TRAIL_HEADING(trail, j) = 0;
    next:;
    }
    trail->point[0].angle = TRAIL_HEADING(trail, 0);
    for (i = 1; i < 31; i++) {
        prev                  = i - 1;
        trail->point[i].angle = MATH_AverageAngle(TRAIL_HEADING(trail, prev), TRAIL_HEADING(trail, i));
    }
    trail->point[31].angle = TRAIL_HEADING(trail, 30);
}

#include "area/effects.h"

/* Area_TrailDraw (func_801F8BE8 in scena07, func_801F90C8 in scena08, func_801F3258 in area088): draws the trail ribbon. */
/* func_801F8BE8 (scena07), func_801F90C8 (scena08), func_801F3258 (area088) */
MATCH void Area_TrailDraw(Trail* trail) {
    TrailPoint* point;
    POLY_G4*    prim;
    s32         color;
    s32         shade;
    u16         i;
    TrailPoint* next;

    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_UI,
                               GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y) & HALF_MASK);
    GFX_DrawFan(&trail->point[0].screen, trail->point[0].width, (u16)(trail->point[0].angle - ANGLE_90), 0x80);
    color = 0x80;
    shade = 0x7C;
    point = trail->point;
    for (i = 0, next = point + 1; i < TRAIL_LENGTH - 1; point++, next++, i++) {
        if (LOWU(point->screen) == LOWU(next->screen)) {
            continue;
        }
        prim = (POLY_G4*)g_GfxPrimCursor;
        SetPolyG4(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setXY0(prim, point[0].screen.vx, point[0].screen.vy);
        prim->x1 = point[0].screen.vx + FIXED_MUL((u16)point[0].width, rcos((u16)point[0].angle + ANGLE_90));
        prim->y1 = point[0].screen.vy + FIXED_MUL((u16)point[0].width, rsin((u16)point[0].angle + ANGLE_90));
        prim->x2 = next[0].screen.vx;
        prim->y2 = next[0].screen.vy;
        prim->x3 = next[0].screen.vx + FIXED_MUL((u16)next[0].width, rcos((u16)next[0].angle + ANGLE_90));
        prim->y3 = next[0].screen.vy + FIXED_MUL((u16)next[0].width, rsin((u16)next[0].angle + ANGLE_90));
        prim->b0 = color;
        prim->g0 = color;
        prim->r0 = color;
        prim->r1 = prim->g1 = prim->b1 = 0;
        prim->b2                       = shade;
        prim->g2                       = shade;
        prim->r2                       = shade;
        prim->r3 = prim->g3 = prim->b3 = 0;
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
        prim     = (POLY_G4*)g_GfxPrimCursor;
        *prim    = prim[-1];
        prim->x1 = point[0].screen.vx + FIXED_MUL((u16)point[0].width, rcos((u16)point[0].angle - ANGLE_90));
        prim->y1 = point[0].screen.vy + FIXED_MUL((u16)point[0].width, rsin((u16)point[0].angle - ANGLE_90));
        prim->x3 = next[0].screen.vx + FIXED_MUL((u16)next[0].width, rcos((u16)next[0].angle - ANGLE_90));
        prim->y3 = next[0].screen.vy + FIXED_MUL((u16)next[0].width, rsin((u16)next[0].angle - ANGLE_90));
        color -= 4;
        shade -= 4;
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
    }
    GFX_DrawFan(&point->screen, point->width, (u16)(point->angle + ANGLE_90), color & BYTE_MASK);
}

/* Average two 12-bit angles along the shorter arc: order the pair, then use the plain midpoint below half a turn and the wrapped midpoint at or above it. */
/* func_801F35B0 (area088), func_801F8F40 (scena07), func_801F9420 (scena08) */
MATCH u32 MATH_AverageAngle(u16 a, u16 b) {
    u16 t;

    a &= ANGLE_MASK;
    b &= ANGLE_MASK;
    if (b < a) {
        t = a;
        a = b;
        b = t;
    }
    if ((b - a) < ANGLE_180) {
        return (u32)(b + a) >> 1;
    }
    return (u16)(((b + a) >> 1) + ANGLE_180);
}

/* Draws a fan of eight semi-transparent triangles from a point, the centre corner in the given shade. */
/* GFX_DrawFan (scena07, scena08, area088) */
/* func_801F3600 (area088), func_801F8F90 (scena07), func_801F9470 (scena08) */
MATCH void GFX_DrawFan(Pos2* point, s16 radius, u16 angle, u8 color) {
    POLY_G3* prim;
    u8       i;

    i = 0;
    do {
        prim = GFX_BeginPolyG3(1);
        setXY2(prim, point->vx, point->vy, point->vx + FIXED_MUL(radius, rcos(angle)),
               point->vy + FIXED_MUL(radius, rsin(angle)));
        angle += 0x100;
        prim->x2 = point->vx + FIXED_MUL(radius, rcos(angle));
        i += 1;
        prim->y2 = point->vy + FIXED_MUL(radius, rsin(angle));
        prim->b0 = color;
        prim->g0 = color;
        prim->r0 = color;
        prim->b2 = 0;
        prim->g2 = 0;
        prim->r2 = 0;
        prim->b1 = 0;
        prim->g1 = 0;
        prim->r1 = 0;
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G3));
    } while (i < 8);
}
