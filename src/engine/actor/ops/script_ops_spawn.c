#include "engine/game/00/game_00.h"
#include "platform/seams.h"

u32 D_80195E74 = 0;

/* The retail caller loads the fifth argument with lh, so the declaration keeps s16 although the definition names it u16; the low halfword is identical. */
/* func_801AB8B0 */
/* Runs one helper-spawn opcode. */
/* func_801AB8B0 */
MATCH s32 Script_OpsRunSpawn(ScriptState* state, ScriptStream table, s32 value) {
    switch (table[state->cursor]) {
        case ACTOR_SCRIPT_SPAWN_CLAIM_AT_SCREEN_FIRST:
        case ACTOR_SCRIPT_SPAWN_CLAIM_AT_SCREEN_FIRST + 1:
        case ACTOR_SCRIPT_SPAWN_CLAIM_AT_SCREEN_FIRST + 2:
        case ACTOR_SCRIPT_SPAWN_CLAIM_AT_SCREEN_FIRST + 3:
        case ACTOR_SCRIPT_SPAWN_CLAIM_AT_SCREEN_FIRST + 4:
        case ACTOR_SCRIPT_SPAWN_CLAIM_AT_SCREEN_FIRST + 5:
            SELF(Actor)->param.value = Actor_ClaimSlot(
                table[state->cursor] - ACTOR_SCRIPT_SPAWN_CLAIM_AT_SCREEN_FIRST, (s8)SCRIPT_ARG8(table, state, 1),
                (s8)SCRIPT_ARG8(table, state, 2), (s16)SELF(Actor)->screen_x, SELF(Actor)->screen_y);
            state->cursor += 2;
            break;
        case ACTOR_SCRIPT_SPAWN_AT_ACTOR_FIRST:
        case ACTOR_SCRIPT_SPAWN_AT_ACTOR_FIRST + 1:
        case ACTOR_SCRIPT_SPAWN_AT_ACTOR_FIRST + 2:
        case ACTOR_SCRIPT_SPAWN_AT_ACTOR_FIRST + 3:
        case ACTOR_SCRIPT_SPAWN_AT_ACTOR_FIRST + 4:
        case ACTOR_SCRIPT_SPAWN_AT_ACTOR_FIRST + 5:
            SELF(Actor)->param.value =
                Actor_SpawnAt(table[state->cursor] - ACTOR_SCRIPT_SPAWN_AT_ACTOR_FIRST,
                              (s8)SCRIPT_ARG8(table, state, 1), (s8)SCRIPT_ARG8(table, state, 2),
                              SELF(Actor)->pos.x.fixed, SELF(Actor)->pos.y.fixed, SELF(Actor)->pos.z.fixed);
            state->cursor += 2;
            break;
        case ACTOR_SCRIPT_SPAWN_WAIT_ALIVE:
            if (Seam_ActorSlotValid(SELF(Actor)->param.actor_slot, ACTOR_SLOT_COUNT) &&
                ACTOR_IN_USE(g_SpawnedActors[SELF(Actor)->param.actor_slot])) {
                state->cursor -= 1;
            }
            break;
        default:
            break;
    }
    return value & BYTE_MASK;
}
