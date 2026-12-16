/* The party cell walk and the fall through. */
#include "engine/game/00/game_00.h"

#define FALL_STEP_HEIGHT_SLOTS 2

static void Party_CellWalkEnd(void);

static void Party_PickFallFacing(void);
static bool Party_IsAtLedgeEdge(void);
static bool Party_CanClimbStep(s32 pos_x, s32 pos_y, s16* distance_out, s32 probe_mode);

/* func_801B870C */
/* Runs the cell walk sub-step the actor's unk_03 selects, then advances the animation. */
/* func_801B870C */
MATCH void Party_CellWalkUpdate(void) {
    /* INFERRED: g_Game.current is an untyped work record in this TU. Offset 0x12B is a u8 flag (also written by Area_ClimbDismountExit). Promotion to a named field needs a proven struct owner/layout from callers, strides, and field accesses. */
    g_Game.current->u.field.mode.unsigned_value = 5;
    g_PartyCellWalkStepHandlers[SELF(Actor)->vars[0]]();
    Script_AnimStepLoop();
}

/* func_801B876C */
/* Stores the actor's facing as its walk direction and sets the run speed index. */
/* func_801B876C */
MATCH void Party_CellWalkStart(void) {
    SELF(Actor)->timer                             = 0;
    SELF(Actor)->param.value                       = SELF(Actor)->direction;
    g_Game.current->u.field.counter.unsigned_value = 4;
    SELF(Actor)->vars[0]                           = PARTY_CELL_WALK_STEP_MOVE;
}

/* func_801B87B8 */
/* Walks the actor by the pad direction until its footprint is clear of the cell, or hands over to the jump. */
/* func_801B87B8 */
MATCH void Party_CellWalkMove(void) {
    Actor* work;

    if (SELF(Actor)->timer == 0) {
        if (Area_CellTestCorners(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed,
                                 SELF(Actor)->voice_flags.scene_flag, 0xD0, 0) &
            BYTE_MASK) {
            Party_CellWalkEnd();
            return;
        }
        Party_PickFallFacing();
        if (Party_IsAtLedgeEdge() & BYTE_MASK) {
            Script_Request(SELF(Actor)->direction);
            SELF(Actor)->header.step = PARTY_MOVE_STEP_JUMP;
            SELF(Actor)->vars[0]     = PARTY_CELL_WALK_STEP_START;
            return;
        }
        if ((Party_GetWalkType() & BYTE_MASK) == 0) {
            work            = SELF(Actor);
            work->direction = (work->direction + 1);
            Party_GetWalkType();
        }
        switch (g_PadStates[0].held & INPUT_DIRECTIONAL) {
            case PADLup:
                SELF(Actor)->param.value = 0;
                break;
            case PADLup | PADLright:
                SELF(Actor)->param.value = 1;
                break;
            case PADLright:
                SELF(Actor)->param.value = 2;
                break;
            case PADLright | PADLdown:
                SELF(Actor)->param.value = 3;
                break;
            case PADLdown:
                SELF(Actor)->param.value = 4;
                break;
            case PADLdown | PADLleft:
                SELF(Actor)->param.value = 5;
                break;
            case PADLleft:
                SELF(Actor)->param.value = 6;
                break;
            case PADLleft | PADLup:
                SELF(Actor)->param.value = 7;
                break;
        }
        Script_Request((SELF(Actor)->param.value + 8) & BYTE_MASK);
        Area_RunWalk();
    }
    SELF(Actor)->timer -= 1;
    Actor_MovementUpdate();
    Script_AnimStepLoop();
}

/* func_801B8A0C */
/* Returns the actor to mode 1, facing its stored walk direction. */
/* func_801B8A0C */
MATCH static void Party_CellWalkEnd(void) {
    Actor* work;

    g_Game.current->u.field.counter.value = 3;
    work                                  = SELF(Actor);
    work->direction                       = work->param.value;
    Script_Request(SELF(Actor)->direction);
    g_Game.current->u.field.mode.value = 0;
    SELF(Actor)->header.mode           = 1;
    SELF(Actor)->header.step           = 0;
    SELF(Actor)->vars[0]               = 0;
}

/* func_801B8A9C */
MATCH static void Party_PickFallFacing(void) {
    s16 vals[FALL_STEP_HEIGHT_SLOTS];
    u8  route;
    /* FAKE: retail keeps the direction counter in s2. */
    FAKE_REG(s32, count, "s2");
    /* FAKE: retail keeps the step count in v1. */
    FAKE_REG(s32, steps, "v1");
    s32 word;
    /* FAKE: retail keeps the work-area pointer in a1. */
    FAKE_REG(Actor*, work, "a1");
    s32        pos_x;
    s32        pos_y;
    u8         index_copy;
    const s32* px;
    s32*       py;
    s32        found;
    s32        iter;

    count = 0;
loop_top:
    work  = SELF(Actor);
    route = count;
    route = (work->direction + route) & 0x7;
    word  = work->voice_flags.raw;
    pos_x = work->pos.x.fixed + g_FacingStepOffsets[route].x * (steps = (word & BYTE_MASK) + 1);
    pos_y = work->pos.y.fixed + g_FacingStepOffsets[route].y * steps;
    if ((Game_TestPlacement(pos_x, pos_y, (u8)word, COORD_INT(SELF(Actor)->pos.z)) & BYTE_MASK) != 0u ||
        (Area_CellTestCorners(pos_x, pos_y, SELF(Actor)->voice_flags.scene_flag, 0xD0, 0) & BYTE_MASK) == 0u) {
        count++;
        if (count < 8) {
            goto loop_top;
        }
        found   = 1;
        route   = SELF(Actor)->direction;
        vals[0] = COORD_INT(SELF(Actor)->pos.z);
        for (iter = 0; iter < 4; iter++) {
            index_copy = iter * 2 + 1;
            px         = &g_FacingStepOffsets[(index_copy & BYTE_MASK)].x;
            py         = (s32*)&g_FacingStepY[(index_copy & BYTE_MASK) * 2];
            if ((Party_CanClimbStep(SELF(Actor)->pos.x.fixed + *px, SELF(Actor)->pos.y.fixed + *py, &vals[found], 1) &
                 BYTE_MASK) != 0u) {
                found++;
            }
            if (found == 2) {
                /* FAKE: the block steers regalloc */
                do {
                    found = 1;
                    if (vals[1] < vals[0]) {
                        vals[0] = vals[1];
                        route   = index_copy;
                    }
                } while (0);
            }
        }
    }
    SELF(Actor)->direction = route;
}

/* func_801B8C64 */
MATCH static bool Party_CanClimbStep(s32 pos_x, s32 pos_y, s16* distance_out, s32 probe_mode) {
    s16 climb;

    climb         = Area_HeightReadStep(pos_x, pos_y, probe_mode & BYTE_MASK);
    *distance_out = climb;
    if (g_ScratchPad.cells.bytes[0] != 0 && climb >= 0x41 &&
        COORD_INT(SELF(Actor)->pos.z) < Area_HeightRead(pos_x, pos_y)) {
        return 0;
    }
    *distance_out = Area_HeightRead(pos_x, pos_y);
    return 1;
}

/* Scratch byte 0: nonzero while the current route probe is active. */

/* func_801B8D18 */
MATCH static bool Party_IsAtLedgeEdge(void) {
    s16 value;
    s32 x;
    s32 y;

    if (SELF(Actor)->voice_flags.scene_flag == 0) {
        if (SELF(Actor)->direction == FACING_RIGHT) {
            if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
                return false;
            }
            x     = SELF(Actor)->pos.x.fixed + COORD_HALF;
            y     = SELF(Actor)->pos.y.fixed & 0xFFFF0000;
            value = Area_HeightReadStep(x, y, FACING_RIGHT);
            if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                return false;
            }
            if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
                value = Area_HeightReadStep(x, y + COORD_HALF, FACING_RIGHT);
                if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                    return false;
                }
            }
            return true;
        }
        if (SELF(Actor)->direction == FACING_DOWN) {
            if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
                return false;
            }
            x     = SELF(Actor)->pos.x.fixed & 0xFFFF0000;
            y     = SELF(Actor)->pos.y.fixed + COORD_HALF;
            value = Area_HeightReadStep(x, y, FACING_DOWN);
            if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                return false;
            }
            if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
                value = Area_HeightReadStep(x + COORD_HALF, y, FACING_DOWN);
                if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                    return false;
                }
            }
            return true;
        }
        return false;
    }

    if (SELF(Actor)->direction == FACING_RIGHT) {
        if (COORD_FRAC(SELF(Actor)->pos.x) == 0) {
            return false;
        }
        x     = SELF(Actor)->pos.x.fixed + TO_COORD(1);
        y     = SELF(Actor)->pos.y.fixed & 0xFFFF0000;
        value = Area_HeightReadStep(x, y, FACING_RIGHT);
        if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
            return false;
        }
        y |= 32768;
        value = Area_HeightReadStep(x, y, FACING_RIGHT);
        if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
            return false;
        }
        if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
            value = Area_HeightReadStep(x, y - TO_COORD(1), FACING_RIGHT);
            if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                return false;
            }
        }
        return true;
    }
    if (SELF(Actor)->direction == FACING_DOWN) {
        if (COORD_FRAC(SELF(Actor)->pos.y) == 0) {
            return false;
        }
        x     = SELF(Actor)->pos.x.fixed & 0xFFFF0000;
        y     = SELF(Actor)->pos.y.fixed + TO_COORD(1);
        value = Area_HeightReadStep(x, y, FACING_DOWN);
        if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
            return false;
        }
        x |= 32768;
        value = Area_HeightReadStep(x, y, FACING_DOWN);
        if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
            return false;
        }
        if (COORD_FRAC(SELF(Actor)->pos.x) == 0) {
            value = Area_HeightReadStep(x - TO_COORD(1), y, FACING_RIGHT);
            if (g_ScratchPad.cells.bytes[0] == 0 || value < 0x41) {
                return false;
            }
        }
        return true;
    }
    return false;
}

/* func_801B9048 */
/* Runs the fall sub-step the actor's unk_03 selects. */
/* func_801B9048 */
MATCH void Party_FallThroughUpdate(void) {
    g_Game.current->u.field.mode.unsigned_value = 6;
    g_PartyFallThroughStepHandlers[SELF(Actor)->vars[0]]();
}

/* func_801B90A0 */
/* Plays the fall sound and requests the area link of the cell. */
/* func_801B90A0 */
MATCH void Party_FallThroughStart(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    Area_RequestLinkAtCell(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y));
    SELF(Actor)->vel.z = 0;
    Script_Request(SELF(Actor)->direction);
    SELF(Actor)->vars[0] = PARTY_FALL_THROUGH_STEP_SPIN;
}

/* func_801B9100 */
/* Spins the actor as it sinks and requests the area change once it is far below the ground. */
/* func_801B9100 */
MATCH void Party_FallThroughSpin(void) {
    Actor* work;
    s32    adjustment;
    s16    distance;

    work            = SELF(Actor);
    work->direction = (work->direction + 1) & 0x7;
    adjustment      = work->vel.z - 8;
    COORD_INT(work->pos.z) += adjustment;
    work->vel.z = adjustment;
    Script_Request(SELF(Actor)->direction);
    distance = Area_HeightRead(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed);
    if (distance - (s16)COORD_INT(SELF(Actor)->pos.z) >= 257) {
        u8* state = &g_GameRequest;

        if (*state != GAME_REQUEST_AREA_CHANGE) {
            *state = GAME_REQUEST_AREA_CHANGE;
            g_AreaWalkFlags |= 0x200;
        }
    }
}
