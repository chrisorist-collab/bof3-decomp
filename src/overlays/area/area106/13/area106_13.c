/* area106: one source file; the bytes show no boundary inside this image. */
#include "area106_13.h"

static void Area_TidalCavesInnerDrawRingQuads(s32 index, s32 height);
static void Area_TidalCavesInnerDrawWaterQuads(s32 depth, s32 height);

/* func_801F2C48 */
#include "overlays/area/shared/Area_RunStep.inc.c"

static void Area_TidalCavesInnerDrawRippleRings(s32 size);
static void Area_TidalCavesInnerStartEvent(s32 state);

/* func_801F2C8C */
MATCH void Area_TidalCavesInnerRingStart(void) {
    Actor* actor;

    actor           = SELF(Actor);
    g_AreaSceneMode = 2;
    actor->header.step++;
}

/* func_801F2CB4 */
MATCH void Area_TidalCavesInnerRingWait(void) {
    Actor* work;

    if (g_AreaSceneMode == 1) {
        SELF(Actor)->timer = 0;
        work               = SELF(Actor);
        work->header.step++;
        Area_TidalCavesInnerDrawRingQuads(0, 0);
    }
}

/* func_801F2D0C */
MATCH void Area_TidalCavesInnerRingTurn(void) {
    Area_TidalCavesInnerDrawRingQuads(SELF(Actor)->timer >= 12,
                                      g_AreaTidalCavesInnerRingHeights[SELF(Actor)->timer] << 4);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 16U) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 79) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        SELF(Actor)->counter = 0;
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F2DDC */
MATCH void Area_TidalCavesInnerRingHold(void) {
    if (SELF(Actor)->timer != 0) {
        Area_TidalCavesInnerDrawRingQuads(1, g_AreaTidalCavesInnerRingHeights[SELF(Actor)->timer] << 4);
        SELF(Actor)->timer += 1;
    }
    if (SELF(Actor)->timer == 23) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 0x50);
        Area_CellSetPalette(0x13, 0x25);
        SELF(Actor)->timer = 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x4F) != 0) {
        if (SELF(Actor)->counter < 0x19) {
            Area_TidalCavesInnerDrawWaterQuads(g_AreaTidalCavesInnerWaterDepths[SELF(Actor)->counter] << 2,
                                               g_AreaTidalCavesInnerWaterHeights[SELF(Actor)->counter >> 1]);
        }
        Area_TidalCavesInnerDrawRippleRings(SELF(Actor)->counter);
    }
    SELF(Actor)->counter += 1;
    if (SELF(Actor)->counter >= 0x31) {
        Actor_Clear();
    }
}

/* Draws four textured quads at the current tilt. */
/* func_801F2F38 */
MATCH static void Area_TidalCavesInnerDrawRingQuads(s32 index, s32 height) {
    SVECTOR   pos;
    SVECTOR   rot;
    MATRIX    matrix;
    s32       flag;
    s32       depth;
    POLY_FT4* prim;
    u8*       first_tile;
    u8*       tile_ids;
    s32       tile_offset;
    u8*       tile;
    s32       vertex;
    SVECTOR*  corner;
    void*     xy0;
    void*     xy1;
    void*     xy2;
    void*     xy3;

    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_SCENE_BACK, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));

    /* FAKE: keeps the tilt ahead of the tile base in register allocation (23 rows with plain C). */
    do {
        rot.vy = -height;
    } while (0);
    pos.vx = -0x37C0;
    pos.vy = -0x2DC0;
    rot.vz = 0;
    rot.vx = 0;
    pos.vz = -0x480;

    PushMatrix();
    RotTransMatrix(&pos, matrix, &flag);
    RotMatrix(&rot, &matrix);
    MulMatrix2(&g_CameraMatrix, &matrix);
    SetRotMatrix(&matrix);
    tile_ids = g_AreaTidalCavesInnerTileOrder;
    SetTransMatrix(&matrix);

    tile_offset = index * 4;
    first_tile  = tile_ids + tile_offset;
    tile        = first_tile;
next_tile:
    {
        prim = GFX_CURSOR(POLY_FT4);
        /* FAKE: keeps the primitive pointer ahead of the tile cursor in register allocation (23 rows with plain C). */
        do {
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
        } while (0);
        for (vertex = 0; vertex < 4; vertex++) {
            g_ScratchPadVectors[vertex].vx = g_AreaTidalCavesInnerRingCorners[*tile][vertex].x << 7;
            g_ScratchPadVectors[vertex].vy = g_AreaTidalCavesInnerRingCorners[*tile][vertex].y << 7;
            g_ScratchPadVectors[vertex].vz = -g_AreaTidalCavesInnerRingCorners[*tile][vertex].depth << 7;
        }
        corner = g_ScratchPadVectors;
        xy0    = &prim->x0;
        xy1    = &prim->x1;
        xy2    = &prim->x2;
        xy3    = &prim->x3;
        RotTransPers4(corner, &corner[1], &corner[2], &corner[3], xy0, xy1, xy2, xy3, &depth, &flag);
        Area_ApplyTileToQuad(
            g_AreaTidalCavesInnerTileWords[*tile] +
                (((height * g_AreaTidalCavesInnerTileDepthScales[*tile]) << 8) & AREA106_TILE_WORD_MASK),
            prim, 1);
        GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(POLY_FT4));
    }
    if ((sptr)++tile < (sptr)(first_tile + 4)) {
        goto next_tile;
    }
    PopMatrix();
}

/* Draws corner rows 1 and 2 of the quad table as back-scene quads, each depth byte scaled by depth. */
/* func_801F31DC */
MATCH static void Area_TidalCavesInnerDrawWaterQuads(s32 depth, s32 height) {
    POLY_FT4* prim;
    s32       i;
    s32       j;
    s32       tpage;
    s32       x_base;
    s32       y_base;
    s32       z_base;
    s32       p;
    s32       flag;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_SCENE_BACK, tpage);

    x_base = -0x37C0;
    y_base = -0x2DC0;
    z_base = -0x3F8;
    for (i = 1; i < 3; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        for (j = 0; j < 4; j++) {
            g_ScratchPadVectors[j].vx = x_base + (g_AreaTidalCavesInnerWaterCorners[i][j][0] << 7);
            g_ScratchPadVectors[j].vy = y_base + (g_AreaTidalCavesInnerWaterCorners[i][j][1] << 7);
            g_ScratchPadVectors[j].vz = z_base - g_AreaTidalCavesInnerWaterCorners[i][j][2] * depth;
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_ApplyTileToQuad((height << 16) | AREA106_QUAD_PART_WORD, prim, 1);
        GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(POLY_FT4));
    }
}

/* Draws one waterfall layer ring: a cap pair, sixteen half-shade segments, a second cap pair and
 * thirty-two further segments, once for each of the three layers. */
/* func_801F33D4 */
MATCH static void Area_TidalCavesInnerDrawRippleRings(s32 size) {
    LINE_F2* prim;
    s32      layer;
    s32      shade;
    s32      radius;
    s32      i;
    s32      rim;
    s32      fade;
    s32      depth;
    s32      flag;

    GFX_ADD_DITHERED_DRAW_MODE(GFX_LAYER_SCENE_BACK, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256));
    g_ScratchPadVectors[0].vz = -0x3F8;
    for (layer = 0; layer < 3; layer++) {
        radius = size - layer * 16;
        radius = (radius < 0) ? 0 : radius;
        shade  = 0xC8 - (size * 5 - layer * 16);
        shade  = (shade >= 0x100) ? 0xFF : shade;
        shade  = (shade < 0) ? 0 : shade;
        prim   = GFX_CURSOR(LINE_F2);
        SetLineF2(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, shade / 2, shade / 2, shade);
        g_ScratchPadVectors[0].vx = -0x37C0;
        g_ScratchPadVectors[0].vy = ((radius << 12) >> 10) - 0x2CC0;
        RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x0, &depth, &flag);
        g_ScratchPadVectors[0].vx = -0x3640;
        D_1F800016                = ((radius << 12) >> 10) - 0x2CC0;
        RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x1, &depth, &flag);
        GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(LINE_F2));
        rim            = shade / 2;
        SPAD_SCREEN[0] = -0x3640;
        SPAD_SCREEN[1] = -0x2CC0;
        for (i = 0; i < 16; i++) {
            prim = GFX_CURSOR(LINE_F2);
            SetLineF2(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            setRGB0(prim, rim, rim, rim);
            g_ScratchPadVectors[0].vx = (u16)SPAD_SCREEN[0] + ((rsin(i * 64) * radius) >> 10);
            g_ScratchPadVectors[0].vy = (u16)SPAD_SCREEN[1] + ((rcos(i * 64) * radius) >> 10);
            RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x0, &depth, &flag);
            g_ScratchPadVectors[0].vx = (u16)SPAD_SCREEN[0] + ((rsin((i + 1) * 64) * radius) >> 10);
            D_1F800016                = (u16)SPAD_SCREEN[1] + ((rcos((i + 1) * 64) * radius) >> 10);
            RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x1, &depth, &flag);
            GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(LINE_F2));
        }

        prim = GFX_CURSOR(LINE_F2);
        SetLineF2(prim);
        PSX_SET_SEMI_TRANSPARENT(prim);
        setRGB0(prim, shade / 2, shade / 2, shade);
        g_ScratchPadVectors[0].vx = ((radius << 12) >> 10) - 0x3640;
        D_1F800016                = -0x2DC0;
        RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x0, &depth, &flag);
        g_ScratchPadVectors[0].vx = ((radius << 12) >> 10) - 0x3640;
        D_1F800016                = -0x2CC0;
        RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x1, &depth, &flag);
        GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(LINE_F2));
        fade           = shade / 2;
        SPAD_SCREEN[0] = -0x3640;
        SPAD_SCREEN[1] = -0x2DC0;
        for (i = 16; i < 32; i++) {
            prim = GFX_CURSOR(LINE_F2);
            SetLineF2(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            setRGB0(prim, fade, fade, fade);
            g_ScratchPadVectors[0].vx = (u16)SPAD_SCREEN[0] + ((rsin(i * 64) * radius) >> 10);
            g_ScratchPadVectors[0].vy = (u16)SPAD_SCREEN[1] + ((rcos(i * 64) * radius) >> 10);
            RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x0, &depth, &flag);
            g_ScratchPadVectors[0].vx = (u16)SPAD_SCREEN[0] + ((rsin((i + 1) * 64) * radius) >> 10);
            D_1F800016                = (u16)SPAD_SCREEN[1] + ((rcos((i + 1) * 64) * radius) >> 10);
            RotTransPers(&g_ScratchPadVectors[0], (s32*)&prim->x1, &depth, &flag);
            GFX_AddPrim(GFX_LAYER_SCENE_BACK, sizeof(LINE_F2));
        }
    }
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_SCENE_BACK, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_ADD, 320, 256));
}

/* func_801F38E8 */
MATCH void Area_TidalCavesInnerTriggerRing(void) {
    ((Actor*)g_CurrentActor)->interaction_flags &= 0xFEu;

    if (g_CharSlot[g_Game.members[0].chr.character_id] == 0) {
        g_AreaSceneMode           = 1;
        SELF(Actor)->header.flags = 0;
    }
}

/* func_801F3940 */
MATCH void Area_PlaceByFlags(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 81)) {
        SELF(Actor)->pos.x.fixed = 0x128000;
        SELF(Actor)->pos.y.fixed = 0xB8000;
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 79)) {
            COORD_INT(SELF(Actor)->pos.z) = 2128;
            g_ScriptState->cursor += 2;
        } else {
            COORD_INT(SELF(Actor)->pos.z) = 1536;
            g_ScriptState->cursor += 4;
        }
        return;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 79)) {
        SELF(Actor)->pos.x.fixed      = 0x128000;
        SELF(Actor)->pos.y.fixed      = 0x238000;
        COORD_INT(SELF(Actor)->pos.z) = 2128;
        return;
    }
    SELF(Actor)->pos.x.fixed      = 0x118000;
    SELF(Actor)->pos.y.fixed      = 0x1F8000;
    COORD_INT(SELF(Actor)->pos.z) = 768;
    g_ScriptState->cursor += 4;
}

/* func_801F3A60 */
MATCH void Area_PlaceByFlagPair(void) {
    s16 odd;
    s32 row;

    odd = SYS_TestFlag(g_SaveData.scene_event_flags, 0x52) != 0;
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x53) == 0) {
        row = odd;
    } else {
        row = odd | 2;
    }

    SELF(Actor)->pos.x.fixed = TO_COORD(g_AreaTidalCavesInnerFlagCells[row].x) | COORD_HALF;
    SELF(Actor)->pos.y.fixed = TO_COORD(g_AreaTidalCavesInnerFlagCells[row].y) | COORD_HALF;
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x4F) != 0) {
        COORD_INT(SELF(Actor)->pos.z) = 2128;
        g_ScriptState->cursor += 8;
    } else {
        COORD_INT(SELF(Actor)->pos.z) = 640;
        g_ScriptState->cursor += row * 2;
    }
}

/* func_801F3B4C */
MATCH void Area_TidalCavesInnerSwitchEvent(void) {
    u8* step;

    switch (g_SaveData.scene_event.step) {
        case 0:
            Scene_SetupParty(0);
            step                        = &g_SaveData.scene_event.mode;
            *step                       = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            SYS_SetFlag(step + 0x63D, 0x51);
            break;
        case 2:
            Scene_SetupParty(1);
            step                        = &g_SaveData.scene_event.mode;
            *step                       = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            SYS_ClearFlag(step + 0x63D, 0x51);
            break;
        case 10:
            Scene_SetupParty(2);
            step                        = &g_SaveData.scene_event.mode;
            *step                       = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            SYS_SetFlag(step + 0x63D, 0x52);
            SYS_ClearFlag(step + 0x63D, 0x53);
            break;
        case 12:
            Scene_SetupParty(3);
            step                        = &g_SaveData.scene_event.mode;
            *step                       = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            SYS_ClearFlag(step + 0x63D, 0x52);
            SYS_SetFlag(step + 0x63D, 0x53);
            break;
        case 14:
            Scene_SetupParty(4);
            step                        = &g_SaveData.scene_event.mode;
            *step                       = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            SYS_SetFlag(step + 0x63D, 0x52);
            SYS_SetFlag(step + 0x63D, 0x53);
            break;
        case 16:
            Scene_SetupParty(5);
            step                        = &g_SaveData.scene_event.mode;
            *step                       = SCENE_EVENT_NONE;
            g_SaveData.scene_event.step = 0;
            SYS_ClearFlag(step + 0x63D, 0x52);
            SYS_ClearFlag(step + 0x63D, 0x53);
            break;
    }
}

/* The step into Tidal Caves: the scene-event flags select one of the six entrance steps, and a
 * position inside that step's window starts scene 0x24 at the step. */
/* func_801F3CD4 */
MATCH s32 Area_TidalCavesInnerStepHook(s32 entry_x, s32 entry_y) {
    if (g_GameArea.cell_type != 0) {
        return 0;
    }

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x4F) != 0) {
        if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x51) == 0) {
            if (entry_y == TO_COORD(36) + COORD_HALF && (FIX_INT(entry_x) - 17) < 3U) {
                Area_TidalCavesInnerStartEvent(0);
                return 1;
            }
        } else if (entry_y == TO_COORD(10) + COORD_HALF && (FIX_INT(entry_x) - 18) < 2U) {
            Area_TidalCavesInnerStartEvent(2);
            return 1;
        }
        return 0;
    }

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x52) != 0) {
        if (entry_y == TO_COORD(37) + COORD_HALF && (FIX_INT(entry_x) - 26) < 2U) {
            if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x53) != 0) {
                Area_TidalCavesInnerStartEvent(0x10);
            } else {
                Area_TidalCavesInnerStartEvent(0xC);
            }
            return 1;
        }
        return 0;
    }

    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x53) != 0) {
        if (entry_x == TO_COORD(38) + COORD_HALF && (FIX_INT(entry_y) - 36) < 2U) {
            Area_TidalCavesInnerStartEvent(0xE);
            return 1;
        }
        return 0;
    }

    if (entry_x == TO_COORD(24) + COORD_HALF && (FIX_INT(entry_y) - 21) < 2U) {
        Area_TidalCavesInnerStartEvent(0xA);
        return 1;
    }
    return 0;
}

/* func_801F3E54 */
MATCH static void Area_TidalCavesInnerStartEvent(s32 state) {
    Scene_StartEvent(0x24, state);
}
