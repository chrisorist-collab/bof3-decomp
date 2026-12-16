/* area157: code that recurs in other area overlays. */
#include "area157_13.h"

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
