/* The party field walk by pad steps and the floor damage run and blink. */
#include "engine/game/00/game_00.h"

#define PARTY_WALK_CELL_3_COUNT 3
#define PARTY_WALK_CELL_5_COUNT 5

static s32 Party_IsStepTooHighRead(s32 x, s32 y);

static s32 Party_GetWalkTypeWide(void);

static s32 Party_GetWalkTypeSingle(void);

static u8   Party_EvalWalkCells3(u8 cell0, u8 cell1, s8 cell2);
static s32  Party_MapSpecialCellAction(s32 selector);
static bool Party_ResolveBlockedFacing(void);
static bool Party_IsLedgeFacingMatch(s32 command);

/* func_801B91CC */
/* Runs the floor damage sub-step the actor's unk_03 selects. */
/* func_801B91CC */
MATCH void Party_FloorDamageRun(void) {
    g_PartyFloorDamageStepHandlers[SELF(Actor)->vars[0]]();
}

/* func_801B9210 */
/* Applies the floor damage, knocks the actor back a step and starts the blink. */
/* func_801B9210 */
MATCH void Party_FloorDamageStart(void) {
    u8  saved;
    u8  mode;
    s32 v;

    if (SELF(Actor)->tint.rgb.flags != 0) {
        GFX_PaletteLoad((GAME_PALETTE_STAGE + (SELF(Actor)->vars[2] << 6)), 0);
        SELF(Actor)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(Actor)->tint.rgb.flags = 0;
        ACTOR_CLEAR_TINT();
    }
    SELF(Actor)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    if ((SELF(Actor)->pos.x.fixed & 0x7FFF) != 0 || (SELF(Actor)->pos.y.fixed & 0x7FFF) != 0) {
        SELF(Actor)->pos.x.fixed = (SELF(Actor)->pos.x.fixed + 0x4800) & ~0x7FFF;
        SELF(Actor)->pos.y.fixed = (SELF(Actor)->pos.y.fixed + 0x4800) & ~0x7FFF;
        COORD_INT(SELF(Actor)->pos.z) =
            Area_HeightReadStep(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->direction);
        if (SELF(Actor)->vars[2] == 0) {
            v                           = SELF(Actor)->pos.x.fixed;
            g_AreaCamera.scroll_x.fixed = v;
            v                           = SELF(Actor)->pos.y.fixed;
            g_AreaCamera.scroll_y.fixed = v;
            Area_InitMapRenderer();
        }
    }
    saved                  = SELF(Actor)->direction;
    SELF(Actor)->direction = saved ^ 0x4;
    mode                   = Party_GetWalkType();
    if (mode == 1 || mode == 3) {
        if ((Area_GetActorFacingStepX() << 24) != 0) {
            SELF(Actor)->timer = 0;
            Actor_ClearVelocity();
        } else {
            Area_RunWalk();
            SELF(Actor)->timer--;
            Actor_Move();
        }
    } else {
        Actor_ClearVelocity();
    }
    Party_FloorDamageApply(SELF(Actor)->param.value);
    SELF(Actor)->direction = saved;
    SELF(Actor)->counter   = 8;
    Script_Request(SELF(Actor)->direction);
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 8));
    SELF(Actor)->vars[0]++;
}

/* func_801B9478 */
/* Blinks the actor for eight frames, then returns it to mode 1. */
/* func_801B9478 */
MATCH void Party_FloorDamageBlink(void) {
    Actor* work;
    Actor* flag_work;
    u8     countdown;

    if (SELF(Actor)->timer != 0) {
        Actor_Move();
        work        = SELF(Actor);
        work->timer = (work->timer - 1);
        if (SELF(Actor)->timer == 0) {
            Actor_ClearVelocity();
        }
    }
    work      = SELF(Actor);
    countdown = work->counter;
    if (countdown != 0) {
        work->counter = (countdown - 1);
        flag_work     = SELF(Actor);
        if (flag_work->counter & 0x1) {
            flag_work->header.flags = (flag_work->header.flags & ~ACTOR_FLAG_HIDDEN);
            return;
        }
        flag_work->header.flags = (flag_work->header.flags | ACTOR_FLAG_HIDDEN);
        return;
    }
    work->header.flags       = (work->header.flags & ~ACTOR_FLAG_HIDDEN);
    SELF(Actor)->header.mode = 1;
    SELF(Actor)->header.step = 0;
    SELF(Actor)->vars[0]     = PARTY_FLOOR_DAMAGE_STEP_START;
}

/* func_801B9598 */
MATCH s32 Party_GetWalkType(void) {
    s32 result;

    if (SELF(Actor)->voice_flags.scene_flag == 0) {
        result = Party_GetWalkTypeSingle();
    } else {
        result = Party_GetWalkTypeWide();
    }
    return result & BYTE_MASK;
}

#define STEP_TILE_X(n) ((((s16)COORD_INT(SELF(Actor)->pos.x) + (n)) << 0x10) >> 1)
#define PAD_FLAG       g_ScratchPad.cells.bytes[0]
#define PAD_A          g_ScratchPad.cells.bytes[8]
#define PAD_B          g_ScratchPad.cells.bytes[9]
#define PAD_C          g_ScratchPad.cells.bytes[10]
#define WDIR           SELF(Actor)->direction

/* func_801B95E0 */
MATCH static s32 Party_GetWalkTypeSingle(void) {
    s16 x;
    s16 y;
    s16 y_arg;
    u8  dir;
    s16 height;
    /* FAKE: retail's frame leaves sp+16..47 unused, between the argument area and the saved registers. */
    FAKE_STACK_PADS(s32, 8);

    if (g_Game.flags & 0x400) {
        return 1;
    }
    dir = WDIR;
    if (COORD_FRAC(SELF(Actor)->pos.x) != 0 && COORD_FRAC(SELF(Actor)->pos.y) != 0) {
        return 1;
    }
    x     = COORD_INT(SELF(Actor)->pos.x) + (s8)g_FacingCellSteps[WDIR].x;
    y_arg = y = COORD_INT(SELF(Actor)->pos.y) + (s8)g_FacingCellSteps[WDIR].y;
    Area_CheckWalkCells(x, y_arg);

    if (!(WDIR & AREA_LOAD_FLAG_WORLD_MAP)) {
        if (COORD_FRAC(SELF(Actor)->pos.x) == 0) {
            if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
                g_ScratchPad.cells.bytes[8] = Party_EvalWalkCells3(1, 2, 3);
                g_ScratchPad.cells.bytes[9] = Party_EvalWalkCells3(2, 0, 0);
                PAD_C                       = Party_EvalWalkCells3(3, 0, 0);
                if (g_ScratchPad.cells.bytes[8] == AREA_CELL_LADDER) {
                    return 6;
                }
                {
                    if (g_ScratchPad.cells.bytes[8] == AREA_CELL_SOLID ||
                        g_ScratchPad.cells.bytes[8] == AREA_CELL_SPLIT_LAYER) {
                        if ((g_ScratchPad.cells.words[2] & 0xFFFF00) == 0x101000) {
                            return 0;
                        }
                        if (g_ScratchPad.cells.bytes[9] == AREA_CELL_SOLID) {
                            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                        } else if (PAD_C == AREA_CELL_SOLID) {
                            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                        } else {
                            SELF(Actor)->direction = (WDIR + 1) & 7;
                        }
                    }
                    if (!(g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP)) {
                        if ((PAD_B & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT && (WDIR == 1 || WDIR == 5)) {
                            return Party_MapSpecialCellAction(9) & BYTE_MASK;
                        }
                        if ((PAD_C & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT && (WDIR == 3 || WDIR == 7)) {
                            return Party_MapSpecialCellAction(0xA) & BYTE_MASK;
                        }
                        if ((PAD_B & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                            WDIR = dir;
                            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                            return Party_MapSpecialCellAction(9) & BYTE_MASK;
                        }
                        if ((PAD_C & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                            WDIR = dir;
                            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                            return Party_MapSpecialCellAction(0xA) & BYTE_MASK;
                        }
                    }
                    if (!(WDIR & AREA_LOAD_FLAG_WORLD_MAP)) {
                        height = Area_HeightReadStep(STEP_TILE_X(x), y << 0x10, FACING_RIGHT);
                        if (PAD_FLAG != 0 && height >= 0x41) {
                            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                            return 1;
                        }
                        if (!(WDIR & AREA_LOAD_FLAG_WORLD_MAP)) {
                            height = Area_HeightReadStep(
                                x << 0x10, (((s16)COORD_INT(SELF(Actor)->pos.y) + y) << 0x10) >> 1, FACING_UP);
                            if (PAD_FLAG != 0 && height >= 0x41) {
                                Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                                return 1;
                            }
                        }
                    }
                    return 3;
                }
            }
        } else if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
            PAD_A = Party_EvalWalkCells3(2, 4, 0);
            if (PAD_A == AREA_CELL_LEDGE) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                return 7;
            }
            if (PAD_A == AREA_CELL_SOLID || PAD_A == AREA_CELL_SPLIT_LAYER) {
                Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
            }
            if ((PAD_A & AREA_CELL_TYPE_MASK) != AREA_CELL_EXIT) {
                return 3;
            }
            if (!(WDIR & AREA_LOAD_FLAG_WORLD_MAP)) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            }
            return Party_MapSpecialCellAction(8) & BYTE_MASK;
        }
        PAD_A = Party_EvalWalkCells3(3, 5, 0);
        if (PAD_A == AREA_CELL_LEDGE) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
            return 7;
        }
        if (PAD_A == AREA_CELL_LADDER) {
            return 6;
        }
        if (PAD_A == AREA_CELL_SOLID || PAD_A == AREA_CELL_SPLIT_LAYER) {
            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
        }
        if ((PAD_A & AREA_CELL_TYPE_MASK) != AREA_CELL_EXIT) {
            return 3;
        }
        if (!(WDIR & AREA_LOAD_FLAG_WORLD_MAP)) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
        }
        return Party_MapSpecialCellAction(8) & BYTE_MASK;
    }

    if (COORD_FRAC(SELF(Actor)->pos.x) == 0) {
        if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
            PAD_A = Party_EvalWalkCells3(1, 0, 0);
            if (PAD_A == AREA_CELL_LADDER) {
                return 6;
            }
            if (PAD_A == AREA_CELL_SOLID) {
                return 0;
            }
            if ((PAD_A & AREA_CELL_TYPE_MASK) != AREA_CELL_EXIT) {
                return 3;
            }
            return Party_MapSpecialCellAction(8) & BYTE_MASK;
        }
    } else if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
        if (SELF(Actor)->direction & 2) {
            return 3;
        }
        PAD_A = Party_EvalWalkCells3(2, 4, 0);
        if (PAD_A == AREA_CELL_LADDER) {
            return 6;
        }
        if (PAD_A == AREA_CELL_LEDGE) {
            return 7;
        }
        if (PAD_A == AREA_CELL_SPLIT_LAYER) {
            return 0;
        }
        if (PAD_A == AREA_CELL_SOLID) {
            if (Actor_SnapFacingByCells(2, 4, 3, GAME_NONE) & BYTE_MASK) {
                return 0;
            }
            if (Actor_SnapFacingByCells(2, 4, 3, AREA_CELL_LEDGE) & BYTE_MASK) {
                return 0;
            }
            if (Actor_SnapFacingByCells(2, 4, 7, AREA_CELL_EXIT) & BYTE_MASK) {
                return 0;
            }
            if (Actor_SnapFacingByCells(2, 4, 7, 0xA1) & BYTE_MASK) {
                return 0;
            }
            if (Actor_SnapFacingByCells(2, 4, 7, 0xA2) & BYTE_MASK) {
                return 0;
            }
            return (Actor_SnapFacingByCells(2, 4, 7, 0xA3) & BYTE_MASK) == 0;
        }
        if ((PAD_A & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            return Party_MapSpecialCellAction(8) & BYTE_MASK;
        }
        height = Area_HeightReadStep(((((s16)COORD_INT(SELF(Actor)->pos.x) * 2) + 1) << 0x10) >> 1, y_arg << 0x10,
                                     FACING_UP);
        if (PAD_FLAG != 0 && height >= 0x41) {
            WDIR = 7;
            return 1;
        }
        return 3;
    }
    if (!(WDIR & 2)) {
        return 3;
    }
    PAD_A = Party_EvalWalkCells3(3, 5, 0);
    if (PAD_A == AREA_CELL_LADDER) {
        return 6;
    }
    if (PAD_A == AREA_CELL_LEDGE) {
        return 7;
    }
    if (PAD_A == AREA_CELL_SPLIT_LAYER) {
        return 0;
    }
    if (PAD_A == AREA_CELL_SOLID) {
        if (Actor_SnapFacingByCells(3, 5, 5, GAME_NONE) & BYTE_MASK) {
            return 0;
        }
        if (Actor_SnapFacingByCells(3, 5, 5, AREA_CELL_LEDGE) & BYTE_MASK) {
            return 0;
        }
        if (Actor_SnapFacingByCells(3, 5, 1, AREA_CELL_EXIT) & BYTE_MASK) {
            return 0;
        }
        if (Actor_SnapFacingByCells(3, 5, 1, 0xA1) & BYTE_MASK) {
            return 0;
        }
        if (Actor_SnapFacingByCells(3, 5, 1, 0xA2) & BYTE_MASK) {
            return 0;
        }
        return -((Actor_SnapFacingByCells(3, 5, 1, 0xA3) & BYTE_MASK) == 0) & 3;
    }
    if ((PAD_A & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
        return Party_MapSpecialCellAction(8) & BYTE_MASK;
    }
    height = Area_HeightReadStep(x << 0x10, ((((s16)COORD_INT(SELF(Actor)->pos.y) * 2) + 1) << 0x10) >> 1, FACING_UP);
    if (PAD_FLAG != 0 && height >= 0x41) {
        WDIR = 1;
        return 1;
    }
    return 3;
}

/* func_801B9F08 */
MATCH static u8 Party_EvalWalkCells3(u8 cell0, u8 cell1, s8 cell2) {
    u8  cells[PARTY_WALK_CELL_3_COUNT];
    s32 count;
    u8* pos;
    u8* end;
    s32 index;
    s32 inner;

    cells[0] = cell0;
    cells[1] = cell1;
    cells[2] = cell2;

    count = 0;
    pos   = cells;
    end   = cells + 3;
    do {
        if (*pos == 0) {
            goto done;
        }
        pos++;
        count++;
    } while ((sptr)pos < (sptr)end);
done:

    for (index = 0; index < (count & BYTE_MASK); index++) {
        cells[index] = g_ScratchPad.cells.bytes[cells[index]];
    }

    if ((count & BYTE_MASK) == 2 && cells[0] == AREA_CELL_LEDGE && cells[1] == cells[0]) {
        return AREA_CELL_LEDGE;
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] == AREA_CELL_LEDGE) {
            cells[index] = GAME_NONE;
        }
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] == GAME_NONE) {
            return AREA_CELL_SOLID;
        }
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] != AREA_CELL_LADDER) {
            break;
        }
    }
    if (index == (count & BYTE_MASK)) {
        return AREA_CELL_LADDER;
    }

    if ((count & 1) != 0) {
        for (index = 0; index < (count & BYTE_MASK); index++) {
            if ((SELF(Actor)->direction & 1) == 0 && cells[index] == 0xA2) {
                return AREA_CELL_SOLID;
            }
            if (cells[index] == 0xA3 || cells[index] == AREA_CELL_EXIT) {
                return AREA_CELL_SOLID;
            }
        }
        if ((count & BYTE_MASK) == 1 && (cells[0] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            return cells[0];
        }
    } else if ((cells[0] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT ||
               (cells[1] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
        if ((cells[0] & BYTE_MASK) == 0xA2 && cells[1] == cells[0]) {
            if ((SELF(Actor)->direction & 1) == 0) {
                return AREA_CELL_SOLID;
            }
            return 0xA2;
        }
        if (cells[0] == 0xA3 && cells[1] == cells[0]) {
            return 0xA3;
        }
        if ((cells[0] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT && (cells[1] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            return 0xA1;
        }
        return AREA_CELL_SOLID;
    }

    if ((count & BYTE_MASK) >= 2U) {
        for (index = 0; index < (count & BYTE_MASK) - 1; index++) {
            if ((cells[index] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER) {
                for (inner = 0; inner < (count & BYTE_MASK); inner++) {
                    if ((cells[inner] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER && cells[index] != cells[inner]) {
                        return AREA_CELL_SPLIT_LAYER;
                    }
                }
                index = (count & BYTE_MASK);
            }
        }
    }
    return 0;
}

/* func_801BA278 */
MATCH static s32 Party_EvalWalkCells5(u8 cell0, u8 cell1, u8 cell2, u8 cell3, u8 cell4) {
    u8  cells[PARTY_WALK_CELL_5_COUNT];
    s32 count;
    u8* pos;
    u8* end;
    s32 index;
    s32 inner;

    cells[0] = cell0;
    cells[1] = cell1;
    cells[2] = cell2;
    cells[3] = cell3;
    cells[4] = cell4;

    count = 0;
    pos   = cells;
    end   = cells + 5;
    do {
        if (*pos == 0) {
            goto done;
        }
        pos++;
        count++;
    } while ((sptr)pos < (sptr)end);
done:

    for (index = 0; index < (count & BYTE_MASK); index++) {
        cells[index] = g_ScratchPad.cells.bytes[cells[index]];
    }

    if ((count & BYTE_MASK) == 2 && cells[0] == AREA_CELL_LEDGE && cells[1] == cells[0]) {
        return AREA_CELL_LEDGE;
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] == AREA_CELL_LEDGE) {
            cells[index] = GAME_NONE;
        }
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] == GAME_NONE) {
            return AREA_CELL_SOLID;
        }
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if (cells[index] != AREA_CELL_LADDER) {
            break;
        }
    }
    if (index == (count & BYTE_MASK)) {
        return AREA_CELL_LADDER;
    }

    if ((count & BYTE_MASK) == 2) {
        if (cells[0] == AREA_CELL_EXIT) {
            return AREA_CELL_SOLID;
        }
        if (cells[1] == AREA_CELL_EXIT) {
            return AREA_CELL_SOLID;
        }
        if (cells[0] == 0xA2 || cells[1] == 0xA2) {
            if ((SELF(Actor)->direction & 0x1) == 0) {
                return AREA_CELL_SOLID;
            }
        }
        if (cells[0] == 0xA3) {
            if (cells[1] == cells[0]) {
                return 0xA3;
            }
            return AREA_CELL_SOLID;
        }
        if ((cells[0] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT || (cells[1] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            if (cells[0] == cells[1]) {
                return cells[0];
            }
            return AREA_CELL_SOLID;
        }
    } else if ((count & BYTE_MASK) == 3) {
        if (cells[0] == 0xA3 || cells[1] == 0xA3 || cells[2] == 0xA3) {
            return AREA_CELL_SOLID;
        }
        if (cells[0] == 0xA2 || cells[1] == 0xA2 || cells[2] == 0xA2) {
            if ((SELF(Actor)->direction & 0x1) == 0) {
                return AREA_CELL_SOLID;
            }
        }
        if ((cells[0] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT || (cells[1] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT ||
            (cells[2] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            if (cells[0] == AREA_CELL_EXIT) {
                cells[0] = 0xA1;
            }
            if (cells[2] == AREA_CELL_EXIT) {
                cells[2] = 0xA1;
            }
            if (cells[0] == cells[1] && cells[0] == cells[2]) {
                return cells[0];
            }
            return AREA_CELL_SOLID;
        }
    } else {
        for (index = 0; index < (count & BYTE_MASK); index++) {
            if ((cells[index] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                return AREA_CELL_SOLID;
            }
        }
    }

    for (index = 0; index < (count & BYTE_MASK); index++) {
        if ((cells[index] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER) {
            inner = index + 1;
            if (inner >= (count & BYTE_MASK)) {
                return 0;
            }
            for (; inner < (count & BYTE_MASK); inner++) {
                if ((cells[inner] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER && cells[index] != cells[inner]) {
                    return AREA_CELL_SPLIT_LAYER;
                }
            }
            return 0;
        }
    }
    return 0;
}

/* func_801BA678 */
MATCH static s32 Party_GetWalkTypeWide(void) {
    s32 cell_x;
    s32 cell_y;
    s32 near_x;
    s32 near_y;
    s32 ahead_x;
    s32 ahead_y;
    s32 dx;
    s32 dy;
    u8  facing;
    u8  dir;
    u8  cell;
    u8  cell_type;
    s16 probe;

    if (g_GameFlags & 0x400) {
        return 1;
    }
    facing = SELF(Actor)->direction;
    if (COORD_FRAC(SELF(Actor)->pos.x) == 0 && COORD_FRAC(SELF(Actor)->pos.y) == 0) {
        return 1;
    }
    switch (g_FacingCellSteps[SELF(Actor)->direction].x) {
        case 1:
            dx = 2;
            break;
        default:
            dx = g_FacingCellSteps[SELF(Actor)->direction].x;
            break;
    }
    switch (g_FacingCellSteps[SELF(Actor)->direction].y) {
        case 1:
            dy = 2;
            break;
        default:
            dy = g_FacingCellSteps[SELF(Actor)->direction].y;
            break;
    }
    ahead_x = (u16)COORD_INT(SELF(Actor)->pos.x) + dx;
    ahead_y = (u16)COORD_INT(SELF(Actor)->pos.y) + dy;
    cell_x  = COORD_INT(SELF(Actor)->pos.x);
    if (g_FacingCellSteps[SELF(Actor)->direction].x != 1) {
        near_x = cell_x;
    } else {
        near_x = cell_x + 1;
    }
    cell_y = COORD_INT(SELF(Actor)->pos.y);
    if (g_FacingCellSteps[SELF(Actor)->direction].y != 1) {
        near_y = cell_y;
    } else {
        near_y = cell_y + 1;
    }
    Area_FillWideWalkCells(ahead_x, ahead_y, near_x, near_y);

    dir = SELF(Actor)->direction;
    if (!(dir & 1)) {
        if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
            if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
                g_ScratchPad.cells.bytes[8]  = Party_EvalWalkCells5(1, 2, 3, 4, 5);
                g_ScratchPad.cells.bytes[9]  = Party_EvalWalkCells5(4, 5, 0, 0, 0);
                cell                         = Party_EvalWalkCells5(2, 3, 0, 0, 0);
                g_ScratchPad.cells.bytes[10] = cell;
                if (g_ScratchPad.cells.bytes[8] == AREA_CELL_LADDER) {
                    return 6;
                }
                if (g_ScratchPad.cells.bytes[9] == AREA_CELL_LEDGE) {
                    Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                    return 7;
                }
                if (cell == AREA_CELL_LEDGE) {
                    Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                    return 7;
                }
                if (Party_ResolveBlockedFacing() & BYTE_MASK) {
                    return 0;
                }
                if ((g_ScratchPad.cells.bytes[9] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT &&
                    (SELF(Actor)->direction == FACING_UP || SELF(Actor)->direction == FACING_DOWN)) {
                    return (u8)Party_MapSpecialCellAction(9);
                }
                if ((g_ScratchPad.cells.bytes[10] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT &&
                    (SELF(Actor)->direction == FACING_RIGHT || SELF(Actor)->direction == FACING_LEFT)) {
                    return (u8)Party_MapSpecialCellAction(10);
                }
                if ((g_ScratchPad.cells.bytes[9] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                    SELF(Actor)->direction = facing;
                    Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
                    return (u8)Party_MapSpecialCellAction(9);
                }
                if ((g_ScratchPad.cells.bytes[10] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                    SELF(Actor)->direction = facing;
                    Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                    return (u8)Party_MapSpecialCellAction(10);
                }
                Area_WalkTurnFromHighStep(ahead_x, ahead_y);
                return 3;
            }
            cell = g_ScratchPad.cells.bytes[8] = Party_EvalWalkCells5(3, 2, 6, 0, 0);
            if (cell == AREA_CELL_LADDER) {
                return 6;
            }
            if (cell == AREA_CELL_SOLID || cell == AREA_CELL_SPLIT_LAYER) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            }
            if ((g_ScratchPad.cells.bytes[8] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                if (!(SELF(Actor)->direction & 1)) {
                    Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
                }
                return (u8)Party_MapSpecialCellAction(8);
            }
            if (SELF(Actor)->direction & 1) {
                return 3;
            }
            probe = ahead_x;
            if (Area_IsStepTooHigh(probe, probe, COORD_INT(SELF(Actor)->pos.y), COORD_INT(SELF(Actor)->pos.y) + 1, 1) &
                BYTE_MASK) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            }
            if (SELF(Actor)->direction & 1) {
                return 3;
            }
            if (Area_IsStepTooHigh(probe, probe, COORD_INT(SELF(Actor)->pos.y), COORD_INT(SELF(Actor)->pos.y) - 1, 1) &
                BYTE_MASK) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            }
            return 3;
        }
        cell = g_ScratchPad.cells.bytes[8] = Party_EvalWalkCells5(5, 4, 7, 0, 0);
        if (cell == AREA_CELL_LADDER) {
            return 6;
        }
        if (cell == AREA_CELL_SOLID || cell == AREA_CELL_SPLIT_LAYER) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
        }
        if ((g_ScratchPad.cells.bytes[8] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            if (!(SELF(Actor)->direction & 1)) {
                Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            }
            return (u8)Party_MapSpecialCellAction(8);
        }
        if (SELF(Actor)->direction & 1) {
            return 3;
        }
        probe = ahead_y;
        if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.x) + 1, probe, probe, 3) &
            BYTE_MASK) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
        }
        if (SELF(Actor)->direction & 1) {
            return 3;
        }
        if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.x) - 1, probe, probe, 3) &
            BYTE_MASK) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
        }
        return 3;
    }

    if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
        if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
            if (dir & 2) {
                g_ScratchPad.cells.bytes[8] = Party_EvalWalkCells5(2, 3, 0, 0, 0);
            } else {
                g_ScratchPad.cells.bytes[8] = Party_EvalWalkCells5(4, 5, 0, 0, 0);
            }
            cell_type = g_ScratchPad.cells.bytes[8];
            if (cell_type == AREA_CELL_LADDER) {
                return 6;
            }
            if (cell_type == AREA_CELL_LEDGE) {
                return 7;
            }
            if (cell_type == AREA_CELL_SOLID || cell_type == AREA_CELL_SPLIT_LAYER) {
                return 0;
            }
            if ((cell_type & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                return (u8)Party_MapSpecialCellAction(8);
            }
            if (SELF(Actor)->direction & 2) {
                probe = ahead_x;
                if (Area_IsStepTooHigh(probe, probe, COORD_INT(SELF(Actor)->pos.y), COORD_INT(SELF(Actor)->pos.y) + 1,
                                       1) &
                    BYTE_MASK) {
                    return 0;
                }
            } else {
                probe = ahead_y;
                if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.x) + 1, probe, probe,
                                       3) &
                    BYTE_MASK) {
                    return 0;
                }
            }
        } else if (dir & 2) {
            g_ScratchPad.cells.bytes[8]  = Party_EvalWalkCells5(3, 2, 6, 0, 0);
            g_ScratchPad.cells.bytes[9]  = Party_EvalWalkCells3(3, 0, 0);
            g_ScratchPad.cells.bytes[10] = Party_EvalWalkCells3(6, 0, 0);
            g_ScratchPad.cells.bytes[11] = Party_EvalWalkCells3(2, 0, 0);
            cell                         = g_ScratchPad.cells.bytes[8];
            if (cell == AREA_CELL_LADDER) {
                return 6;
            }
            if (cell == AREA_CELL_LEDGE) {
                return 7;
            }
            if (cell == AREA_CELL_SPLIT_LAYER || cell == AREA_CELL_SOLID) {
                if (cell == AREA_CELL_SPLIT_LAYER &&
                    (g_ScratchPad.cells.bytes[2] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER) {
                    return 0;
                }
                if (g_ScratchPad.cells.bytes[11] == AREA_CELL_SOLID) {
                    return 0;
                }
                if (Actor_SnapFacingByCells(9, 10, 1, AREA_CELL_SOLID) & BYTE_MASK) {
                    return 0;
                }
                if (g_ScratchPad.cells.bytes[11] == 0xA2) {
                    if (Actor_SnapFacingByCells(9, 10, 5, 0xA2) & BYTE_MASK) {
                        return 0;
                    }
                } else if (Actor_SnapFacingByCells(9, 10, 1, 0xA2) & BYTE_MASK) {
                    return 0;
                }
            }
            if ((g_ScratchPad.cells.bytes[8] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
                return (u8)Party_MapSpecialCellAction(8);
            }
            probe = ahead_x;
            if (Area_IsStepTooHigh(probe, probe, COORD_INT(SELF(Actor)->pos.y), COORD_INT(SELF(Actor)->pos.y) + 1, 1) &
                BYTE_MASK) {
                SELF(Actor)->direction = FACING_UP;
                return 1;
            }
            if (Area_IsStepTooHigh(probe, probe, COORD_INT(SELF(Actor)->pos.y), COORD_INT(SELF(Actor)->pos.y) - 1, 1) &
                BYTE_MASK) {
                SELF(Actor)->direction = FACING_DOWN;
                return 1;
            }
        }
    } else if (!(dir & 2)) {
        g_ScratchPad.cells.bytes[8]  = Party_EvalWalkCells5(5, 4, 7, 0, 0);
        g_ScratchPad.cells.bytes[9]  = Party_EvalWalkCells3(5, 0, 0);
        g_ScratchPad.cells.bytes[10] = Party_EvalWalkCells3(7, 0, 0);
        g_ScratchPad.cells.bytes[11] = Party_EvalWalkCells3(4, 0, 0);
        cell                         = g_ScratchPad.cells.bytes[8];
        if (cell == AREA_CELL_LADDER) {
            return 6;
        }
        if (cell == AREA_CELL_LEDGE) {
            return 7;
        }
        if (cell == AREA_CELL_SPLIT_LAYER || cell == AREA_CELL_SOLID) {
            if (cell == AREA_CELL_SPLIT_LAYER &&
                (g_ScratchPad.cells.bytes[4] & AREA_CELL_TYPE_MASK) == AREA_CELL_SPLIT_LAYER) {
                return 0;
            }
            if (g_ScratchPad.cells.bytes[11] == AREA_CELL_SOLID) {
                return 0;
            }
            if (Actor_SnapFacingByCells(9, 10, 7, AREA_CELL_SOLID) & BYTE_MASK) {
                return 0;
            }
            if (g_ScratchPad.cells.bytes[11] == 0xA2) {
                if (Actor_SnapFacingByCells(9, 10, 3, 0xA2) & BYTE_MASK) {
                    return 0;
                }
            } else if (Actor_SnapFacingByCells(9, 10, 7, 0xA2) & BYTE_MASK) {
                return 0;
            }
        }
        if ((g_ScratchPad.cells.bytes[8] & AREA_CELL_TYPE_MASK) == AREA_CELL_EXIT) {
            return (u8)Party_MapSpecialCellAction(8);
        }
        probe = ahead_y;
        if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.x) + 1, probe, probe, 3) &
            BYTE_MASK) {
            SELF(Actor)->direction = FACING_LEFT;
            return 1;
        }
        if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.x) - 1, probe, probe, 3) &
            BYTE_MASK) {
            SELF(Actor)->direction = FACING_RIGHT;
            return 1;
        }
    }
    return 3;
}

/* The retail code never reads $a0; the caller's argument is a leftover register value kept in the prototype. */
/* func_801BB1B8 */
MATCH static bool Party_ResolveBlockedFacing(void) {
    u8 mode;

    mode = g_ScratchPad.cells.bytes[8];
    if (mode == AREA_CELL_SOLID || mode == AREA_CELL_SPLIT_LAYER) {
        if ((g_ScratchPad.cells.bytes[9] == AREA_CELL_SOLID || g_ScratchPad.cells.bytes[9] == AREA_CELL_SPLIT_LAYER) &&
            (g_ScratchPad.cells.bytes[10] == AREA_CELL_SOLID ||
             g_ScratchPad.cells.bytes[10] == AREA_CELL_SPLIT_LAYER)) {
            return 1;
        }
        if (g_ScratchPad.cells.bytes[9] == AREA_CELL_SOLID || g_ScratchPad.cells.bytes[9] == AREA_CELL_SPLIT_LAYER) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
            return 0;
        }
        if (g_ScratchPad.cells.bytes[10] == AREA_CELL_SOLID || g_ScratchPad.cells.bytes[10] == AREA_CELL_SPLIT_LAYER) {
            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
            return 0;
        }
        SELF(Actor)->direction = (SELF(Actor)->direction + 1) & 0x7;
    }
    return 0;
}

/* func_801BB2B8 */
MATCH s32 Party_ClassifyStepCell(s32 x0, s32 y0, s32 x1, s32 y1) {
    s32    hx0;
    s32    hy0;
    Coord  to_x;
    Coord  to_y;
    s32    code1;
    s32    code2;
    s32    key;
    s32    bit;
    Actor* actor;
    FAKE_REG(s32, mask, "v0"); /* FAKE: keeps the high-half mask in v0. */

    hx0 = TO_COORD((u32)x0);
    hy0 = TO_COORD((u32)y0);
    /* The retail pack preserves each old fraction until the high-half mask clears it. */
#ifdef AVOID_UB
    COORD_FRAC(to_x) = 0;
    COORD_FRAC(to_y) = 0;
#endif
    COORD_INT(to_x) = 0;
    to_x.fixed |= TO_COORD((u32)x1);
    COORD_INT(to_y) = 0;
    to_y.fixed |= TO_COORD((u32)y1);
    mask  = -COORD_ONE;
    actor = (Actor*)g_ScratchPad.self;
    to_x.fixed &= mask;
    to_y.fixed &= mask;

    if ((COORD_FRAC(actor->pos.x) == 0 && actor->voice_flags.scene_flag == 0) ||
        (COORD_FRAC(actor->pos.x) != 0 && actor->voice_flags.scene_flag != 0)) {
        hx0 = (hx0 + to_x.fixed) / 2;
    }
    if ((COORD_FRAC(SELF(Actor)->pos.y) == 0 && SELF(Actor)->voice_flags.scene_flag == 0) ||
        (COORD_FRAC(SELF(Actor)->pos.y) != 0 && SELF(Actor)->voice_flags.scene_flag != 0)) {
        hy0 = (hy0 + to_y.fixed) / 2;
    }

    code1 = AREA_CELL_CODE_S16(x0, y0);
    code2 = AREA_CELL_CODE_S16(x1, y1);
    key   = code1 & AREA_CELL_TYPE_MASK;
    /* FAKE: weight the X and Y coordinates above the cell codes in the saved-register allocation. */
    do {
        FAKE_USE(hx0);
        FAKE_USE(hx0);
        FAKE_USE(hx0);
    } while (0);
    FAKE_USE(hy0);

    switch (key) {
        case AREA_CELL_HAZARD:
            if (SELF(Actor)->vars[2] != 0)
                return GAME_NONE;
        case AREA_CELL_OPEN:
        case AREA_CELL_WALKABLE_60:
        case 0x90:
        case AREA_CELL_LADDER:
        case AREA_CELL_THRESHOLD:
        case 0xD0:
        case 0xE0:
            if ((u8)Party_IsLedgeFacingMatch(code2 & BYTE_MASK))
                return AREA_CELL_LADDER;
            if ((u8)Party_IsStepTooHighRead(hx0, hy0))
                return GAME_NONE;
            return code1 & BYTE_MASK;
        case AREA_CELL_SOLID:
            if ((code1 & BYTE_MASK) == 0x11) {
                if (g_Self == (void*)&g_Game.indicator)
                    bit = g_Game.indicator.param.value & 1;
                else
                    bit = g_GameState->status.field.flags.unsigned_value & 1;
                if (bit != 0)
                    return 0;
            }
        case AREA_CELL_COUNTER:
        case AREA_CELL_BLOCKED_40:
        case AREA_CELL_EXAMINE:
            if ((code1 & BYTE_MASK) == 0x52 && (u8)Party_IsStepTooHighRead(hx0, hy0) == 0)
                return 0;
            return GAME_NONE;
        case AREA_CELL_LEDGE:
            if ((code2 & BYTE_MASK) == key && (u8)Party_IsStepTooHighRead(hx0, hy0))
                return AREA_CELL_LEDGE;
            break;
        case AREA_CELL_SPLIT_LAYER:
            if ((u8)Party_IsStepTooHighRead(hx0, hy0))
                return GAME_NONE;
            if ((code2 & AREA_CELL_TYPE_MASK) != key)
                return code1 & 0xF1;
            if ((code1 & 0xF1) != (code2 & 0xF1))
                return GAME_NONE;
            return code1 & 0xF1;
        case AREA_CELL_PROP:
            return GAME_NONE;
        default:
            return code1 & BYTE_MASK;
        case AREA_CELL_EXIT:
            if ((code2 & BYTE_MASK) == AREA_CELL_THRESHOLD) {
                if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
                    if ((code1 & BYTE_MASK) == key || (code1 & BYTE_MASK) == 0xAE)
                        return 0;
                }
                if ((code1 & BYTE_MASK) == 0xAF)
                    return 0xA1;
                if (SELF(Actor)->vars[2] == 0)
                    return code1 & BYTE_MASK;
                return GAME_NONE;
            }
            if ((code1 & BYTE_MASK) == 0xA2)
                return GAME_NONE;
            if ((code1 & BYTE_MASK) == 0xA3) {
                /* FAKE: keeps this branch pointed at the shared 0xFF return. */
                FAKE_ORDER_FENCE();
                return GAME_NONE;
            }
            break;
    }
    return (u8)Party_IsStepTooHighRead(hx0, hy0) ? GAME_NONE : 0;
}

/* func_801BB6F0 */
MATCH static bool Party_IsLedgeFacingMatch(s32 command) {
    u32 facing_code;
    u8  route;

    if ((command & AREA_CELL_TYPE_MASK) == AREA_CELL_LADDER) {
        facing_code = command & 0xF;
        if (facing_code < 6U) {
            route = SELF(Actor)->direction;
            if (facing_code == route) {
                return 1;
            }
        } else if (facing_code == 8) {
            route = SELF(Actor)->direction;
            if ((route == FACING_RIGHT) || (route == FACING_DOWN)) {
                return 1;
            }
        }
    }
    return 0;
}

/* func_801BB760 */
MATCH static s32 Party_IsStepTooHighRead(s32 x, s32 y) {
    s32 step_height;

    step_height = Area_HeightReadStep(x, y, SELF(Actor)->direction);
    if (g_ScratchPad.cells.bytes[0] != 0 && (step_height << 0x10) > 0x400000) {
        return 1;
    }
    return 0;
}

/* func_801BB7B0 */
MATCH static s32 Party_MapSpecialCellAction(s32 selector) {
    s32 cell_code;

    cell_code = g_ScratchPad.cells.bytes[selector & BYTE_MASK] & 0xF;
    switch (cell_code) {
        case 0x0F:
            return 2;
        case 2:
            return 5;
        case 1:
            return 2;
        case 3:
            return 4;
        default:
            return 4;
    }
}

/* func_801BB81C */
MATCH static s32 Party_CellsSplitLayerMismatch(s32 first_slot, s32 second_slot) {
    u8  value_a;
    u8  value_b;
    s32 class_a;

    value_a = g_ScratchPad.cells.bytes[first_slot & BYTE_MASK];
    class_a = value_a & AREA_CELL_TYPE_MASK;
    if (class_a == AREA_CELL_SPLIT_LAYER) {
        value_b = g_ScratchPad.cells.bytes[second_slot & BYTE_MASK];
        if ((value_b & 0xF0) == class_a && value_a != value_b) {
            return 1;
        }
    }
    return 0;
}
