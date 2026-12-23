/* The scene reset. */
#include "engine/slus/slus.h"

/* Resets the mode work record: clears the counters g_AreaCameraSpeed/g_AreaCameraHeightDelta and the words at +0x0C..+0x14 of the work area, sets byte +0x11C of the mode work area to 3, then runs Area_SceneCameraUpdate (when the 0xF000 field of g_Game.input is set) or arms the work flag byte at +0x01. */
/* func_8016788C */
MATCH void Area_SceneReset(void) {
    Actor*       work;
    PartyMember* mode_work;

    work                              = SELF(Actor);
    mode_work                         = g_Game.current;
    g_AreaCameraSpeed                 = 0;
    g_AreaCameraHeightDelta           = 0;
    work->vel.x                       = 0;
    work->vel.y                       = 0;
    work->vel.z                       = 0;
    LOBU(mode_work->u.turn.hp_change) = 3; /* FAKE: retail stores the byte. */
    if (g_Game.input & INPUT_DIRECTIONAL) {
        Area_SceneCameraUpdate();
    } else {
        SELF(Actor)->header.mode = 1;
    }
}

/* Draws the outlined, rotating fairy portrait. */
/* func_80167910 */
MATCH void Area_DrawIndicator(void) {
    SVECTOR   rot;
    SVECTOR   axis;
    MATRIX    mtx;
    SVECTOR   pos;
    DVECTOR   sxy;
    s32       p;
    s32       flag;
    s32       sxy2;
    POLY_FT4* poly;
    POLY_G3*  prim;
    s16       sy;
    s16       radius;
    s32       angle;
    s32       i;
    s32       mode;

    SELF_SET(&g_Game.indicator);
    if (g_Game.indicator.header.flags & ACTOR_FLAG_HIDDEN) {
        return;
    }
    setVector(&pos, (s16)((g_Game.indicator.pos.x.fixed >> 9) - AREA_CELL_ORIGIN),
              (s16)((g_Game.indicator.pos.y.fixed >> 9) - AREA_CELL_ORIGIN),
              (s16)(-(COORD_INT(g_Game.indicator.pos.z) + 0x80) / 2));
    SELF(ActorBase)->screen_depth = RotTransPers(&pos, (s32*)&sxy, &p, &flag);
    SELF(ActorBase)->screen_x     = sxy.vx;
    SELF(ActorBase)->screen_y     = sxy.vy;
    poly                          = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(poly);
    sy       = SELF(ActorBase)->screen_x;
    poly->x0 = sy - 6;
    poly->x1 = sy + 7;
    poly->x2 = poly->x0;
    poly->x3 = poly->x1;
    if (g_FrameCount & 0x8) {
        poly->y0 = SELF(ActorBase)->screen_y - 27 + (((u32)g_FrameCount >> 1) & 0x3);
    } else {
        poly->y0 = SELF(ActorBase)->screen_y - 24 - (((u32)g_FrameCount >> 1) & 0x3);
    }
    poly->u0 = 204;
    poly->u1 = 204;
    poly->v1 = 155;
    poly->v0 = poly->v1 + 12;
    poly->v2 = poly->v0;
    PSX_SET_NEUTRAL_RGB(poly);
    poly->y1    = poly->y0;
    poly->y2    = poly->y0 + 24;
    poly->y3    = poly->y2;
    poly->u2    = poly->u0 + 24;
    poly->u3    = poly->u2;
    poly->v3    = poly->v1;
    poly->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, FONT_TPAGE_X, FONT_TPAGE_Y);
    poly->clut  = getClut(32, 480);
    if (!(SELF(Actor)->param.value & 0x1)) {
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));
    } else {
        GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_FT4));
    }
    PushMatrix();
    setVector(&axis, 0, 0, 0);
    setVector(&rot, (s16)((SELF(Actor)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN),
              (s16)((SELF(Actor)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN), (s16)(-COORD_INT(SELF(Actor)->pos.z) / 2));
    RotTransMatrix(&rot, mtx, &flag);
    Camera_SetModelMatrix(&axis, &mtx);
    mode = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 896, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, mode, NULL);
    if (!(SELF(Actor)->param.value & 0x1)) {
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
    } else {
        GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(DR_MODE));
    }
    if (g_FrameCount & 0x8) {
        radius = (s16)(0x38 - ((~((u32)g_FrameCount >> 1) & 0x3) * 2));
    } else {
        radius = (s16)(0x38 - (g_FrameCount & 0x6));
    }
    for (i = 0; i < 32; i++) {
        angle                     = i << 7;
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[0].vz = 0;
        g_ScratchPadVectors[1].vx = (s16)FIXED_MUL(radius, rcos(angle));
        g_ScratchPadVectors[1].vy = (s16)FIXED_MUL(radius, rsin(angle));
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[2].vx = (s16)FIXED_MUL(radius, rcos(angle + 128));
        g_ScratchPadVectors[2].vy = (s16)FIXED_MUL(radius, rsin(angle + 128));
        g_ScratchPadVectors[2].vz = 0;
        prim                      = GFX_CURSOR(POLY_G3);
        setPolyG3(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &p, &sxy2);
        PSX_SET_NEUTRAL_RGB(prim);
        setRGB1(prim, 0, 0, 0);
        setRGB2(prim, 0, 0, 0);
        if (!(SELF(Actor)->param.value & 0x1)) {
            Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_G3));
        } else {
            GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_G3));
        }
    }
    PopMatrix();
}

/* Steps the 30 field actor slots: when the selected slot is live it refreshes its state byte and runs the type-10 step, or looks its scene up in the loaded scene table and g_AreaGridActorIds and runs the type step only on a listed scene. */
#define SCENE_SLOTS g_SceneActorDefs

/* func_80167E00 */
MATCH void Area_AssignDrawLayers(void) {
    u8 i;
    u8 slot;
    u8 j;

    for (i = 0; i < ACTOR_COUNT; i++) {
        SELF_SET(&g_Actors[i]);
        if (!(SELF(Actor)->header.flags & ACTOR_FLAG_IN_USE)) {
            continue;
        }
        if (SELF(Actor)->vars[3] != 9) {
            if (SELF(Actor)->active_flags & 0x10) {
                SELF(Actor)->draw_layer = 4;
            } else {
                SELF(Actor)->draw_layer = g_AreaDrawMode;
            }
        } else if (g_AreaDrawMode == GFX_LAYER_BATTLE_SCENE) {
            continue;
        }
        if (SELF(Actor)->vars[3] == 10) {
            Actor_ProjectForDraw();
            continue;
        }
        for (slot = 0; slot < MEM(u8, SCENE_TABLE_BASE); slot++) {
            if (SCENE_SLOTS[slot].script_section == SELF(Actor)->script_section) {
                break;
            }
        }
        for (j = 0; g_AreaGridActorIds[j] != 0xFFFF; j++) {
            if (SCENE_SLOTS[slot].id == g_AreaGridActorIds[j]) {
                Area_AddGridActor();
                break;
            }
        }
    }
}
