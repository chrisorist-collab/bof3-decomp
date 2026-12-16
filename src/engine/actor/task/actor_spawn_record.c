/* The actor spawn from a record: route, blocker, attached, voiced, action and battle entry. */
#include "engine/game/00/game_00.h"

/* Claims the next actor slot, loads its scene record, and initializes its 16.16 position and ground height. */
#define ACTOR_SPAWN_RECORD_HEAD(script, x_int, x_half, y_int, y_half)                                             \
    slot = g_ScratchPad.cells.halves[0];                                                                          \
    if (slot >= ENTITY_MAX) {                                                                                     \
        return;                                                                                                   \
    }                                                                                                             \
    SELF_SET(&g_Actors[slot]);                                                                                    \
    GAME_WORK_AREA_PTR       = &g_Actors[slot];                                                                   \
    g_ScratchPad.cells.ray.y = (((script)[1] << 8) | (script)[2]);                                                \
    Actor_ResetMotion();                                                                                          \
    Area_SceneSelectRecord(g_ScratchPad.cells.ray.y);                                                             \
    SELF(Actor)->header.flags                          = ACTOR_FLAG_IN_USE;                                       \
    work                                               = SELF(Actor);                                             \
    g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_x = work->pos.x.fixed =                                      \
        TO_COORD((script)[x_int]) | ((script)[x_half] != 0 ? COORD_HALF : 0);                                     \
    g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_y = work->pos.y.fixed =                                      \
        TO_COORD((script)[y_int]) | ((script)[y_half] != 0 ? COORD_HALF : 0);                                     \
    g_Actors[g_ScratchPad.cells.halves[0]].best_dist_sq = 0;                                                      \
    COORD_INT(SELF(Actor)->pos.z)                       = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed)

/* Applies transparency/tint flags (preserving retail r/b/g store order), starts the facing script, and advances the slot counter. */
#define ACTOR_SPAWN_RECORD_TAIL(script)                           \
    if ((script)[3] & 0x80) {                                     \
        SELF(Actor)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT; \
    }                                                             \
    SELF(Actor)->tint.rgb.r     = 0;                              \
    SELF(Actor)->tint.rgb.b     = 0;                              \
    SELF(Actor)->tint.rgb.g     = 0;                              \
    SELF(Actor)->tint.rgb.flags = (script)[3] & 0xF;              \
    Actor_StartFacingScript();                                    \
    g_ScratchPad.cells.halves[0]++

/* Spawns an actor in the next free slot from a scene script record. */
/* func_801A4D54 */
MATCH void Actor_SpawnFromRecord(u8* script) {
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 7, 6, 9, 8);
    SELF(Actor)->header.mode = script[0xA];
    SELF(Actor)->header.step = script[0xC];
    SELF(Actor)->direction   = script[0] & 0xF;
    SELF(Actor)->vars[3]     = script[0] >> 4;

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[5];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = (script[0xF] | (script[0xE] << 8));
    g_Actors[g_ScratchPad.cells.halves[0]].script_index           = script[0x10];
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xB];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = ACTOR_ACTION_NONE;

    Actor_SetOptionFlags(script + 0xD);
    ACTOR_SPAWN_RECORD_TAIL(script);
}

/* Spawns an actor from a type 1 setup record: Actor_SpawnFromRecord without the route row byte. */
/* func_801A50C0 */
MATCH void Actor_SpawnNoRoute(u8* script) {
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 7, 6, 9, 8);
    SELF(Actor)->header.mode = script[0xA];
    SELF(Actor)->header.step = script[0xC];
    SELF(Actor)->direction   = script[0] & 0xF;
    SELF(Actor)->vars[3]     = script[0] >> 4;

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[5];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = (script[0xF] | (script[0xE] << 8));
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xB];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = ACTOR_ACTION_NONE;

    Actor_SetOptionFlags(script + 0xD);
    ACTOR_SPAWN_RECORD_TAIL(script);
}

/* Spawns an actor from a short type 8 setup record and marks the cells under it as solid. */
/* func_801A5400 */
MATCH void Actor_SpawnBlocker(u8* script) {
    Actor* coord_record;
    Actor* cell_record_a;
    Actor* slot_record;
    Actor* dist_record;
    Actor* flags_record;
    Actor* bits_record;
    Actor* cell_record_b;
    Actor* cell_record_c;
    s16    dist;
    u8*    data;
    s16*   counter;
    u16*   counter_words;

    counter       = (s16*)&g_ScratchPad;
    counter_words = (u16*)&g_ScratchPad;
    data          = script;
    if (g_ScratchPad.cells.halves[0] < ENTITY_MAX) {
        slot_record = &g_Actors[g_ScratchPad.cells.halves[0]];
        SELF_SET(slot_record);
        g_CurrentActor   = slot_record;
        counter_words[1] = data[0x2] | (data[0x1] << 8);
        Actor_ResetMotion();
        Area_SceneSelectRecord(counter_words[1]);
        SELF(Actor)->header.flags                          = ACTOR_FLAG_IN_USE;
        coord_record                                       = SELF(Actor);
        g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_x = coord_record->pos.x.fixed =
            TO_COORD(data[0x5]) | (data[0x4] != 0 ? COORD_HALF : 0);
        g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_y = coord_record->pos.y.fixed =
            TO_COORD(data[0x7]) | (data[0x6] != 0 ? COORD_HALF : 0);
        g_Actors[g_ScratchPad.cells.halves[0]].best_dist_sq = 0;
        dist                          = Area_HeightSample(coord_record->pos.x.fixed, coord_record->pos.y.fixed);
        dist_record                   = SELF(Actor);
        COORD_INT(dist_record->pos.z) = dist;
        dist_record->header.mode      = data[0x8];
        SELF(Actor)->header.step      = data[0xA];
        SELF(Actor)->direction        = data[0] & 0xF;
        SELF(Actor)->vars[3]          = data[0] >> 4;
        g_Actors[g_ScratchPad.cells.halves[0]].message_id   = 0xFFFF;
        g_Actors[g_ScratchPad.cells.halves[0]].move_mode    = data[0x9];
        g_Actors[g_ScratchPad.cells.halves[0]].action_index = ACTOR_ACTION_NONE;
        Actor_SetOptionFlags(data + 0xB);
        if (data[0x3] & 0x80) {
            flags_record = SELF(Actor);
            flags_record->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        }
        SELF(Actor)->tint.rgb.r     = 0;
        SELF(Actor)->tint.rgb.b     = 0;
        SELF(Actor)->tint.rgb.g     = 0;
        SELF(Actor)->tint.rgb.flags = data[0x3] & 0xF;
        bits_record                 = SELF(Actor);
        bits_record->mirror         = (bits_record->option_flags >> ACTOR_OPT_NO_SCRIPT_START) & 0x1;
        Script_Select(SELF(Actor)->direction);
        cell_record_a = SELF(Actor);
        Area_CellSetCode(COORD_INT(cell_record_a->pos.x), COORD_INT(cell_record_a->pos.y), AREA_CELL_SOLID);
        cell_record_b = SELF(Actor);
        if (COORD_FRAC(cell_record_b->pos.x) != 0) {
            Area_CellSetCode((s16)((u16)COORD_INT(cell_record_b->pos.x) + 1), COORD_INT(cell_record_b->pos.y),
                             AREA_CELL_SOLID);
        }
        if (COORD_FRAC(SELF(Actor)->pos.y) != 0) {
            Area_CellSetCode(COORD_INT(SELF(Actor)->pos.x), (s16)(COORD_INT(SELF(Actor)->pos.y) + 1), AREA_CELL_SOLID);
        }
        cell_record_c = SELF(Actor);
        if ((COORD_FRAC(cell_record_c->pos.x) != 0) && (COORD_FRAC(cell_record_c->pos.y) != 0)) {
            Area_CellSetCode((s16)((u16)COORD_INT(cell_record_c->pos.x) + 1),
                             (s16)((u16)COORD_INT(cell_record_c->pos.y) + 1), AREA_CELL_SOLID);
        }
        g_ScratchPad.cells.halves[0]++;
    }
}

/* Spawns an actor from a type 2 setup record: Actor_SpawnFromRecord plus the attach actor and offset row bytes. */
/* func_801A57F0 */
MATCH void Actor_SpawnAttached(u8* script) {
    s32    coord_x;
    s32    coord_y;
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 7, 6, 9, 8);
    SELF(Actor)->header.mode = script[0xA];
    SELF(Actor)->header.step = script[0xC];
    SELF(Actor)->args[0]     = script[0x11];
    SELF(Actor)->args[1]     = script[0x12];
    SELF(Actor)->direction   = script[0] & 0xF;
    SELF(Actor)->vars[3]     = script[0] >> 4;

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[5];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = (script[0xF] | (script[0xE] << 8));
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xB];
    g_Actors[g_ScratchPad.cells.halves[0]].script_index           = script[0x10];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = ACTOR_ACTION_NONE;

    Actor_SetOptionFlags(script + 0xD);
    ACTOR_SPAWN_RECORD_TAIL(script);
}

/* Spawns an actor from a type 3 setup record: Actor_SpawnFromRecord plus a voice flags byte. */
/* func_801A5B78 */
MATCH void Actor_SpawnVoiced(u8* script) {
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 7, 6, 9, 8);
    SELF(Actor)->vars[3]         = script[0] >> 4;
    SELF(Actor)->direction       = script[0] & 0xF;
    SELF(Actor)->header.mode     = script[0xA];
    SELF(Actor)->header.step     = script[0xC];
    SELF(Actor)->voice_flags.raw = script[0x11];

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[5];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = (script[0xF] | (script[0xE] << 8));
    g_Actors[g_ScratchPad.cells.halves[0]].script_index           = script[0x10];
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xB];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = ACTOR_ACTION_NONE;

    Actor_SetOptionFlags(script + 0xD);
    ACTOR_SPAWN_RECORD_TAIL(script);
}

/* Spawns an actor from a type 4 setup record: byte 0x10 is the area action index, not a route row. */
/* func_801A5EFC */
MATCH void Actor_SpawnWithAction(u8* script) {
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 7, 6, 9, 8);
    SELF(Actor)->header.mode = script[0xA];
    SELF(Actor)->header.step = script[0xC];
    SELF(Actor)->direction   = script[0] & 0xF;
    SELF(Actor)->vars[3]     = script[0] >> 4;

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[5];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = script[0xF] | (script[0xE] << 8);
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xB];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = script[0x10];

    Actor_SetOptionFlags(script + 0xD);
    ACTOR_SPAWN_RECORD_TAIL(script);
}

/* Spawns a map actor from a type 7 setup record; its last byte is the entry id Battle_FindActorEntry matches. */
/* func_801A623C */
MATCH void Actor_SpawnBattleEntry(u8* script) {
    s16    slot;
    Actor* work;

    ACTOR_SPAWN_RECORD_HEAD(script, 6, 5, 8, 7);
    SELF(Actor)->header.mode = script[9];
    SELF(Actor)->header.step = script[0xB];
    SELF(Actor)->direction   = script[0] & 0xF;
    SELF(Actor)->vars[3]     = script[0] >> 4;

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[3];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = (script[0xE] | (script[0xD] << 8));
    g_Actors[g_ScratchPad.cells.halves[0]].script_index           = script[0xF];
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xA];
    g_Actors[g_ScratchPad.cells.halves[0]].fish_row               = script[0x10];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = ACTOR_ACTION_NONE;

    Actor_SetOptionFlags(script + 0xC);

    SELF(Actor)->tint.rgb.r     = 0;
    SELF(Actor)->tint.rgb.b     = 0;
    SELF(Actor)->tint.rgb.g     = 0;
    SELF(Actor)->tint.rgb.flags = 2;

    Actor_StartFacingScript();

    g_ScratchPad.cells.halves[0]++;
}

/* Spawns a party member actor from a scene script record. */
/* func_801A65A0 */
MATCH void Actor_SpawnPartyFromRecord(u8* script) {
    s16*   counter = (s16*)&g_ScratchPad;
    s16    slot;
    s32    coord_x;
    s32    coord_y;
    s16    dist;
    Actor* work;
    Actor* record;
    s32    slot_off;

    slot = *counter;
    if (slot < ENTITY_MAX) {
        SELF_SET(&g_Actors[slot]);
        g_CurrentActor = &g_Actors[slot];
        Actor_ResetMotion();
        Party_MemberLoadSprite(script[1], script[0xF]);
        SELF(Actor)->header.flags = ACTOR_FLAG_IN_USE;
        coord_x                   = TO_COORD(script[5]);
        slot_off                  = *counter * sizeof(Actor);
        work                      = SELF(Actor);
        if (script[4] != 0) {
            coord_x |= COORD_HALF;
        }
        work->pos.x.fixed              = coord_x;
        g_Actors[*counter].walk_dest_x = coord_x;
        /* FAKE: barrier pins the x store before the y loads. */
        FAKE_BARRIER();
        g_Actors[*counter].walk_dest_y = work->pos.y.fixed = TO_COORD(script[7]) | (script[6] != 0 ? COORD_HALF : 0);
        /* FAKE: forces the counter re-read before the next shadow store. */
        FAKE_BARRIER();
        g_Actors[*counter].best_dist_sq = 0;
        dist                            = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);
        record                          = SELF(Actor);
        COORD_INT(record->pos.z)        = (u16)dist;
        record->header.mode             = script[8];

        SELF(Actor)->header.step                 = script[0xA];
        SELF(Actor)->direction                   = script[0] & 0xF;
        SELF(Actor)->vars[3]                     = script[0] >> 4;
        g_Actors[*counter].ext.bounds.half_width = script[2];
        /* FAKE: forces the counter re-read after the halfword member store. */
        FAKE_BARRIER();
        g_Actors[*counter].ext.bounds.half_height = script[3];
        /* FAKE: forces the counter re-read after the halfword member store. */
        FAKE_BARRIER();
        g_Actors[*counter].message_id = (u16)(script[0xD] | (script[0xC] << 8));
        /* FAKE: forces the counter re-read after the halfword member store. */
        FAKE_BARRIER();
        g_Actors[*counter].script_index = script[0xE];
        g_Actors[*counter].move_mode    = script[9];
        g_Actors[*counter].action_index = ACTOR_ACTION_NONE;
        Actor_SetOptionFlags((u8*)script + 0xB);
        SELF(Actor)->tint.rgb.r     = 0;
        SELF(Actor)->tint.rgb.b     = 0;
        SELF(Actor)->tint.rgb.g     = 0;
        SELF(Actor)->tint.rgb.flags = 2;
        Actor_StartFacingScript();
        *counter = (u16)(*counter + 1);
    }
}
