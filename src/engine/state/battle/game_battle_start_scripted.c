#include "engine/game/00/game_00.h"
#include "hooks/mods.h"

/* func_801C7A54 */
MATCH void Game_BattleStartScripted(u8 mode_byte) {
    u8 seed;

    (void)HOOK_EVENT(HOOK_BATTLE_BEFORE, mode_byte);
    g_Battle.encounter      = mode_byte;
    g_PartyLeaderMode[0]    = 5;
    g_PartyLeaderStep[0]    = 0;
    g_PartyLeaderSubStep[0] = 0;
    g_PartyLeaderPick[0]    = 0;
    g_AreaWalkFlags |= AREA_WALK_TRANSITION;
    seed                      = s_BattleEncounters[mode_byte & BYTE_MASK].options;
    g_Battle.outcome.surprise = 0;
    g_Battle.outcome.options  = seed;
}
