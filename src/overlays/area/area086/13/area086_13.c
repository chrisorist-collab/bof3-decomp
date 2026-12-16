/* area086: one source file; the bytes show no boundary inside this image. */
#include "area086_13.h"

static void Area_FreighterUpdateGateCells(void);
static s8   Area_FindMemberAt(s32 x, s32 y);

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F2C48 */
MATCH void Area_FreighterGateInit(void) {
    COORD_FRAC(SELF(Actor)->pos.x) = g_AreaFreighterGateFlags[COORD_INT(SELF(Actor)->pos.x)];
    COORD_INT(SELF(Actor)->pos.z)  = g_AreaFreighterGateHeights[COORD_INT(SELF(Actor)->pos.y)];
    SELF(Actor)->header.step++;
    Area_FreighterUpdateGateCells();
    Area_FreighterDrawGate();
}

/* func_801F2CAC */
MATCH static void Area_FreighterGateWait(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, COORD_FRAC(SELF(Actor)->pos.x)) != 0) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step++;
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
    }
    Area_FreighterDrawGate();
}

/* func_801F2D28 */
MATCH void Area_FreighterGateMove(void) {
    COORD_INT(SELF(Actor)->pos.z) += g_AreaFreighterGateStepDeltas[COORD_INT(SELF(Actor)->pos.y)];
    SELF(Actor)->timer++;
    if (SELF(Actor)->timer >= 16) {
        COORD_INT(SELF(Actor)->pos.y) = (COORD_INT(SELF(Actor)->pos.y) + 1) & 3;
        SYS_ClearFlag(g_SaveData.scene_event_flags, COORD_FRAC(SELF(Actor)->pos.x));
        SELF(Actor)->header.step--;
    }
    Area_FreighterUpdateGateCells();
    Area_FreighterDrawGate();
}

/* Marks the gate span's cells with byte code 0x21 (0 while pos.z is -0x200), then rewrites each cell's height byte from the ground height and pos.z. */
/* func_801F2DE8 */
MATCH static void Area_FreighterUpdateGateCells(void) {
    AreaMapBundle* map;
    s32            x;
    s32            y;
    s16            height;
    s32            value;

    value = COORD_INT(SELF(Actor)->pos.z) != -0x200 ? 0x21 : 0;
    for (x = g_AreaFreighterGateSpans[COORD_INT(SELF(Actor)->pos.x)].x0;
         x < g_AreaFreighterGateSpans[COORD_INT(SELF(Actor)->pos.x)].x_end; x++) {
        for (y = g_AreaFreighterGateSpans[COORD_INT(SELF(Actor)->pos.x)].y0;
             y < g_AreaFreighterGateSpans[COORD_INT(SELF(Actor)->pos.x)].y_end; y++) {
            (g_AreaCellCodes + y * AREA_MAP_BUNDLE->width)[x] = value;
        }
    }
    for (x = g_AreaFreighterGateSpans[COORD_INT(SELF(Actor)->pos.x)].x0;
         x < g_AreaFreighterGateSpans[COORD_INT(SELF(Actor)->pos.x)].x_end; x++) {
        map = AREA_MAP_BUNDLE;
        for (y = g_AreaFreighterGateSpans[COORD_INT(SELF(Actor)->pos.x)].y0;
             y < g_AreaFreighterGateSpans[COORD_INT(SELF(Actor)->pos.x)].y_end; y++) {
            height = Area_HeightSample(TO_COORD(x), TO_COORD(y));
            value  = (-(COORD_INT(SELF(Actor)->pos.z) * 2) - height) / 32;
            /* FAKE: retail adds the bundle base after the offset; every u8* index or sum adds the base first. */
            AREA_MAP_BYTES[g_AreaMapBundle.height_offset * 4 + x + y * map->width] = value;
        }
    }
}

/* func_801F3070 */
MATCH void Area_FreighterDrawGate(void) {
    POLY_FT4* prim;
    Coord     x;
    Coord     y;
    s32       depth;
    s32       flag;
    s32       part;
    s32       corner;

    for (part = g_AreaFreighterPartRanges[COORD_INT(SELF(Actor)->pos.x)].start;
         part < g_AreaFreighterPartRanges[COORD_INT(SELF(Actor)->pos.x)].end; part++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        COORD_INT(x) = (((g_AreaFreighterQuadParts[part].cell.packed >> 24) - 0x80) << 7) + 0x40;
        COORD_INT(y) = ((((g_AreaFreighterQuadParts[part].cell.packed >> 16) & BYTE_MASK) - 0x80) << 7) + 0x40;
        for (corner = 0; corner < AREA086_QUAD_CORNER_COUNT; corner++) {
            g_ScratchPadVectors[corner].vx =
                COORD_INT(x) -
                (g_AreaFreighterQuadCornerOffsets[g_AreaFreighterQuadParts[part].cell.bytes[1]][corner][0] * 128);
            g_ScratchPadVectors[corner].vy =
                COORD_INT(y) -
                (g_AreaFreighterQuadCornerOffsets[g_AreaFreighterQuadParts[part].cell.bytes[1]][corner][1] * 128);
            g_ScratchPadVectors[corner].vz =
                COORD_INT(SELF(Actor)->pos.z) +
                (g_AreaFreighterQuadCornerOffsets[g_AreaFreighterQuadParts[part].cell.bytes[1]][corner][2] * 128);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad(g_AreaFreighterQuadParts[part].tile, prim, 1);
        x.fixed = (g_AreaFreighterQuadParts[part].cell.packed >> 8) & 0xFF0000;
        y.fixed = g_AreaFreighterQuadParts[part].cell.packed & 0xFF0000;
        Area_CellAddPrim(x.fixed, y.fixed,
                         (g_AreaFreighterCellDepths + (g_AreaFreighterQuadParts[part].cell.packed & BYTE_MASK))
                             ->depths[COORD_INT(SELF(Actor)->pos.z) != -0x200],
                         sizeof(POLY_FT4));
    }
}

/* func_801F3350 */
MATCH s32 Area_FreighterTryTriggerSwitch(s32 x, s32 y) {
    s32 i;
    s32 cell_x;
    s32 cell_y;
    u8* facing;

    i = 0;
    x &= BYTE_MASK;
    y &= BYTE_MASK;
    facing = &g_Game.members[0].facing;
    for (; i < AREA086_SWITCH_COUNT; i++) {
        if (x == g_AreaFreighterSwitchTriggers[i].x && y == g_AreaFreighterSwitchTriggers[i].y &&
            g_AreaFreighterSwitchTriggers[i].facing == *facing) {
            break;
        }
    }
    if (i == AREA086_SWITCH_COUNT) {
        return 0;
    }
    for (cell_x = g_AreaFreighterGateClearSpans[i].x0; cell_x < g_AreaFreighterGateClearSpans[i].x_end; cell_x++) {
        for (cell_y = g_AreaFreighterGateClearSpans[i].y0; cell_y < g_AreaFreighterGateClearSpans[i].y_end; cell_y++) {
            if ((s8)Area_FindMemberAt(cell_x, cell_y) >= 0) {
                return 0;
            }
        }
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1C) != 0) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, g_AreaFreighterSwitchTriggers[i].flag);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
    Scene_StartToggleLock(15);
    return 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FindMemberAt.inc.c"

/* func_801F3604 */
MATCH void Area_FreighterOnLoad(void) {
    if (g_ScenarioState.scenario_id < SCENARIO_DRAGNIER) {
        Area_CellSetCode(11, 9, 0x50);
        Area_CellSetCode(11, 10, 0x50);
    }
}

/* D_801F3658 */
PORT(const)
Callback g_AreaStepHandlers[AREA086_STEP_HANDLER_COUNT] = {Area_FreighterGateInit, Area_FreighterGateWait,
                                                           Area_FreighterGateMove};
