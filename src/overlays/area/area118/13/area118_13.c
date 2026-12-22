#include "area118_13.h"
#include "hooks/viewport.h"
#include "overlays/area/shared/Area_FindTriggerBox.h"

/* area118: the overlay's own code, ahead of the first recurring or proven edge. */

#define AREA118_EXITS_BYTES           288
#define AREA118_UNK_2_C_BYTES         72
#define AREA118_SETUP_STREAM_BYTES    232
#define AREA118_SCRIPT_0_BYTES        4
#define AREA118_SCRIPTS_COUNT         1
#define AREA118_SCRIPT_14_0_BYTES     4
#define AREA118_SCRIPT_14_1_BYTES     4
#define AREA118_SCRIPT_14_2_BYTES     4
#define AREA118_SCRIPT_14_3_BYTES     16
#define AREA118_SCRIPT_14_4_BYTES     12
#define AREA118_SCRIPT_14_5_BYTES     4
#define AREA118_SCRIPT_14_6_BYTES     4
#define AREA118_SCRIPT_14_7_BYTES     12
#define AREA118_SCRIPT_14_8_BYTES     12
#define AREA118_SCRIPT_14_9_BYTES     16
#define AREA118_SCRIPT_14_10_BYTES    4
#define AREA118_SCRIPT_14_11_BYTES    4
#define AREA118_SCRIPT_14_12_BYTES    4
#define AREA118_SCRIPT_14_13_BYTES    20
#define AREA118_SCRIPT_14_14_BYTES    12
#define AREA118_SCRIPT_14_15_BYTES    12
#define AREA118_SCRIPTS_14_COUNT      16
#define AREA118_CAMERA_SCRIPT_0_BYTES 4
#define AREA118_CAMERA_SCRIPTS_COUNT  1
#define AREA118_DEF_TARGET_0_COUNT    28
#define AREA118_DEF_ROWS_COUNT        1
#define AREA118_SETUP_CHAIN_0_BYTES   12
#define AREA118_SETUP_CHAIN_1_BYTES   12
#define AREA118_SETUP_CHAIN_2_BYTES   16
#define AREA118_SETUP_LISTS_COUNT     3
#define AREA118_AREA_SCRIPTS_COUNT    1

/* func_801F2C04 */
MATCH static void Area_FactoryClockUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaFactoryClockModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2C48 */
MATCH void Area_FactoryClockStart(void) {
    g_AreaFactoryClockState = 0;
    SELF(Actor)->header.mode += 1;
}

/* Runs the scene clock while the field is free: a tick every 30 frames (40 in phase 1); 15 ticks step the task. */
/* func_801F2C6C */
MATCH static void Area_FactoryClockTick(void) {
    u16 clock;
    u8  phase;
    u8  frames;
    u8  tick;
    if (g_GameRequest == GAME_REQUEST_MESSAGE) {
        return;
    }
    if (g_GameMode == GAME_MODE_MESSAGE) {
        return;
    }
    if ((u8)g_Game.members[2].u.field.mode.value == 2) {
        return;
    }
    if (g_GameRequest == GAME_REQUEST_MENU) {
        return;
    }
    if (g_GameMode == GAME_MODE_MENU) {
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[FIELD_INPUT_MENU]) != 0) {
        return;
    }

    /* The packed word stays raw: bit-fields write each field back and grow the body. */
    clock  = g_AreaFactoryClockState;
    phase  = clock >> 15;
    frames = (clock & 0x7F00) >> 8;
    tick   = clock;
    frames++;
    if ((phase == 0 && frames >= 30) || (phase != 0 && frames >= 40)) {
        frames = 0;
        tick++;
    }
    clock                   = (phase << 15) | (frames << 8) | tick;
    g_AreaFactoryClockState = clock;
    if ((clock & BYTE_MASK) >= 15) {
        SELF(Actor)->header.mode++;
    }
}

/* func_801F2D78 */
MATCH static void Area_FactoryClockStop(void) {
    if (g_GameRequest != GAME_REQUEST_MESSAGE && g_GameMode != GAME_MODE_MESSAGE &&
        g_Game.members[0].u.field.mode.unsigned_value != 2 && g_GameRequest != GAME_REQUEST_MENU &&
        g_GameMode != GAME_MODE_MENU && (g_PadStates[0].pressed & g_InputMasks[FIELD_INPUT_MENU]) == 0) {
        Game_SetScriptActive();
        g_ScenarioState.sub_step = 5;
        g_ScenarioState.step     = 7;
        Actor_Clear();
    }
}

/* func_801F2E20 */
MATCH static void Area_FactoryPulseUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaFactoryPulseModeHandlers, SELF(Actor)->header.mode);
}

/* func_801F2E64 */
MATCH static void Area_FactoryPulseStart(void) {
    SELF(Actor)->timer           = 0;
    SELF(Actor)->header.mode     = 1;
    g_AreaFactoryPulseShade      = 0xF;
    g_AreaFactoryPulseShadeIndex = 0;
}

/* func_801F2EA0 */
MATCH static void Area_FactoryPulsePulse(void) {
    POLY_G4* prim;

    if (SELF(Actor)->timer++ >= 16) {
        g_AreaFactoryPulseShade = g_AreaFactoryPulseShades[g_AreaFactoryPulseShadeIndex];
        SELF(Actor)->timer      = 0;
        if (g_AreaFactoryPulseShadeIndex++ >= 7) {
            g_AreaFactoryPulseShadeIndex = 0;
        }
    }
    GFX_AddDitheredDrawMode(GFX_LAYER_FIELD_SCENE, GetTPage(TPAGE_DEPTH_15BIT, TPAGE_ABR_SUB, 320, 320) & HALF_MASK);
    prim = GFX_CURSOR(POLY_G4);
    SetPolyG4(prim);
    setRGB0(prim, prim->r1 = g_AreaFactoryPulseShade, prim->g1 = 0, prim->b1 = g_AreaFactoryPulseShade);
    setRGB2(prim, prim->r3 = g_AreaFactoryPulseShade, prim->g3 = 0, prim->b3 = g_AreaFactoryPulseShade);
    setXY4(prim, HOOK_VIEWPORT_LEFT(), 0, HOOK_VIEWPORT_RIGHT(), 0, HOOK_VIEWPORT_LEFT(), 320, HOOK_VIEWPORT_RIGHT(),
           320);
    PSX_SET_SEMI_TRANSPARENT(GFX_CURSOR(POLY_G4));
    GFX_AddPrim(GFX_LAYER_EFFECT_FRONT, sizeof(POLY_G4));
}

/* func_801F3014 */
MATCH static void Area_FactoryGateUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaFactoryGateStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

static void Area_FactoryDrawGate(s32 sample_height);
static void Area_FactoryWallShine(void);
static void Area_FactoryWallWaitSet(void);
static void Area_FactoryDrawWall(s32 tile, s32 height);
static void Area_FactoryDrawWallLine(void);

/* Places the gate at its entry cell and height, marks its two cells closed (0x52) or, once its scene flag is set, open (0xA1), and starts the away step when the party stands in it. */
/* func_801F3058 */
MATCH static void Area_FactoryGateStart(void) {
    Actor* work;
    Actor* cell;
    Actor* gate;
    Actor* actor;
    s32    entry;
    s16    screen_y;
    s32    height;

    work                          = SELF(Actor);
    work->counter                 = COORD_INT(work->pos.y) + 1;
    cell                          = SELF(Actor);
    entry                         = COORD_INT(work->pos.x);
    cell->param.value             = g_AreaFactoryGateFlags[COORD_INT(cell->pos.y)];
    gate                          = SELF(Actor);
    COORD_INT(gate->pos.x)        = g_AreaFactoryGateCells[entry].x;
    COORD_INT(gate->pos.y)        = g_AreaFactoryGateCells[entry].y;
    gate->direction               = entry == 0;
    height                        = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    COORD_INT(SELF(Actor)->pos.z) = -height / 2 - g_AreaFactoryGateHeights[entry];
    SELF(Actor)->sort_key         = g_AreaFactoryGateHeights[entry];
    SELF(Actor)->screen_x         = g_AreaFactoryGateTileOffsets[entry];
    SELF(Actor)->screen_y         = 0;
    if (!SYS_TestFlag(g_Scenario9Flags, SELF(Actor)->param.value)) {
        (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] =
            0x52;
        (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + (SELF(Actor)->direction == FACING_UP_LEFT)) *
                               AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x) + SELF(Actor)->direction] = 0x52;
        SELF(Actor)->header.step                                                                               = 5;
    } else {
        (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] =
            0xA1;
        (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + (SELF(Actor)->direction == FACING_UP_LEFT)) *
                               AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x) + SELF(Actor)->direction] = 0xA1;
        SELF(Actor)->header.step++;
        AREA_ENTRY_CELL_AWAY_STEP(-0x100, 1)
    }
    Area_FactoryDrawGate(0);
}

/* func_801F33A4 */
MATCH static void Area_FactoryGateWait(void) {
    if (g_GameArea.cell_type == 0) {
        if (g_AreaSceneMode == SELF(Actor)->counter) {
            if (g_GameRequest == GAME_REQUEST_IDLE) {
                SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
            }
            SELF(Actor)->header.step = 2;
        }
    }
    if (SELF(Actor)->direction != FACING_UP_LEFT) {
        if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD(COORD_INT(SELF(Actor)->pos.y) + 1) | COORD_HALF)) <=
            COORD_HALF) {
            if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.x))) <= TO_COORD(1) ||
                abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.x) + 1)) <= TO_COORD(1)) {
                if (g_GameRequest == GAME_REQUEST_IDLE) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
                }
                SELF(Actor)->header.step = 2;
            }
        }
    } else {
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) <=
            COORD_HALF) {
            if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y))) <= TO_COORD(1) ||
                abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y) + 1)) <= TO_COORD(1)) {
                if (g_GameRequest == GAME_REQUEST_IDLE) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
                }
                SELF(Actor)->header.step = 2;
            }
        }
    }
    Area_FactoryDrawGate(1);
}

/* func_801F3534 */
MATCH static void Area_FactoryGateLower(void) {
    SELF(Actor)->screen_y -= 0x20;
    if (SELF(Actor)->screen_y < -0xFF) {
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawGate(0);
}

/* func_801F3590 */
MATCH static void Area_FactoryGateOpenWait(void) {
    Actor* work;

    if (g_GameArea.cell_type == 0 && g_AreaSceneMode == SELF(Actor)->counter) {
        return;
    }
    work = SELF(Actor);
    /* FAKE: keeps the work pseudo first in allocation, so the task pointer stays in a1 as retail has it. */
    FAKE_USE(work);
    if (work->direction != 0) {
        if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD(COORD_INT(work->pos.y) + 1) | COORD_HALF)) > TO_COORD(2)) {
            goto advance;
        }
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x))) <= TO_COORD(2)) {
            return;
        }
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x) + 1)) <= TO_COORD(2)) {
            return;
        }
    } else {
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(work->pos.x) + 1) | COORD_HALF)) > TO_COORD(2)) {
            goto advance;
        }
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(work->pos.y))) <= TO_COORD(2)) {
            return;
        }
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(work->pos.y) + 1)) <= TO_COORD(2)) {
            return;
        }
    }
advance:
    work->header.step = 4;
}

/* func_801F36B4 */
MATCH static void Area_FactoryGateRaise(void) {
    u16 count;

    count                 = SELF(Actor)->screen_y + 0x20;
    SELF(Actor)->screen_y = count;
    if ((s16)count >= 0) {
        Area_FactoryGateWait();
        if (SELF(Actor)->header.step == 2) {
            return;
        }
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x01));
        }
        SELF(Actor)->header.step = 1;
    }
    Area_FactoryDrawGate(0);
}

/* func_801F3748 */
MATCH static void Area_FactoryGateClosed(void) {
    if (SYS_TestFlag(g_Scenario9Flags, SELF(Actor)->param.value)) {
        (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] =
            0xA1;
        (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + (SELF(Actor)->direction == FACING_UP_LEFT)) *
                               AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x) + SELF(Actor)->direction] = 0xA1;
        SELF(Actor)->header.step                                                                               = 1;
    }
    Area_FactoryDrawGate(1);
}

/* The tile row the actor's facing picks and the page word Area_ApplyTileToQuad
 * stamps into the quad; the page's low half is the actor's screen x. */
#define AREA118_FLOOR_QUAD_DIRECTION_STEP 0x29
#define AREA118_FLOOR_QUAD_SPRITE_WORD    (0x2650 << 16)

/* Lay the actor's floor quad on the cell: its long side follows the facing, and
 * the flag picks sampled terrain heights over the actor's cached height. */
/* func_801F381C */
MATCH static void Area_FactoryDrawGate(s32 sample_height) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       x;
    s32       y;
    s32       x1;
    s32       y1;

    if ((g_AreaDrawFlags & AREA_DRAW_CELL_LAYERS) == 0) {
        return;
    }
    GFX_ADD_LAYER_DRAW_MODE(GFX_LAYER_FIELD_SCENE, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    if (SELF(Actor)->direction != 0) {
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) | 0x40;
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x7F) << 7) - ((u16)SELF(Actor)->screen_y - 0x40);
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) - ((u16)SELF(Actor)->screen_y + 0x40);
    } else {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) | 0x40;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x7F) << 7) + ((u16)SELF(Actor)->screen_y + 0x40);
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) + (s16)(SELF(Actor)->screen_y - 0x40);
    }
    if (sample_height != 0) {
        x                         = (g_ScratchPadVectors[0].vx + 0x4000) << 9;
        y                         = (g_ScratchPadVectors[0].vy + 0x4000) << 9;
        g_ScratchPadVectors[0].vz = -Area_HeightSample(x, y) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z) - 0x140;
        g_ScratchPadVectors[2].vz = -Area_HeightSample(x, y) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z);
        x1                        = (g_ScratchPadVectors[1].vx + 0x4000) << 9;
        y1                        = (g_ScratchPadVectors[1].vy + 0x4000) << 9;
        g_ScratchPadVectors[1].vz = -Area_HeightSample(x1, y1) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z) - 0x140;
        g_ScratchPadVectors[3].vz = -Area_HeightSample(x1, y1) / 2 - (u16)COORD_INT(SELF(Actor)->pos.z);
    } else {
        g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = (u16)SELF(Actor)->sort_key - 0x140;
        g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = (u16)SELF(Actor)->sort_key;
    }
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad((SELF(Actor)->direction * AREA118_FLOOR_QUAD_DIRECTION_STEP << 16) |
                             AREA118_FLOOR_QUAD_SPRITE_WORD | (s16)SELF(Actor)->screen_x,
                         prim, 1);
    GFX_AddPrim(GFX_LAYER_FIELD_SCENE, sizeof(POLY_FT4));
}

/* func_801F3C10 */
MATCH static void Area_FactoryMirrorGateUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaFactoryMirrorGateStepHandlers, SELF(Actor)->header.step);
}

/* func_801F3C54 */
MATCH static void Area_FactoryMirrorGateStart(void) {
    s32 entry;
    s32 height;
    s32 z;
    s16 screen_y;

    entry                         = COORD_INT(SELF(Actor)->pos.x);
    SELF(Actor)->counter          = 8 - entry;
    SELF(Actor)->param.value      = g_AreaFactoryGateFlags[COORD_INT(SELF(Actor)->pos.y)];
    COORD_INT(SELF(Actor)->pos.x) = g_AreaFactoryGateCells[entry].x;
    COORD_INT(SELF(Actor)->pos.y) = g_AreaFactoryGateCells[entry].y;
    SELF(Actor)->direction        = entry == 0;

    height                        = Area_HeightSample(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    z                             = -height / 2;
    COORD_INT(SELF(Actor)->pos.z) = z - g_AreaFactoryGateHeights[entry];
    SELF(Actor)->sort_key         = g_AreaFactoryGateHeights[entry];
    SELF(Actor)->screen_x         = g_AreaFactoryGateTileOffsets[entry];
    SELF(Actor)->screen_y         = 0;

    (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] = 0x52;
    (g_AreaCellCodes + (COORD_INT(SELF(Actor)->pos.y) + 1) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] =
        0x52;
    SELF(Actor)->header.step++;

    if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD(COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) <= COORD_HALF) {
        if (abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y))) <= TO_COORD(1) ||
            abs(g_Game.members[0].pos.y.fixed - TO_COORD(COORD_INT(SELF(Actor)->pos.y) + 1)) <= TO_COORD(1)) {
            (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] =
                0xA1;
            (g_AreaCellCodes +
             (COORD_INT(SELF(Actor)->pos.y) + 1) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] = 0xA1;
            screen_y                                                                                      = -0x100;
            SELF(Actor)->screen_y                                                                         = screen_y;
            SELF(Actor)->header.step                                                                      = 3;
        }
    }
    Area_FactoryDrawGate(0);
}

/* func_801F3EEC */
MATCH static void Area_FactoryMirrorGateWait(void) {
    if (g_AreaSceneMode == SELF(Actor)->counter) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0x00));
        }
        (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] =
            0xA1;
        (g_AreaCellCodes +
         (COORD_INT(SELF(Actor)->pos.y) + 1) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] = 0xA1;
        SELF(Actor)->header.step                                                                      = 2;
    }
    Area_FactoryDrawGate(1);
}

/* func_801F3FD0 */
MATCH static void Area_FactoryMirrorGateOpenWait(void) {
    if (g_AreaSceneMode != SELF(Actor)->counter) {
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x) + 1) | COORD_HALF)) >
                TO_COORD(2) ||
            (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y))) > TO_COORD(2) &&
             abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y) + 1)) > TO_COORD(2))) {
            (g_AreaCellCodes + COORD_INT(SELF(Actor)->pos.y) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] =
                0x52;
            (g_AreaCellCodes +
             (COORD_INT(SELF(Actor)->pos.y) + 1) * AREA_MAP_BUNDLE->width)[COORD_INT(SELF(Actor)->pos.x)] = 0x52;
            SELF(Actor)->header.step                                                                      = 4;
        }
    }
    Area_FactoryDrawGate(0);
}

/* func_801F410C */
MATCH static void Area_FactoryWallUpdate(void) {
    SYS_DISPATCH_BYTE(g_AreaFactoryWallStepHandlers, SELF(Actor)->header.step);
}

/* func_801F4150 */
MATCH static void Area_FactoryWallStart(void) {
    s16 distance;
    s32 y;

    SELF(Actor)->param.value = COORD_INT(SELF(Actor)->pos.x);
    COORD_SET_INT(SELF(Actor)->pos.x, (s32)g_AreaFactoryWallCells[SELF(Actor)->param.value].x);
    y                             = (s32)g_AreaFactoryWallCells[SELF(Actor)->param.value].y << 16;
    SELF(Actor)->pos.y.fixed      = y;
    distance                      = Area_HeightSample(SELF(Actor)->pos.x.fixed, y);
    COORD_INT(SELF(Actor)->pos.z) = -distance / 2 - g_AreaFactoryWallHeights[SELF(Actor)->param.value];
    SELF(Actor)->param.value++;
    if (SYS_TestFlag(g_Scenario9Flags, g_AreaFactoryWallFlags[SELF(Actor)->param.value]) != 0) {
        SELF(Actor)->header.step++;
        Area_FactoryWallShine();
    } else {
        SELF(Actor)->header.step = 3;
        Area_FactoryWallWaitSet();
    }
}

/* func_801F4278 */
MATCH static void Area_FactoryWallShine(void) {
    u8* flags;

    flags = g_Scenario9Flags;
    if (!SYS_TestFlag(flags, g_AreaFactoryWallFlags[SELF(Actor)->param.value])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawWall(
        SELF(Actor)->param.value + SYS_TestFlag(flags, g_AreaFactoryGateFlags[SELF(Actor)->param.value]) * 4 + 1, 0x40);
    Area_FactoryDrawWallLine();
}

/* func_801F4340 */
MATCH static void Area_FactoryWallSink(void) {
    SELF(Actor)->timer--;
    if (SELF(Actor)->timer == 0) {
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawWall(0, 0x40);
    Area_FactoryDrawWall(SELF(Actor)->param.value +
                             SYS_TestFlag(g_Scenario9Flags, g_AreaFactoryGateFlags[SELF(Actor)->param.value]) * 4 + 1,
                         SELF(Actor)->timer << 3);
    Area_FactoryDrawWallLine();
}

/* func_801F43FC */
MATCH static void Area_FactoryWallWaitSet(void) {
    if (SYS_TestFlag(g_Scenario9Flags, g_AreaFactoryWallFlags[SELF(Actor)->param.value])) {
        SELF(Actor)->timer = 9;
        SELF(Actor)->header.step++;
    }
    Area_FactoryDrawWall(0, 64);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_FadingCellStep.inc.c"

/* func_801F447C */
MATCH static void Area_FactoryWallFlash(void) {
    AREA_FADING_CELL_STEP(g_AreaFactoryGateFlags, Area_FactoryDrawWall, Area_FactoryDrawWallLine);
}

/* Lays the textured quad over the neighbouring cells at the actor's position. */
/* func_801F4634 */
MATCH static void Area_FactoryDrawWall(s32 tile, s32 height) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s32       x;
    s32       y;
    s32       x1;
    s32       y1;
    SVECTOR*  vectors;

    vectors       = g_ScratchPadVectors;
    vectors[0].vx = vectors[1].vx = vectors[2].vx = vectors[3].vx =
        ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) + 0x40;
    vectors[0].vy = vectors[2].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) + height - 8;
    vectors[1].vy = vectors[3].vy = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) - height + 8;
    x                             = (vectors[0].vx + 0x4000) << 9;
    y                             = (vectors[0].vy + 0x4000) << 9;
    vectors[0].vz                 = -Area_HeightSample(x, y) / 2 - COORD_INT(SELF(Actor)->pos.z) - height + 8;
    vectors[2].vz                 = -Area_HeightSample(x, y) / 2 - COORD_INT(SELF(Actor)->pos.z) + height;
    x1                            = (vectors[1].vx + 0x4000) << 9;
    y1                            = (vectors[1].vy + 0x4000) << 9;
    vectors[1].vz                 = -Area_HeightSample(x1, y1) / 2 - COORD_INT(SELF(Actor)->pos.z) - height + 8;
    vectors[3].vz                 = -Area_HeightSample(x1, y1) / 2 - COORD_INT(SELF(Actor)->pos.z) + height;
    prim                          = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    RotTransPers4(&vectors[0], &vectors[1], &vectors[2], &vectors[3], (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2,
                  (s32*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad(((0x2850 << 16) | 0xF3) + tile, prim, 1);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(POLY_FT4));
}

/* Draws the actor's cell outline as a projected line, with its vertex heights
 * lifted off the sampled ground and the actor's stage height. */
/* Area_FactoryDrawWallLine */
/* func_801F48E0 */
MATCH static void Area_FactoryDrawWallLine(void) {
    LINE_F2* prim;
    s32      depth;
    s32      flag;
    s32      shade;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 1, tpage, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
    prim = GFX_CURSOR(LINE_F2);
    SetLineF2(prim);
    PSX_SET_SEMI_TRANSPARENT(prim);
    shade    = (g_FrameCount & 1) << 7;
    prim->b0 = shade;
    prim->g0 = shade;
    prim->r0 = shade;
    g_ScratchPadVectors[0].vz =
        -Area_HeightSample((g_ScratchPadVectors[0].vx + 0x4000) << 9, (g_ScratchPadVectors[0].vy + 0x4000) << 9) / 2 -
        COORD_INT(SELF(Actor)->pos.z) - 60 + (g_FrameCount % 48) * 2;
    g_ScratchPadVectors[1].vz =
        -Area_HeightSample((g_ScratchPadVectors[1].vx + 0x4000) << 9, (g_ScratchPadVectors[1].vy + 0x4000) << 9) / 2 -
        COORD_INT(SELF(Actor)->pos.z) - 60 + (g_FrameCount % 48) * 2;
    RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                  (s32*)&prim->x1, (s32*)g_ScratchPad.screen, &depth, &flag);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(LINE_F2));

    tpage = getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256);
    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, tpage, NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, 1, sizeof(DR_MODE));
}

/* Area_ClaimPartySlot0Type1 */
/* Area_ClaimPartySlot0Type1 */
/* func_801F4B88 */
MATCH static void Area_ClaimPartySlot0Type1(void) {
    Area_ClaimPartyActor(0, g_AreaFactoryPartyClaimScripts, 1);
}

/* D_801F511C */
u8 g_AreaFactoryPulseShades[AREA118_FACTORY_PULSE_SHADES_BYTES] = {47, 63, 79, 95, 111, 95, 79, 63};

/* D_801F5124 */
PORT(const)
Callback g_AreaFactoryClockModeHandlers[AREA118_FACTORY_CLOCK_MODE_HANDLERS_COUNT] = {
    Area_FactoryClockStart, Area_FactoryClockTick, Area_FactoryClockStop};

/* D_801F5130 */
PORT(const)
Callback g_AreaFactoryPulseModeHandlers[AREA118_FACTORY_PULSE_MODE_HANDLERS_COUNT] = {Area_FactoryPulseStart,
                                                                                      Area_FactoryPulsePulse};

/* g_AreaFactoryGateFlags */
/* D_801F5138 */
u8    g_AreaFactoryGateFlags[AREA_FACTORY_GATE_FLAG_COUNT] ALIGNED(4)  = {0x0C, 0x0D, 0x0F, 0x11};
/* g_AreaFactoryGateHeights */
/* D_801F513C */
u16   g_AreaFactoryGateHeights[AREA_FACTORY_GATE_COUNT] ALIGNED(4)     = {0xFE00, 0xFAC0, 0xFC40, 0xFC40,
                                                                          0xFC40, 0xFE00, 0xFF80, 0x0000};
/* g_AreaFactoryGateTileOffsets */
/* D_801F514C */
u16   g_AreaFactoryGateTileOffsets[AREA_FACTORY_GATE_COUNT] ALIGNED(4) = {0x0125, 0x0129, 0x0127, 0x0125,
                                                                          0x0123, 0x0127, 0x0125, 0x0000};
/* D_801F515C */
Cell2 g_AreaFactoryGateCells[AREA_FACTORY_GATE_COUNT] ALIGNED(4)       = {
    {71, 3 },
    {6,  3 },
    {6,  7 },
    {6,  17},
    {6,  27},
    {58, 17},
    {63, 22},
    {0,  0 }
};

/* D_801F516C */
PORT(const)
Callback g_AreaFactoryGateStepHandlers[AREA118_FACTORY_GATE_STEP_HANDLERS_COUNT] = {
    Area_FactoryGateStart,    Area_FactoryGateWait,  Area_FactoryGateLower,
    Area_FactoryGateOpenWait, Area_FactoryGateRaise, Area_FactoryGateClosed};

/* D_801F5184 */
PORT(const)
Callback g_AreaFactoryMirrorGateStepHandlers[AREA118_FACTORY_MIRROR_GATE_STEP_HANDLERS_COUNT] = {
    Area_FactoryMirrorGateStart, Area_FactoryMirrorGateWait, Area_FactoryGateLower, Area_FactoryMirrorGateOpenWait,
    Area_FactoryGateRaise};

/* D_801F5198 */
u8 g_AreaFactoryWallFlags[AREA118_FACTORY_WALL_FLAGS_BYTES] = {0, 12, 13, 15};

/* D_801F519C */
PORT(const)
Callback g_AreaFactoryWallStepHandlers[AREA118_FACTORY_WALL_STEP_HANDLERS_COUNT] = {
    Area_FactoryWallStart, Area_FactoryWallShine, Area_FactoryWallSink, Area_FactoryWallWaitSet, Area_FactoryWallFlash};

/* D_801F51B0 */
Cell2 g_AreaFactoryWallCells[AREA_FACTORY_WALL_COUNT] ALIGNED(4) = {
    {64, 18},
    {59, 13}
};
/* g_AreaFactoryWallHeights */
/* D_801F51B4 */
u16 g_AreaFactoryWallHeights[AREA_FACTORY_WALL_COUNT] ALIGNED(4)              = {0xFEC0, 0xFD40};
/* D_801F51B8 */
u8  g_AreaFactoryPartyClaimScripts[AREA_FACTORY_PARTY_CLAIM_BYTES] ALIGNED(4) = {0x00, 0x00, 0x2C, 0x00, 0x2C, 0x28,
                                                                                 0x14, 0x24, 0x24, 0x00, 0x00, 0x00};

u8 g_AreaExits[AREA118_EXITS_BYTES] = {
    34, 6,  118, 0, 0,   59, 128, 17, 1, 2, 3,  0, 39, 11, 118, 0, 0,   64, 128, 22, 1, 2, 3, 0,
    58, 17, 118, 0, 0,   33, 128, 6,  1, 2, 7,  0, 63, 22, 118, 0, 0,   38, 128, 11, 1, 2, 7, 0,
    60, 24, 118, 0, 128, 37, 0,   94, 0, 2, 5,  0, 37, 93, 118, 0, 128, 60, 0,   23, 0, 2, 1, 0,
    73, 24, 118, 0, 0,   54, 128, 89, 1, 2, 3,  0, 53, 89, 118, 0, 0,   72, 128, 24, 1, 2, 7, 0,
    77, 17, 118, 0, 0,   7,  128, 27, 1, 2, 3,  0, 77, 6,  118, 0, 0,   7,  128, 17, 1, 2, 3, 0,
    71, 3,  119, 0, 128, 81, 0,   76, 0, 2, 1,  0, 52, 80, 118, 0, 0,   15, 0,   24, 1, 3, 7, 0,
    6,  58, 117, 0, 0,   22, 0,   29, 0, 3, 1,  0, 18, 66, 117, 0, 0,   34, 128, 36, 1, 2, 3, 0,
    2,  69, 118, 0, 0,   74, 128, 82, 1, 2, 23, 0, 12, 3,  117, 0, 0,   68, 128, 75, 1, 2, 3, 0,
    6,  3,  119, 0, 0,   88, 128, 65, 1, 2, 7,  0, 6,  7,  119, 0, 0,   88, 128, 69, 1, 2, 7, 0,
    3,  12, 119, 0, 0,   90, 128, 74, 1, 2, 7,  0, 6,  17, 118, 0, 0,   76, 128, 6,  1, 2, 7, 0,
    6,  27, 118, 0, 0,   76, 128, 17, 1, 2, 7,  0, 16, 23, 118, 0, 0,   53, 0,   81, 1, 3, 3, 0,
    15, 8,  117, 0, 0,   2,  128, 21, 1, 2, 3,  0, 75, 82, 118, 0, 0,   3,  128, 69, 1, 2, 3, 0};

u8 g_AreaUnk2C[AREA118_UNK_2_C_BYTES] = {
    29, 5,  1,   2, 1,  128, 0, 0, 64, 9,  1,   2, 1,  128, 0, 0, 67, 9,  1,   2, 76, 14,  0, 0,
    6,  17, 135, 2, 14, 128, 1, 0, 71, 3,  7,   2, 14, 128, 1, 0, 63, 22, 135, 2, 14, 128, 1, 0,
    6,  7,  135, 2, 14, 128, 1, 0, 58, 17, 135, 2, 14, 128, 1, 0, 6,  3,  135, 2, 2,  128, 2, 0};

u8 g_AreaSetupStream[AREA118_SETUP_STREAM_BYTES] = {
    183, 1,   70,  1,   81,  6,   0,   0,   0,   0,   0,   0,   255, 255, 240, 8,   0,   224, 24, 0,   1,  0,
    3,   15,  224, 24,  0,   2,   0,   2,   15,  224, 24,  0,   3,   0,   1,   15,  224, 24,  0,  4,   0,  0,
    15,  254, 240, 8,   2,   240, 0,   9,   224, 24,  0,   5,   0,   2,   79,  224, 24,  0,   6,  0,   1,  79,
    253, 224, 24,  0,   5,   0,   2,   15,  224, 24,  0,   6,   0,   1,   15,  254, 224, 24,  0,  0,   0,  1,
    15,  224, 24,  0,   0,   0,   1,   80,  224, 24,  0,   1,   0,   2,   80,  254, 144, 1,   2,  0,   0,  33,
    0,   12,  81,  16,  2,   0,   0,   244, 0,   246, 9,   240, 8,   4,   16,  0,   183, 0,   1,  1,   5,  58,
    0,   69,  6,   0,   0,   9,   128, 0,   254, 240, 8,   3,   16,  0,   183, 0,   1,   1,   5,  3,   5,  56,
    6,   0,   0,   9,   128, 1,   224, 112, 0,   0,   0,   0,   0,   254, 248, 246, 10,  246, 11, 246, 12, 246,
    13,  246, 14,  246, 15,  240, 8,   4,   16,  0,   183, 0,   1,   1,   5,   58,  0,   69,  6,  0,   0,  9,
    0,   29,  254, 240, 8,   3,   16,  0,   183, 0,   1,   1,   5,   3,   5,   56,  6,   0,   0,  9,   0,  30,
    224, 112, 0,   0,   0,   0,   0,   254, 248, 245, 255, 0};

u8 g_AreaScript0[AREA118_SCRIPT_0_BYTES] = {255, 0, 0, 0};

u8* g_AreaScripts[AREA118_SCRIPTS_COUNT] = {g_AreaScript0};

u8 g_AreaScript14_0[AREA118_SCRIPT_14_0_BYTES] = {131, 0, 1, 2};

u8 g_AreaScript14_1[AREA118_SCRIPT_14_1_BYTES] = {131, 3, 4, 5};

u8 g_AreaScript14_2[AREA118_SCRIPT_14_2_BYTES] = {131, 6, 7, 8};

u8 g_AreaScript14_3[AREA118_SCRIPT_14_3_BYTES] = {3, 5, 7, 128, 9, 10, 11, 0, 3, 5, 7, 128, 9, 10, 11, 0};

u8 g_AreaScript14_4[AREA118_SCRIPT_14_4_BYTES] = {222, 0, 95, 95, 227, 27, 160, 1, 161, 1, 239, 0};

u8 g_AreaScript14_5[AREA118_SCRIPT_14_5_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_6[AREA118_SCRIPT_14_6_BYTES] = {161, 1, 239, 0};

u8 g_AreaScript14_7[AREA118_SCRIPT_14_7_BYTES] = {13, 73, 0, 24, 5, 72, 88, 76, 239, 0, 0, 0};

u8 g_AreaScript14_8[AREA118_SCRIPT_14_8_BYTES] = {13, 73, 0, 24, 5, 72, 95, 76, 239, 0, 0, 0};

u8 g_AreaScript14_9[AREA118_SCRIPT_14_9_BYTES] = {13, 73, 0, 24, 5, 72, 95, 88, 76, 95, 95, 227, 28, 160, 1, 239};

u8 g_AreaScript14_10[AREA118_SCRIPT_14_10_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_11[AREA118_SCRIPT_14_11_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_12[AREA118_SCRIPT_14_12_BYTES] = {161, 99, 239, 0};

u8 g_AreaScript14_13[AREA118_SCRIPT_14_13_BYTES] = {13, 90, 0,  90,  0, 40,  161, 1,   95, 95,
                                                    95, 95, 95, 160, 2, 161, 99,  239, 0,  0};

u8 g_AreaScript14_14[AREA118_SCRIPT_14_14_BYTES] = {13, 90, 0, 90, 0, 40, 161, 99, 239, 0, 0, 0};

u8 g_AreaScript14_15[AREA118_SCRIPT_14_15_BYTES] = {13, 90, 0, 90, 0, 40, 161, 99, 239, 0, 0, 0};

u8* g_AreaScripts14[AREA118_SCRIPTS_14_COUNT] = {
    g_AreaScript14_0,  g_AreaScript14_1,  g_AreaScript14_2,  g_AreaScript14_3, g_AreaScript14_4,  g_AreaScript14_5,
    g_AreaScript14_6,  g_AreaScript14_7,  g_AreaScript14_8,  g_AreaScript14_9, g_AreaScript14_10, g_AreaScript14_11,
    g_AreaScript14_12, g_AreaScript14_13, g_AreaScript14_14, g_AreaScript14_15};

u8 g_AreaCameraScript0[AREA118_CAMERA_SCRIPT_0_BYTES] = {239, 0, 0, 0};

u8* g_AreaCameraScripts[AREA118_CAMERA_SCRIPTS_COUNT] = {g_AreaCameraScript0};

PanelPiece g_AreaDefTarget0[AREA118_DEF_TARGET_0_COUNT] = {
    {9, {{64, 112, 0}, {64, -48, 0}, {64, 64, -112}, {64, 0, -112}},           {-ONE, 10, -10},    {0xF65E, 0xF640, 0xD753, 0xD747}},
    {9, {{-48, 112, 0}, {-48, 64, -112}, {-48, -48, 0}, {-48, 0, -112}},       {ONE, 0, 0},        {0xF65E, 0xD753, 0xF640, 0xD747}},
    {9, {{64, -96, 0}, {64, -48, 0}, {-48, -96, 0}, {-48, -48, 0}},            {0, 0, -ONE},       {0xD478, 0xD483, 0xF078, 0xF083}},
    {9, {{-48, -96, 0}, {-48, -48, 0}, {-64, -96, 0}, {-96, -16, 0}},          {0, 0, -ONE},       {0xF078, 0xF083, 0xF378, 0xFD86}},
    {9, {{64, -96, 0}, {64, -96, 0}, {64, -48, 0}, {96, -16, 0}},              {-188, 111, -4090}, {0xD478, 0xD178, 0xD483, 0xC886}},
    {9,
     {{64, -48, 0}, {96, -16, 0}, {64, 0, -112}, {96, 16, -112}},
     {1537, -3617, -1155},
     {0xAD30, 0xAD21, 0x8C30, 0x8C21}                                                                                              },
    {9,
     {{-48, -48, 0}, {-48, 0, -112}, {-96, -16, 0}, {-96, 16, -112}},
     {-1544, -3612, -1160},
     {0xAD1F, 0x8C1F, 0xAD2E, 0x8C2E}                                                                                              },
    {9,
     {{-48, -48, 0}, {64, -48, 0}, {-48, 0, -112}, {64, 0, -112}},
     {0, -3902, -1246},
     {0xFC76, 0xFC60, 0xD876, 0xD860}                                                                                              },
    {9,
     {{-48, 32, -112}, {-48, 0, -112}, {64, 32, -112}, {64, 0, -112}},
     {0, 0, -ONE},
     {0x9E6F, 0x9E67, 0x7F6F, 0x7F67}                                                                                              },
    {9,
     {{-16, 352, -160}, {-16, 352, -176}, {16, 352, -160}, {16, 352, -176}},
     {0, 4095, -91},
     {0xBE5E, 0xBE56, 0xAF5E, 0xAF56}                                                                                              },
    {9,
     {{96, 64, -112}, {64, 64, -112}, {96, 16, -112}, {64, 0, -112}},
     {0, 0, -ONE},
     {0xC79E, 0xD69E, 0xC794, 0xD690}                                                                                              },
    {9,
     {{-96, 64, -112}, {-96, 16, -112}, {-48, 64, -112}, {-48, 0, -112}},
     {0, 0, -ONE},
     {0xD69E, 0xD695, 0xC79E, 0xC791}                                                                                              },
    {9,
     {{96, 112, 0}, {64, 112, 0}, {96, 64, -112}, {64, 64, -112}},
     {0, 3717, -1721},
     {0xDDAF, 0xDDA0, 0xB7AF, 0xB7A0}                                                                                              },
    {9,
     {{-96, 112, 0}, {-96, 64, -112}, {-48, 112, 0}, {-48, 64, -112}},
     {15, 3712, -1731},
     {0xDDA0, 0xB7A0, 0xDDAF, 0xB7AF}                                                                                              },
    {9, {{96, 112, 0}, {96, 64, -112}, {96, -16, 0}, {96, 16, -112}},          {ONE, 0, 0},        {0xAE1F, 0x9012, 0xAE01, 0x900A}},
    {9,
     {{-96, 112, 0}, {-96, -16, 0}, {-96, 64, -112}, {-96, 16, -112}},
     {-ONE, -12, -4},
     {0xAD1F, 0xAD00, 0x8E13, 0x8E0A}                                                                                              },
    {9,
     {{-16, 288, -192}, {-32, 32, -112}, {16, 288, -192}, {48, 32, -112}},
     {0, -1185, -3921},
     {0x915E, 0x9630, 0x845E, 0x7F30}                                                                                              },
    {9,
     {{-32, 64, -64}, {-32, 32, -112}, {-16, 288, -160}, {-16, 288, -192}},
     {-4083, 292, -140},
     {0xA631, 0x9730, 0x9F5D, 0x975E}                                                                                              },
    {9,
     {{48, 64, -64}, {16, 288, -160}, {48, 32, -112}, {16, 288, -192}},
     {4079, 372, 0},
     {0xA632, 0x9F5D, 0x9830, 0x985E}                                                                                              },
    {9,
     {{16, 352, -176}, {-16, 352, -176}, {16, 288, -192}, {-16, 288, -192}},
     {0, 769, -4023},
     {0xAF56, 0xBE56, 0xAF47, 0xBE47}                                                                                              },
    {9,
     {{-16, 352, -176}, {-16, 352, -160}, {-16, 288, -192}, {-16, 288, -160}},
     {-ONE, 0, 0},
     {0xC356, 0xC956, 0xBF47, 0xC947}                                                                                              },
    {9,
     {{16, 352, -176}, {16, 288, -192}, {16, 352, -160}, {16, 288, -160}},
     {ONE, 0, 0},
     {0xC356, 0xBF47, 0xC956, 0xC947}                                                                                              },
    {9,
     {{0, 352, -48}, {0, 288, -48}, {0, 352, -160}, {0, 288, -160}},
     {-ONE, -8, 0},
     {0xCE6F, 0xCE60, 0xAF6F, 0xAF60}                                                                                              },
    {9,
     {{64, -96, -48}, {96, -16, -48}, {64, -96, 0}, {96, -16, 0}},
     {3695, -1768, 14},
     {0xE09F, 0xE088, 0xEF9F, 0xEF88}                                                                                              },
    {9,
     {{-64, -96, -32}, {-96, -16, -48}, {-64, -96, 0}, {-96, -16, 0}},
     {-3709, -1737, 29},
     {0xE088, 0xE09F, 0xEE88, 0xEE9F}                                                                                              },
    {9,
     {{-48, 96, 0}, {-48, 32, -112}, {64, 96, 0}, {64, 32, -112}},
     {0, 3685, -1788},
     {0xF528, 0xCF28, 0xF53E, 0xCF3E}                                                                                              },
    {9, {{-48, 112, 0}, {-48, 96, 0}, {64, 112, 0}, {64, 96, 0}},              {0, 0, -ONE},       {0xD657, 0xCF57, 0xD640, 0xCF40}},
    {9,
     {{-48, -96, -32}, {48, -96, -32}, {-48, -96, 0}, {64, -96, 0}},
     {0, -ONE, 36},
     {0xE0CF, 0xE0A8, 0xEFCF, 0xEFA8}                                                                                              },
};

AreaDefRow g_AreaDefRows[AREA118_DEF_ROWS_COUNT] = {
    {{28, 0, 1, 128}, g_AreaDefTarget0}
};

u8 g_AreaSetupChain0[AREA118_SETUP_CHAIN_0_BYTES] = {208, 0, 0, 29, 208, 8, 128, 7, 255, 0, 0, 0};

u8 g_AreaSetupChain1[AREA118_SETUP_CHAIN_1_BYTES] = {208, 0, 0, 30, 208, 8, 128, 9, 255, 0, 0, 0};

u8 g_AreaSetupChain2[AREA118_SETUP_CHAIN_2_BYTES] = {241, 2, 29, 208, 0, 0, 14, 253, 208, 0, 0, 31, 254, 255, 0, 0};

u8* g_AreaSetupLists[AREA118_SETUP_LISTS_COUNT] = {g_AreaSetupChain0, g_AreaSetupChain1, g_AreaSetupChain2};

PORT(const) Callback g_AreaAreaScripts[AREA118_AREA_SCRIPTS_COUNT] = {Area_ClaimPartySlot0Type1};

/* D_801F5994 */
FlaggedTriggerBox g_AreaFactoryTriggerBoxes[AREA_FACTORY_TRIGGER_BOX_COUNT] ALIGNED(4) = {
    {13, 68, 14, 70, 1, 133}
};

AreaLoad g_AreaLoad = {g_AreaSetupStream,
                       g_AreaSetupLists,
                       g_AreaDefRows,
                       NULL,
                       g_AreaScripts,
                       g_AreaScripts14,
                       &g_AreaScripts14[4],
                       g_AreaCameraScripts,
                       g_AreaExits,
                       NULL,
                       NULL,
                       g_AreaUnk2C,
                       23,
                       8,
                       0,
                       0,
                       NULL,
                       NULL,
                       g_AreaAreaScripts,
                       NULL};

/* D_801F59E0 */
u8 g_AreaFactorySwitchTriggers[AREA_FACTORY_SWITCH_TRIGGER_BYTES] ALIGNED(4) = {0x0B, 0x46, 0x01, 0x85};
/* g_AreaFactoryClockState */
/* D_801F59E4 */
u16 g_AreaFactoryClockState     ALIGNED(4)                                   = 0;
/* g_AreaFactoryPulseShadeIndex */
/* D_801F59E8 */
u8 g_AreaFactoryPulseShadeIndex ALIGNED(4)                                   = 0;
/* g_AreaFactoryPulseShade */
/* D_801F59EC */
u8 g_AreaFactoryPulseShade      ALIGNED(4)                                   = 0;

#include "overlays/area/shared/Area_TriggerWalkSync.inc.c"

/* func_801F4C08 */
MATCH static u8 Area_FactoryFindTriggerBox(u8 member) {
    AREA_FIND_FLAGGED_TRIGGER_BOX_DO(member, g_AreaFactoryTriggerBoxes, 0);
}

/* func_801F4CD0 */
MATCH void Area_FactoryTriggerWalkSync(void) {
    AREA_TRIGGER_WALK_SYNC_FLAGGED_BOX(Area_FactoryFindTriggerBox, g_AreaFactoryTriggerBoxes);
}

/* func_801F502C */
MATCH s32 Area_FactorySwitchHook(s32 x, s32 y) {
    AREA_TOGGLE_TRIGGER_SWITCH(x, y, g_AreaFactorySwitchTriggers, (g_AreaFactorySwitchTriggers + 1),
                               (g_AreaFactorySwitchTriggers + 2), (g_AreaFactorySwitchTriggers + 3));
}
