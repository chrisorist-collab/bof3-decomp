/* area040: one source file; the bytes show no boundary inside this image. */
#include "area040_13.h"

#define AREA040_EXITS_BYTES           240
#define AREA040_UNK_2_C_BYTES         200
#define AREA040_SETUP_STREAM_BYTES    344
#define AREA040_SCRIPT_0_BYTES        4
#define AREA040_SCRIPT_1_BYTES        20
#define AREA040_SCRIPT_2_BYTES        32
#define AREA040_SCRIPT_3_BYTES        16
#define AREA040_SCRIPT_4_BYTES        108
#define AREA040_SCRIPT_5_BYTES        12
#define AREA040_SCRIPT_6_BYTES        8
#define AREA040_SCRIPT_7_BYTES        28
#define AREA040_SCRIPT_8_BYTES        20
#define AREA040_SCRIPT_9_BYTES        8
#define AREA040_SCRIPT_10_BYTES       8
#define AREA040_SCRIPTS_COUNT         11
#define AREA040_SCRIPT_14_0_BYTES     8
#define AREA040_SCRIPT_14_1_BYTES     8
#define AREA040_SCRIPT_14_2_BYTES     8
#define AREA040_SCRIPT_14_3_BYTES     8
#define AREA040_SCRIPT_14_4_BYTES     4
#define AREA040_SCRIPT_14_5_BYTES     28
#define AREA040_SCRIPT_14_6_BYTES     20
#define AREA040_SCRIPT_14_7_BYTES     276
#define AREA040_SCRIPT_14_8_BYTES     204
#define AREA040_SCRIPT_14_9_BYTES     216
#define AREA040_SCRIPT_14_10_BYTES    28
#define AREA040_SCRIPT_14_11_BYTES    24
#define AREA040_SCRIPT_14_12_BYTES    32
#define AREA040_SCRIPT_14_13_BYTES    48
#define AREA040_SCRIPT_14_14_BYTES    36
#define AREA040_SCRIPT_14_15_BYTES    84
#define AREA040_SCRIPT_14_16_BYTES    12
#define AREA040_SCRIPT_14_17_BYTES    16
#define AREA040_SCRIPT_14_18_BYTES    16
#define AREA040_SCRIPTS_14_COUNT      19
#define AREA040_CAMERA_SCRIPT_0_BYTES 16
#define AREA040_CAMERA_SCRIPT_1_BYTES 8
#define AREA040_CAMERA_SCRIPTS_COUNT  2
#define AREA040_DEF_TARGET_0_COUNT    5
#define AREA040_DEF_TARGET_1_COUNT    6
#define AREA040_DEF_TARGET_2_COUNT    6
#define AREA040_DEF_TARGET_3_COUNT    6
#define AREA040_DEF_ROWS_COUNT        4
#define AREA040_SETUP_CHAIN_0_BYTES   16
#define AREA040_SETUP_CHAIN_1_BYTES   16
#define AREA040_SETUP_CHAIN_2_BYTES   16
#define AREA040_SETUP_CHAIN_3_BYTES   16
#define AREA040_SETUP_LISTS_COUNT     4
#define AREA040_STEPS_COUNT           10

static s32  Area_GateUpdateCells(void);
static void Area_DrawMarkedCellQuads(void);
static void Area_PuzzleClearGrid(void);
static void Area_PuzzleMarkPrevCell(s32 pos0, s32 pos1);
static s32  Area_IsPuzzleSolved(void);

/* func_801F2C04 */
MATCH static void Area_SpawnActorFromRecord(void) {
    s16 slot;

    slot = g_ScratchPad.cells.halves[0] = Actor_FindFreeField();
    if (slot != GAME_NONE) {
        Actor_SpawnFromRecord(g_AreaMomoTowerPuzzleActorSpawn);
    } else {
        g_ScriptState->cursor -= 2;
    }
}

/* func_801F2C74 */
MATCH static void Area_NudgeActorX(void) {
    Actor* actor;

    if (g_Game.current->chr.character_id == CHAR_ID_GARR) {
        actor = SELF(Actor);
        actor->pos.x.fixed += COORD_HALF;
    }
}

/* func_801F2CB4 */
MATCH static void Area_ChoiceSetGateFlag5(void) {
    u8* flags;

    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_ARMED()) {
        g_ScenarioState.sub_step = 0x1E;
    } else {
        g_ScenarioState.sub_step = 0x1C;
    }
    SYS_SetFlag(g_SceneFlags, 5);
    flags = &g_ScenarioState.flags_01;
    g_GameFlags &= 0xFF77;
    *flags &= ~SCENARIO_STATE_SCRIPT_ACTIVE;
}

/* func_801F2D28 */
MATCH static void Area_ChoiceSetGateFlag11(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        SYS_SetFlag(g_Scenario4Flags, 11);
        Area_GateUpdateCells();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

/* func_801F2D7C */
MATCH static void Area_ChoiceSetGateFlag10(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        SYS_SetFlag(g_Scenario4Flags, 10);
        Area_GateUpdateCells();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

/* func_801F2DD0 */
MATCH static void Area_ChoiceSetGateFlag9(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        SYS_SetFlag(g_Scenario4Flags, 9);
        Area_GateUpdateCells();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

/* func_801F2E24 */
MATCH static void Area_ChoiceSetGateFlag8(void) {
    MESSAGE_REQUEST_CLEAR();
    if (MENU_SELECTION_IDLE()) {
        SYS_SetFlag(g_Scenario4Flags, 8);
        Area_GateUpdateCells();
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 3));
    }
}

/* func_801F2E78 */
MATCH static s32 Area_GateUpdateCells(void) {
    s32 value;
    s32 value2;
    s32 i;
    s32 j;

    if ((g_Scenario4FlagByte1 & 0xF) == 5) {
        i = 0;
        do {
            value = (i & BYTE_MASK) + 3;
            Area_CellSetCode(65, value, 0);
            Area_CellSetCode(66, value, 0);
            Area_CellSetCode(67, value, 0);
            Area_CellSetCode(68, value, 0);
            i += 1;
        } while ((i & BYTE_MASK) < 7U);
        return 1;
    }
    j = 0;
    do {
        value2 = (j & BYTE_MASK) + 3;
        Area_CellSetCode(65, value2, 0xA4);
        Area_CellSetCode(66, value2, 0xA4);
        Area_CellSetCode(67, value2, 0xA4);
        Area_CellSetCode(68, value2, 0xA4);
        j += 1;
    } while ((j & BYTE_MASK) < 7U);
    return 0;
}

/* func_801F2F80 */
MATCH static void Area_AnswerStartPuzzle(void) {
    u16* request;
    s8*  mode;

    request  = &g_UIMessageState.request;
    *request = MESSAGE_NONE;
    if (MENU_SELECTION_IDLE()) {
        if (g_Game.members[0].chr.character_id != CHAR_ID_GARR) {
            mode = &g_SaveData.scene_event.mode;
            if (*mode == 0) {
                Game_SetScriptActive();
                *mode                       = 0x10;
                g_SaveData.scene_event.step = 0;
            }
        } else {
            *request = 0x3C;
        }
    } else {
        g_GameFlags &= ~0x1006;
        g_SaveData.scene_event.mode = 0;
        g_SaveData.scene_event.step = 0;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/UI_MessageClearRequest.inc.c"

#include "overlays/area/shared/UI_MessageClear.inc.c"

static inline u16 Area_BundleReadU16(const u8* ptr) {
    return *(const u16*)ptr;
}

static inline s32 Area_BundleReadS32(const u8* ptr) {
    return *(const s32*)ptr;
}

/* func_801F30B8 */
MATCH static s32 Area_PuzzleTileLit(s32 x, s32 y) {
    s16  dx;
    s16  dy;
    s32  row;
    s32  col;
    s32  one;
    s32  next;
    u16  cell;
    u8*  map;
    u8*  entry;
    u8*  end;
    s32  word;
    s32  value;
    s32* object;

    dx  = x - g_AreaTileOriginX;
    dy  = y - g_AreaTileOriginY;
    row = dx + dy;
    if (((u32)row) >= AREA_CELL_GRID_ROWS) {
        return 0;
    }
    next = row + 1;
    row  = g_AreaGridRowCursor + next;
    row  = (row >= AREA_CELL_GRID_ROWS) ? (row - AREA_CELL_GRID_ROWS) : (row);
    col  = dx - dy;
    one  = 1;
    if (((u32)col) >= AREA_CELL_GRID_ROWS) {
        return 0;
    }
    col  = g_AreaGridColCursor + ((col / 2) + one);
    col  = (col >= AREA_CELL_GRID_COLS) ? (col - AREA_CELL_GRID_COLS) : (col);
    cell = g_AreaCellGrid[row][col];
    if (cell == 0) {
        return 0;
    }
    map   = AREA_MAP_BYTES;
    entry = (u8*)(g_AreaMapBundle.cell_record_offset * 4 + (uptr)(map + cell * 4));
    end   = entry + ((Area_BundleReadU16(entry - 2) * 4) - 4);
    if (entry != end) {
        do {
            word = Area_BundleReadS32(entry);
            if ((word & BUNDLE_COMMAND_MASK) == BUNDLE_COMMAND(0x23) ||
                (word & BUNDLE_COMMAND_MASK) == BUNDLE_COMMAND(0x24) ||
                (word & BUNDLE_COMMAND_MASK) == BUNDLE_COMMAND(0x25)) {
                /* kept: the folded constant address keeps retail's own base load; the member form shares the register of map. */
                object = (s32*)((*MEM_PTR(u16, MAP_BUNDLE_BASE + DECOMP_OFFSETOF(AreaMapBundle, object_list_28)) * 4) +
                                AREA_MAP_BYTES + Area_BundleReadU16(entry) * 4);
                value  = *object;
                if ((value & 0xF000) == 0x8000) {
                    return value & 1;
                }
            }
            entry += entry[2] * 4;
        } while (entry != end);
    }
    return 0;
}

/* func_801F3254 */
MATCH void Area_PuzzleRun(void) {
    u16  held;
    u16* input;
    s8*  step;

    step = &g_SaveData.scene_event.step;
    switch (*step) {
        case 0:
            Game_ClearScriptActive();
            /* The event flags sit 0x63C bytes past the step byte. */
            if (SYS_TestFlag(step + 0x63C, 0x27) == 0) {
                Scene_SetupParty(4);
                *step = 1;
                /* The flag word has no named bits 12 and 1-2; the load sets them. */
                g_GameFlags |= 0x1000;
            } else {
                *step = 10;
            }
            break;
        case 1:
            if (g_ScriptVars[0] == 0x63) {
                g_ScriptVars[0] = 0;
                *step           = 2;
                g_GameFlags |= 0x6;
            }
            break;
        case 2:
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                input                        = &g_PadStates[0].held;
                held                         = *input;
                g_ScratchPad.cells.halves[0] = held;
                *input                       = held & 0xFFF;
                *input |= g_AreaMomoTowerPuzzleDpadRemap[held >> 12] << 12;
            }
            Area_DrawMarkedCellQuads();
            break;
    }
    if (g_GameAreaId != AREA_ID_MOMO_TOWER_FIRST_FLOOR || g_SaveData.scene_event.step == 10 || g_GameCellType != 6) {
        g_SaveData.scene_event.mode = 0;
        g_SaveData.scene_event.step = 0;
        g_GameFlags &= ~0x1006;
    }
}

/* func_801F3400 */
MATCH s32 Area_PuzzleArriveHook(s32 x, s32 y) {
    s32 i;
    s32 j;
    /* FAKE: un-pinned C leaves 6 rows different; keep the x range value in a0. */
    FAKE_REG(s32, test_x, "a0");
    /* FAKE: un-pinned C leaves 6 rows different; keep the y range value in a1. */
    FAKE_REG(s32, test_y, "a1");
    /* FAKE: un-pinned C leaves 6 rows different; preserve the accepted x in s0. */
    FAKE_REG(s32, cell_x, "s0");
    /* FAKE: un-pinned C leaves 6 rows different; preserve the accepted y in s1. */
    FAKE_REG(s32, cell_y, "s1");

    if (g_GameCellType != 6) {
        return 0;
    }
    if (LOBU(g_Game.current->rotation) != 0) {
        return 0;
    }
    if (SYS_TestFlag(g_SaveData.scene_event_flags, 0x27) != 0) {
        return 0;
    }
    if (g_SaveData.scene_event.mode != 0x10) {
        return 0;
    }
    Area_PuzzleClearGrid();
    test_x = FIX_INT(x);
    test_y = FIX_INT(y);
    if ((u32)(test_x - 0x94) < 4U && (u32)(test_y - 0x20) < 4U) {
        cell_x = test_x;
        cell_y = test_y;
        if ((Area_PuzzleTileLit(cell_x, cell_y) & BYTE_MASK) == 0) {
            Area_CellSetPalette(cell_x, cell_y);
        } else {
            Area_CellClearPalette(cell_x, cell_y);
        }
        Area_PuzzleMarkPrevCell(x, y);
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
        return 0;
    }
    if ((Area_IsPuzzleSolved() & BYTE_MASK) != 0) {
        return 0;
    }
    for (i = 0; (i & BYTE_MASK) < 4U; i++) {
        for (j = 0; (j & BYTE_MASK) < 4U; j++) {
            Area_CellClearPalette((s16)((i & BYTE_MASK) + 0x94), (j & BYTE_MASK) + 0x20);
        }
    }
    return 0;
}

/* func_801F3570 */
MATCH static s32 Area_IsPuzzleSolved(void) {
    u8 row;
    u8 column;

    for (row = 0; row < 4; row++) {
        for (column = 0; column < 4; column++) {
            if ((Area_PuzzleTileLit((s16)(column + 0x94), (s16)(row + 0x20)) & BYTE_MASK) !=
                g_AreaMomoTowerPuzzleGrid[row][column]) {
                return 0;
            }
        }
    }

    SYS_SetFlag(g_SaveData.scene_event_flags, 0x27);
    Area_CellSetCode(0x92, 0x1C, 0xA1);
    Area_CellSetCode(0x93, 0x1C, 0xA1);
    Area_CellSetCode(0x92, 0x1D, 0xC0);
    Area_CellSetCode(0x93, 0x1D, 0xC0);
    g_SaveData.scene_event.step = 0xA;
    Area_CellSetPalette(0x92, 0x1D);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
    return 1;
}

/* func_801F369C */
MATCH static void Area_PuzzleClearGrid(void) {
    s8 row;
    s8 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            Area_CellSetCode(col + 0x94, row + 0x20, 0);
        }
    }
}

/* func_801F372C */
MATCH static void Area_PuzzleMarkPrevCell(s32 pos0, s32 pos1) {
    s16 cell0;
    s16 cell1;
    s32 off;
    s32 x;
    s32 y;

    cell0 = FIX_INT(pos0);
    pos0  = FIX_FRAC(pos0);
    cell1 = FIX_INT(pos1);
    pos1  = FIX_FRAC(pos1);
    off   = g_Game.members[0].facing & 7;
    cell0 -= g_FacingCellSteps[off].x;
    pos0 = pos0 | (cell0 << 16);
    cell1 -= g_FacingCellSteps[off].y;
    pos1 = pos1 | (cell1 << 16);
    x    = FIX_INT(pos0);
    if ((u32)(x - 0x94) < 4) {
        y = FIX_INT(pos1);
        if ((u32)(y - 0x20) < 4) {
            Area_CellSetCode(x, y, 0x50);
        }
    }
}

/* Each 4x4 cell with code 0x50 and a cell id gets a flat quad at its corners, grey pulsing with the frame. */
/* func_801F37D4 */
MATCH static void Area_DrawMarkedCellQuads(void) {
    POLY_F4* prim;
    s32      shade;
    s32      id;
    s32      x;
    u8       i;
    s32      j;

    for (i = 0; i < 4; i++) {
        for (j = 0; (u8)j < 4; j++) {
            if ((u8)Area_CellGetCode((j & BYTE_MASK) + 0x94, (s16)(i + 0x20)) != 0x50) {
                continue;
            }
            x  = ((u8)j) + 0x94;
            id = Area_CellGetId(x, i + 0x20);
            if (id == 0) {
                continue;
            }
            prim = GFX_CURSOR(POLY_F4);
            SetPolyF4(prim);
            PSX_SET_SEMI_TRANSPARENT(prim);
            prim->x0 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].x0,
            prim->y0 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].y0,
            prim->x1 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].x1,
            prim->y1 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].y1,
            prim->x2 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].x2,
            prim->y2 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].y2,
            prim->x3 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].x3,
            prim->y3 = g_AreaCellPrims[id][(g_GfxBufferIndex) ? (0) : (1)].y3;
            shade    = ((g_FrameCount >> 1) & 0xF) - 8;
            shade    = (shade < 0 ? -shade : shade) * 31;
            prim->r0 = (prim->g0 = (prim->b0 = shade));
            Area_CellAddPrim(TO_COORD(x), TO_COORD(i + 0x20), 0, sizeof(POLY_F4));
        }
    }
}

/* func_801F3A00 */
MATCH static void Area_PuzzleInitCells(void) {
    u8* mode;
    u8  y;
    u8  x;

    mode = &g_Scenario4FlagByte1;
    if (g_GameCellType != 1) {
        *mode &= 0xF0;
        for (y = 0; y < 7; y++) {
            Area_CellSetCode(0x41, y + 3, 0xA4);
            Area_CellSetCode(0x42, y + 3, 0xA4);
            Area_CellSetCode(0x43, y + 3, 0xA4);
            Area_CellSetCode(0x44, y + 3, 0xA4);
        }
    }
    if (g_GameCellType == 6 && SYS_TestFlag(g_SaveData.scene_event_flags, 0x27) == 0) {
        Area_CellSetCode(0x92, 0x1D, 0);
        Area_CellSetCode(0x93, 0x1D, 0);
        Area_CellSetCode(0x92, 0x1C, 0x50);
        Area_CellSetCode(0x93, 0x1C, 0x50);
    }
    if (g_GameLastCellType == 6) {
        if (g_GameCellType == 2) {
            g_GameFlags &= ~BIT(12);
            SYS_ClearFlag(g_SaveData.scene_event_flags, 0x27);
            g_ScriptVars[0] = 0;
        }
    }
    if (g_GameLastCellType == 4) {
        for (y = 0; y < 4; y++) {
            for (x = 0; x < 4; x++) {
                if (g_AreaMomoTowerPuzzleGrid[y][x] != 0) {
                    Area_CellSetPalette((s16)(x + 0x94), (s16)(y + 0x20));
                }
            }
        }
    }
}

u8 g_AreaExits[AREA040_EXITS_BYTES] = {
    14,  5,  40, 0, 0,   179, 0,   16, 0, 2, 1, 0, 178, 17, 40, 0, 128, 14,  0,   6,  0, 3, 5, 0,
    4,   28, 40, 0, 0,   77,  128, 24, 1, 2, 7, 0, 78,  24, 40, 0, 0,   5,   128, 28, 1, 2, 3, 0,
    86,  18, 40, 0, 0,   180, 128, 34, 1, 2, 7, 0, 181, 34, 40, 0, 0,   87,  128, 18, 1, 2, 3, 0,
    86,  9,  40, 0, 0,   153, 128, 33, 1, 2, 7, 0, 154, 33, 40, 0, 0,   87,  128, 9,  1, 2, 3, 0,
    146, 28, 40, 0, 128, 148, 0,   9,  0, 2, 1, 0, 148, 10, 40, 0, 128, 146, 0,   29, 0, 2, 5, 0,
    86,  2,  40, 0, 0,   108, 128, 14, 1, 2, 7, 0, 109, 14, 40, 0, 0,   87,  128, 2,  1, 2, 3, 0,
    126, 32, 40, 0, 0,   71,  0,   6,  1, 2, 7, 0, 72,  5,  40, 0, 0,   127, 128, 32, 1, 3, 3, 0,
    65,  3,  40, 0, 0,   16,  0,   16, 1, 7, 4, 0, 66,  3,  40, 0, 0,   16,  0,   16, 1, 7, 4, 0,
    67,  3,  40, 0, 0,   16,  0,   16, 1, 7, 4, 0, 68,  3,  40, 0, 0,   16,  0,   16, 1, 7, 4, 0,
    50,  19, 44, 0, 128, 86,  0,   9,  0, 2, 5, 0, 31,  37, 42, 0, 128, 123, 0,   49, 0, 3, 5, 0};

u8 g_AreaUnk2C[AREA040_UNK_2_C_BYTES] = {
    145, 34,  135, 2,   42,  128, 1,   0,   145, 36,  135, 2,   43,  128, 1,   0,   144, 31,  135, 1,   44,  128, 1,
    0,   171, 35,  135, 2,   45,  128, 1,   0,   171, 37,  135, 2,   46,  128, 1,   0,   171, 3,   135, 2,   47,  128,
    1,   0,   171, 5,   135, 2,   48,  128, 1,   0,   171, 7,   135, 2,   49,  128, 1,   0,   171, 10,  135, 2,   50,
    128, 1,   0,   171, 12,  135, 2,   51,  128, 1,   0,   171, 14,  135, 2,   52,  128, 1,   0,   176, 31,  1,   2,
    1,   128, 0,   0,   180, 3,   135, 2,   1,   128, 0,   0,   180, 5,   135, 2,   1,   128, 0,   0,   180, 7,   135,
    2,   1,   128, 0,   0,   69,  2,   135, 1,   0,   128, 2,   0,   69,  4,   135, 1,   1,   128, 2,   0,   69,  8,
    135, 1,   2,   128, 2,   0,   69,  10,  135, 1,   3,   128, 2,   0,   146, 28,  1,   2,   7,   128, 0,   0,   148,
    32,  8,   4,   58,  128, 1,   0,   148, 33,  8,   4,   58,  128, 1,   0,   148, 34,  8,   4,   58,  128, 1,   0,
    148, 35,  8,   4,   58,  128, 1,   0,   151, 1,   1,   1,   59,  128, 1,   0};

u8 g_AreaSetupStream[AREA040_SETUP_STREAM_BYTES] = {
    240, 0,   4,   244, 8,   246, 1,   241, 2,   5,   3,   0,   2,   0,   1,  1,   0,   0,   0,   0,   4,   2,   0,
    1,   0,   0,   6,   254, 248, 246, 2,   241, 2,   2,   3,   0,   204, 0,  1,   1,   0,   0,   0,   0,   4,   2,
    0,   0,   0,   0,   2,   3,   0,   101, 0,   1,   1,   1,   86,  1,   18, 4,   2,   0,   137, 0,   0,   3,   254,
    248, 246, 3,   241, 2,   5,   16,  0,   129, 0,   1,   1,   0,   105, 0,  10,  6,   0,   0,   8,   0,   0,   16,
    0,   129, 0,   1,   1,   0,   113, 0,   4,   6,   0,   0,   24,  0,   0,  17,  0,   208, 0,   1,   1,   0,   123,
    0,   7,   6,   0,   0,   8,   0,   0,   3,   0,   2,   0,   1,   1,   0,  0,   0,   0,   4,   2,   0,   1,   0,
    0,   5,   254, 248, 246, 7,   241, 2,   3,   7,   0,   204, 0,   1,   1,  0,   174, 0,   33,  4,   2,   0,   0,
    0,   0,   4,   254, 248, 245, 254, 244, 8,   246, 1,   183, 0,   69,  0,  2,   4,   2,   0,   128, 1,   7,   0,
    0,   56,  183, 0,   69,  0,   4,   4,   2,   0,   128, 2,   1,   1,   0,  55,  183, 0,   69,  0,   8,   4,   2,
    0,   128, 1,   1,   2,   0,   54,  183, 0,   69,  0,   10,  4,   2,   0,  128, 3,   8,   3,   0,   53,  167, 0,
    63,  0,   6,   4,   2,   0,   128, 1,   1,   0,   255, 255, 248, 246, 4,  144, 0,   75,  0,   0,   147, 0,   3,
    33,  88,  0,   0,   0,   144, 0,   75,  0,   0,   150, 0,   2,   34,  71, 1,   0,   0,   144, 0,   75,  0,   0,
    152, 0,   2,   35,  72,  1,   0,   0,   248, 246, 5,   48,  0,   2,   0,  1,   1,   5,   182, 5,   10,  4,   2,
    0,   9,   0,   39,  10,  1,   48,  0,   2,   0,   1,   1,   5,   182, 5,  13,  4,   2,   0,   9,   0,   39,  10,
    1,   0,   0,   2,   0,   1,   1,   0,   175, 0,   11,  4,   2,   0,   9,  0,   40,  10,  248, 245, 255, 0};

u8 g_AreaScript0[AREA040_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8 g_AreaScript1[AREA040_SCRIPT_1_BYTES] = {244, 2, 0, 1, 245, 10, 0, 212, 4, 0, 0, 0, 2, 0, 64, 213, 1, 64, 0, 0};

u8 g_AreaScript2[AREA040_SCRIPT_2_BYTES] = {161, 1,  84,  13,  87,  0, 18,  128, 135, 44, 59, 14, 7,   1,   0,   147,
                                            0,   15, 159, 162, 161, 4, 228, 200, 1,   2,  27, 76, 251, 136, 162, 230};

u8 g_AreaScript3[AREA040_SCRIPT_3_BYTES] = {244, 1, 128, 1, 161, 3, 235, 14, 1, 0, 2, 4, 253, 41, 221, 230};

u8 g_AreaScript4[AREA040_SCRIPT_4_BYTES] = {
    161, 2,   200, 3,   130, 145, 0,   15,  159, 200, 7,   1,   74,  14,  8,   1,   0,   253, 162, 161, 4,   14,
    8,   1,   0,   253, 162, 200, 3,   128, 228, 44,  147, 0,   15,  159, 161, 10,  200, 7,   129, 161, 11,  200,
    3,   1,   95,  95,  162, 227, 10,  95,  95,  95,  95,  200, 7,   129, 162, 161, 15,  200, 3,   1,   162, 161,
    21,  13,  177, 0,   37,  0,   201, 2,   14,  9,   0,   1,   161, 33,  14,  10,  0,   0,   253, 222, 0,   201,
    0,   228, 200, 1,   2,   26,  233, 0,   254, 0,   64,  248, 0,   255, 0,   162, 230, 0,   0,   0};

u8 g_AreaScript5[AREA040_SCRIPT_5_BYTES] = {12, 0, 218, 227, 28, 161, 1, 217, 227, 29, 162, 230};

u8 g_AreaScript6[AREA040_SCRIPT_6_BYTES] = {12, 0, 218, 227, 30, 162, 230, 0};

u8 g_AreaScript7[AREA040_SCRIPT_7_BYTES] = {212, 4,   0, 0, 0, 2, 0, 1, 244, 2,   0, 1,  245, 10,
                                            0,   212, 4, 0, 0, 0, 2, 0, 32,  213, 1, 64, 0,   0};

u8 g_AreaScript8[AREA040_SCRIPT_8_BYTES] = {244, 2, 0, 1, 245, 10, 0, 212, 4, 0, 0, 0, 254, 0, 32, 213, 1, 64, 0, 0};

u8 g_AreaScript9[AREA040_SCRIPT_9_BYTES] = {201, 2, 161, 36, 230, 0, 0, 0};

u8 g_AreaScript10[AREA040_SCRIPT_10_BYTES] = {244, 1, 0, 0, 255, 0, 0, 0};

u8* g_AreaScripts[AREA040_SCRIPTS_COUNT] = {g_AreaScript0, g_AreaScript1, g_AreaScript2, g_AreaScript3,
                                            g_AreaScript4, g_AreaScript5, g_AreaScript6, g_AreaScript7,
                                            g_AreaScript8, g_AreaScript9, g_AreaScript10};

u8 g_AreaScript14_0[AREA040_SCRIPT_14_0_BYTES] = {2, 1, 0, 0, 1, 0, 0, 0};

u8 g_AreaScript14_1[AREA040_SCRIPT_14_1_BYTES] = {51, 1, 0, 5, 2, 3, 4, 0};

u8 g_AreaScript14_2[AREA040_SCRIPT_14_2_BYTES] = {3, 1, 0, 5, 5, 6, 7, 0};

u8 g_AreaScript14_3[AREA040_SCRIPT_14_3_BYTES] = {3, 1, 0, 5, 8, 9, 10, 0};

u8 g_AreaScript14_4[AREA040_SCRIPT_14_4_BYTES] = {195, 11, 12, 13};

u8 g_AreaScript14_5[AREA040_SCRIPT_14_5_BYTES] = {146, 0,   30,  159, 162, 161, 3, 147, 0, 30,  161, 5, 147, 0,
                                                  30,  159, 227, 1,   162, 161, 7, 160, 0, 133, 239, 0, 0,   0};

u8 g_AreaScript14_6[AREA040_SCRIPT_14_6_BYTES] = {146, 0,   30, 159, 161, 3,   147, 0, 30, 161,
                                                  6,   147, 0,  30,  159, 162, 239, 0, 0,  0};

u8 g_AreaScript14_7[AREA040_SCRIPT_14_7_BYTES] = {
    13,  0,   0,   0,   0,   72,  130, 13,  181, 128, 34,  128, 131, 162, 78,  19,  72,  161, 2,   14,  51,  0,   0,
    161, 4,   228, 161, 6,   155, 0,   30,  159, 95,  162, 161, 8,   155, 0,   30,  159, 14,  87,  0,   0,   253, 95,
    228, 227, 8,   162, 161, 10,  155, 0,   30,  159, 161, 11,  14,  51,  0,   0,   161, 12,  228, 161, 14,  155, 0,
    30,  159, 161, 16,  200, 5,   2,   14,  49,  0,   0,   82,  14,  5,   0,   0,   82,  14,  41,  0,   0,   82,  14,
    5,   0,   0,   82,  162, 161, 18,  14,  33,  0,   0,   82,  14,  5,   0,   0,   82,  162, 200, 7,   130, 95,  227,
    12,  162, 195, 1,   0,   0,   0,   0,   161, 21,  13,  175, 0,   33,  0,   195, 0,   0,   0,   0,   0,   218, 14,
    51,  0,   0,   82,  14,  7,   0,   0,   82,  14,  43,  0,   0,   82,  14,  7,   0,   0,   82,  2,   236, 1,   95,
    162, 161, 23,  14,  51,  0,   0,   95,  95,  95,  95,  228, 14,  87,  0,   0,   253, 227, 16,  228, 162, 161, 25,
    14,  35,  0,   0,   82,  14,  7,   0,   0,   82,  95,  95,  162, 161, 27,  147, 0,   30,  159, 228, 74,  227, 20,
    162, 147, 0,   30,  159, 227, 21,  162, 147, 0,   30,  228, 161, 30,  64,  161, 31,  56,  161, 32,  48,  161, 36,
    13,  172, 0,   33,  0,   72,  218, 14,  65,  0,   0,   253, 228, 177, 3,   162, 145, 0,   30,  200, 3,   130, 161,
    40,  14,  39,  0,   0,   95,  95,  228, 82,  14,  31,  0,   0,   82,  228, 161, 42,  145, 0,   30,  159, 255, 0};

u8 g_AreaScript14_8[AREA040_SCRIPT_14_8_BYTES] = {
    13,  0,   0,   0,  0,   72,  130, 161, 1,   13,  181, 128, 34, 128, 131, 76,  77,  95,  227, 4,   162, 14,  43,
    0,   0,   161, 4,  228, 161, 6,   155, 0,   30,  159, 161, 8,  155, 0,   30,  159, 161, 10,  155, 0,   30,  159,
    161, 11,  14,  43, 0,   0,   161, 12,  228, 161, 14,  155, 0,  30,  159, 161, 16,  200, 1,   130, 161, 17,  14,
    45,  0,   0,   82, 14,  1,   0,   0,   82,  14,  37,  0,   0,  82,  14,  1,   0,   0,   82,  162, 161, 19,  200,
    7,   2,   161, 20, 195, 1,   0,   0,   0,   0,   161, 21,  13, 175, 0,   34,  0,   195, 0,   0,   0,   0,   0,
    218, 155, 0,   30, 159, 161, 23,  14,  43,  0,   0,   95,  95, 95,  95,  228, 161, 27,  147, 0,   30,  159, 161,
    29,  147, 0,   30, 161, 30,  64,  161, 31,  56,  161, 32,  48, 161, 36,  13,  172, 0,   36,  0,   40,  14,  89,
    0,   0,   161, 37, 14,  90,  0,   0,   253, 228, 162, 161, 39, 32,  161, 40,  14,  46,  0,   0,   95,  95,  228,
    82,  14,  30,  0,  0,   82,  228, 82,  162, 161, 42,  145, 0,  30,  159, 162, 255, 0,   0,   0};

u8 g_AreaScript14_9[AREA040_SCRIPT_14_9_BYTES] = {
    13,  172, 0,   33,  0,   72,  161, 3,   149, 0,   40,  159, 227, 5,   162, 161, 5,   200, 3,   130, 227, 6,
    162, 161, 7,   152, 0,   40,  159, 227, 7,   162, 161, 9,   14,  76,  0,   0,   253, 95,  162, 227, 9,   95,
    162, 161, 13,  146, 0,   40,  159, 162, 227, 11,  162, 161, 20,  195, 1,   0,   0,   0,   0,   161, 21,  13,
    173, 0,   33,  0,   228, 195, 0,   0,   0,   0,   0,   161, 22,  14,  31,  0,   0,   82,  14,  3,   0,   0,
    82,  227, 15,  162, 161, 24,  146, 0,   40,  159, 227, 17,  162, 161, 26,  14,  11,  0,   1,   73,  40,  228,
    149, 0,   40,  159, 227, 18,  14,  11,  0,   1,   73,  40,  228, 147, 0,   40,  159, 14,  75,  0,   1,   227,
    19,  162, 161, 28,  228, 161, 29,  50,  162, 50,  162, 46,  162, 200, 0,   2,   227, 22,  200, 5,   2,   14,
    54,  0,   0,   227, 23,  162, 161, 34,  228, 48,  80,  40,  80,  44,  162, 44,  161, 36,  13,  183, 0,   34,
    0,   72,  161, 38,  242, 7,   18,  162, 227, 24,  162, 161, 41,  14,  43,  0,   0,   82,  14,  7,   0,   0,
    82,  14,  51,  0,   0,   82,  14,  7,   0,   0,   82,  2,   236, 1,   227, 25,  162, 255};

u8 g_AreaScript14_10[AREA040_SCRIPT_14_10_BYTES] = {13,  172, 0, 33,  0,   40, 147, 0,   30, 159, 14,  39, 0, 0,
                                                    162, 161, 2, 228, 161, 3,  32,  161, 4,  24,  255, 0,  0, 0};

u8 g_AreaScript14_11[AREA040_SCRIPT_14_11_BYTES] = {13, 172, 0,   36, 0,   32,  147, 0,  30,  159, 14, 46,
                                                    0,  0,   161, 2,  228, 161, 4,   24, 255, 0,   0,  0};

u8 g_AreaScript14_12[AREA040_SCRIPT_14_12_BYTES] = {13, 174, 0,  34,  0,   72,  161, 1,   227, 26, 162,
                                                    16, 81,  28, 162, 18,  74,  162, 64,  80,  56, 80,
                                                    14, 80,  0,  0,   253, 227, 27,  162, 255, 0};

u8 g_AreaScript14_13[AREA040_SCRIPT_14_13_BYTES] = {
    13, 172, 0,   33,  0, 24,  161, 1,   147, 0,   30, 159, 162, 161, 3,  147, 0, 30, 159, 162, 161, 5,   146, 0,
    30, 159, 162, 161, 7, 200, 5,   130, 95,  162, 14, 33,  0,   0,   82, 14,  5, 0,  0,   82,  162, 161, 0,   239};

u8 g_AreaScript14_14[AREA040_SCRIPT_14_14_BYTES] = {13,  172, 0,   36, 0,  24,  161, 1, 147, 0,  30, 159,
                                                    161, 3,   147, 0,  30, 159, 161, 8, 14,  29, 0,  0,
                                                    82,  14,  1,   0,  0,  82,  161, 0, 239, 0,  0,  0};

u8 g_AreaScript14_15[AREA040_SCRIPT_14_15_BYTES] = {
    13,  172, 0,   31,  0,  56,  218, 14, 77, 0,  0,   253, 227, 31,  95,  95,  95,  95,  162, 161, 2,
    227, 32,  149, 0,   40, 238, 14,  78, 0,  0,  159, 227, 33,  95,  95,  162, 161, 4,   227, 34,  147,
    0,   40,  228, 159, 14, 33,  0,   0,  82, 14, 5,   0,   0,   82,  2,   246, 2,   227, 35,  162, 161,
    6,   14,  33,  0,   0,  82,  14,  5,  0,  0,  82,  227, 36,  162, 161, 10,  227, 37,  160, 0,   239};

u8 g_AreaScript14_16[AREA040_SCRIPT_14_16_BYTES] = {130, 13, 146, 0, 31, 0, 40, 131, 133, 160, 99, 239};

u8 g_AreaScript14_17[AREA040_SCRIPT_14_17_BYTES] = {130, 13, 145, 0, 30, 0, 40, 222, 1, 131, 95, 95, 239, 0, 0, 0};

u8 g_AreaScript14_18[AREA040_SCRIPT_14_18_BYTES] = {130, 13, 145, 0, 32, 0, 40, 222, 1, 131, 95, 95, 239, 0, 0, 0};

u8* g_AreaScripts14[AREA040_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3,  g_AreaScript14_4,
    g_AreaScript14_5,  g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9,
    g_AreaScript14_10, g_AreaScript14_11, g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14,
    g_AreaScript14_15, g_AreaScript14_16, g_AreaScript14_17, g_AreaScript14_18};

u8 g_AreaCameraScript0[AREA040_CAMERA_SCRIPT_0_BYTES] = {232, 2,   161, 1,  75, 19,  161, 5,
                                                         13,  175, 0,   33, 0,  131, 239, 0};

u8 g_AreaCameraScript1[AREA040_CAMERA_SCRIPT_1_BYTES] = {232, 2, 242, 3, 30, 162, 239, 0};

u8* g_AreaCameraScripts[AREA040_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0, g_AreaCameraScript1};

PanelPiece g_AreaDefTarget0[AREA040_DEF_TARGET_0_COUNT] = {
    {3,
     {{-128, -128, 0}, {128, -128, 0}, {-128, -128, -64}, {128, -128, -64}},
     {0, -ONE, 0},
     {0xF79F, 0xF781, 0xF09F, 0xF081}},
    {3,
     {{128, 128, 0}, {-128, 128, 0}, {128, 128, -64}, {-128, 128, -64}},
     {0, ONE, 0},
     {0xF79F, 0xF781, 0xF09F, 0xF081}},
    {3,
     {{128, 128, 0}, {128, 128, -64}, {128, -128, 0}, {128, -128, -64}},
     {ONE, 0, 0},
     {0xF781, 0xF081, 0xF79F, 0xF09F}},
    {3,
     {{-128, 128, 0}, {-128, -128, 0}, {-128, 128, -64}, {-128, -128, -64}},
     {-ONE, 0, 0},
     {0xF79F, 0xF780, 0xF09F, 0xF080}},
    {3,
     {{-128, 128, -64}, {-128, -128, -64}, {128, 128, -64}, {128, -128, -64}},
     {0, 0, -ONE},
     {0xD09F, 0xEF9F, 0xD080, 0xEF80}},
};

PanelPiece g_AreaDefTarget1[AREA040_DEF_TARGET_1_COUNT] = {
    {7,
     {{-32, -32, 32}, {32, -32, 32}, {-32, -32, -32}, {32, -32, -32}},
     {0, -ONE, 0},
     {0xC61F, 0xC608, 0xAF1F, 0xAF08}                                                                               },
    {7, {{32, -32, 32}, {-32, -32, 32}, {32, 32, 32}, {-32, 32, 32}},  {0, 0, ONE}, {0xAF20, 0xAF36, 0xC620, 0xC636}},
    {7, {{32, -32, 32}, {32, 32, 32}, {32, -32, -32}, {32, 32, -32}},  {ONE, 0, 0}, {0xC54D, 0xC539, 0xAF4D, 0xAF39}},
    {7,
     {{-32, -32, 32}, {-32, -32, -32}, {-32, 32, 32}, {-32, 32, -32}},
     {-ONE, 0, 0},
     {0xC638, 0xAF38, 0xC64E, 0xAF4E}                                                                               },
    {7,
     {{-32, -32, -32}, {32, -32, -32}, {-32, 32, -32}, {32, 32, -32}},
     {0, 0, -ONE},
     {0xC636, 0xC620, 0xAF36, 0xAF20}                                                                               },
    {7, {{-32, 32, 32}, {-32, 32, -32}, {32, 32, 32}, {32, 32, -32}},  {0, ONE, 0}, {0xAF1F, 0xC61F, 0xAF08, 0xC608}},
};

PanelPiece g_AreaDefTarget2[AREA040_DEF_TARGET_2_COUNT] = {
    {7,
     {{-32, -32, 32}, {32, -32, 32}, {-32, -32, -32}, {32, -32, -32}},
     {0, -ONE, 0},
     {0xC64D, 0xC639, 0xB04D, 0xB039}                                                                               },
    {7, {{32, -32, 32}, {-32, -32, 32}, {32, 32, 32}, {-32, 32, 32}},  {0, 0, ONE}, {0xC509, 0xAF09, 0xC51D, 0xAF1D}},
    {7, {{32, -32, 32}, {32, 32, 32}, {32, -32, -32}, {32, 32, -32}},  {ONE, 0, 0}, {0xC64D, 0xC639, 0xB04D, 0xB039}},
    {7,
     {{-32, -32, 32}, {-32, -32, -32}, {-32, 32, 32}, {-32, 32, -32}},
     {-ONE, 0, 0},
     {0xC521, 0xAF21, 0xC535, 0xAF35}                                                                               },
    {7,
     {{-32, -32, -32}, {32, -32, -32}, {-32, 32, -32}, {32, 32, -32}},
     {0, 0, -ONE},
     {0xC51E, 0xC509, 0xAF1E, 0xAF09}                                                                               },
    {7, {{-32, 32, 32}, {-32, 32, -32}, {32, 32, 32}, {32, 32, -32}},  {0, ONE, 0}, {0xC521, 0xAF21, 0xC535, 0xAF35}},
};

PanelPiece g_AreaDefTarget3[AREA040_DEF_TARGET_3_COUNT] = {
    {7,
     {{-32, -32, 32}, {32, -32, 32}, {-32, -32, -32}, {32, -32, -32}},
     {0, -ONE, 0},
     {0xC61D, 0xC60A, 0xAF1D, 0xAF0A}                                                                               },
    {7, {{32, -32, 32}, {-32, -32, 32}, {32, 32, 32}, {-32, 32, 32}},  {0, 0, ONE}, {0xB01E, 0xC61E, 0xB00A, 0xC60A}},
    {7, {{32, -32, 32}, {32, 32, 32}, {32, -32, -32}, {32, 32, -32}},  {ONE, 0, 0}, {0xC636, 0xC622, 0xAF36, 0xAF22}},
    {7,
     {{-32, -32, 32}, {-32, -32, -32}, {-32, 32, 32}, {-32, 32, -32}},
     {-ONE, 0, 0},
     {0xC63A, 0xAF3A, 0xC64D, 0xAF4D}                                                                               },
    {7,
     {{-32, -32, -32}, {32, -32, -32}, {-32, 32, -32}, {32, 32, -32}},
     {0, 0, -ONE},
     {0xC64E, 0xC639, 0xAF4E, 0xAF39}                                                                               },
    {7, {{-32, 32, 32}, {-32, 32, -32}, {32, 32, 32}, {32, 32, -32}},  {0, ONE, 0}, {0xC622, 0xAF22, 0xC636, 0xAF36}},
};

AreaDefRow g_AreaDefRows[AREA040_DEF_ROWS_COUNT] = {
    {{4, 0, 0, 128}, g_AreaDefTarget0},
    {{6, 1, 0, 128}, g_AreaDefTarget1},
    {{6, 1, 0, 128}, g_AreaDefTarget2},
    {{6, 1, 0, 128}, g_AreaDefTarget3}
};

u8 g_AreaSetupChain0[AREA040_SETUP_CHAIN_0_BYTES] = {249, 4, 241, 2, 8, 208, 0, 0, 56, 253, 208, 0, 0, 57, 254, 255};

u8 g_AreaSetupChain1[AREA040_SETUP_CHAIN_1_BYTES] = {249, 4, 241, 2, 9, 208, 0, 0, 55, 253, 208, 0, 0, 57, 254, 255};

u8 g_AreaSetupChain2[AREA040_SETUP_CHAIN_2_BYTES] = {249, 4, 241, 2, 10, 208, 0, 0, 54, 253, 208, 0, 0, 57, 254, 255};

u8 g_AreaSetupChain3[AREA040_SETUP_CHAIN_3_BYTES] = {249, 4, 241, 2, 11, 208, 0, 0, 53, 253, 208, 0, 0, 57, 254, 255};

u8* g_AreaSetupLists[AREA040_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2,
                                                   g_AreaSetupChain3};

PORT(const)
Callback g_AreaSteps[AREA040_STEPS_COUNT] = {
    Area_ChoiceSetGateFlag5,   Area_ChoiceSetGateFlag11, Area_ChoiceSetGateFlag10, Area_ChoiceSetGateFlag9,
    Area_ChoiceSetGateFlag8,   Area_AnswerStartPuzzle,   UI_MessageClearRequest,   UI_MessageClear,
    Area_SpawnActorFromRecord, Area_NudgeActorX};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[5],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       19,
                       24,
                       0,
                       0,
                       g_AreaSteps,
                       NULL,
                       &g_AreaSteps[8],
                       Area_PuzzleInitCells};

/* D_801F4960 */
u8 g_AreaMomoTowerPuzzleGrid[AREA040_MOMO_TOWER_PUZZLE_GRID_ROWS][AREA040_MOMO_TOWER_PUZZLE_GRID_BYTES] = {
    {1, 1, 1, 1},
    {1, 0, 1, 0},
    {1, 1, 0, 1},
    {1, 1, 1, 1}
};

/* D_801F4970 */
u8 g_AreaMomoTowerPuzzleActorSpawn[AREA040_MOMO_TOWER_PUZZLE_ACTOR_SPAWN_BYTES] = {
    11, 0, 204, 0, 1, 1, 0, 177, 0, 37, 4, 2, 0, 136, 255, 255, 9, 0, 0, 0};

/* D_801F4984 */
u8 g_AreaMomoTowerPuzzleDpadRemap[AREA040_MOMO_TOWER_PUZZLE_DPAD_REMAP_BYTES] = {0, 3, 6, 3, 12, 0, 6, 0,
                                                                                 9, 9, 0, 0, 12, 0, 0, 0};
