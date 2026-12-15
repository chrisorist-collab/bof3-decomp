/* The member swap and the battler row swap. */
#include "engine/game/00/game_00.h"

/* The battler rows embed the character record as `chr`; byte 0x79 indexes g_CharSlot and `character_index` stores the mapped record id. */
/* func_801BE738 */
MATCH void Party_MemberSwap(u32 slot_a, u32 slot_b, u32 skip_state) {
    Party_BattlersSwapRows(slot_a & BYTE_MASK, slot_b & BYTE_MASK, skip_state & BYTE_MASK);

    g_GameState = &g_Game.members[slot_a & BYTE_MASK];
    SELF_SET(g_GameState);
    Party_MemberLoadSprite(g_GameState->chr.character_id, slot_a & BYTE_MASK);
    g_GameState->chr             = g_SaveData.characters[g_CharSlot[g_GameState->chr.character_id]];
    g_GameState->character_index = g_CharSlot[g_GameState->chr.character_id];

    g_GameState = &g_Game.members[slot_b & BYTE_MASK];
    SELF_SET(g_GameState);
    Party_MemberLoadSprite(g_GameState->chr.character_id, slot_b & BYTE_MASK);
    g_GameState->chr             = g_SaveData.characters[g_CharSlot[g_GameState->chr.character_id]];
    g_GameState->character_index = g_CharSlot[g_GameState->chr.character_id];
}

/* func_801BE920 */
MATCH void Party_BattlersSwapRows(s32 slot_a, s32 slot_b, s32 skip_state) {
    u8  val_b;
    s32 val_w;

    val_b                                       = g_Game.members[(u8)slot_a].chr.character_id;
    g_Game.members[(u8)slot_a].chr.character_id = g_Game.members[(u8)slot_b].chr.character_id;
    g_Game.members[(u8)slot_b].chr.character_id = val_b;
    if (!(skip_state & BYTE_MASK)) {
        val_b                                 = g_Game.members[(u8)slot_a].facing;
        g_Game.members[(u8)slot_a].facing     = g_Game.members[(u8)slot_b].facing;
        g_Game.members[(u8)slot_b].facing     = val_b;
        val_b                                 = g_Game.members[(u8)slot_a].draw_layer;
        g_Game.members[(u8)slot_a].draw_layer = g_Game.members[(u8)slot_b].draw_layer;
        g_Game.members[(u8)slot_b].draw_layer = val_b;
        val_b                                 = g_Game.members[(u8)slot_a].status.field.flags.unsigned_value;
        g_Game.members[(u8)slot_a].status.field.flags.unsigned_value =
            g_Game.members[(u8)slot_b].status.field.flags.unsigned_value;
        g_Game.members[(u8)slot_b].status.field.flags.unsigned_value = val_b;
        val_w                                                        = g_Game.members[(u8)slot_a].pos.x.fixed;
        g_Game.members[(u8)slot_a].pos.x.fixed                       = g_Game.members[(u8)slot_b].pos.x.fixed;
        g_Game.members[(u8)slot_b].pos.x.fixed                       = val_w;
        val_w                                                        = g_Game.members[(u8)slot_a].pos.y.fixed;
        g_Game.members[(u8)slot_a].pos.y.fixed                       = g_Game.members[(u8)slot_b].pos.y.fixed;
        g_Game.members[(u8)slot_b].pos.y.fixed                       = val_w;
        val_w                                                        = g_Game.members[(u8)slot_a].pos.z.fixed;
        g_Game.members[(u8)slot_a].pos.z.fixed                       = g_Game.members[(u8)slot_b].pos.z.fixed;
        g_Game.members[(u8)slot_b].pos.z.fixed                       = val_w;
    }
    val_w                                            = g_Game.members[(u8)slot_a].vars[0];
    g_Game.members[(u8)slot_a].vars[0]               = g_Game.members[(u8)slot_b].vars[0];
    g_Game.members[(u8)slot_b].vars[0]               = val_w;
    val_w                                            = g_Game.members[(u8)slot_a].vars[1];
    g_Game.members[(u8)slot_a].vars[1]               = g_Game.members[(u8)slot_b].vars[1];
    g_Game.members[(u8)slot_b].vars[1]               = val_w;
    val_w                                            = g_Game.members[(u8)slot_a].vars[2];
    g_Game.members[(u8)slot_a].vars[2]               = g_Game.members[(u8)slot_b].vars[2];
    g_Game.members[(u8)slot_b].vars[2]               = val_w;
    val_b                                            = g_Game.members[(u8)slot_a].u.turn.command.type;
    g_Game.members[(u8)slot_a].u.turn.command.type   = g_Game.members[(u8)slot_b].u.turn.command.type;
    g_Game.members[(u8)slot_b].u.turn.command.type   = val_b;
    val_b                                            = g_Game.members[(u8)slot_a].u.turn.command.target;
    g_Game.members[(u8)slot_a].u.turn.command.target = g_Game.members[(u8)slot_b].u.turn.command.target;
    g_Game.members[(u8)slot_b].u.turn.command.target = val_b;
    g_Game.members[(u8)slot_a].script_record         = 0xFF;
    g_Game.members[(u8)slot_b].script_record         = 0xFF;
}

/* The retail passes the roll in $a0 and the callee discards it, so the value is caller context and not part of the shared no-argument prototype. */

/* Typed view of the party stats table (the 0xA4-byte Character rows). */

/* func_801BEBB0 */
MATCH void Party_RollPreemptiveBattle(void) {
    u8* base;
    u8* cell;
    s32 slot;
    s32 one;
    s32 offset;
    u8  count;
    u8  random;
    u8  id;

    count  = 0;
    base   = &g_Game.members[0].param.vars;
    *base  = 0xFF;
    slot   = 0;
    /* FAKE: a local holding 1 places li s4,1 after the slot init; pure-C best 96.32%. */
    one    = 1;
    cell   = base + (DECOMP_OFFSETOF(PartyMember, chr.character_id) - DECOMP_OFFSETOF(PartyMember, param));
    offset = 0;
    do {
        while ((random = RANDOM_MASK(0x7F)) >= 101) {
        }
        if (slot < g_Game.party_size) {
            if (g_SaveData.characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][slot]]]
                    .stats.surprise_chance >= random) {
                id = Actor_FindFreeSpawned();
                if (id != GAME_NONE) {
                    g_SpawnedActors[id].header.flags = one;
                    g_SpawnedActors[id].type         = 6;
                    g_SpawnedActors[id].area_slot    = one;
                    g_SpawnedActors[id].screen_x     = *(u16*)(((u8*)&g_Game.members[0].screen_x) + offset);
                    g_SpawnedActors[id].screen_y     = *(u16*)(((u8*)&g_Game.members[0].screen_x) + offset + 2);
                    g_SpawnedActors[id].vx           = s_BattleStartOffsets[cell[0]][0];
                    g_SpawnedActors[id].selection    = s_BattleStartOffsets[cell[0]][1];
                    /* FAKE: keeps the selection store ahead of the work record's id store (retail order). */
                    FAKE_ORDER_FENCE();
                    g_Game.members[0].param.vars = id;
                }
                count++;
            }
        } else if (random < 51) {
            count++;
        }
        cell += sizeof(PartyMember);
        slot++;
        offset += sizeof(PartyMember);
    } while (slot < 5);
    if (count == 5) {
        g_Battle.outcome.surprise = 1;
    } else if (count == 0) {
        g_Battle.outcome.surprise = 2;
    } else {
        g_Battle.outcome.surprise = 0;
    }
}
