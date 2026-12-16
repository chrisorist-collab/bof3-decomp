/* The actor owner, the run and its helpers. */
#include "engine/slus/slus.h"

/* Classifies the active scratchpad work area. */
/* func_8015C148 */
MATCH s32 Actor_GetOwner(void) {
    void* work;

    work = SELF(void);
    if (work == &g_ScrollActor) {
        return 2;
    }
    if ((work == g_Game.members) || (work == &g_Game.members[1]) || (work == &g_Game.members[2])) {
        return 1;
    }
    return ((Actor*)work < g_PartyActors) ? 0 : 3;
}

/* Writes the two record fields selected by slot and sets the mode flag. */
/* func_8015C1A8 */
MATCH static void Actor_StartMemberAttach(s32 slot, u8 slot_var4, u8 slot_var3) {
    u32 index;
    u16 flags;

    index                             = slot & BYTE_MASK;
    flags                             = g_AreaWalkFlags;
    g_Game.members[index].vars[3]     = slot_var3;
    g_Game.members[index].vars[4]     = slot_var4;
    g_Game.walk_flags                 = flags | AREA_WALK_MAP_LOADING;
    g_Game.members[index].header.mode = 2;
    g_Game.members[index].header.step = PARTY_MOVE_STEP_ATTACH;
}

/* Writes the 0x140-stride record flags selected by slot. */
/* func_8015C214 */
MATCH void Actor_StartMemberFloorDamage(s32 slot, u8 value) {
    u32 index;

    index                              = slot & BYTE_MASK;
    g_Game.members[index].header.mode  = 2;
    g_Game.members[index].header.step  = PARTY_MOVE_STEP_FLOOR_DAMAGE;
    g_Game.members[index].sub.sub_step = 0;
    g_Game.members[index].param.vars   = value;
}

/* Dispatch ABI of the reviewed dispatch table this unit owns (0x801821D0, 16 bytes): four handler entries taking the caller's seven arguments and returning a byte result code. */

/* D_801821D0 */
ActorMovementCallback const g_ActorMovementHandlers[ACTOR_MOVEMENT_HANDLER_COUNT] = {
    Actor_MovementInit,
    Actor_MovementStep,
    Actor_StepScroll,
    Actor_RiseToGround,
};

/* Forwards the caller's seven arguments to the handler the work area's dispatch byte at +0x04 selects and returns the handler's byte result. */
/* func_8015C264 */
MATCH s32 Actor_DispatchMovement(void* entry, s8 dir_x, s8 dir_y, s16 vz_start, s16 vz_delta, u8 landing_script,
                                 u8 landing_flags) {
    return ((ActorMovementCallback*)(void*)&g_ActorMovementHandlers)[SELF(Actor)->vars[1]](
        entry, dir_x, dir_y, vz_start, vz_delta, landing_script, landing_flags);
}
