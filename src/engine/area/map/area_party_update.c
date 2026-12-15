/* The area party update. */
#include "engine/slus/slus.h"

/* Publishes each of the four field work records as the scratchpad work pointer and steps the ones that are active and not yet flagged 0x40. */
/* func_8015A758 */
MATCH void Area_UpdateParty(void) {
    u8 index;

    for (index = 0; index < PARTY_ACTOR_COUNT; index++) {
        Actor* work;

        work = &g_PartyActors[index];
        SELF_SET(work);

        if ((work->header.flags & ACTOR_FLAG_IN_USE) && ((work->header.flags & 0x40u) == 0u)) {
            Actor_ProjectForDraw();
        }
    }
}

/* Publishes each of the four 0x98-byte work records, honouring the record flag and dispatching the mode table for active records. */
/* func_8015A7E8 */
MATCH void Area_StepPartyActors(void) {
    Actor* rec;
    Actor* base;
    u32    i;
    u8     ctrl;

    rec = g_PartyActors;
    i   = 0;
    for (base = rec; (i & BYTE_MASK) < 4; i++, rec++) {
        SELF_SET(rec);
        g_CurrentActor = rec;
        if ((rec->header.flags & ACTOR_FLAG_IN_USE) == 0) {
            continue;
        }
        if (rec->timer == 0) {
            ctrl = g_PartyActors[i & BYTE_MASK].interaction_flags;
            if ((ctrl & 0x20) != 0) {
                if ((ctrl & LZ77_CONTROL_LITERAL_FLAG) != 0) {
                    Actor_StartMessage((ScriptState*)&g_PartyActors[i & BYTE_MASK].interaction_flags);
                } else {
                    Actor_EndInteraction((Actor*)((i & BYTE_MASK) * sizeof(Actor) + (uptr)base));
                }
                continue;
            }
        }
        if ((g_CurrentActor->interaction_flags & ACTOR_INTERACTION_PENDING) != 0) {
            Game_RunAreaAction();
            continue;
        }
        g_ActorModeHandlers[SELF(Actor)->header.mode]((u8*)((i & BYTE_MASK) * sizeof(Actor) + (uptr)base));
    }
}
