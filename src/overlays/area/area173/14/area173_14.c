/* area173: one source file; the bytes show no boundary inside this image. */
#include "area173_14.h"

#define AREA173_FIRST_CODES_ROWS  2
#define AREA173_FIRST_CODES_BYTES 3
#define AREA173_CODES_ROWS        2
#define AREA173_CODES_BYTES       3

static void Area_MyriaStationSetTileCodes(s32 index, s32 flag);

static void Area_MyriaStationCopyRect(s32 source_y, s32 dest_y);
static void Area_MyriaStationDoorDrawPart(s32 frame);
static void Area_MyriaStationPanelDraw(s32 half, s32 value);

/* func_801F2C48 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaStationTileStepHandlers, SELF(Actor)->header.step);
}

/* func_801F2C8C */
MATCH void Area_MyriaStationTilesStart(void) {
    SELF(Actor)->timer = 0;
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 128)) {
        SELF(Actor)->header.step = 5;
    } else {
        SELF(Actor)->header.step++;
    }
}

/* func_801F2CF0 */
MATCH void Area_MyriaStationTilesWait(void) {
    if (g_AreaSceneMode == 2) {
        SELF(Actor)->header.step++;
    }
}

/* func_801F2D28 */
MATCH void Area_MyriaStationTilesStep(void) {
    u8 mode;

    mode = SELF(Actor)->timer;
    Area_MyriaStationSetTileCodes(mode >> 3, (mode >> 2) & 0x1);
    SELF(Actor)->timer += 1;
    if (SELF(Actor)->timer >= 208U) {
        SELF(Actor)->header.step += 1;
    }
}

/* func_801F2DAC */
MATCH void Area_MyriaStationTilesSet(void) {
    u32* entry;
    s32  id;
    s32  i;
    u32  value;

    SYS_SetFlag(g_SaveData.scene_event_flags, 0x80);
    SELF(Actor)->timer = 0;
    Area_MyriaStationCopyRect(0xC0, 0);
    for (i = 0; i < 2; i++) {
        entry  = &AREA_MAP_TILES[AREA_MAP_GRID_ROW(0x61)[i + 0x11]];
        value  = *entry;
        *entry = (value & ~0xFFu) | (i + 0xE6);
        id     = Area_CellGetId(i + 0x11, 0x61);
        if (id != 0) {
            Area_ApplyTileToQuad(*entry, &g_AreaCellPrims[id][0], 2);
        }
    }
    SELF(Actor)->header.step++;
}

/* func_801F2EF0 */
MATCH void Area_MyriaStationTilesCycleOff(void){AREA_CYCLE_FRAME(0, 0xC0)}

/* func_801F2FA8 */
MATCH void Area_MyriaStationTilesCycleOn(void){AREA_CYCLE_FRAME(4, 0)}

/* func_801F3060 */
MATCH static void Area_MyriaStationSetTileCodes(s32 index, s32 flag) {
    u8   first_codes[AREA173_FIRST_CODES_ROWS][AREA173_FIRST_CODES_BYTES];
    u8   codes[AREA173_CODES_ROWS][AREA173_CODES_BYTES];
    u32* entry;
    s32  id;
    s32  i;

    memcpy(first_codes, g_AreaMyriaStationTileCodeTables, sizeof(first_codes));
    memcpy(codes, g_AreaMyriaStationTileCodeTables + 8, sizeof(codes));
    entry = &AREA_MAP_TILES[AREA_MAP_GRID_ROW(index + 0x47)[13]];
    entry[1] &= ~0xFFu;
    entry[1] |= first_codes[flag][index % 3];
    id = Area_CellGetId(13, index + 0x47);
    if (id != 0) {
        id = g_AreaCellPrims[id][1].pad1 & AREA_CELL_PRIM_MASK;
        Area_ApplyTileToQuad(entry[1], &g_AreaCellPrims[id][0], 2);
    }

    for (i = 0; i < 8; i++) {
        entry = &AREA_MAP_TILES[AREA_MAP_GRID_ROW(index + 0x47)[i + 14]];
        entry[0] &= ~0xFFu;
        entry[0] |= codes[flag][index % 3] | (i + 3);
        id = Area_CellGetId(i + 14, index + 0x47);
        if (id != 0) {
            Area_ApplyTileToQuad(entry[0], &g_AreaCellPrims[id][0], 2);
        }
    }
}

/* func_801F3324 */
MATCH static void Area_MyriaStationCopyRect(s32 source_y, s32 dest_y) {
    RECT rect;
    setRECT(&rect, 576, source_y + 256, 88, 48);
    SetDrawMove(GFX_CURSOR(DR_MOVE), &rect, 576, dest_y + 256);
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(DR_MOVE));
}

/* func_801F3380 */
MATCH static void Area_MyriaStationDoorUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaStationDoorStepHandlers, SELF(Actor)->header.step);
}

/* func_801F33C4 */
MATCH void Area_MyriaStationDoorStart(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 129)) {
        SELF(Actor)->header.step = 6;
    } else {
        g_AreaSceneMode = 3;
        SELF(Actor)->header.step++;
    }
}

/* func_801F3424 */
MATCH void Area_MyriaStationDoorWait(void) {
    Actor* work;

    if (g_AreaSceneMode == 2) {
        g_ScratchPad.screen[2] = 0;
        g_ScratchPad.screen[3] = 0;
        Area_MyriaStationDoorDrawPart(0);
        Area_MyriaStationDoorDrawPart(1);
        Area_MyriaStationDoorDrawPart(2);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x05));
        work = SELF(Actor);
        work->header.step++;
    }
}

/* func_801F3498 */
MATCH void Area_MyriaStationDoorSlideOut(void) {
    AREA_SWEEP_STEP(9);
}

/* func_801F3570 */
MATCH void Area_MyriaStationDoorHold(void) {
    s16* slot;

    slot                = &g_ScratchPadScreen2;
    *slot               = -0x40;
    g_ScratchPadScreen3 = 0;
    Area_MyriaStationDoorDrawPart(0);
    *slot = 64;
    Area_MyriaStationDoorDrawPart(1);
    *slot = 0;
    Area_MyriaStationDoorDrawPart(2);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 31) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        SELF(Actor)->timer = 8;
        SELF(Actor)->header.step++;
    }
}

/* func_801F363C */
MATCH void Area_MyriaStationDoorSlideWide(void) {
    AREA_SWEEP_STEP(49);
}

/* func_801F3714 */
MATCH void Area_MyriaStationDoorLift(void) {
    s16* slot;

    slot                = &g_ScratchPadScreen2;
    *slot               = -0x180;
    g_ScratchPadScreen3 = 0;
    Area_MyriaStationDoorDrawPart(0);
    *slot = 384;
    Area_MyriaStationDoorDrawPart(1);
    *slot               = 0;
    g_ScratchPadScreen3 = SELF(Actor)->timer << 3;
    Area_MyriaStationDoorDrawPart(2);
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 49) {
        SYS_SetFlag(g_SaveData.scene_event_flags, 129);
        Area_CellSetPalette(48, 113);
        Actor_Clear();
    }
}

/* func_801F37EC */
MATCH void Area_MyriaStationDoorReopen(void) {
    s16* slot;

    if (g_AreaSceneMode == 2) {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 129);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        slot                = &g_ScratchPadScreen2;
        *slot               = -0x180;
        g_ScratchPadScreen3 = 0;
        Area_MyriaStationDoorDrawPart(0);
        *slot = 384;
        Area_MyriaStationDoorDrawPart(1);
        *slot               = 0;
        g_ScratchPadScreen3 = 0x180;
        Area_MyriaStationDoorDrawPart(2);
        SELF(Actor)->timer = 96;
        SELF(Actor)->header.step++;
    }
}

/* func_801F38AC */
MATCH void Area_MyriaStationDoorClose(void) {
    s16* slot;
    u8   x;
    u8   mode;

    slot                = &g_ScratchPadScreen2;
    x                   = SELF(Actor)->timer;
    g_ScratchPadScreen3 = 0;
    *slot               = -(x * 4);
    Area_MyriaStationDoorDrawPart(0);
    *slot = SELF(Actor)->timer * 4;
    Area_MyriaStationDoorDrawPart(1);
    *slot               = 0;
    g_ScratchPadScreen3 = 0x180;
    Area_MyriaStationDoorDrawPart(2);
    mode = SELF(Actor)->timer;
    if (mode != 0) {
        SELF(Actor)->timer = mode - 1;
    }
}

/* Draws one sweep frame: each cell row builds an FT4 quad from the four vertex cells around its
 * cell pair, projects the quad and stages the cell origin for the sprite pass. */
/* func_801F3954 */
MATCH static void Area_MyriaStationDoorDrawPart(s32 frame) {
    POLY_FT4* prim;
    u16*      slot;
    s32       part;
    s32       i;
    s32       depth;
    s32       flag;

    part = g_AreaMyriaStationDoorPartRanges[frame].start;
    if (part >= g_AreaMyriaStationDoorPartRanges[frame].end) {
        return;
    }
    slot = SPAD_SCREEN_U16;
    while (part < g_AreaMyriaStationDoorPartRanges[frame].end) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        slot[0] = (g_AreaMyriaStationDoorParts[part].x << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
        slot[1] = (g_AreaMyriaStationDoorParts[part].y << 7) - (AREA_CELL_ORIGIN + AREA_CELL_HALF);
        for (i = 0; i < 4; i++) {
            g_ScratchPadVectors[i].vx = (slot[0] + g_AreaMyriaStationDoorParts[part].cells[i][0] * 64) + slot[2];
            g_ScratchPadVectors[i].vy = slot[1] + g_AreaMyriaStationDoorParts[part].cells[i][1] * 64;
            g_ScratchPadVectors[i].vz = slot[3] + 0x180 - g_AreaMyriaStationDoorParts[part].cells[i][2] * 64;
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad(g_AreaMyriaStationDoorParts[part].cell, prim, 1);
        Area_CellAddPrim(TO_COORD(g_AreaMyriaStationDoorParts[part].x) + (g_ScratchPadScreen2 << 9),
                         TO_COORD(g_AreaMyriaStationDoorParts[part].y), 0, sizeof(POLY_FT4));
        part++;
    }
}

/* func_801F3B94 */
MATCH static void Area_MyriaStationPanelUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaStationPanelStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3BD8 */
MATCH void Area_MyriaStationPanelPlace(void) {
    s32 index;

    index                         = COORD_INT(SELF(Actor)->pos.x);
    SELF(Actor)->param.value      = index;
    COORD_INT(SELF(Actor)->pos.x) = g_AreaMyriaStationPanelCells[index].x;
    COORD_INT(SELF(Actor)->pos.y) = g_AreaMyriaStationPanelCells[index].y;
    SELF(Actor)->direction        = g_AreaMyriaStationPanelFlags[index];
    SYS_SetFlag(g_SaveData.scene_event_flags, SELF(Actor)->direction);
    SELF(Actor)->screen_y = 0;
    SELF(Actor)->header.step++;
    Area_MyriaStationPanelDraw(0, 1);
    Area_MyriaStationPanelDraw(1, 1);
}

/* func_801F3C9C */
MATCH void Area_MyriaStationPanelWaitNear(void) {
    s32 trigger;

    trigger = 0;
    if (g_AreaSceneMode == 1) {
        trigger         = 1;
        g_AreaSceneMode = 0;
    }
    if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD(COORD_INT(SELF(Actor)->pos.y) + 1) | COORD_HALF)) <= COORD_HALF &&
        abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.x) + 1)) <= TO_COORD(2)) {
        trigger = 1;
    }
    if (trigger == 0) {
        return;
    }
    SYS_ClearFlag(g_SaveData.scene_event_flags, SELF(Actor)->direction);
    if (g_GameRequest == GAME_REQUEST_IDLE) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
    }
    SELF(Actor)->header.step++;
    Area_MyriaStationPanelDraw(0, 1);
    Area_MyriaStationPanelDraw(1, 1);
}

/* func_801F3DC0 */
MATCH void Area_MyriaStationPanelOpen(void) {
    Actor* work;
    u16    screen_y;

    work           = SELF(Actor);
    screen_y       = work->screen_y + 0x10;
    work->screen_y = screen_y;
    if ((s16)screen_y >= 0xC0) {
        SELF(Actor)->header.step += 1;
    }
    Area_MyriaStationPanelDraw(0, SELF(Actor)->screen_y >= 0x80 ? -2 : -1);
    Area_MyriaStationPanelDraw(1, 1);
}

/* func_801F3E4C */
MATCH void Area_MyriaStationPanelWaitAway(void) {
    Actor* work;

    if (g_AreaSceneMode == 1) {
        g_AreaSceneMode = 0;
        SELF(Actor)->header.step++;
    }
    work = SELF(Actor);
    if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(work->pos.y))) > TO_COORD(4) ||
        abs(g_Game.members[0].pos.x.fixed - TO_COORD((s32)COORD_INT(work->pos.x) + 1)) > TO_COORD(3)) {
        work->header.step++;
    }
}

/* func_801F3F08 */
MATCH void Area_MyriaStationPanelClose(void) {
    Actor* work;
    s32    delta;

    work = SELF(Actor);
    work->screen_y -= 0x10;
    if (work->screen_y <= 0) {
        SYS_SetFlag(g_SaveData.scene_event_flags, work->direction);
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        work              = SELF(Actor);
        work->header.step = 1;
    }
    if (SELF(Actor)->screen_y >= 0x80) {
        delta = -2;
    } else {
        delta = -1;
    }
    Area_MyriaStationPanelDraw(0, delta);
    Area_MyriaStationPanelDraw(1, 1);
}

/* Draws the three runs of one half of the panel, shifted by the open amount (screen_y) times the
 * half's g_AreaMyriaStationPanelShifts entry: a draw-mode packet and a projected quad per run. */
/* func_801F3FBC */
MATCH static void Area_MyriaStationPanelDraw(s32 half, s32 value) {
    POLY_FT4* prim;
    s32       tpage;
    s32       i;
    s32       j;
    s8        factor;
    s32       p;
    s32       flag;

    factor = g_AreaMyriaStationPanelShifts[half];
    g_ScratchPad.screen[0] =
        (((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) - 0x40) + half * 0xC0 - SELF(Actor)->screen_y * factor;
    g_ScratchPad.screen[1] = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) - 0x40;

    i = 0;
    do {
        tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
        SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, tpage, NULL);
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (s8)value, sizeof(DR_MODE));
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        for (j = 0; j < 4; j++) {
            g_ScratchPadVectors[j].vx = g_ScratchPad.screen[0] + g_AreaMyriaStationPanelOffsets[i][j].x;
            g_ScratchPadVectors[j].vy = g_ScratchPad.screen[1] + g_AreaMyriaStationPanelOffsets[i][j].y;
            g_ScratchPadVectors[j].vz = g_AreaMyriaStationPanelOffsets[i][j].z;
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &p,
                      &flag);
        Area_ApplyTileToQuad(g_AreaMyriaStationPanelTiles[SELF(Actor)->param.value][half][i], prim, 1);
        i++;
        Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, (s8)value, sizeof(POLY_FT4));
    } while (i < 3);
}

/* func_801F4254 */
MATCH static void Area_MyriaStationGateUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaMyriaStationGateStepHandlers, SELF(Actor)->header.step);
}

/* func_801F4298 */
MATCH void Area_MyriaStationGateStart(void) {
    Actor* work;

    COORD_INT(SELF(Actor)->pos.z) = -128;
    SELF(Actor)->screen_y         = 0;
    SELF(Actor)->header.step++;
    work = SELF(Actor);
    if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD(COORD_INT(work->pos.y) + 1) | COORD_HALF)) > COORD_HALF) {
        goto call;
    }
    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x))) > TO_COORD(1) &&
        abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x) + 1)) > TO_COORD(1)) {
        goto call;
    }
    work->screen_y    = 192;
    work->header.step = 3;
call:
    Area_Update();
}

/* func_801F4374 */
MATCH void Area_MyriaStationGateWaitNear(void) {
    if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y) + 1) | COORD_HALF)) <=
        COORD_HALF) {
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x))) <= TO_COORD(1) ||
            abs(g_Game.members[0].pos.x.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x) + 1)) <= TO_COORD(1)) {
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
            }
            SELF(Actor)->header.step++;
        }
    }
    Area_Update();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideScreenX.inc.c"

/* func_801F44B4 */
MATCH void Area_MyriaStationGateWaitAway(void) {
    Actor* work;

    work = SELF(Actor);
    if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD((s32)COORD_INT(work->pos.y) + 1) | COORD_HALF)) > TO_COORD(2)) {
        goto advance;
    }
    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD((s32)COORD_INT(work->pos.x))) <= TO_COORD(2)) {
        goto call;
    }
    if (abs(g_Game.members[0].pos.x.fixed - TO_COORD((s32)COORD_INT(work->pos.x) + 1)) <= TO_COORD(2)) {
        goto call;
    }
advance:
    work->header.step++;
call:
    Area_Update();
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_SlideScreenDown16.inc.c"

/* func_801F45E0 */
MATCH void Area_Update(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       i;
    s32       y;
    s32       x;
    s32       y1;
    s32       x1;
    s8        bias;

    g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy =
        ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) | 0x40;
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));

    for (i = 0; i < 2; i++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        bias                      = g_AreaMyriaStationGateShifts[i];
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x7F) << 7) + (s16)(SELF(Actor)->screen_y * bias + 0x40);
        bias                      = g_AreaMyriaStationGateShifts[i];
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) + (s16)(SELF(Actor)->screen_y * bias - 0x40);
        x                         = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
        y                         = (g_ScratchPadVectors[0].vy + 0x4000) << 9;
        g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2;
        g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 + 0x180;
        x1                        = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
        y1                        = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
        g_ScratchPadVectors[1].vz = -Area_HeightSample(x1, y1) / 2;
        g_ScratchPadVectors[3].vz = -Area_HeightSample(x1, y1) / 2 + 0x180;
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad((0x179 << 16) | (0x11D - i), prim, 1);
        GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
    }
}

/* func_801F48B0 */
MATCH void Area_SetSceneMode1(void) {
    g_AreaSceneMode = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageShowPartySlot0.inc.c"

/* func_801F4988 */
MATCH void Area_MyriaStationShowPartyMessage(void) {
    u8 i;
    u8 j;

    WORLD_SHOW_PARTY_MESSAGE(1, i, j);
}

/* func_801F4A4C */
MATCH void Area_MyriaStationPlaceSampleActor(void) {
    Actor*       work;
    PartyMember* current;

    work              = SELF(Actor);
    current           = g_Game.current;
    work->pos.x.fixed = TO_COORD(22) + COORD_HALF;
    work->pos.z.fixed = TO_COORD(1280);
    if (current->chr.character_id == CHAR_ID_GARR) {
        work->pos.y.fixed = TO_COORD(122) + COORD_HALF;
    } else {
        work->pos.y.fixed = TO_COORD(122);
    }
    SELF(Actor)->direction = FACING_UP;
}

/* func_801F4A9C */
MATCH void Area_SkipIfGarr(void) {
    if (g_Game.current->chr.character_id == CHAR_ID_GARR) {
        g_ScriptState->cursor += 1;
    }
}

/* func_801F4ADC */
MATCH void Area_MyriaStationSpawnEffect9DSlot0(void) {
    s32 actor_index;

    actor_index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_index != GAME_NONE) {
        g_SpawnedActors[actor_index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[actor_index].type         = 0x9D;
        g_SpawnedActors[actor_index].screen_x     = 0xC;
        g_SpawnedActors[actor_index].area_slot    = 0;
        g_SpawnedActors[actor_index].screen_y     = 0xA5;
        g_SpawnedActors[actor_index].link         = g_CurrentActor - g_Actors;
    }
}

/* func_801F4BB0 */
MATCH void Area_MyriaStationSpawnEffect9DSlot1(void) {
    s32 actor_index;

    actor_index = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_index != GAME_NONE) {
        g_SpawnedActors[actor_index].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[actor_index].type         = 0x9D;
        g_SpawnedActors[actor_index].screen_x     = 0xC;
        g_SpawnedActors[actor_index].area_slot    = 1;
        g_SpawnedActors[actor_index].screen_y     = 0xA5;
        g_SpawnedActors[actor_index].link         = g_CurrentActor - g_Actors;
    }
}

/* func_801F4C84 */
MATCH void Area_AfterSamplesEvent(void) {
    switch (g_SaveData.scene_event.step) {
        case 0:
            Scene_SetupParty(0);
            g_SaveData.scene_event.step = 1;
            break;
        case 1:
            if (g_ScriptVars[3] == 0x18) {
                if (g_GameArea.cell_type == 2) {
                    Game_RequestAreaChange(AREA_ID_LOOP_ELEVATOR, TO_COORD(4) + COORD_HALF, TO_COORD(10),
                                           AREA_ENTRY_MAP_LOADING);
                } else {
                    Game_RequestAreaChange(AREA_ID_LOOP_ELEVATOR, TO_COORD(4) + COORD_HALF, TO_COORD(100),
                                           AREA_ENTRY_MAP_LOADING);
                }
                SYS_SetFlag(g_SaveData.scene_event_flags, 0x58);
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
        case 10:
            if (g_ScriptVars[3] == 0x20) {
                g_AreaSceneMode              = 1;
                g_SaveData.scene_event_timer = 30;
                g_SaveData.scene_event.step  = 0xB;
            }
            break;
        case 11:
            if (--LOHU(g_SaveData.scene_event_timer) == 0) {
                g_ScriptVars[3]             = 0x24;
                g_SaveData.scene_event.step = 0xC;
            }
            break;
        case 12:
            if (g_ScriptVars[3] == 0) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 0x58);
                g_SaveData.scene_event.mode = 0;
                g_SaveData.scene_event.step = 0;
            }
            break;
    }
}

/* func_801F4DF8 */
MATCH s32 Area_MyriaStationArriveHook(s32 entry_x, s32 entry_y) {
    if ((g_GameArea.cell_type == 1 && entry_y == TO_COORD(70) && FIX_INT(entry_x) >= 17 && FIX_INT(entry_x) <= 19) ||
        (g_GameArea.cell_type == 2 && entry_y == TO_COORD(96) && FIX_INT(entry_x) >= 48 && FIX_INT(entry_x) <= 50)) {
        Scene_StartEvent(0x26, 0);
        return 1;
    }
    return 0;
}

/* func_801F4E90 */
MATCH void Area_MyriaStationInit(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 88) != 0) {
        g_SaveData.scene_event.mode = 0x26;
        g_SaveData.scene_event.step = 0xA;
    }
}
