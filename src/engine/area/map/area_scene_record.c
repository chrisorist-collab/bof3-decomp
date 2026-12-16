/* The scene record select. */
#include "engine/slus/slus.h"

#define SCENE_RECORD_PAD_BYTES 8

/* Copies the matching eight-byte selection record into the active scratch work record, including its paired palette bytes; returns true when the table has no matching id. */
/* FAKE: retail accesses the word at +0x70 whole; the member is the byte the entity rows use. */
/* func_8014DD3C */
MATCH bool Area_SceneSelectRecord(s32 wanted_id) {
    s32 i;
    u16 id;
    u32 mask;
    u8* count_ptr;
    /* FAKE: empty frame allocation. */
    u8  scratch[SCENE_RECORD_PAD_BYTES];
    s32 palette_offset;
    u8* unused;
    s32 count;

    unused = scratch;
    i      = 0;
    count  = g_AreaSceneRecordCount;
    if (count > 0) {
        wanted_id &= HALF_MASK;
        mask      = ~0xFF;
        count_ptr = MEM_PTR(u8, SCENE_TABLE_BASE);
        do {
            id = g_SceneActorDefs[i].id;
            if (id == wanted_id) {
                SELF(Actor)->sheet_page     = g_SceneActorDefs[i].texture_page;
                SELF(Actor)->sheet_row      = g_SceneActorDefs[i].texture_v;
                SELF(Actor)->clut_select    = g_SceneActorDefs[i].clut_select;
                palette_offset              = id * 2;
                SELF(Actor)->palette_8bit   = g_SceneActorDefs[i].texture_mode;
                SELF(Actor)->script_section = g_SceneActorDefs[i].script_section;
                SELF(Actor)->voice_flags.raw &= mask;
                /* FAKE: non-const byte view of the flag table; a const read lets the address loads fold. */
                SELF(Actor)->voice_flags.raw = ((u8*)g_SceneFlagPairs)[palette_offset];
                SELF(Actor)->rotation        = ((u8*)g_SceneFlagPairs)[palette_offset + 1];
                return false;
            }
            i++;
        } while (i < *count_ptr);
    }
    return true;
}

/* func_8014DE78 */
MATCH s8 Area_FindOverlappingActor(void) {
    Actor* self;
    s32    range;
    s8     i;

    i    = 0;
    self = SELF(Actor);
    for (; i < ACTOR_COUNT + PARTY_ACTOR_COUNT; i++) {
        if (!ACTOR_IN_USE(g_Actors[i])) {
            continue;
        }
        if (!(g_Actors[i].active_flags & ACTOR_ACTIVE_READY)) {
            continue;
        }
        if (g_Actors[i].vars[3] != 0xA) {
            continue;
        }
        if (&g_Actors[i] == (Actor*)self) {
            continue;
        }
        if (g_Actors[i].range_54.table[3] & 0x10) {
            continue;
        }
        range = (s8)g_Actors[i].range_54.table[2] << 15;
        if (range < abs(self->pos.x.fixed - g_Actors[i].pos.x.fixed)) {
            continue;
        }
        if (range < abs(self->pos.y.fixed - g_Actors[i].pos.y.fixed)) {
            continue;
        }
        if (abs(COORD_INT(self->pos.z) - COORD_INT(g_Actors[i].pos.z)) < 769) {
            return i;
        }
    }
    return -1;
}
