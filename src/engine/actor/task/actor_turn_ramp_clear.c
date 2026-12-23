#include "engine/game/00/game_00.h"
#include "platform/seams.h"

/* func_801A4B80 */
/* Clears the turn ramp of one party slot. */
/* func_801A4B80 */
MATCH void Actor_TurnRampClear(s32 index) {
    s32 slot;

    slot                             = Seam_TurnRampSlot(index & BYTE_MASK, ACTOR_TURN_RAMP_COUNT);
    g_ActorTurnRamps[slot].frames_xy = 0;
    g_ActorTurnRamps[slot].frames_z  = 0;
    g_ActorTurnRamps[slot].unk_03    = 0;
    g_ActorTurnRamps[slot].flags     = 0;
}
