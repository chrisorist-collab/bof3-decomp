/* area099: a second object, set off by its own .rodata. */
#include "area099_13.h"

/* Advances the actor by its velocity, damps vz by 0x700 and requests script 0x51 when it lands. */
/* func_801F2FD4 */
MATCH void Area_HopStep(void) {
    Actor* actor;
    Actor* task;
    /* FAKE: retail keeps the counter byte in a2 and the x velocity in a0; against 53 instructions the pure-C best leaves 7 rows. */
    FAKE_REG(u8, counter, "a2");
    s32 x;
    s32 vx;
    s32 y;
    s32 vy;
    s32 vz;

    actor   = SELF(Actor);
    x       = actor->pos.x.fixed;
    counter = actor->counter;
    /* FAKE: the barrier keeps the counter load above the vx load. */
    FAKE_ORDER_FENCE();
    vx                 = actor->vel.x;
    vy                 = actor->vel.y;
    actor->pos.x.fixed = x + vx;
    y                  = actor->pos.y.fixed;
    vz                 = actor->vel.z;
    actor->counter     = counter - 1;
    actor->pos.y.fixed = y + vy;
    COORD_INT(actor->pos.z) += actor->vel.z >> 8;
    actor->vel.z = vz - 0x700;
    if (vz > 0 && SELF(Actor)->vel.z < 0) {
        Script_Request(0x51);
    }
    task = SELF(Actor);
    if (task->counter == 0) {
        task->vars[1] = 0;
    } else {
        g_Game.current->u.field.slide_counter -= 2;
    }
}

/* func_801F30A8 */
MATCH void Area_BoumoreToggleSceneFlag31(void) {
    SYS_ToggleFlag(g_SceneFlags, 31);
}

/* Area_SetCellCodeFromFlags */
/* Area_SetCellCodeFromFlags */
/* func_801F30D0 */
MATCH void Area_SetCellCodeFromFlags(void) {
    u8* flags;

    if (g_GameArea.cell_type == 1) {
        flags = g_Scenario3Flags;
        if (SYS_TestFlag(flags, 28) && !SYS_TestFlag(flags, 29)) {
            Area_CellSetCode(35, 79, 0x51);
        } else {
            Area_CellSetCode(35, 79, 0x50);
        }
    }
}
