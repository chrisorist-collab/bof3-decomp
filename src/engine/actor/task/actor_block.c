/* The block task: run, wait, slide, shatter and the blocked tests. */
#include "engine/game/00/game_00.h"

static void Actor_BlockReleaseCells(void);

static bool Actor_BlockIsPathBlocked(s32 point_x, s32 point_y);

static s32 Actor_BlockIsCellSolid(s16 map_x, s16 map_y);

static void Actor_BlockClaimCells(void);

/* func_8019CB94 */
/* Runs the mode of the current block actor. */
/* func_8019CB94 */
MATCH void Actor_BlockUpdate(void) {
    g_ActorBlockModeHandlers[SELF(Actor)->header.mode]();
}

/* func_8019CBD8 */
/* Starts a block: claims its cells and waits for a push. */
/* func_8019CBD8 */
MATCH void Actor_BlockStart(void) {
    Actor* other;
    Actor* record;
    Actor* work;
    Actor* counter;

    SELF(Actor)->direction = FACING_UP;
    SYS_InitScratchpad((u8*)((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->def_rows +
                       (SELF(Actor)->param.value * sizeof(AreaDefRow)));
    record                    = SELF(Actor);
    record->tint.delta.r      = -0x80;
    other                     = SELF(Actor);
    record->voice_flags.raw   = 1;
    other->tint.delta.g       = -0x80;
    SELF(Actor)->tint.delta.b = -0x80;
    work                      = SELF(Actor);
    work->vel.x               = 0;
    work->vel.y               = 0;
    work->vel.z               = 0;
    work->timer               = 0;
    Actor_BlockClaimCells();
    SELF(Actor)->param.value = 0U;
    counter                  = SELF(Actor);
    counter->header.mode     = (counter->header.mode + 1);
    Actor_ProjectForDraw();
}

/* func_8019CCB8 */
/* Waits for Garr's push; slides one step ahead, or shatters when the way ahead is blocked. */
/* func_8019CCB8 */
MATCH void Actor_BlockWait(void) {
    /* FAKE: retail frame is 0x28; the 8 bytes below the saved registers are unexplained by this draft's locals. */
    FAKE_STACK_PADS(u8, 8);
    s32 copy_count;
    s32 copy_index;
    s32 move_x;
    s32 move_y;
    u8* copy_dest;
    u8  step;

    if (g_SysThreads[0].tail.game_entry.state != GAME_MODE_AREA_LOAD) {
        if (g_SysThreads[0].tail.game_entry.request == GAME_REQUEST_AREA_CHANGE) {
            Actor_BlockReleaseCells();
            goto next_step;
        }
        if (SELF(Actor)->param.value != 0) {
            SELF(Actor)->direction = g_Game.members[0].facing;
            SELF(Actor)->vel.x     = g_FacingOffsets[SELF(Actor)->direction].x * 2;
            SELF(Actor)->vel.y     = g_FacingOffsets[SELF(Actor)->direction].y * 2;
            SELF(Actor)->timer     = 16;
            step                   = SELF(Actor)->timer;
            move_x                 = SELF(Actor)->pos.x.fixed;
            move_y                 = SELF(Actor)->pos.y.fixed;
            move_x += SELF(Actor)->vel.x * step;
            move_y += SELF(Actor)->vel.y * step;
            Actor_BlockReleaseCells();
            if (Actor_BlockIsPathBlocked(move_x, move_y) & BYTE_MASK) {
                copy_dest  = MEM_PTR(u8, BATTLE_SCRIPT_TABLE);
                copy_count = *SELF(Actor)->range_54.table * 0x28;
                copy_index = 0;
                if (copy_count > 0) {
                    do {
                        *copy_dest = *SELF(Actor)->script;
                        copy_index += 1;
                        SELF(Actor)->script = (u8*)SELF(Actor)->script + 1;
                        copy_dest += 1;
                    } while (copy_index < copy_count);
                }
                SELF(Actor)->script = MEM_PTR(u8, BATTLE_SCRIPT_TABLE);
                Actor_ShatterBuildShards();
                Actor_ShatterStartDust();
                SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 14));
                SELF(Actor)->header.mode = ACTOR_BLOCK_MODE_SHATTER;
            } else {
                Actor_BlockSlide();
                SELF(Actor)->header.mode += 1;
                return;
            }
        } else {
        }
    }
next_step:
    if (g_GameRequest != GAME_REQUEST_BATTLE) {
        Actor_ProjectForDraw();
    }
}

/* func_8019CEDC */
/* Moves the block on by its velocity each frame and claims its new cells when it stops. */
/* func_8019CEDC */
MATCH void Actor_BlockSlide(void) {
    Actor* work;
    s32    moved;

    SELF(Actor)->timer = (SELF(Actor)->timer - 1);
    work               = SELF(Actor);
    work->pos.x.fixed += work->vel.x;
    moved             = work->pos.y.fixed + work->vel.y;
    work->pos.y.fixed = moved;
    if (work->timer == 0) {
        if (LOHU(g_GameArea.area_id) == AREA_ID_ANGEL_TOWER_LOWER) {
            if ((work->pos.x.fixed == TO_COORD(17) + COORD_HALF) && (moved == TO_COORD(74) + COORD_HALF)) {
                SYS_SetFlag(g_SaveData.scene_event_flags, 54);
            } else {
                SYS_ClearFlag(g_SaveData.scene_event_flags, 54);
            }
        }
        Actor_BlockClaimCells();
        SELF(Actor)->param.value = 0;
        SELF(Actor)->header.mode = ACTOR_BLOCK_MODE_WAIT;
    }
    Actor_ProjectForDraw();
}

/* func_8019CFCC */
/* Spins the shards and puffs of a broken block until the timer ends, then clears the actor. */
/* func_8019CFCC */
MATCH void Actor_BlockShatter(void) {
    u8 timer_left;

    ACTOR_COUNT_DOWN(SELF(Actor), timer_left, timer);
    if ((timer_left & BYTE_MASK) == 0) {
        if (LOHU(g_GameArea.area_id) == AREA_ID_CONTAINER_YARD) {
            SYS_SetFlag(g_SaveData.scene_event_flags, 68);
        }
        Actor_Clear();
        return;
    }
    Actor_ShatterSpinShards();
    Actor_ShatterRunDust();
    Actor_ProjectForDraw();
}

/* func_8019D054 */
/* Returns whether the cells at a point stop the block: a solid cell or uneven ground; flags an actor there. */
/* func_8019D054 */
MATCH static bool Actor_BlockIsPathBlocked(s32 point_x, s32 point_y) {
    s16 dist[QUAD_VERTEX_COUNT];
    s16 xi;
    s16 yi;
    s16 xp;
    s16 yp;
    s32 x;
    s32 y;
    s32 y2;
    s32 i;
    s32 index;

    x     = point_x;
    y     = point_y;
    index = Actor_FindInRange(x, y, 1) & BYTE_MASK;
    if (index != GAME_NONE) {
        g_Actors[index].interaction_flags |= ACTOR_INTERACTION_PENDING;
    }
    x &= 0xFFFF0000;
    y &= 0xFFFF0000;
    xi = (s16)FIX_INT(x);
    yi = FIX_INT(y);
    if (Actor_BlockIsCellSolid(xi, yi) & BYTE_MASK) {
        return true;
    }
    dist[0] = Area_HeightSample(x, y);
    xp      = (xi + 1);
    if (Actor_BlockIsCellSolid(xp, yi) & BYTE_MASK) {
        return true;
    }
    dist[1] = Area_HeightSample(x + TO_COORD(1), y);
    yp      = (yi + 1);
    if (Actor_BlockIsCellSolid(xi, yp) & BYTE_MASK) {
        return true;
    }
    y2      = y + TO_COORD(1);
    dist[2] = Area_HeightSample(x, y2);
    if (Actor_BlockIsCellSolid(xp, yp) & BYTE_MASK) {
        return true;
    }
    dist[3] = Area_HeightSample(x + TO_COORD(1), y2);
    for (i = 1; i < 4; i++) {
        if (dist[0] != dist[i]) {
            return true;
        }
    }
    return false;
}

/* func_8019D20C */
/* Returns whether one map cell code stops the block. */
/* func_8019D20C */
MATCH static s32 Actor_BlockIsCellSolid(s16 map_x, s16 map_y) {
    s32 code     = Area_CellGetCode(map_x, map_y);
    s32 low_code = code & BYTE_MASK;

    if (low_code != 0 && low_code != 0xC0 && (code & 0xF0) != 0x80 && (code & 0xF0) != 0xA0 && low_code != 0x20) {
        return 1;
    }
    return 0;
}

/* func_8019D270 */
/* Saves the codes of the cells under the block and marks them 0x11. */
/* func_8019D270 */
MATCH static void Actor_BlockClaimCells(void) {
    Area_HeightSet((s32)COORD_INT(SELF(Actor)->pos.x), (s32)COORD_INT(SELF(Actor)->pos.y), 0x10U);
    SELF(Actor)->vel.z =
        (s32)(Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y)) & BYTE_MASK);
    Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), 0x11);
    if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
        Area_HeightSet((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), (s32)COORD_INT(SELF(Actor)->pos.y), 0x10U);
        SELF(Actor)->vel.z =
            (s32)(SELF(Actor)->vel.z |
                  ((Area_CellGetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y)) &
                    BYTE_MASK)
                   << 8));
        Area_CellSetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y), 0x11);
    }
    if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
        Area_HeightSet((s32)COORD_INT(SELF(Actor)->pos.x), (s32)(s16)(*(u16*)&COORD_INT(SELF(Actor)->pos.y) + 1),
                       0x10U);
        SELF(Actor)->vel.z =
            (s32)(SELF(Actor)->vel.z |
                  ((Area_CellGetCode(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1)) &
                    BYTE_MASK)
                   << 0x10));
        Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1), 0x11);
    }
    if ((COORD_FRAC(SELF(Actor)->pos.x) != 0) && (COORD_FRAC(SELF(Actor)->pos.y) != 0)) {
        Area_HeightSet((s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                       (s32)(s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1), 0x10U);
        SELF(Actor)->vel.z = (s32)(SELF(Actor)->vel.z | (Area_CellGetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1),
                                                                          (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1))
                                                         << 0x18));
        Area_CellSetCode((s16)((u16)COORD_INT(SELF(Actor)->pos.x) + 1), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1),
                         0x11);
    }
}

#define BLOCK_SAVED_CELLS_PAD_SIZE 0x14

typedef struct BlockSavedCells {
    u8 pad_00[BLOCK_SAVED_CELLS_PAD_SIZE];
    u8 cells[QUAD_VERTEX_COUNT];
} BlockSavedCells;

ASSERT_SIZE(BlockSavedCells, 0x18);

/* func_8019D4BC */
/* Writes back the saved cell codes under the block. */
/* func_8019D4BC */
MATCH static void Actor_BlockReleaseCells(void) {
    Area_HeightSet(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), 0);
    Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), COORD_INT(SELF(Actor)->pos.y), SELF(BlockSavedCells)->cells[0]);
    if (COORD_FRAC(SELF(Actor)->pos.x) != 0) {
        Area_HeightSet((s16)(COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y), 0);
        Area_CellSetCode((s16)(COORD_INT(SELF(Actor)->pos.x) + 1), COORD_INT(SELF(Actor)->pos.y),
                         SELF(BlockSavedCells)->cells[1]);
    }
    if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
        Area_HeightSet(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1), 0);
        Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), (s16)((u16)COORD_INT(SELF(Actor)->pos.y) + 1),
                         SELF(BlockSavedCells)->cells[2]);
    }
    if ((COORD_FRAC(SELF(Actor)->pos.x) != 0) && (COORD_FRAC(SELF(Actor)->pos.y) != 0)) {
        Area_HeightSet((s16)(COORD_INT(SELF(Actor)->pos.x) + 1), (s16)(COORD_INT(SELF(Actor)->pos.y) + 1), 0);
        Area_CellSetCode((s16)(COORD_INT(SELF(Actor)->pos.x) + 1), (s16)(COORD_INT(SELF(Actor)->pos.y) + 1),
                         SELF(BlockSavedCells)->cells[3]);
    }
}
