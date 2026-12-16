#ifndef WORLD01_FAMILY_H
#define WORLD01_FAMILY_H

#include "overlays/area/area.h"
#include "overlays/area/shared/WorldAreaRequest.h"

/* The work origin offset, step and threshold this overlay advances. */
#define AREA_ORIGIN_OFFSET       0x2E
#define ACTOR_SCREEN_X_STEP      0x10
#define ACTOR_SCREEN_X_THRESHOLD 0x10

/* The variant byte the cancel path stores in the game-overlay state. */
#define AREA_RESET_SELECTION     0xFF

/* Draws the ring of eight Gouraud triangles around (x, y) at the radius, one per angle step, its
 * colour row read from the three channel symbols. A bare statement macro, not `do { } while (0)`:
 * the wrapper steers register allocation. Each member declares `prim` and `i`; every change must
 * verify func_801F30C0 and func_801F3274. */
#define AREA_DRAW_TRIANGLE_FAN_BODY(x, y, radius, angle, red_expr, green_expr, blue_expr)           \
    i = 0;                                                                                          \
    do {                                                                                            \
        prim = GFX_BeginPolyG3(1);                                                                  \
        setXY2(prim, x, y, x + FIXED_MUL(radius, rcos(angle)), y + FIXED_MUL(radius, rsin(angle))); \
        angle += AREA_RING_ANGLE_STEP;                                                              \
        prim->x2 = x + FIXED_MUL(radius, rcos(angle));                                              \
        prim->y2 = y + FIXED_MUL(radius, rsin(angle));                                              \
        setRGB0(prim, (red_expr), (green_expr), (blue_expr));                                       \
        setRGB1(prim, 0, 0, 0);                                                                     \
        setRGB2(prim, 0, 0, 0);                                                                     \
        i += 1;                                                                                     \
        GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G3));                                             \
    } while (i < 8)

#define AREA_DRAW_TRIANGLE_FAN(x, y, radius, angle, red, green, blue)                                                \
    AREA_DRAW_TRIANGLE_FAN_BODY(x, y, radius, angle, red[SELF(Actor)->vars[3] * 3], green[SELF(Actor)->vars[3] * 3], \
                                blue[SELF(Actor)->vars[3] * 3])

#define AREA_DRAW_TRIANGLE_FAN_RGB(x, y, radius, angle, colors)                                     \
    AREA_DRAW_TRIANGLE_FAN_BODY(x, y, radius, angle, (colors)[SELF(Actor)->vars[3]].r,              \
                                (colors)[SELF(Actor)->vars[3]].g, (colors)[SELF(Actor)->vars[3]].b)

#endif
