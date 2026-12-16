/* The member sprite load, the battlers build and the palette load. */
#include "engine/game/00/game_00.h"

/* func_801C1254 */
/* Loads the party member's field sprite into the work record. */
/* func_801C1254 */
MATCH void Party_MemberLoadSprite(s32 character_id, s32 party_slot) {
    Actor*    work;
    const u8* base;
    const u8* entry;
    s32       index;
    s32       key;
    s32       masked;
    u8        hint;
    s32       slot;
    /* FAKE: retail accumulates the record value in v0. */
    FAKE_REG(s32, value, "v0");
    Actor* first;
    u8*    next;
    Actor* next_5d;

    index = 0;
    key   = character_id & BYTE_MASK;
    hint  = g_EmiLoadedCharacterIndex;
    base  = g_PartyArchiveMembers[0];
    entry = base + (hint & 0x7F) * 3;
    do {
        if (entry[index & BYTE_MASK] == key) {
            /* The mode table hit leaves the loop with index at the match. */
            goto found;
        }
        index++;
    } while ((index & BYTE_MASK) < 3U);
found:
    GFX_PaletteFreeFadeTarget(SELF(void));

    first                       = SELF(Actor);
    masked                      = index & BYTE_MASK;
    first->script_section       = masked;
    value                       = (&MEM_PTR(CharacterSprites, CHARACTER_SPRITES_BASE)->section_offset[0])[masked];
    first->active_flags         = 1;
    next                        = SELF(u8) + 0x27u;
    first->sprite_section       = MEM_PTR(u8, CHARACTER_SPRITES_BASE) + value;
    next[0]                     = (party_slot + 0x78);
    slot                        = party_slot & BYTE_MASK;
    SELF(Actor)->palette_8bit   = PALETTE_TYPE_CELLS_2;
    SELF(Actor)->sheet_page     = 5;
    SELF(Actor)->sheet_row      = (slot * 0x50);
    SELF(Actor)->rotation       = g_CharFootprintFlags[key];
    work                        = SELF(Actor);
    work->draw_layer            = g_AreaDrawMode;
    value                       = work->voice_flags.raw & ~0xFF;
    work->voice_flags.raw       = value;
    next_5d                     = SELF(Actor);
    LOW(work->voice_flags.raw)  = value | (work->rotation != 0);
    next_5d->tint.rgb.r         = 0;
    SELF(Actor)->tint.rgb.g     = 0;
    SELF(Actor)->tint.rgb.b     = 0;
    SELF(Actor)->tint.rgb.flags = 0;
    GFX_PaletteLoad((slot * 0x40) + GAME_PALETTE_STAGE, 0);
}

/* func_801C1400 */
MATCH void Party_BattlersBuild(u32 order) {
    s32          i;
    u8           type;
    u8*          entry_table;
    Character*   record_base;
    PartyMember* battler;
    if (g_GameRequest != GAME_REQUEST_SHOP) {
        Party_BattlersReset();
    }
    for (i = 0; i < g_Game.party_size; i++) {
        battler        = &g_BattlePartyBattlers[i];
        g_Game.current = battler;
        SELF_SET(battler);
        battler->header.flags = PARTY_MEMBER_FLAG_OCCUPIED;
        entry_table           = g_SaveData.party.order[0];
        SELF(Actor)->vars[2]  = i;
        Party_MemberLoadSprite(*((entry_table + ((order & BYTE_MASK) * 3)) + i), i & BYTE_MASK);
        SELF(Actor)->scale_flag           = 0;
        SELF(Actor)->scale.x              = 65536;
        SELF(Actor)->scale.y              = 65536;
        type                              = g_CharSlot[*((entry_table + ((order & BYTE_MASK) * 3)) + i)];
        g_Game.members[i].character_index = type;
        record_base                       = g_SaveData.characters;
        g_BattlePartyBattlers[i].chr      = record_base[type];
        g_BattlePartyBattlers[i].status.field.flags.unsigned_value &= 0xFE;
        if ((order & BYTE_MASK) != 0) {
            if ((g_Characters[g_Game.members[i].character_index].status & STATUS_POISONED) != 0) {
                GFX_PaletteAllocFade(SELF(void), -4, -8, 0, 0);
            }
        } else {
            Party_SetFieldFlagsByStatus();
        }
    }
}

/* func_801C1630 */
MATCH void Party_LoadPalettes(void) {
    Actor* work;
    s32    i;
    u8*    block;

    for (i = 0; i < g_PartySize; i++) {
        work  = (Actor*)&g_Game.members[i];
        block = GAME_PALETTE_STAGE + i * 0x40;
        SELF_SET(work);
        GFX_PaletteFreeFadeTarget(work);
        GFX_PaletteLoad(block, 0);
    }
}
