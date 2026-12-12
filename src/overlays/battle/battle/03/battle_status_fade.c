/* The status fade effects. */
#include "battle_03.h"

/* func_801DDAB4 */
MATCH void Battle_StartStatusFade(u32 status) {
    if ((status & STATUS_POISONED) != 0u) {
        GFX_PaletteAllocFade(SELF(void), -6, -10, 0, 0);
    }
}

/* func_801DDAF0 */
MATCH static void Battle_SpawnPartyEffect(void) {
    PartyMember* target;
    PartyMember* source;
    u32          index;

    index                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 6u) & BYTE_MASK;
    target                              = SELF(PartyMember);
    g_BattleEffects[index].arg.count    = 0u;
    source                              = SELF(PartyMember);
    g_BattleEffects[index].target.party = target;
    g_BattleEffects[index].pos.x        = source->pos.x;
    g_BattleEffects[index].pos.y        = source->pos.y;
    g_BattleEffects[index].pos.z.fixed  = source->pos.z.fixed;
}

/* func_801DDB7C */
MATCH void Battle_SpawnActorEffects(void) {
    PartyMember*  work;
    EnemyBattler* enemy;
    u8            index;

    index = 0u;
    while (index < BATTLE_PARTY_CHARACTERS_COUNT) {
        if (ACTOR_IN_USE(g_Game.members[index])) {
            work = &g_Game.members[index];
            SELF_SET(work);
            g_GameState = work;
            Battle_SpawnPartyEffect();
        } else {
            Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 0u);
        }
        index += 1u;
    }

    index = BATTLE_PARTY_CHARACTERS_COUNT;
    while (index < COMBATANT_COUNT) {
        if (ACTOR_IN_USE(ENEMY_COMBATANT(index))) {
            enemy = &ENEMY_COMBATANT(index);
            SELF_SET(enemy);
            g_BattleCurrentEnemy = enemy;
            Battle_SpawnPartyEffect();
        } else {
            Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 0u);
        }
        index += 1u;
    }
}

/* func_801DDCB4 */
MATCH u8 Battle_RollStatusRecovery(u32 battler_index) {
    u32       counter_slot;
    u32       resistance_slot;
    u8        counter;
    const u8* penalty;
    s32       limit;
    s32       r100;
    const u8* penalties;

    counter_slot = battler_index & BYTE_MASK;
    if (BATTLER_IS_PLAYER(counter_slot)) {
        counter = g_Game.members[counter_slot].u.turn.counter;
    } else {
        counter = ENEMY_COMBATANT(counter_slot).turn.counter;
    }
    if (counter == 0u) {
        return 0u;
    }

    r100 = RANDOM_PERCENT();
    if (counter < 3u ? (s_BattleStatusRecoveryChances[counter] >= r100) : (r100 < 76)) {
        return 1u;
    }

    /* Reusing counter_slot across the roll changes mfhi from a2 to a1 at +0x8C. */
    penalties       = s_BattleStatusRecoveryPenalties;
    resistance_slot = battler_index & BYTE_MASK;
    if (BATTLER_IS_PLAYER(resistance_slot)) {
        penalty = &penalties[g_Game.members[resistance_slot].chr.stats.resistances[RES_INDEX_STATUS]];
    } else {
        penalty = &penalties[ENEMY_COMBATANT(resistance_slot).stats.resistances[RES_INDEX_STATUS]];
    }

    limit = 10000 - *penalty * 50;
    return (RANDOM_MOD(10000) <= limit) ? 1u : 0u;
}
