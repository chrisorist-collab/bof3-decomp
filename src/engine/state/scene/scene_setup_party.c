/* The scene party setup. */
#include "engine/game/00/game_00.h"

static void Scene_PlacePartyMembers(s32 count, u8* ids);

#define SP_VALUES ((u8*)&g_ScratchPad.cells.bytes[4] - 4)
#define SP_SLOTS  ((u8*)&g_ScratchPad.cells.bytes[4])
#define SP_TAKEN  ((u8*)&g_ScratchPad.cells.halves[4])

/* func_801BE1B0 */
MATCH s32 Scene_SetupParty(u32 scene) {
    u8** lists;
    u8*  ids;
    u8   command;
    u32  type;
    u8   count;
    u8   size;
    s32  i;
    s32  j;

    lists   = ((AreaLoad*)g_AreaLoads[g_GameAreaId])->scripts_14;
    ids     = lists[(u8)scene];
    count   = *ids & 0xF;
    command = *ids++;
    type    = command & 0xC0;
    if (type == 0) {
        size = g_PartySize;
        if (size != count)
            return 1;
        for (i = 0; i < size; i++)
            SP_TAKEN[i] = g_PartyFieldOrder[i];
        for (i = 0; i < count; i++) {
            if (ids[i] != 0x80) {
                for (j = 0; j < g_PartySize; j++) {
                    if (g_Game.members[j].chr.character_id == ids[i]) {
                        SP_VALUES[i] = (u8)g_Game.members[j].script_section.value;
                        SP_SLOTS[i]  = j;
                        SP_TAKEN[j]  = 0xFF;
                        break;
                    }
                }
                if (j == g_PartySize)
                    return 1;
            } else {
                for (j = 0; j < g_PartySize; j++) {
                    if (SP_TAKEN[j] != GAME_NONE) {
                        SP_VALUES[i] = (u8)g_Game.members[j].script_section.value;
                        SP_SLOTS[i]  = j;
                        SP_TAKEN[j]  = 0xFF;
                        break;
                    }
                }
            }
        }
        for (i = 0; i < count; i++)
            g_PartyFieldOrder[i] = g_Game.members[SP_SLOTS[i]].chr.character_id;
        for (i = 0; i < count - 1; i++) {
            if (i != SP_SLOTS[i]) {
                Party_MemberSwap((u8)i, SP_SLOTS[i], 0);
                for (j = i; j < count; j++) {
                    if (i == SP_SLOTS[j]) {
                        SP_SLOTS[j] = SP_SLOTS[i];
                        break;
                    }
                }
            }
        }
        ids += count;
    } else if (type == 0x80) {
        if (g_PartySize < (u32)count)
            return 1;
    }
    Scene_PlacePartyMembers(g_PartySize, ids);
    ids += count;
    command &= 0x30;
    if (command & 0x20)
        g_GameFlags |= GAME_FLAG_SCROLL_LOCK;
    if (command == 0x30)
        ((void (*)(u8))Area_ScrollStartRoute)(*ids);
    g_GameFlags |= GAME_FLAG_SCRIPT_ACTIVE;
    g_AreaWalkFlags |= AREA_WALK_MAP_LOADING;
    return 0;
}

/* func_801BE574 */
MATCH static void Scene_PlacePartyMembers(s32 count, u8* ids) {
    s32 i;

    for (i = 0; i < (count & BYTE_MASK); i++) {
        SELF_SET(&g_Game.members[i]);
        ((u8*)g_Game.members)[i * sizeof(PartyMember)] &= 0xDF;
        ACTOR_CLEAR_TINT();
        SELF(Actor)->tint.rgb.flags = 2;
        Party_BattlersClearState(i & BYTE_MASK);
        SELF(Actor)->header.mode  = 2;
        SELF(Actor)->option_flags = 0;
        SELF(Actor)->timer        = 0;
        g_Game.members[i].u.field.index =
            PSX_PACK_ADDR(((uptr*)((AreaLoad*)g_AreaLoads[g_GameAreaId])->actor_indices)[ids[i]]);
        Scene_ClearMemberState(
            (GameReset*)&((u8*)g_Game.members)[i * sizeof(PartyMember) + DECOMP_OFFSETOF(PartyMember, u.field)]);
        GFX_PaletteLoad((SELF(Actor)->vars[2] << 6) + GAME_PALETTE_STAGE, 0);
    }
    g_AreaWalkFlags &= ~AREA_WALK_BUSY_ALL;
}

/* func_801BE710 */
MATCH void Scene_ClearMemberState(GameReset* record) {
    record->cursor       = 0;
    record->wait         = 0;
    record->count        = 0;
    record->direction    = 0;
    record->flags        = 0;
    record->countdown    = 0;
    record->script_index = 0;
    record->move_mode    = 3;
}
