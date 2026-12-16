/* The party stat rebuild. */
#include "engine/game/00/game_00.h"

#define CHAR_REBUILD_PAD_BYTES 8

/* func_801C16B8 */
MATCH void Char_RebuildPartyStats(void) {
    Character* record;
    s32        count;
    s32        dest_off;
    Character* src_base;
    u8*        dest_base;
    /* FAKE: address-taken 8-byte local reserves retail's unused frame slot; the pointer itself is never dereferenced. */
    u8         buffer[CHAR_REBUILD_PAD_BYTES];
    u8*        buffer_ptr;

    buffer_ptr = buffer;
    count      = 0;
    record     = g_SaveData.characters;
    do {
        if (g_SaveData.characters[count].party_flags & 0x1) {
            g_SaveData.characters[count].fatigue = 0;
            Char_RebuildStats(record);
            g_SaveData.characters[count].status    = 0;
            g_SaveData.characters[count].willpower = g_SaveData.characters[count].stats.willpower;
            g_SaveData.characters[count].hp        = g_SaveData.characters[count].stats.max_hp;
            g_SaveData.characters[count].ap        = g_SaveData.characters[count].stats.max_ap;
        }
        record += 1;
        count += 1;
    } while (count < CHAR_INDEX_COUNT);

    /* Signed gate: retail tests the party byte with blez. */
    /* Signed gate: retail tests the party byte with blez. */
    count = 0;
    if ((s16)g_Game.party_size > 0) {
        src_base  = g_SaveData.characters;
        dest_base = g_BattlePartyCharacters;
        dest_off  = 0;
        do {
            /* Destination offset-first addition keeps retail's addu operand order. */
            *(Character*)(dest_off + (uptr)dest_base) =
                src_base[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_FIELD][count]]];
            dest_off += sizeof(PartyMember);
            count += 1;
        } while (count < g_PartySize);
    }
}

/* func_801C1840 */
MATCH void Char_ClearBattleAbilityCursors(void) {
    u8* entry;
    u8* cell;
    s32 outer;
    s32 inner;

    outer = 0;
    entry = (u8*)g_SaveData.battle_ability_cursors;
loop:
    inner = 2;
    cell  = entry + 2;
    do {
        *cell = 0;
        inner -= 1;
        cell -= 1;
    } while (inner >= 0);
    outer += 1;
    entry += 3;
    if (outer < 3) {
        goto loop;
    }
}
