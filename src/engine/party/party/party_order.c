/* The party order count. */
#include "engine/game/00/game_00.h"

/* func_801BDB7C */
MATCH u8 Party_CountOrder(u8 order) {
    s32 index    = 0;
    /* FAKE: pin holds 0xFF sentinel in a2. */
    s32 sentinel = 0xFF;
    u32 masked   = order & sentinel;
    u8* base     = g_PartyOrders[PARTY_ORDER_FIELD];
    s32 off      = masked * 3;
    u8* cell     = base + off;

    while (index < 3) {
        if (*cell == sentinel) {
            break;
        }
        index++;
        cell++;
    }
    return index;
}

/* func_801BDBC4 */
MATCH void Party_ReadFieldInput(void) {
    s32 i;
    s32 offset;
    s32 count;
    u8  found;

    found = 0;
    if (g_GameArea.request_flags & AREA_LOAD_FLAG_WORLD_MAP) {
        i = 0;
        if (i < g_Game.party_size) {
            count  = g_Game.party_size;
            offset = 0;
        loop:
            if (g_SaveData.characters[(&g_Game.members[0].character_index)[offset]].status & STATUS_CONFUSED) {
                found = 1;
            }
            i++;
            offset += sizeof(PartyMember);
            if (i < count) {
                /* A structured loop would hoist the table bases. */
                goto loop;
            }
        }
    } else if (g_SaveData.characters[g_Game.members[0].character_index].status & STATUS_CONFUSED) {
        found = 1;
    }
    if (found != 0) {
        g_Game.input =
            (g_PadStates[0].held & INPUT_ACTION_BUTTONS) | (((g_PadStates[0].held & (PADLup | PADLright)) << 2) |
                                                            ((g_PadStates[0].held & (PADLdown | PADLleft)) >> 2));
    } else {
        g_Game.input = g_PadStates[0].held;
    }
}

/* func_801BDCF8 */
MATCH s16 Party_ClampFloorHeight(s32 x, s32 y) {
    s16 floor_z;
    s16 limit;
    s32 delta;

    floor_z = Area_HeightSample(x, y);
    limit   = COORD_INT(SELF(Actor)->pos.z);
    delta   = limit;
    delta -= floor_z;
    delta = ABS(delta);
    delta = delta < 0x101;
    if (!delta) {
        floor_z = limit;
    }
    return floor_z;
}
