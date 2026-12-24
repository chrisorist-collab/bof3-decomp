/* The party actor spawn from a definition row and the attached spawn with fixed flags. */
#include "engine/game/00/game_00.h"
#include "platform/seams.h"

typedef struct SpawnScript {
    u8 dir_var;
    u8 x_half;
    u8 x_tile;
    u8 y_half;
    u8 y_tile;
    u8 mode;
    u8 move_mode;
    u8 step;
    u8 option_flags;
    u8 def_row;
    u8 script_index;
    u8 index;
    u8 message_id_hi;
    u8 message_id_lo;
} SpawnScript;

/* Spawns a party actor row from a type 11 setup record that names its scene record by row index. */
/* func_801A6C98 */
MATCH void Actor_SpawnPartyFromDefRow(u8* record) {
    u8*          script;
    SpawnScript* data;
    u8*          src;
    Actor*       work;
    u8*          shared;
    u32          x;
    u32          y;
    s32          off;
    u8           index;
    Actor*       tail;
    Actor*       entry;

    script = record;
    off    = script[9] * sizeof(AreaDefRow);
    SELF_SET(&g_PartyActors[Seam_PartyActorSlot(script[0xB], PARTY_ACTOR_COUNT)]);
    g_CurrentActor         = &g_PartyActors[Seam_PartyActorSlot(script[0xB], PARTY_ACTOR_COUNT)];
    src                    = (u8*)((AreaLoad*)g_AreaLoads[g_GameArea.area_id])->def_rows + off;
    SELF(Actor)->direction = script[0] & 0xF;

    Actor_ResetMotion();
    Actor_TurnRampClear(Seam_PartyActorSlot(script[0xB], PARTY_ACTOR_COUNT));
    SYS_InitScratchpad(src);

    x    = TO_COORD(script[2]);
    work = SELF(Actor);
    if (script[1] != 0) {
        x |= COORD_HALF;
    }
    work->pos.x.fixed = x;

    y = TO_COORD(script[4]);
    if (script[3] != 0) {
        y |= COORD_HALF;
    }
    work->pos.y.fixed             = y;
    COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(work->pos.x.fixed, y);
    data                          = (SpawnScript*)script;

    work                     = SELF(Actor);
    work->header.mode        = data->mode;
    SELF(Actor)->header.step = data->step;
    SELF(Actor)->vars[3]     = (data->dir_var >> 4) - 1;
    tail                     = SELF(Actor);
    shared                   = tail->range_54.table;
    tail->gravity            = 0;
    tail->args[1]            = 0;
    tail->args[0]            = 0;
    tail->voice_flags.raw    = shared[2];

    index               = data->index;
    entry               = &g_PartyActors[Seam_PartyActorSlot(index, PARTY_ACTOR_COUNT)];
    entry->best_dist_sq = 0;
    entry->walk_dest_y  = 0;
    g_PartyActors[Seam_PartyActorSlot(index, PARTY_ACTOR_COUNT)].walk_dest_x        = 0;
    g_PartyActors[Seam_PartyActorSlot(data->index, PARTY_ACTOR_COUNT)].script_index = data->script_index;
    g_PartyActors[Seam_PartyActorSlot(data->index, PARTY_ACTOR_COUNT)].move_mode    = data->move_mode;
    g_PartyActors[Seam_PartyActorSlot(data->index, PARTY_ACTOR_COUNT)].message_id =
        (data->message_id_lo | (data->message_id_hi << 8));
    g_PartyActors[Seam_PartyActorSlot(data->index, PARTY_ACTOR_COUNT)].action_index = 0x7F;

    Actor_SetOptionFlags((u8*)data + 8);
    SELF(Actor)->tint.delta.r   = -0x80;
    SELF(Actor)->tint.delta.b   = -0x80;
    SELF(Actor)->tint.delta.g   = -0x80;
    SELF(Actor)->tint.rgb.flags = 2;
}

/* Spawns an actor from a type 5 setup record: attach bytes, no tint byte, tint flags fixed at 2. */
/* func_801A6F58 */
MATCH void Actor_SpawnAttachedFixedFlags(u8* script) {
    s16    slot;
    Actor* work;

    slot = g_ScratchPad.cells.halves[0];
    if (slot >= ENTITY_MAX) {
        return;
    }

    SELF_SET(&g_Actors[slot]);
    GAME_WORK_AREA_PTR = &g_Actors[slot];

    g_ScratchPad.cells.ray.y = ((script[1] << 8) | script[2]);

    Actor_ResetMotion();
    Area_SceneSelectRecord(g_ScratchPad.cells.ray.y);

    SELF(Actor)->header.flags = ACTOR_FLAG_IN_USE;

    work                                               = SELF(Actor);
    g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_x = work->pos.x.fixed =
        TO_COORD(script[6]) | (script[5] != 0 ? COORD_HALF : 0);

    g_Actors[g_ScratchPad.cells.halves[0]].walk_dest_y = work->pos.y.fixed =
        TO_COORD(script[8]) | (script[7] != 0 ? COORD_HALF : 0);

    g_Actors[g_ScratchPad.cells.halves[0]].best_dist_sq = 0;

    COORD_INT(SELF(Actor)->pos.z) = Area_HeightSample(work->pos.x.fixed, work->pos.y.fixed);
    SELF(Actor)->header.mode      = script[9];
    SELF(Actor)->header.step      = script[0xB];
    SELF(Actor)->direction        = script[0] & 0xF;
    SELF(Actor)->vars[3]          = script[0] >> 4;
    SELF(Actor)->args[0]          = script[0x10];
    SELF(Actor)->args[1]          = script[0x11];

    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_width  = script[3];
    g_Actors[g_ScratchPad.cells.halves[0]].ext.bounds.half_height = script[4];
    g_Actors[g_ScratchPad.cells.halves[0]].message_id             = (script[0xE] | (script[0xD] << 8));
    g_Actors[g_ScratchPad.cells.halves[0]].script_index           = script[0xF];
    g_Actors[g_ScratchPad.cells.halves[0]].move_mode              = script[0xA];
    g_Actors[g_ScratchPad.cells.halves[0]].action_index           = 0x7F;

    Actor_SetOptionFlags(script + 0xC);

    SELF(Actor)->tint.rgb.r     = 0;
    SELF(Actor)->tint.rgb.b     = 0;
    SELF(Actor)->tint.rgb.g     = 0;
    SELF(Actor)->tint.rgb.flags = 2;

    Actor_StartFacingScript();

    g_ScratchPad.cells.halves[0]++;
}
