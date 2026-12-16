/* area086: one source file; the bytes show no boundary inside this image. */
#include "area086_13.h"

static void Area_FreighterUpdateGateCells(void);
static s8   Area_FindMemberAt(s32 x, s32 y);

/* func_801F2C04 */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F2C48 */
MATCH void Area_FreighterGateInit(void) {
    COORD_FRAC(SELF(Actor)->pos.x) = D_801F3664[COORD_INT(SELF(Actor)->pos.x)];
    COORD_INT(SELF(Actor)->pos.z)  = D_801F3668[COORD_INT(SELF(Actor)->pos.y)];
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
    COORD_INT(SELF(Actor)->pos.z) += D_801F3670[COORD_INT(SELF(Actor)->pos.y)];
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
    for (x = D_801F364C[COORD_INT(SELF(Actor)->pos.x)].x0; x < D_801F364C[COORD_INT(SELF(Actor)->pos.x)].x_end; x++) {
        for (y = D_801F364C[COORD_INT(SELF(Actor)->pos.x)].y0; y < D_801F364C[COORD_INT(SELF(Actor)->pos.x)].y_end;
             y++) {
            (g_AreaCellCodes + y * AREA_MAP_BUNDLE->width)[x] = value;
        }
    }
    for (x = D_801F364C[COORD_INT(SELF(Actor)->pos.x)].x0; x < D_801F364C[COORD_INT(SELF(Actor)->pos.x)].x_end; x++) {
        map = AREA_MAP_BUNDLE;
        for (y = D_801F364C[COORD_INT(SELF(Actor)->pos.x)].y0; y < D_801F364C[COORD_INT(SELF(Actor)->pos.x)].y_end;
             y++) {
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

    for (part = D_801F367C[COORD_INT(SELF(Actor)->pos.x)].start; part < D_801F367C[COORD_INT(SELF(Actor)->pos.x)].end;
         part++) {
        prim = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(prim);
        SetShadeTex(prim, 0);
        COORD_INT(x) = (((D_801F36C0[part].cell.packed >> 24) - 0x80) << 7) + 0x40;
        COORD_INT(y) = ((((D_801F36C0[part].cell.packed >> 16) & BYTE_MASK) - 0x80) << 7) + 0x40;
        for (corner = 0; corner < 4; corner++) {
            g_ScratchPadVectors[corner].vx =
                COORD_INT(x) - (D_801F3684[D_801F36C0[part].cell.bytes[1]][corner][0] * 128);
            g_ScratchPadVectors[corner].vy =
                COORD_INT(y) - (D_801F3684[D_801F36C0[part].cell.bytes[1]][corner][1] * 128);
            g_ScratchPadVectors[corner].vz =
                COORD_INT(SELF(Actor)->pos.z) + (D_801F3684[D_801F36C0[part].cell.bytes[1]][corner][2] * 128);
        }
        RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                      &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                      &depth, &flag);
        Area_ApplyTileToQuad(D_801F36C0[part].tile, prim, 1);
        x.fixed = (D_801F36C0[part].cell.packed >> 8) & 0xFF0000;
        y.fixed = D_801F36C0[part].cell.packed & 0xFF0000;
        Area_CellAddPrim(
            x.fixed, y.fixed,
            (D_801F3674 + (D_801F36C0[part].cell.packed & BYTE_MASK))->depths[COORD_INT(SELF(Actor)->pos.z) != -0x200],
            sizeof(POLY_FT4));
    }
}

/* func_801F3350 */
MATCH s32 Area_FreighterTryTriggerSwitch(s32 x, s32 y) {
    s32 i;
    s32 entry;
    s32 rect;
    s32 scan;
    s32 cell_x;
    s32 cell_y;
    u8* facing;

    i = 0;
    x &= BYTE_MASK;
    y &= BYTE_MASK;
    facing = &g_Game.members[0].facing;
    entry  = 0;
    for (; i < 3; i++, entry += 4) {
        if (x == D_801F3CEC[entry] && y == D_801F3CED[entry] && D_801F3CEE[entry] == *facing) {
            break;
        }
    }
    if (i == 3) {
        return 0;
    }
    rect   = i * 4;
    cell_x = D_801F3CF8[rect];
    if (cell_x < D_801F3CFA[rect]) {
        do {
            cell_y = D_801F3CF9[rect];
            if (cell_y < D_801F3CFB[rect]) {
                scan = rect;
                do {
                    if ((s8)Area_FindMemberAt(cell_x, cell_y) >= 0) {
                        return 0;
                    }
                    cell_y++;
                } while (cell_y < D_801F3CFB[scan]);
            }
            cell_x++;
            rect = i * 4;
        } while (cell_x < D_801F3CFA[rect]);
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1C) != 0) {
        return 0;
    }
    SYS_ToggleFlag(g_SaveData.scene_event_flags, D_801F3CEF[i * 4]);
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
Callback g_AreaStepHandlers[3] = {Area_FreighterGateInit, Area_FreighterGateWait, Area_FreighterGateMove};
