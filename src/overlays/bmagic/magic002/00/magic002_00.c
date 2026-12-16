/* magic002: one source file; the bytes show no boundary inside this image. */
#include "magic002_00.h"

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

#define BMAGIC_MAGIC002_POINT_COUNT       6
#define BMAGIC_MAGIC002_PREV_X_COUNT      12
#define BMAGIC_MAGIC002_PREV_Z_COUNT      12
#define BMAGIC_MAGIC002_RING_X_COUNT      12
#define BMAGIC_MAGIC002_RING_Z_COUNT      12
#define BMAGIC_MAGIC002_PREV_LIGHT_COUNT  16
#define BMAGIC_MAGIC002_RING_LIGHT_COUNT  16
#define BMAGIC_MAGIC002_PREV_MIRROR_COUNT 16
#define BMAGIC_MAGIC002_RING_MIRROR_COUNT 16

/* func_801EEC78 */
MATCH void BMagic_OrbSpawn(void) {
    u32 index;

    index                              = Battle_AllocEffect(BATTLE_EFFECT_MODE_BOSS, 1) & BYTE_MASK;
    g_BattleEffects[index].header.mode = 0;
    g_BattleEffects[index].vars[0]     = TO_COORD(g_Game.members[0].screen_x.signed_value);
    g_BattleEffects[index].vars[1]     = TO_COORD(g_Game.members[0].screen_y.signed_value);
    g_BattleEffects[index].vars[2]     = 0;
    g_BattleEffects[index].vars[3]     = 40;
    g_BattleEffects[index].arg.count   = 0;
    g_BattleEffects[index].vars[4] =
        ((g_Battle.selected_actor->screen_x.signed_value - g_Game.members[0].screen_x.signed_value) << 16) / 10;
    g_BattleEffects[index].vars[5] =
        ((g_Battle.selected_actor->screen_y.signed_value - g_Game.members[0].screen_y.signed_value) << 16) / 10;
    g_BattleEffects[index].target_index.target_index = 0x100;
    g_BattleEffects[index].script_pc                 = 0x100;
    g_BattleActiveEffect->target.effect              = &g_BattleEffects[index];
    SELF(PartyMember)->header.mode += 1;
}

/* func_801EEDE4 */
MATCH void BMagic_OrbWait(void) {
    if (g_BattleActiveEffect->target.party->arg.count >= 0x28) {
        SELF(PartyMember)->header.mode++;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

/* func_801EF1FC */
static void BMagic_OrbDrawSphere(s16 x0, s16 y0, s16 x1, s16 y1, s16 x2, s16 y2);

/* func_801EEE64 */
MATCH void BMagic_OrbUpdate(void) {
    BMagic_DispatchTaskPair(BMagic_OrbFly, BMagic_OrbDissolve);
}

/* func_801EEEBC */
MATCH void BMagic_OrbFly(void) {
    PartyMember* member;
    PartyMember* draw;

    member = SELF(PartyMember);
    member->vars[2] += 0x100;
    member->vars[3] += 4;
    member->vars[0] += member->vars[4];
    member->arg.count++;
    member->vars[1] += member->vars[5];
    draw = SELF(PartyMember);
    BMagic_OrbDrawSphere(draw->vars[0] >> 16, draw->vars[1] >> 16, (draw->vars[3] << 15) >> 16, draw->vars[2],
                         draw->rotation_angle, draw->script_pc);
    if (SELF(PartyMember)->arg.count >= 0xB) {
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EEF84 */
MATCH void BMagic_OrbDissolve(void) {
    PartyMember* member;
    PartyMember* draw;

    member = SELF(PartyMember);
    member->rotation_angle += 4;
    member->arg.count++;
    member->script_pc -= 8;
    member->vars[2] += 0x20;
    draw = SELF(PartyMember);
    BMagic_OrbDrawSphere(draw->vars[0] >> 16, draw->vars[1] >> 16, (draw->vars[3] << 15) >> 16, draw->vars[2],
                         draw->rotation_angle, draw->script_pc);
    if (SELF(PartyMember)->arg.count >= 0x29) {
        Effect_Reset();
    }
}

/* func_801EF030 */
MATCH static void BMagic_OrbDrawStar(s32 x, s32 y, u16 radius, s32 phase) {
    SVECTOR  points[BMAGIC_MAGIC002_POINT_COUNT];
    POLY_F3* prim;
    s32      angle;
    u16      tpage;
    u8       i;

    for (i = 0; i < 6; i++) {
        angle        = (i << 12) / 6 + (u16)phase;
        points[i].vx = x + FIXED_MUL(rsin(angle), radius);
        points[i].vy = y + FIXED_MUL(rcos(angle), radius);
    }
    /* @bug retail passed VRAM (960, 256) as (tp, abr) and (0, 0) as (x, y); masked to 0, benign for untextured prims. */
    tpage = GetTPage(0x3C0, 0x100, 0, 0);
    GFX_ADD_DRAW_MODE(tpage);
    for (i = 0; i < 2; i++) {
        prim = GFX_CURSOR(POLY_F3);
        SetPolyF3(prim);
        setXY3(prim, points[i].vx, points[i].vy, points[i + 2].vx, points[i + 2].vy, points[i + 4].vx,
               points[i + 4].vy);
        setRGB0(prim, 0xFF, 0xFF, 0);
        PSX_SET_SEMI_TRANSPARENT(prim);
        GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_F3));
    }
}

/* Draws the magic002 effect's shaded sphere: rings of ten points from the south pole to the equator, each ring quad also drawn mirrored below the centre. */
/* func_801EF1FC */
MATCH static void BMagic_OrbDrawSphere(s16 x0, s16 y0, s16 x1, s16 y1, s16 x2, s16 y2) {
    POLY_G4* prim;
    s16      prev_x[BMAGIC_MAGIC002_PREV_X_COUNT];
    s16      prev_z[BMAGIC_MAGIC002_PREV_Z_COUNT];
    s16      ring_x[BMAGIC_MAGIC002_RING_X_COUNT];
    s16      ring_z[BMAGIC_MAGIC002_RING_Z_COUNT];
    u8       prev_light[BMAGIC_MAGIC002_PREV_LIGHT_COUNT];
    u8       ring_light[BMAGIC_MAGIC002_RING_LIGHT_COUNT];
    u8       prev_mirror[BMAGIC_MAGIC002_PREV_MIRROR_COUNT];
    u8       ring_mirror[BMAGIC_MAGIC002_RING_MIRROR_COUNT];
    VECTOR   centre;
    VECTOR   vec;
    SVECTOR  normal;
    SVECTOR  light = g_BMagicOrbLightVector;
    s16      quad_x[QUAD_VERTEX_COUNT];
    s16      quad_y[QUAD_VERTEX_COUNT];
    s16      ring_radius;
    s32      dot;
    s16      angle;
    s16      prev_height;
    s16      i;
    s16      j;
    s16      ring_height;
    s8       point;
    u16      tpage;

    /* @bug retail passed VRAM (960, 256) as (tp, abr) and (0, 0) as (x, y); masked to 0, benign for untextured prims. */
    tpage = GetTPage(0x3C0, 0x100, 0, 0);
    GFX_ADD_DRAW_MODE(tpage);

    ring_height = -x1;
    for (i = 0; i < 10; i++) {
        ring_x[i] = 0;
        ring_z[i] = 0;
        vec.vx    = ring_x[i];
        vec.vz    = ring_z[i];
        vec.vy    = ring_height;
        VectorNormalS(&vec, &normal);
        dot            = normal.vx * light.vx + normal.vy * light.vy + normal.vz * light.vz;
        ring_light[i]  = (u8)((u32)SquareRoot0(dot) >> 4);
        normal.vy      = -normal.vy;
        dot            = normal.vx * light.vx + normal.vy * light.vy + normal.vz * light.vz;
        ring_mirror[i] = (u8)((u32)SquareRoot0(dot) >> 4);
    }

    for (i = 1; i < 5; i++) {
        prev_height = ring_height;
        for (j = 0; j < 10; j++) {
            prev_x[j]      = ring_x[j];
            prev_z[j]      = ring_z[j];
            prev_light[j]  = ring_light[j];
            prev_mirror[j] = ring_mirror[j];
        }
        ring_radius = -(x1 * rsin(i << 8)) >> 12;
        ring_height = -(x1 * rcos(i << 8)) >> 12;
        ring_x[0]   = ring_radius;
        ring_z[0]   = 0;
        vec.vx      = ring_x[0];
        vec.vz      = ring_z[0];
        vec.vy      = ring_height;
        VectorNormalS(&vec, &normal);
        dot            = normal.vx * light.vx + normal.vy * light.vy + normal.vz * light.vz;
        ring_light[0]  = (u8)((u32)SquareRoot0(dot) >> 4);
        normal.vy      = -normal.vy;
        dot            = normal.vx * light.vx + normal.vy * light.vy + normal.vz * light.vz;
        ring_mirror[0] = (u8)((u32)SquareRoot0(dot) >> 4);

        angle = y1 & BYTE_MASK;
        for (point = 1; angle < ANGLE_180; point++, angle += 0x100) {
            ring_x[point] = FIXED_MUL(ring_radius, rcos(angle));
            ring_z[point] = FIXED_MUL(ring_radius, rsin(angle));
            vec.vx        = ring_x[point];
            vec.vz        = ring_z[point];
            vec.vy        = ring_height;
            VectorNormalS(&vec, &normal);
            dot                = normal.vx * light.vx + normal.vy * light.vy + normal.vz * light.vz;
            ring_light[point]  = (u8)((u32)SquareRoot0(dot) >> 4);
            normal.vy          = -normal.vy;
            dot                = normal.vx * light.vx + normal.vy * light.vy + normal.vz * light.vz;
            ring_mirror[point] = (u8)((u32)SquareRoot0(dot) >> 4);
        }

        ring_x[point] = -ring_radius;
        ring_z[point] = 0;
        vec.vx        = ring_x[point];
        vec.vz        = ring_z[point];
        vec.vy        = ring_height;
        VectorNormalS(&vec, &normal);
        dot                = normal.vx * light.vx + normal.vy * light.vy + normal.vz * light.vz;
        ring_light[point]  = (u8)((u32)SquareRoot0(dot) >> 4);
        normal.vy          = -normal.vy;
        dot                = normal.vx * light.vx + normal.vy * light.vy + normal.vz * light.vz;
        ring_mirror[point] = (u8)((u32)SquareRoot0(dot) >> 4);
        point++;

        for (j = 0; j < point - 1; j++) {
            centre.vx = (prev_x[j] + prev_x[j + 1] + ring_x[j] + ring_x[j + 1]) / 4;
            centre.vz = (prev_z[j] + prev_z[j + 1] + ring_z[j] + ring_z[j + 1]) / 4;
            centre.vy = (prev_height + prev_height + ring_height + ring_height) / 4;
            quad_x[0] = ((prev_x[j] - centre.vx) * y2) >> 8;
            quad_y[0] = ((prev_height - centre.vy) * y2) >> 8;
            quad_x[1] = ((prev_x[j + 1] - centre.vx) * y2) >> 8;
            quad_y[1] = ((prev_height - centre.vy) * y2) >> 8;
            quad_x[2] = ((ring_x[j] - centre.vx) * y2) >> 8;
            quad_y[2] = ((ring_height - centre.vy) * y2) >> 8;
            quad_x[3] = ((ring_x[j + 1] - centre.vx) * y2) >> 8;
            quad_y[3] = ((ring_height - centre.vy) * y2) >> 8;
            setVector(&centre, (centre.vx * x2) >> 8, (centre.vy * x2) >> 8, (centre.vz * x2) >> 8);

            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            setXY4(prim, x0 + centre.vx + quad_x[0], y0 + centre.vy + quad_y[0], x0 + centre.vx + quad_x[1],
                   y0 + centre.vy + quad_y[1], x0 + centre.vx + quad_x[2], y0 + centre.vy + quad_y[2],
                   x0 + centre.vx + quad_x[3], y0 + centre.vy + quad_y[3]);
            prim->r0 = prim->g0 = prev_light[j];
            prim->b0            = 0;
            prim->r1 = prim->g1 = prev_light[j];
            prim->b1            = 0;
            prim->r2 = prim->g2 = ring_light[j + 1];
            prim->b2            = 0;
            prim->r3 = prim->g3 = ring_light[j + 1];
            prim->b3            = 0;
            PSX_SET_SEMI_TRANSPARENT(prim);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));

            prim = GFX_CURSOR(POLY_G4);
            SetPolyG4(prim);
            setXY4(prim, x0 + centre.vx + quad_x[0], y0 - centre.vy - quad_y[0], x0 + centre.vx + quad_x[1],
                   y0 - centre.vy - quad_y[1], x0 + centre.vx + quad_x[2], y0 - centre.vy - quad_y[2],
                   x0 + centre.vx + quad_x[3], y0 - centre.vy - quad_y[3]);
            prim->r0 = prim->g0 = prev_mirror[j];
            prim->b0            = 0;
            prim->r1 = prim->g1 = prev_mirror[j];
            prim->b1            = 0;
            prim->r2 = prim->g2 = ring_mirror[j + 1];
            prim->b2            = 0;
            prim->r3 = prim->g3 = ring_mirror[j + 1];
            prim->b3            = 0;
            PSX_SET_SEMI_TRANSPARENT(prim);
            GFX_AddPrim(GFX_LAYER_UI, sizeof(POLY_G4));
        }
    }
}
