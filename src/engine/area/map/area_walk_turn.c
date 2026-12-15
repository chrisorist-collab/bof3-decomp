/* The walk turn from a high step and the walk cell probe. */
#include "engine/game/00/game_00.h"

/* Probes the step height along the actor's tile on each axis and turns the facing away from a step that is too high. */
/* func_801BB9B4 */
MATCH void Area_WalkTurnFromHighStep(s16 probe_x, s16 probe_y) {
    u8 route;

    if (SELF(Actor)->direction & 0x1) {
        return;
    }
    if (Area_IsStepTooHigh(probe_x, probe_x, COORD_INT(SELF(Actor)->pos.y), (s16)(COORD_INT(SELF(Actor)->pos.y) + 1),
                           1) &
        BYTE_MASK) {
        Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
    }
    if (SELF(Actor)->direction & 0x1) {
        return;
    }
    if (!(SELF(Actor)->direction & 0x4)) {
        if (Area_IsStepTooHigh(probe_x, probe_x, COORD_INT(SELF(Actor)->pos.y), probe_y, 1) & BYTE_MASK) {
            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
        }
    } else {
        if (Area_IsStepTooHigh(probe_x, probe_x, probe_y, (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1), 1) &
            BYTE_MASK) {
            Actor_SnapFacing(FACING_DOWN_RIGHT, FACING_DOWN_LEFT, FACING_DOWN);
        }
    }
    if (SELF(Actor)->direction & 0x1) {
        return;
    }
    if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), (s16)(COORD_INT(SELF(Actor)->pos.x) + 1), probe_y, probe_y,
                           3) &
        BYTE_MASK) {
        Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
    }
    route = SELF(Actor)->direction;
    if (route & 0x1) {
        return;
    }
    if ((route == FACING_UP_LEFT) || (route == FACING_DOWN_LEFT)) {
        if (Area_IsStepTooHigh(COORD_INT(SELF(Actor)->pos.x), probe_x, probe_y, probe_y, 3) & BYTE_MASK) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
        }
    } else {
        if (Area_IsStepTooHigh((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), probe_x, probe_y, probe_y, 3) &
            BYTE_MASK) {
            Actor_SnapFacing(FACING_UP_RIGHT, FACING_DOWN_RIGHT, FACING_RIGHT);
        }
    }
}

/* Probes the five neighbouring cells of the actor's tile and stores each result byte in scratchpad cells 1 to 5. */
/* func_801BBBC8 */
MATCH void Area_CheckWalkCells(s16 from_x, s16 from_y) {
    g_ScratchPad.cells.bytes[1] =
        Party_ClassifyStepCell(from_x, from_y, COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
    g_ScratchPad.cells.bytes[2] = Party_ClassifyStepCell(COORD_INT(SELF(Actor)->pos.x), from_y,
                                                         COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
    g_ScratchPad.cells.bytes[3] = Party_ClassifyStepCell(from_x, COORD_INT(SELF(Actor)->pos.y),
                                                         COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
    g_ScratchPad.cells.bytes[4] =
        Party_ClassifyStepCell((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), from_y,
                               (s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y));
    g_ScratchPad.cells.bytes[5] =
        Party_ClassifyStepCell(from_x, (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1), COORD_INT(SELF(Actor)->pos.x),
                               (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
}

/* func_801BBCCC */
MATCH void Area_FillWideWalkCells(s16 from_x, s16 from_y, s16 to_x, s16 to_y) {
    g_ScratchPad.cells.bytes[1] = Party_ClassifyStepCell(from_x, from_y, to_x, to_y);
    g_ScratchPad.cells.bytes[2] =
        Party_ClassifyStepCell(from_x, COORD_INT(SELF(Actor)->pos.y), to_x, COORD_INT(SELF(Actor)->pos.y));
    g_ScratchPad.cells.bytes[3] = Party_ClassifyStepCell(from_x, (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1), to_x,
                                                         (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1));
    g_ScratchPad.cells.bytes[4] =
        Party_ClassifyStepCell(COORD_INT(SELF(Actor)->pos.x), from_y, COORD_INT(SELF(Actor)->pos.x), to_y);
    g_ScratchPad.cells.bytes[5] = Party_ClassifyStepCell((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), from_y,
                                                         (s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), to_y);
    g_ScratchPad.cells.bytes[6] = Party_ClassifyStepCell(from_x, (s16)((u16)COORD_INT(SELF(Actor)->pos.y) - 1), to_x,
                                                         (s16)((u16)COORD_INT(SELF(Actor)->pos.y) - 1));
    g_ScratchPad.cells.bytes[7] = Party_ClassifyStepCell((s16)((u16)COORD_INT(SELF(Actor)->pos.x) - 1), from_y,
                                                         (s16)((u16)COORD_INT(SELF(Actor)->pos.x) - 1), to_y);
}
