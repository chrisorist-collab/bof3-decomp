#include "area157_13.h"

/* area157: the overlay's own code, ahead of the first recurring or proven edge. */

/* area157's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static void Area_RunStep(void) {
    SYS_DISPATCH_BYTE(g_AreaCaerXhanLockDoorStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F2C48 */
MATCH void Area_LockDoorInit(void) {
    Actor* work;
    Actor* cell;
    Actor* actor;
    s32    entry;
    s32    pair;
    s16    screen_y;
    work                   = SELF(Actor);
    work->counter          = ((u16)COORD_INT(work->pos.y) >> 1) & 1;
    entry                  = COORD_INT(work->pos.x);
    pair                   = entry * 2;
    SELF(Actor)->direction = (COORD_INT(SELF(Actor)->pos.y) ^ 1) & 1;
    cell                   = SELF(Actor);
    COORD_INT(cell->pos.x) = AREA_PAYLOAD_FIELD(g_AreaCaerXhanLockDoorSpawns, u8, 0, pair);
    COORD_INT(cell->pos.y) = AREA_PAYLOAD_FIELD(g_AreaCaerXhanLockDoorSpawns, u8, 1, pair);
    COORD_INT(cell->pos.z) = AREA_PAYLOAD_FIELD(g_AreaCaerXhanLockDoorSpawns, u16, 0x20, pair);
    cell->screen_y         = 0;
    cell->header.step += 1;
    AREA_ENTRY_CELL_AWAY_STEP(256, 1)
    Area_Update();
}

/* func_801F2DEC */
#include "overlays/area/shared/Area_ActorAdvanceWhenPartyNear.inc.c"

#include "overlays/area/shared/Area_SlideScreenX.inc.c"

#include "overlays/area/shared/Area_ActorAdvanceWhenPartyAway.inc.c"

/* The screen slide and area update shared by the area overlays. */

#include "overlays/area/shared/Area_SlideScreenDown.inc.c"

/* Draws the area157 floor quad at the work record's cell: the four corner vectors the GTE
 * projects, the tile word of the sprite row, and the cell primitive before and after it. */
/* func_801F3108 */
MATCH void Area_Update(void) {
    POLY_FT4* prim;
    s32       depth;
    s32       flag;
    s8        bias;
    s16       product;
    s16       offset;
    s16       corner;

    SetDrawMode(GFX_CURSOR(DR_MODE), 0, 0, getTPage(TPAGE_DEPTH_8BIT, TPAGE_ABR_HALF, 320, 256), NULL);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -2, sizeof(DR_MODE));
    prim = GFX_CURSOR(POLY_FT4);
    SetPolyFT4(prim);
    SetShadeTex(prim, 0);
    if (SELF(Actor)->direction != 0) {
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy = g_ScratchPadVectors[3].vy =
            ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7) | 0x40;
        bias                      = g_AreaCaerXhanLockDoorSpawns[AREA_ROW_SCALE_OFFSET + SELF(Actor)->counter];
        product                   = SELF(Actor)->screen_y * bias;
        offset                    = product - 0x40;
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[2].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x7F) << 7) - offset;
        bias                      = g_AreaCaerXhanLockDoorSpawns[AREA_ROW_SCALE_OFFSET + SELF(Actor)->counter];
        product                   = SELF(Actor)->screen_y * bias;
        offset                    = product + 0x40;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) - offset;
    } else {
        g_ScratchPadVectors[0].vx = g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx = g_ScratchPadVectors[3].vx =
            ((FIX_INT(SELF(Actor)->pos.x.fixed) - 0x80) << 7) | 0x40;
        bias    = g_AreaCaerXhanLockDoorSpawns[AREA_ROW_SCALE_OFFSET + SELF(Actor)->counter];
        product = SELF(Actor)->screen_y * bias;
        offset  = product + 0x40;
        corner  = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x7F) << 7);
        corner += offset;
        g_ScratchPadVectors[0].vy = g_ScratchPadVectors[2].vy = corner;
        bias    = g_AreaCaerXhanLockDoorSpawns[AREA_ROW_SCALE_OFFSET + SELF(Actor)->counter];
        product = SELF(Actor)->screen_y * bias;
        offset  = product - 0x40;
        corner  = ((FIX_INT(SELF(Actor)->pos.y.fixed) - 0x80) << 7);
        corner += offset;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[3].vy = corner;
    }
    g_ScratchPadVectors[0].vz = g_ScratchPadVectors[1].vz = (u16)COORD_INT(SELF(Actor)->pos.z) - 0x140;
    g_ScratchPadVectors[2].vz = g_ScratchPadVectors[3].vz = (u16)COORD_INT(SELF(Actor)->pos.z);
    RotTransPers4(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], &g_ScratchPadVectors[3],
                  (s32*)&prim->x0, (s32*)&prim->x1, (s32*)&prim->x2, (s32*)&prim->x3, &depth, &flag);
    Area_ApplyTileToQuad((0x150 << 16) | 0x117 | (SELF(Actor)->direction << 21) |
                             ((SELF(Actor)->counter ^ (SELF(Actor)->direction == 0)) << 16),
                         prim, 1);
    Area_CellAddPrim(SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, -2, sizeof(POLY_FT4));
}

/* area157: code that recurs in other area overlays. */

/* func_801F3440 */
MATCH static void Area_RunLockTrigger(void) {
    SYS_DISPATCH_BYTE(g_AreaCaerXhanLockTriggerStepHandlers, SELF(Actor)->header.step);
}

/* Shared code, placed here for link order. */
#include "overlays/area/shared/Area_StartEntryCell.inc.c"

/* func_801F3484 */
MATCH void Area_LockTriggerInit(void) {
    AREA_START_ENTRY_CELL(g_AreaCaerXhanLockTriggerCells, 256, -2);
}

/* func_801F35E0 */
MATCH void Area_LockTriggerWaitNear(void) {
    if (SELF(Actor)->direction != FACING_UP_LEFT) {
        if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y) - 2) | COORD_HALF)) <=
            COORD_HALF) {
            if (abs(g_Game.members[0].pos.x.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x))) <= TO_COORD(1) ||
                abs(g_Game.members[0].pos.x.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x) + 1)) <= TO_COORD(1)) {
                if (g_GameRequest == GAME_REQUEST_IDLE) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
                }
                SELF(Actor)->header.step++;
            }
        }
    } else {
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(SELF(Actor)->pos.x) - 2) | COORD_HALF)) <=
            COORD_HALF) {
            if (abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y))) <= TO_COORD(1) ||
                abs(g_Game.members[0].pos.y.fixed - TO_COORD((s32)COORD_INT(SELF(Actor)->pos.y) + 1)) <= TO_COORD(1)) {
                if (g_GameRequest == GAME_REQUEST_IDLE) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 0));
                }
                SELF(Actor)->header.step++;
            }
        }
    }
}

/* func_801F3718 */
MATCH void Area_LockTriggerSlideOpen(void) {
    SELF(Actor)->screen_y += 0x20;
    if (SELF(Actor)->screen_y >= 0x100) {
        SELF(Actor)->header.step++;
    }
}

/* func_801F3760 */
MATCH void Area_LockTriggerWaitAway(void) {
    Actor* work;

    work = SELF(Actor);
    if (work->direction != FACING_UP_LEFT) {
        if (abs(g_Game.members[0].pos.y.fixed - (TO_COORD((s32)COORD_INT(work->pos.y) - 2) | COORD_HALF)) >
            COORD_HALF) {
            goto advance;
        }
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x))) <= TO_COORD(2)) {
            return;
        }
        if (abs(g_Game.members[0].pos.x.fixed - TO_COORD(COORD_INT(work->pos.x) + 1)) <= TO_COORD(2)) {
            return;
        }
    } else {
        if (abs(g_Game.members[0].pos.x.fixed - (TO_COORD((s32)COORD_INT(work->pos.x) - 2) | COORD_HALF)) >
            COORD_HALF) {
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
    work->header.step++;
}

/* func_801F3864 */
MATCH void Area_LockTriggerSlideClose(void) {
    Actor* work;

    work = SELF(Actor);
    work->screen_y -= 0x20;
    if (work->screen_y <= 0) {
        if (g_GameRequest == GAME_REQUEST_IDLE) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 1));
        }
        SELF(Actor)->header.step = 1;
    }
}
