#ifndef OVERLAY_BATTLE_BATL_OVR_00_H
#define OVERLAY_BATTLE_BATL_OVR_00_H

#include "overlays/battle/battle.h"

#define BATTLE_GAME_OVER_STEP_COUNT  5
#define BATTLE_GAME_OVER_COORD_COUNT 2

/* FAKE: g_Battle.ui_step as a global of its own; the sites that use it match only with a separate symbol. */
FAKE_ALIAS_DECL(u8 g_BattleUIStep);
extern PORT(const) Callback g_BattleGameOverStepHandlers[BATTLE_GAME_OVER_STEP_COUNT];

/* The party's start screen positions: one 24-byte row per party size, three (x, y) s32 pairs
 * copied to each member's screen_x and screen_y. */
extern s32 g_BattleGameOverPartyPositions[BATTLE_PARTY_CHARACTERS_COUNT][BATTLE_PARTY_CHARACTERS_COUNT]
                                         [BATTLE_GAME_OVER_COORD_COUNT];

#endif
