/* The field actor slot search, state read, claim and spawn. */
#include "engine/slus/slus.h"

/* Returns the index of the first empty record at g_Actors, or 0xFF when all 0x1E records are occupied (Actor_FindFreeSpawned searches g_SpawnedActors). */
/* func_8015CA48 */
MATCH s32 Actor_FindFreeField(void) {
    s32 index;

    index = 0;
    while ((index & BYTE_MASK) < 30U) {
        if (g_Actors[index & BYTE_MASK].header.flags == 0) {
            return index & BYTE_MASK;
        }
        index++;
    }
    return 0xFF;
}

/* Reads the scratchpad work record: with mode byte +0x4A == 1 it returns 2 when half the entry index (+0x58) matches the filter byte (+0x49), else the length of the indexed stream entry at +0x50; otherwise the raw index halfword. */
/* func_8015CA9C */
MATCH u16 Actor_ReadState(void) {
    Actor* record;
    u8*    entry;
    u32    pc;
    s32    next_pc;

    record = SELF(Actor);
    if (record->anim_delay == 1) {
        pc = record->script_pc;
        if (((u16)pc >> 1) == record->script_step_count) {
            next_pc = 2;
        } else {
            entry = record->script + (u16)pc;
            if (*entry >= 0x80) {
                next_pc = (entry[1] << 1) + 2;
            } else {
                next_pc = pc + 2;
            }
        }
    } else {
        next_pc = record->script_pc;
    }
    return next_pc;
}

/* Claims the free record slot reported by Actor_FindFreeSpawned and fills its header, the two signed words, the id byte and the two halfword fields. */
/* func_8015CB18 */
MATCH s32 Actor_ClaimSlot(s32 raw_id, s32 raw_vx, s32 raw_selection, s32 raw_x, s32 raw_y) {
    u16 id        = raw_id;
    s8  vx        = raw_vx;
    s8  selection = raw_selection;
    s16 x         = raw_x;
    u16 y         = raw_y;
    u8  byte_value;
    s16 half_value;
    s32 slot;

    slot       = Actor_FindFreeSpawned() & BYTE_MASK;
    byte_value = id;
    half_value = x;
    if (slot != GAME_NONE) {
        g_SpawnedActors[slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[slot].type         = 6;
        g_SpawnedActors[slot].vx           = vx;
        g_SpawnedActors[slot].area_slot    = byte_value;
        g_SpawnedActors[slot].selection    = selection;
        g_SpawnedActors[slot].screen_x     = half_value;
        g_SpawnedActors[slot].screen_y     = y;
    }
    return slot;
}

/* Claims the record slot returned by Actor_FindFreeSpawned and fills it: flag and type bytes, the caller's byte argument, two sign-extended byte fields and three coordinate fields; a slot index of 0xFF is left untouched. */
/* func_8015CC00 */
MATCH s32 Actor_SpawnAt(s32 raw_id, s32 vx, s32 selection, s32 x, s32 y, s32 z) {
    u8  id = raw_id;
    s32 actor_slot;
    u32 offset;

    actor_slot = Actor_FindFreeSpawned() & BYTE_MASK;
    if (actor_slot != GAME_NONE) {
        offset                                   = actor_slot * 0x74u;
        g_SpawnedActors[actor_slot].header.flags = ACTOR_FLAG_IN_USE;
        g_SpawnedActors[actor_slot].type         = 0x19;
        g_SpawnedActors[actor_slot].area_slot    = id;
        g_SpawnedActors[actor_slot].vx           = (s8)vx;
        g_SpawnedActors[actor_slot].selection    = (s8)selection;
        g_SpawnedActors[actor_slot].pos.x.fixed  = x;
        g_SpawnedActors[actor_slot].pos.y.fixed  = y;
        g_SpawnedActors[actor_slot].pos.z.fixed  = z;
    }
    return actor_slot;
}
