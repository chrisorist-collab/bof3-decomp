#include "engine/game/00/game_00.h"

/* D_80195FE0 */
u8 s_FairyConstructionThresholds[FAIRY_AREA_LIMIT_COUNT] = {0x14, 0x14, 0x14, 0x28, 0x14, 0x14,
                                                            0x3C, 0x14, 0x14, 0x14, 0x0D, 0x00};

/* D_80195FEC */
FloorDamageColors g_PartyFloorDamageColors = {
    {
     PARTY_DAMAGE_COLOR_RED, PARTY_DAMAGE_COLOR_RED,
     PARTY_DAMAGE_COLOR_RED, PARTY_DAMAGE_COLOR_RED,
     PARTY_DAMAGE_COLOR_PURPLE, PARTY_DAMAGE_COLOR_YELLOW,
     PARTY_DAMAGE_COLOR_BLUE, PARTY_DAMAGE_COLOR_BLUE,
     PARTY_DAMAGE_COLOR_BLUE, }
};

/* D_80195FF8 */
FloorDamages g_PartyFloorDamages = {
    {
     {4, 0, 0},
     {8, 0, 0},
     {16, 0, 0},
     {32, 0, 0},
     {2, 0, STATUS_POISONED},
     {0, 0, STATUS_CONFUSED},
     {0, 4, 0},
     {0, 8, 0},
     {0, 32, 0},
     },
};

/* D_80196014 */
PaletteColors g_PartyDamageColors = {
    {0x0010, 0x4010, 0x0210, 0x4000}
};
