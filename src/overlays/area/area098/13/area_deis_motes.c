/* area098: code that recurs in other area overlays. */
#include "area098_13.h"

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
