/* area112: one source file; the bytes show no boundary inside this image. */
#include "area112_13.h"
#include "platform/seams.h"

#define AREA112_RELAY_PORTAL_SCRIPTS_COUNT           2
#define AREA112_RELAY_PORTAL_SCRIPTS_14_STREAM_BYTES 388
#define AREA112_SCRIPTS_COUNT                        1
#define AREA112_RELAY_PORTAL_GATE_BOUNDS_BYTES       16

static void Area_RelayDrawGate(void);

static bool Area_IsMemberNearBoxes(void);

static void Area_RelayUpdateGateCells(void);
static void Area_DrawLightPillar(s32* pos);

/* func_801F2C18 */
#include "overlays/area/shared/Area_RunStep.inc.c"

/* func_801F2C5C */
MATCH void Area_RelayGateInit(void) {
    u8 flag_id;

    flag_id                        = g_AreaRelayPortalGateFlags[COORD_INT(SELF(Actor)->pos.x)];
    COORD_FRAC(SELF(Actor)->pos.x) = flag_id;
    if (SYS_TestFlag(g_SaveData.scene_event_flags, flag_id) != 0) {
        Actor* task = SELF(Actor);

        COORD_INT(task->pos.z) = g_AreaRelayPortalGateHeights[COORD_INT(task->pos.x)] - 0x80;
        task->header.step      = 2;
    } else {
        Actor* task = SELF(Actor);

        COORD_INT(task->pos.z) = g_AreaRelayPortalGateHeights[COORD_INT(task->pos.x)];
        task->header.step      = 4;
    }
    Area_RelayUpdateGateCells();
    Area_RelayDrawGate();
}

/* func_801F2D18 */
MATCH void Area_RelayGateWaitOpen(void) {
    if (SYS_TestFlag(g_SaveData.scene_event_flags, COORD_FRAC(SELF(Actor)->pos.x))) {
        SELF(Actor)->timer            = 0;
        SELF(Actor)->header.step      = 1;
        COORD_INT(SELF(Actor)->pos.y) = -8;
        Area_RelayUpdateGateCells();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
    }
    Area_RelayDrawGate();
}

/* func_801F2DA0 */
MATCH void Area_RelayGateMove(void) {
    Actor* work  = SELF(Actor);
    u8     timer = work->timer + 1;
    u16    y     = COORD_INT(work->pos.y);

    work->timer = timer;
    COORD_INT(work->pos.z) += y;
    if (SELF(Actor)->timer >= 16) {
        SELF(Actor)->header.step++;
        Area_RelayUpdateGateCells();
    }
    Area_RelayDrawGate();
}

/* func_801F2E14 */
MATCH static void Area_RelayGateWaitClose(void) {
    if (!SYS_TestFlag(g_SaveData.scene_event_flags, COORD_FRAC(SELF(Actor)->pos.x))) {
        SELF(Actor)->timer = 0;
        SELF(Actor)->header.step++;
        COORD_INT(SELF(Actor)->pos.y) = 8;
        Area_RelayUpdateGateCells();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x02));
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
    }
    Area_RelayDrawGate();
}

/* Marks the gate span's cells with byte code 0x11 (0 while the task step is 2), writes the
 * span's cell words from the gate's shade row when the cell column is not zero, then rewrites
 * each cell's height byte from the ground height and the gate's z. */
/* func_801F2EA8 */
MATCH static void Area_RelayUpdateGateCells(void) {
    s32 n;
    s32 flag;
    s32 x;
    s32 y;
    s32 value;
    s32 shade;
    s16 height;

    n    = 0;
    flag = SYS_TestFlag(g_SaveData.scene_event_flags, COORD_FRAC(SELF(Actor)->pos.x));
    if (COORD_INT(SELF(Actor)->pos.x) == 0) {
        for (x = g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].x0;
             x < g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].x_end; x++) {
            for (y = g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].y0;
                 y < g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].y_end; y++) {
                *(g_AreaCellCodes + y * AREA_MAP_BUNDLE->width + x) = SELF(Actor)->header.step != 2 ? 0x11 : 0;
            }
        }
    } else {
        for (x = g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].x0;
             x < g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].x_end; x++) {
            for (y = g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].y0;
                 y < g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].y_end; y++) {
                shade = g_AreaRelayPortalGateShades[flag][n++];
                value = (shade << 24) | (shade << 16) | (shade << 8) | shade;
                /* FAKE: integer cell address; cells[y * width + x] folds both terms into one shift. */
                ((AreaCellCorners*)((u8*)AREA_MAP_CELLS + (y * AREA_MAP_BUNDLE->width << 2) + (x << 2)))->word = value;
            }
        }
    }
    for (x = g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].x0;
         x < g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].x_end; x++) {
        for (y = g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].y0;
             y < g_AreaRelayPortalGateSpans[COORD_INT(SELF(Actor)->pos.x)].y_end; y++) {
            height = Area_HeightSample(TO_COORD(x), TO_COORD(y));
            value  = (-(COORD_INT(SELF(Actor)->pos.z) * 2) - height) / 32;
            AREA_MAP_BYTES[g_AreaMapHeightOffset * 4 + x + y * AREA_MAP_BUNDLE->width] = value;
        }
    }
}

/* func_801F3274 */
MATCH static void Area_RelayDrawGate(void) {
    POLY_FT4*     prim;
    Coord         x;
    Coord         y;
    s32           depth;
    s32           flag;
    s32           part;
    s32           corner;
    AreaQuadPart* quad;

    part = g_AreaRelayPortalGatePartRanges[COORD_INT(SELF(Actor)->pos.x)].start;
    if (part < g_AreaRelayPortalGatePartRanges[COORD_INT(SELF(Actor)->pos.x)].end) {
        quad = &g_AreaRelayPortalGateQuads[part];
        do {
            prim = (POLY_FT4*)g_GfxPrimCursor;
            SetPolyFT4(prim);
            SetShadeTex(prim, 0);
            COORD_INT(x) = (((quad->cell.packed >> 24) - 0x80) << 7) + 0x40;
            COORD_INT(y) = ((((quad->cell.packed >> 16) & 0xFF) - 0x80) << 7) + 0x40;
            for (corner = 0; corner < 4; corner++) {
                g_ScratchPadVectors[corner].vx =
                    COORD_INT(x) -
                    (g_AreaRelayPortalGateQuadCorners[(&g_AreaRelayPortalGateQuads[part])->cell.bytes[1]][corner][0] *
                     128);
                g_ScratchPadVectors[corner].vy =
                    COORD_INT(y) -
                    (g_AreaRelayPortalGateQuadCorners[(&g_AreaRelayPortalGateQuads[part])->cell.bytes[1]][corner][1] *
                     128);
                g_ScratchPadVectors[corner].vz =
                    COORD_INT(SELF(Actor)->pos.z) +
                    (g_AreaRelayPortalGateQuadCorners[(&g_AreaRelayPortalGateQuads[part])->cell.bytes[1]][corner][2] *
                     128);
            }
            RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2],
                          &g_ScratchPadVectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3,
                          &depth, &flag);
            Area_ApplyTileToQuad(g_AreaRelayPortalGateQuads[part].tile, prim, 1);
            x.fixed = (quad->cell.packed >> 8) & 0xFF0000;
            y.fixed = quad->cell.packed & 0xFF0000;
            if (g_AreaRelayPortalGateDepths[quad->cell.packed & 0xFF].depths[SELF(Actor)->header.step == 2] < 0) {
                GFX_AddPrim(GFX_LAYER_EFFECT, sizeof(POLY_FT4));
            } else {
                Area_CellAddPrim(
                    x.fixed, y.fixed,
                    g_AreaRelayPortalGateDepths[quad->cell.packed & 0xFF].depths[SELF(Actor)->header.step == 2],
                    sizeof(POLY_FT4));
            }
            part++;
            quad = &g_AreaRelayPortalGateQuads[part];
        } while (part < g_AreaRelayPortalGatePartRanges[COORD_INT(SELF(Actor)->pos.x)].end);
    }
}

/* func_801F3558 */
MATCH static void Area_RelayChangeArea(void) {
    s32 base;
    u8  state;

    base  = (SYS_TestFlag(g_SaveData.scene_event_flags, 52) != 0) << 1;
    state = SYS_TestFlag(g_SaveData.scene_event_flags, 53) ? (base | 0x1) : base;
    switch (state) {
        case 0:
        default:
            Game_RequestAreaChange(AREA_ID_COLONY_OUTSIDE, 0xA8000, 0x630000,
                                   AREA_ENTRY_MAP_LOADING | FACING_DOWN_RIGHT);
            break;
        case 1:
            Game_RequestAreaChange(AREA_ID_DRAGNIER_SURFACE, 0x388000, 0x650000, AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
        case 2:
            Game_RequestAreaChange(AREA_ID_CONTAINER_YARD, 0x458000, 0x2B0000, AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
        case 3:
            Game_RequestAreaChange(AREA_ID_WYNDIA_BASEMENT_TELEPORTER, 0x468000, 0x340000,
                                   AREA_ENTRY_MAP_LOADING | FACING_UP);
            break;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_ActorRunAreaStep.inc.c"

/* func_801F366C */
#include "overlays/area/shared/UI_MessageShowPartySlot0.inc.c"

/* func_801F3730 */
MATCH static void Area_RelayChoiceDestination(void) {
    g_UIMessageState.request = g_UIMessageChoice + 3;
    SYS_SetFlag(g_SaveData.scene_event_flags, 0x33);
    switch (g_UIMessageChoice) {
        case 0:
        default:
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x34);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x35);
            break;
        case 1:
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x34);
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x35);
            break;
        case 2:
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x34);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x35);
            break;
        case 3:
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x34);
            SYS_SetFlag(g_SaveData.scene_event_flags, 0x35);
            break;
        case 4:
            g_UIMessageState.request = MESSAGE_NONE;
            break;
    }
    if (SYS_TestFlag(g_Scenario13Flags, 0x10) == 0) {
        g_UIMessageState.request = MSG_AREA112_WARP_LOCK_FAILED;
        /* FAKE: retail reaches g_SceneEventFlags as g_Scenario13Flags + 0x38. */
        SYS_ClearFlag(PORT_EXPR(g_Scenario13Flags + 0x38, g_SaveData.scene_event_flags), 0x33);
    }
}

/* func_801F3870 */
MATCH static void UI_MessageAnswerSelect(void) {
    WORLD_SELECT_ANSWER_MESSAGE(0x14, 0x13);
}

/* func_801F3898 */
MATCH static void Area_RelayChoiceClearFlags(void) {
    MESSAGE_REQUEST_CLEAR();
    if (g_UIMessageChoice == 0) {
        SYS_ClearFlag(g_SaveData.scene_event_flags, 60U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 61U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 62U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 63U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 56U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 57U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 58U);
        SYS_ClearFlag(g_SaveData.scene_event_flags, 59U);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
    }
}

/* func_801F3944 */
MATCH s32 Area_RelayStepTrigger(s32 entry_x, s32 entry_y) {
    if ((g_GameArea.cell_type == 3) && (SYS_TestFlag(g_SaveData.scene_event_flags, 51) != 0) &&
        (SYS_TestFlag(g_SaveData.scene_event_flags - 0x38, 16) != 0) && (((entry_x >> 0x10) - 11) < 3U)) {
        if ((((entry_y >> 0x10) - 87) < 3U) &&
            ((g_Game.members[0].facing == FACING_UP_LEFT) || ((g_Game.members[0].facing - 6) < 2U))) {
            *g_ScriptVars = 0;
            Scene_SetupParty(0U);
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Runs the answer cell the party stands on: the first cell whose leader is not
 * facing right sets its scene flag and the direction flags its mask names. */
/* func_801F3A14 */
MATCH u8 Area_RelayCellHook(u8 x, u8 y) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        if (x == g_AreaRelayPortalAnswerCells[i].x && y == g_AreaRelayPortalAnswerCells[i].y &&
            g_Game.members[0].facing != FACING_RIGHT) {
            break;
        }
    }
    if (i == 4) {
        return 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x1C) != 0) {
        return 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, g_AreaRelayPortalAnswerCells[i].flag_id) != 0) {
        return 0;
    }
    if ((Area_IsMemberNearBoxes() & BYTE_MASK) != 0) {
        Scene_StartEvent(SCENE_EVENT_INN, 10);
        g_SaveData.scene_event.selection = 0x15;
        return 0;
    }
    for (j = 0; j < 8; j++) {
        if ((g_AreaRelayPortalAnswerCells[i].flag_mask >> j) & 1) {
            if (j < 4) {
                SYS_ClearFlag(g_SaveData.scene_event_flags, g_AreaRelayPortalDirectionFlags[j & 0x3]);
            } else {
                SYS_SetFlag(g_SaveData.scene_event_flags, g_AreaRelayPortalDirectionFlags[j & 0x3]);
            }
        }
    }
    SYS_SetFlag(g_SaveData.scene_event_flags, g_AreaRelayPortalAnswerCells[i].flag_id);
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
    Scene_StartToggleLock(15);
    return 1;
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FindMemberAt.inc.c"

/* Returns whether a party member's offset position lies inside one of the four zones. */
/* func_801F3CF0 */
MATCH static bool Area_IsMemberNearBoxes(void) {
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 delta_x;
    s32 delta_y;

    for (i = 0; i < g_Game.party_size; i++) {
        x = FIX_INT(g_Game.members[i].pos.x.fixed + g_Game.members[i].vars[0] * g_Game.members[i].arg.count);
        y = FIX_INT(g_Game.members[i].pos.y.fixed + g_Game.members[i].vars[1] * g_Game.members[i].arg.count);
        for (j = 0; j < 4; j++) {
            delta_x = abs(x - g_AreaRelayPortalGateBoxes[j].x);
            delta_y = abs(y - g_AreaRelayPortalGateBoxes[j].y);
            if (delta_x < g_AreaRelayPortalGateBoxes[j].w && delta_y < g_AreaRelayPortalGateBoxes[j].h) {
                return true;
            }
        }
    }
    return false;
}

/* func_801F3E14 */
/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_RunMode.inc.c"

#include "overlays/area/shared/Area_ActorSnapToGround.inc.c"

#include "overlays/area/shared/Area_DrawActorLightPillar.inc.c"

#include "overlays/area/shared/Area_DrawLightPillar.inc.c"

/* D_801F41F8 */
PORT(const)
Callback g_AreaStepHandlers[AREA112_STEP_HANDLER_COUNT] = {
    Area_RelayGateInit, Area_RelayGateMove, Area_RelayGateWaitClose, Area_RelayGateMove, Area_RelayGateWaitOpen};

/* g_AreaRelayPortalGateFlags */
/* D_801F420C */
u8           g_AreaRelayPortalGateFlags[AREA_RELAY_GATE_COUNT] ALIGNED(4)   = {0x3C, 0x3E, 0x3D, 0x3F};
/* g_AreaRelayPortalGateHeights */
/* D_801F4210 */
u16          g_AreaRelayPortalGateHeights[AREA_RELAY_GATE_COUNT] ALIGNED(4) = {0xFB00, 0xFC80, 0xFC80, 0xFC80};
/* g_AreaRelayPortalGateSpans */
/* D_801F4218 */
AreaCellSpan g_AreaRelayPortalGateSpans[AREA_RELAY_GATE_COUNT] ALIGNED(4)   = {
    {12, 18, 13, 25},
    {19, 11, 30, 12},
    {21, 31, 32, 32},
    {33, 17, 34, 28}
};
/* g_AreaRelayPortalGateShades */
/* D_801F4228 */
u8 g_AreaRelayPortalGateShades[AREA_RELAY_SHADE_ROW_COUNT][AREA_RELAY_SHADE_COL_COUNT] ALIGNED(4) = {
    {0x38, 0x38, 0x38, 0x38, 0x38, 0x38, 0x38, 0x38, 0x38, 0x38, 0x38},
    {0x30, 0x30, 0x28, 0x28, 0x30, 0x30, 0x30, 0x28, 0x28, 0x30, 0x30}
};
/* g_AreaRelayPortalGateDepths */
/* D_801F4240 */
AreaCellDepthPair g_AreaRelayPortalGateDepths[AREA_RELAY_DEPTH_COUNT] ALIGNED(4) = {
    {{0, 0}}, {{0, 1}}, {{0, 4}}, {{1, 4}}, {{1, -1}}, {{0, 2}}, {{0, 3}}, {{0, 0}}};
/* g_AreaRelayPortalGatePartRanges */
/* D_801F4250 */
RangeU8 g_AreaRelayPortalGatePartRanges[AREA_RELAY_GATE_COUNT] ALIGNED(4) = {
    {0x00, 0x11},
    {0x11, 0x29},
    {0x29, 0x41},
    {0x41, 0x59}
};
/* g_AreaRelayPortalGateQuadCorners */
/* D_801F4258 */
s8           g_AreaRelayPortalGateQuadCorners[AREA_RELAY_QUAD_SHAPE_COUNT][AREA_RELAY_QUAD_CORNER_COUNT]
                                             [AREA_RELAY_QUAD_AXIS_COUNT] ALIGNED(4) = {
                                                 {{1, 1, 0}, {0, 1, 0}, {1, 0, 0}, {0, 0, 0}},
                                                 {{0, 0, 0}, {0, 1, 0}, {0, 0, 1}, {0, 1, 1}},
                                                 {{1, 0, 0}, {0, 0, 0}, {1, 0, 1}, {0, 0, 1}},
                                                 {{0, 0, 1}, {0, 1, 1}, {0, 0, 2}, {0, 1, 2}},
                                                 {{1, 0, 1}, {0, 0, 1}, {1, 0, 2}, {0, 0, 2}}
};
/* g_AreaRelayPortalGateQuads */
/* D_801F4294 */
AreaQuadPart g_AreaRelayPortalGateQuads[AREA_RELAY_GATE_QUAD_COUNT] ALIGNED(4) = {
    {{0x0C120004u}, 0x13800013u},
    {{0x0C120104u}, 0x13500035u},
    {{0x0C130004u}, 0x13800013u},
    {{0x0C130104u}, 0x13500034u},
    {{0x0C140004u}, 0x13800013u},
    {{0x0C140104u}, 0x13500034u},
    {{0x0C150004u}, 0x13800015u},
    {{0x0C150104u}, 0x13500034u},
    {{0x0C150300u}, 0x13510004u},
    {{0x0C150400u}, 0x13780004u},
    {{0x0C160002u}, 0x13800013u},
    {{0x0C160103u}, 0x13500034u},
    {{0x0C170002u}, 0x13800013u},
    {{0x0C170103u}, 0x13500034u},
    {{0x0C180002u}, 0x13800023u},
    {{0x0C180103u}, 0x13500034u},
    {{0x0C180202u}, 0x13780033u},
    {{0x130B0002u}, 0x13850013u},
    {{0x130B0201u}, 0x13790035u},
    {{0x140B0002u}, 0x13850013u},
    {{0x140B0201u}, 0x13790034u},
    {{0x150B0002u}, 0x13850013u},
    {{0x150B0203u}, 0x13790034u},
    {{0x160B0002u}, 0x13850013u},
    {{0x160B0203u}, 0x13790034u},
    {{0x170B0002u}, 0x13850013u},
    {{0x170B0203u}, 0x13790034u},
    {{0x180B0002u}, 0x13800003u},
    {{0x180B0203u}, 0x13790034u},
    {{0x180B0300u}, 0x13510004u},
    {{0x180B0400u}, 0x13780004u},
    {{0x190B0002u}, 0x13850013u},
    {{0x190B0203u}, 0x13790034u},
    {{0x1A0B0006u}, 0x13850013u},
    {{0x1A0B0206u}, 0x13790034u},
    {{0x1B0B0005u}, 0x13850013u},
    {{0x1B0B0205u}, 0x13790034u},
    {{0x1C0B0001u}, 0x13850013u},
    {{0x1C0B0201u}, 0x13790034u},
    {{0x1D0B0001u}, 0x13850023u},
    {{0x1D0B0201u}, 0x13790034u},
    {{0x151F0002u}, 0x13850013u},
    {{0x151F0201u}, 0x13790035u},
    {{0x161F0002u}, 0x13850013u},
    {{0x161F0201u}, 0x13790034u},
    {{0x171F0002u}, 0x13850013u},
    {{0x171F0203u}, 0x13790034u},
    {{0x181F0002u}, 0x13850013u},
    {{0x181F0203u}, 0x13790034u},
    {{0x191F0002u}, 0x13850013u},
    {{0x191F0203u}, 0x13790034u},
    {{0x1A1F0002u}, 0x13800005u},
    {{0x1A1F0203u}, 0x13790034u},
    {{0x1A1F0300u}, 0x13510004u},
    {{0x1A1F0400u}, 0x13780004u},
    {{0x1B1F0002u}, 0x13850013u},
    {{0x1B1F0203u}, 0x13790034u},
    {{0x1C1F0002u}, 0x13850013u},
    {{0x1C1F0203u}, 0x13790034u},
    {{0x1D1F0002u}, 0x13850013u},
    {{0x1D1F0203u}, 0x13790034u},
    {{0x1E1F0002u}, 0x13850013u},
    {{0x1E1F0201u}, 0x13790034u},
    {{0x1F1F0002u}, 0x13850023u},
    {{0x1F1F0201u}, 0x13790034u},
    {{0x21110002u}, 0x13800013u},
    {{0x21110101u}, 0x13500035u},
    {{0x21120002u}, 0x13800013u},
    {{0x21120101u}, 0x13500034u},
    {{0x21130002u}, 0x13800013u},
    {{0x21130103u}, 0x13500034u},
    {{0x21140002u}, 0x13800013u},
    {{0x21140103u}, 0x13500034u},
    {{0x21150002u}, 0x13800013u},
    {{0x21150103u}, 0x13500034u},
    {{0x21160002u}, 0x13800006u},
    {{0x21160103u}, 0x13500034u},
    {{0x21160300u}, 0x13510004u},
    {{0x21160400u}, 0x13780004u},
    {{0x21170002u}, 0x13800013u},
    {{0x21170103u}, 0x13500034u},
    {{0x21180002u}, 0x13800013u},
    {{0x21180103u}, 0x13500034u},
    {{0x21190002u}, 0x13800013u},
    {{0x21190103u}, 0x13500034u},
    {{0x211A0002u}, 0x13800013u},
    {{0x211A0101u}, 0x13500034u},
    {{0x211B0002u}, 0x13800023u},
    {{0x211B0101u}, 0x13500034u}
};
/* D_801F455C */
u8 g_AreaRelayPortalExits[AREA_RELAY_EXITS_BYTES] ALIGNED(4) = {
    0x07, 0x12, 0x6F, 0x00, 0x00, 0x06, 0x00, 0xE1, 0x01, 0x07, 0x07, 0x00, 0x33, 0x1E, 0x56, 0x00, 0x80, 0x2F,
    0x00, 0x3E, 0x00, 0x02, 0x01, 0x00, 0x2C, 0x33, 0x70, 0x00, 0x00, 0x17, 0x00, 0x58, 0x01, 0x02, 0x17, 0x00,
    0x18, 0x57, 0x70, 0x00, 0x00, 0x2D, 0x80, 0x33, 0x01, 0x03, 0x03, 0x00, 0x2B, 0x5E, 0x70, 0x00, 0x00, 0x06,
    0x00, 0x22, 0x01, 0x03, 0x07, 0x00, 0x07, 0x21, 0x70, 0x00, 0x00, 0x2C, 0x00, 0x5F, 0x01, 0x03, 0x03, 0x00,
    0x40, 0x3E, 0x70, 0x00, 0x00, 0x3D, 0x00, 0x08, 0x01, 0x03, 0x07, 0x00, 0x3E, 0x07, 0x70, 0x00, 0x00, 0x41,
    0x00, 0x3F, 0x01, 0x03, 0x03, 0x00, 0x0B, 0x07, 0x70, 0x00, 0x80, 0x32, 0x00, 0x0E, 0x00, 0x02, 0x11, 0x00,
    0x32, 0x0F, 0x70, 0x00, 0x80, 0x0B, 0x00, 0x08, 0x00, 0x02, 0x05, 0x00, 0x22, 0x06, 0x70, 0x00, 0x80, 0x48,
    0x00, 0x0E, 0x00, 0x02, 0x11, 0x00, 0x48, 0x0F, 0x70, 0x00, 0x80, 0x22, 0x00, 0x07, 0x00, 0x02, 0x05, 0x00,
    0x17, 0x07, 0x70, 0x00, 0x80, 0x3E, 0x00, 0x0F, 0x00, 0x02, 0x11, 0x00, 0x3E, 0x10, 0x70, 0x00, 0x80, 0x17,
    0x00, 0x08, 0x00, 0x02, 0x05, 0x00, 0x0D, 0x26, 0x70, 0x00, 0x80, 0x06, 0x00, 0x3B, 0x00, 0x02, 0x05, 0x00,
    0x06, 0x3A, 0x70, 0x00, 0x80, 0x0D, 0x00, 0x25, 0x00, 0x02, 0x11, 0x00, 0x22, 0x21, 0x70, 0x00, 0x80, 0x1F,
    0x00, 0x45, 0x00, 0x02, 0x11, 0x00, 0x1F, 0x46, 0x70, 0x00, 0x80, 0x22, 0x00, 0x22, 0x00, 0x02, 0x05, 0x00};
/* D_801F4634 */
u8 g_AreaRelayPortalTileRuns[AREA_RELAY_TILE_RUNS_BYTES] ALIGNED(4) = {
    0x13, 0x55, 0x87, 0x02, 0x00, 0x80, 0x02, 0x00, 0x12, 0x14, 0x87, 0x02, 0x08, 0x80, 0x01, 0x00,
    0x05, 0x3E, 0x87, 0x02, 0x09, 0x80, 0x01, 0x00, 0x1F, 0x41, 0x01, 0x02, 0x0A, 0x80, 0x01, 0x00,
    0x38, 0x07, 0x81, 0x02, 0x0B, 0x80, 0x01, 0x00, 0x43, 0x4D, 0x87, 0x02, 0x0C, 0x80, 0x01, 0x00};
/* D_801F4664 */
u8 g_AreaRelayPortalSetupStream[AREA_RELAY_SETUP_STREAM_BYTES] ALIGNED(4) = {
    0xF4, 0x00, 0xF6, 0x0D, 0xF4, 0x08, 0xF6, 0x04, 0xF1, 0x02, 0x0C, 0x03, 0x00, 0xCC, 0x00, 0x01,
    0x01, 0x00, 0x2D, 0x05, 0x33, 0x04, 0x03, 0x00, 0x80, 0xFF, 0xFF, 0x01, 0xFE, 0xF8, 0xF5, 0xF8,
    0xF5, 0xE0, 0xB2, 0x00, 0x0C, 0x00, 0x58, 0x00, 0xE0, 0x18, 0x00, 0x00, 0x00, 0x02, 0x22, 0xE0,
    0x18, 0x00, 0x01, 0x00, 0x00, 0x22, 0xE0, 0x18, 0x00, 0x02, 0x00, 0x02, 0x22, 0xE0, 0x18, 0x00,
    0x03, 0x00, 0x02, 0x22, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x42, 0x00, 0x48, 0x70, 0x20, 0x00, 0x00,
    0x00, 0x90, 0x00, 0x4B, 0x00, 0x00, 0x0A, 0x00, 0x19, 0x71, 0x24, 0x01, 0x00, 0x00, 0xFF, 0x00};
/* D_801F46C4 */
u8 g_AreaRelayPortalScriptStream[AREA_RELAY_SCRIPT_STREAM_BYTES] ALIGNED(4) = {0xFF, 0x00, 0x00, 0x00, 0x2E, 0x2D,
                                                                               0x1E, 0x1E, 0xA2, 0xE6, 0x00, 0x00};

/* D_801F46D0 */
u8* g_AreaRelayPortalScripts[AREA112_RELAY_PORTAL_SCRIPTS_COUNT] = {g_AreaRelayPortalScriptStream,
                                                                    &g_AreaRelayPortalScriptStream[4]};

/* D_801F46D8 */
u8 g_AreaRelayPortalScripts14Stream[AREA112_RELAY_PORTAL_SCRIPTS_14_STREAM_BYTES] = {
    0xC3, 0x00, 0x01, 0x02, 0xC3, 0x03, 0x04, 0x05, 0xC3, 0x06, 0x07, 0x08, 0x82, 0x28, 0x0D, 0x0C, 0x80, 0x58, 0x00,
    0x83, 0x5F, 0x5F, 0x5F, 0xC0, 0x00, 0x00, 0x00, 0x01, 0xC1, 0x02, 0x02, 0x02, 0x02, 0xFC, 0x0F, 0xC4, 0x02, 0x00,
    0x20, 0x00, 0x00, 0x02, 0xFA, 0x04, 0xC3, 0x02, 0x00, 0x00, 0x00, 0x20, 0x02, 0xFA, 0x04, 0xB2, 0x05, 0xB2, 0x06,
    0xF4, 0x0A, 0x00, 0x08, 0xEB, 0xDE, 0x00, 0xEF, 0x00, 0x00, 0x00, 0x82, 0x28, 0x0D, 0x0B, 0x80, 0x57, 0x00, 0x83,
    0x5F, 0x5F, 0x5F, 0x57, 0xC0, 0x00, 0x00, 0x00, 0x01, 0xC1, 0x02, 0x02, 0x02, 0x02, 0xFC, 0x0F, 0xC4, 0x02, 0x00,
    0x20, 0x00, 0x00, 0x02, 0xFA, 0x04, 0xC3, 0x02, 0x00, 0x00, 0x00, 0x20, 0x02, 0xFA, 0x04, 0xF4, 0x0A, 0x00, 0x08,
    0xEB, 0xEF, 0x82, 0x28, 0x0D, 0x0B, 0x80, 0x59, 0x00, 0x83, 0x5F, 0x5F, 0x5F, 0x5F, 0xC0, 0x00, 0x00, 0x00, 0x01,
    0xC1, 0x02, 0x02, 0x02, 0x02, 0xFC, 0x0F, 0xC4, 0x02, 0x00, 0x20, 0x00, 0x00, 0x02, 0xFA, 0x04, 0xC3, 0x02, 0x00,
    0x00, 0x00, 0x20, 0x02, 0xFA, 0x04, 0xF4, 0x0A, 0x00, 0x08, 0xEB, 0xEF, 0x0D, 0x0C, 0x80, 0x58, 0x00, 0xF4, 0x0A,
    0x00, 0x00, 0x28, 0xC0, 0x00, 0x00, 0x00, 0x01, 0xC1, 0x20, 0x20, 0x20, 0xB2, 0x05, 0xF4, 0x06, 0x00, 0x08, 0xC4,
    0x02, 0x00, 0x00, 0x00, 0x20, 0x02, 0xFA, 0x04, 0xC3, 0x02, 0x00, 0x20, 0x00, 0x00, 0x02, 0xFA, 0x04, 0xC1, 0xFE,
    0xFE, 0xFE, 0x02, 0xFC, 0x0F, 0xDE, 0x01, 0xEF, 0x00, 0x00, 0x00, 0x0D, 0x0B, 0x80, 0x57, 0x00, 0xF4, 0x0A, 0x00,
    0x00, 0x28, 0xC0, 0x00, 0x00, 0x00, 0x01, 0xC1, 0x20, 0x20, 0x20, 0x54, 0xF4, 0x06, 0x00, 0x08, 0xC4, 0x02, 0x00,
    0x00, 0x00, 0x20, 0x02, 0xFA, 0x04, 0xC3, 0x02, 0x00, 0x20, 0x00, 0x00, 0x02, 0xFA, 0x04, 0xC1, 0xFE, 0xFE, 0xFE,
    0x02, 0xFC, 0x0F, 0xDE, 0x01, 0xEF, 0x0D, 0x0B, 0x80, 0x59, 0x00, 0xF4, 0x0A, 0x00, 0x00, 0x28, 0xC0, 0x00, 0x00,
    0x00, 0x01, 0xC1, 0x20, 0x20, 0x20, 0x58, 0xF4, 0x06, 0x00, 0x08, 0xC4, 0x02, 0x00, 0x00, 0x00, 0x20, 0x02, 0xFA,
    0x04, 0xC3, 0x02, 0x00, 0x20, 0x00, 0x00, 0x02, 0xFA, 0x04, 0xC1, 0xFE, 0xFE, 0xFE, 0x02, 0xFC, 0x0F, 0xDE, 0x01,
    0xEF, 0xA0, 0x00, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x82, 0xE8, 0x02, 0x0D, 0x2D, 0x00, 0x33, 0x80, 0x83, 0x2E, 0x8C,
    0x91, 0x9F, 0xA1, 0x01, 0xDE, 0x02, 0xD9, 0xA0, 0x00, 0xEF, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x82, 0xE8, 0x02, 0x5F,
    0x0D, 0x2D, 0x00, 0x33, 0x80, 0x83, 0xEF, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x82, 0xE8, 0x02, 0x5F, 0x5F, 0x0D, 0x2D,
    0x00, 0x33, 0x80, 0x83, 0xEF, 0x00, 0x00, 0x00};

/* D_801F485C */
u8* g_AreaRelayPortalScripts14[AREA112_RELAY_PORTAL_SCRIPTS_14_COUNT] = {
    g_AreaRelayPortalScripts14Stream,       &g_AreaRelayPortalScripts14Stream[4],
    &g_AreaRelayPortalScripts14Stream[8],   &g_AreaRelayPortalScripts14Stream[12],
    &g_AreaRelayPortalScripts14Stream[68],  &g_AreaRelayPortalScripts14Stream[116],
    &g_AreaRelayPortalScripts14Stream[164], &g_AreaRelayPortalScripts14Stream[220],
    &g_AreaRelayPortalScripts14Stream[272], &g_AreaRelayPortalScripts14Stream[324],
    &g_AreaRelayPortalScripts14Stream[352], &g_AreaRelayPortalScripts14Stream[368]};

/* D_801F488C */
u8 g_AreaRelayPortalSetupChain0[AREA112_RELAY_PORTAL_SETUP_CHAIN_0_BYTES] = {
    0xF9, 0x0D, 0xF1, 0x02, 0x10, 0xD0, 0x00, 0x00, 0x0D, 0xFD, 0xD0, 0x00, 0x00, 0x01, 0xFE, 0xFF,
};

u8* g_AreaScripts[AREA112_SCRIPTS_COUNT] = {g_AreaRelayPortalSetupChain0};

/* D_801F48A0 */
PORT(const)
Callback g_AreaRelayPortalAreaScripts[AREA112_RELAY_PORTAL_AREA_SCRIPTS_COUNT] = {
    Area_RelayChangeArea,        Area_ActorRunAreaStep,  UI_MessageShowParty,
    Area_RelayChoiceDestination, UI_MessageAnswerSelect, Area_RelayChoiceClearFlags};

/* D_801F48B8 */
AreaLoad g_AreaLoad = {
    g_AreaRelayPortalSetupStream,
    g_AreaScripts,
    g_AreaRelayPortalAreaScripts,
    NULL,
    g_AreaRelayPortalScripts,
    g_AreaRelayPortalScripts14,
    &g_AreaRelayPortalScripts14[3],
    NULL,
    g_AreaRelayPortalExits,
    NULL,
    NULL,
    g_AreaRelayPortalTileRuns,
    17,
    5,
    0,
    0,
    &g_AreaRelayPortalAreaScripts[3],
    NULL,
    g_AreaRelayPortalAreaScripts,
    NULL,
};

/* D_801F48FC */
PartyMemberMessages g_PartyMemberMessages[AREA112_PARTY_MEMBER_MESSAGES_COUNT] = {
    {{0x05, 0x08, 0x04, 0x02}, {14, 15, 16, 17}}
};

/* D_801F4908 */
AnswerCell g_AreaRelayPortalAnswerCells[AREA112_RELAY_PORTAL_ANSWER_CELLS_COUNT] = {
    {0x15, 0x15, 0x10, 0x38},
    {0x18, 0x18, 0x25, 0x39},
    {0x18, 0x12, 0x52, 0x3A},
    {0x1B, 0x15, 0xA1, 0x3B},
};

/* D_801F4918 */
u8 g_AreaRelayPortalGateBounds[AREA112_RELAY_PORTAL_GATE_BOUNDS_BYTES] = {
    0x0C, 0x12, 0x0D, 0x19, 0x15, 0x1F, 0x20, 0x20, 0x13, 0x0B, 0x1E, 0x0C, 0x21, 0x11, 0x22, 0x1C,
};

/* D_801F4928 */
u8 g_AreaRelayPortalDirectionFlags[AREA112_RELAY_PORTAL_DIRECTION_FLAGS_BYTES] = {0x3C, 0x3D, 0x3E, 0x3F};

/* D_801F492C */
AreaCellRect g_AreaRelayPortalGateBoxes[AREA112_RELAY_PORTAL_GATE_BOXES_COUNT] = {
    {0x13, 0x0B, 0x0A, 0x01},
    {0x15, 0x1F, 0x0A, 0x01},
    {0x21, 0x11, 0x01, 0x0A},
    {0x0C, 0x12, 0x01, 0x06},
};
/* D_801F493C */
PORT(const)
Callback g_AreaModeHandlers[AREA112_MODE_HANDLERS_COUNT] = {Area_ActorSnapToGround, Area_DrawActorLightPillar};
