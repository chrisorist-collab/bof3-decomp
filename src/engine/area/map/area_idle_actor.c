/* The idle actor timer and update. */
#include "engine/game/00/game_00.h"

#define AREA_SCENE_TIMER_EXPIRED Area_UpdateIdleActor

/* func_801BC3B8 */
/* Tick the scene timer and run Area_UpdateIdleActor when it expires, else the motion update. */
/* func_801BC3B8 */
MATCH void Area_StepIdleActorTimer(void) {
    Actor* work;
    u8     timer;

    work  = SELF(Actor);
    timer = work->timer;
    if (timer == 0) {
        AREA_SCENE_TIMER_EXPIRED();
        return;
    }
    work->timer = timer - 1;
    Actor_MovementUpdate();
}

/* func_801BC400 */
MATCH void Area_UpdateIdleActor(void) {
    Actor* work;

    Party_RegenHPByEquipment();
    Party_TickConfusion();
    Party_TickPoison();
    Party_FloorDamageUpdate();
    if (!(Party_TestFloorDamageHeavy(0) & BYTE_MASK) && !(Party_TestFloorDamageMedium(0) & BYTE_MASK) &&
        !(Party_StartCellWalk() & BYTE_MASK)) {
        Actor_ClearVelocity();
        g_Game.current->u.field.counter.value = 3;
        Party_FollowerWalk();
        work = SELF(Actor);
        if ((work->vel.x == 0) && (work->vel.y == 0) && (work->header.mode == 1)) {
            work->header.step = 0;
        }
    }
}
