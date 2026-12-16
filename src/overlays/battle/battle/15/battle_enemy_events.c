/* The enemy events: which ones trigger and how they run. */
#include "battle_15.h"

static void Battle_SetEnemyEventTriggered(EnemyBattler* enemy, s32 bit, u8 set);

static u8 Battle_ActionHasElement(u16 required_mask);
static u8 Battle_OtherEventsTriggered(s32 skip_index, s32 enemy_slot);
static u8 Battle_EnemyEventTriggered(volatile EnemyBattler* enemy, s32 bit_index);

/* Applies the event packet and, for a once-only trigger, marks it triggered. */
#define BATTLE_TRIGGER_ENEMY_EVENT(condition)                 \
    if (condition) {                                          \
        Battle_ApplyEnemyEvent(g_BattleCurrentEnemy, packet); \
    }

#define BATTLE_TRIGGER_ENEMY_EVENT_ONCE(condition)                      \
    if (condition) {                                                    \
        if (Battle_EnemyEventTriggered(g_BattleCurrentEnemy, i) == 0) { \
            Battle_ApplyEnemyEvent(g_BattleCurrentEnemy, packet);       \
            Battle_SetEnemyEventTriggered(g_BattleCurrentEnemy, i, 1);  \
        }                                                               \
    }

/* walks the four battle event packets of the current enemy type and
 * triggers the ones whose condition holds, then hands the frame to the
 * event dispatcher.
 */
/* func_8009BBE8 */
MATCH void Battle_TriggerEnemyEvents(void) {
    BattleEventPacket* packet;
    u8                 i;

    for (i = 0; i < ENEMY_AI_COUNT; i++) {
        packet = &BATTLE_ENEMY_EVENTS[g_BattleCurrentEnemy->type].packets[i];
        switch (packet->type) {
            case BATTLE_EVENT_HIT_FIRE:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(Battle_ActionHasElement(ELEM_FIRE));
                break;
            case BATTLE_EVENT_HIT_FROST:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(Battle_ActionHasElement(ELEM_FROST));
                break;
            case BATTLE_EVENT_HIT_ELECTRIC:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(Battle_ActionHasElement(ELEM_ELECTRIC));
                break;
            case BATTLE_EVENT_HIT_EARTH:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(Battle_ActionHasElement(ELEM_EARTH));
                break;
            case BATTLE_EVENT_HIT_WIND:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(Battle_ActionHasElement(ELEM_WIND));
                break;
            case BATTLE_EVENT_HIT_HOLY:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(Battle_ActionHasElement(ELEM_HOLY));
                break;
            case BATTLE_EVENT_HIT_PSIONIC:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(Battle_ActionHasElement(ELEM_PSIONIC));
                break;
            case BATTLE_EVENT_HIT_DEATH:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(Battle_ActionHasElement(ELEM_DEATH));
                break;
            case BATTLE_EVENT_HIT_STATUS:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(Battle_ActionHasElement(ELEM_STATUS));
                break;
            case BATTLE_EVENT_HIT_BY_ABILITY:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(LOBU(g_Battle.action_type) == BATTLE_ACTION_ABILITY &&
                                                g_BattleCurrentEnemy->turn.hp_change != 0);
                break;
            case BATTLE_EVENT_HIT_BY_ATTACK:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(LOBU(g_Battle.action_type) == BATTLE_ACTION_ATTACK &&
                                                g_BattleCurrentEnemy->turn.hp_change != 0);
                break;
            case BATTLE_EVENT_BLINDED:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE((g_BattleCurrentEnemy->status & STATUS_BLIND) != 0);
                break;
            case BATTLE_EVENT_POISONED:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE((g_BattleCurrentEnemy->status & STATUS_POISONED) != 0);
                break;
            case BATTLE_EVENT_NOTHING_TO_STEAL:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(g_BattleCurrentEnemy->drops[0].rate == 0);
                break;
            case BATTLE_EVENT_REPEAT_HIT_FIRE:
                BATTLE_TRIGGER_ENEMY_EVENT(Battle_ActionHasElement(ELEM_FIRE));
                break;
            case BATTLE_EVENT_REPEAT_HIT_FROST:
                BATTLE_TRIGGER_ENEMY_EVENT(Battle_ActionHasElement(ELEM_FROST));
                break;
            case BATTLE_EVENT_REPEAT_HIT_ELECTRIC:
                BATTLE_TRIGGER_ENEMY_EVENT(Battle_ActionHasElement(ELEM_ELECTRIC));
                break;
            case BATTLE_EVENT_REPEAT_HIT_BY_ATTACK:
                BATTLE_TRIGGER_ENEMY_EVENT(LOBU(g_Battle.action_type) == BATTLE_ACTION_ATTACK &&
                                           g_BattleCurrentEnemy->turn.hp_change != 0);
                break;
            case BATTLE_EVENT_LETHAL_HIT:
                BATTLE_TRIGGER_ENEMY_EVENT_ONCE(g_BattleCurrentEnemy->hp <= g_BattleCurrentEnemy->turn.hp_change);
                break;
        }
    }
    Battle_MergeEnemyPanels();
}

#define BATTLE_UPDATE_ENEMY_EVENT(condition)                    \
    {                                                           \
        if (condition) {                                        \
            if (Battle_EnemyEventTriggered(enemy, i) == 0) {    \
                Battle_ApplyEnemyEvent(enemy, packet);          \
                Battle_SetEnemyEventTriggered(enemy, i, 1);     \
            }                                                   \
        } else if (Battle_EnemyEventTriggered(enemy, i) != 0) { \
            Battle_SetEnemyEventTriggered(enemy, i, 0);         \
        }                                                       \
    }

/* Fires or clears the event packets of each enemy slot by their conditions. */
/* func_8009BFC4 */
MATCH void Battle_RunEnemyEvents(void) {
    BattleEventPacket* packet;
    EnemyBattler*      enemy;
    u8                 enemy_slot;
    u8                 i;
    u8                 other_enemy;
    u8                 count;

    for (enemy_slot = 0; enemy_slot < 8; enemy_slot++) {
        if (Battle_SlotIsBlocked((u8)(enemy_slot + 3)) != 0) {
            continue;
        }

        enemy = &g_BattleEnemyBattlers[enemy_slot];
        for (i = 0; i < ENEMY_AI_COUNT; i++) {
            packet = &BATTLE_ENEMY_EVENTS[g_BattleEnemyBattlers[enemy_slot].type].packets[i];
            switch (packet->type) {
                case BATTLE_EVENT_HP_QUARTER:
                    BATTLE_UPDATE_ENEMY_EVENT(enemy->hp <= enemy->stats.max_hp / 4);
                    break;
                case BATTLE_EVENT_HP_HALF:
                    BATTLE_UPDATE_ENEMY_EVENT(enemy->hp <= enemy->stats.max_hp / 2);
                    break;
                case BATTLE_EVENT_AP_FIFTH:
                    BATTLE_UPDATE_ENEMY_EVENT(enemy->ap <= enemy->stats.max_ap / 5);
                    break;
                case BATTLE_EVENT_ENEMY_LOW_HP:
                    count = 0;
                    for (other_enemy = 0; other_enemy < 8; other_enemy++) {
                        if (Battle_SlotIsBlocked((u8)(other_enemy + 3)) == 0 &&
                            (g_BattleEnemyBattlers[other_enemy].status & STATUS_LOW_HP) != 0) {
                            count++;
                        }
                    }
                    BATTLE_UPDATE_ENEMY_EVENT(count != 0);
                    break;
                case BATTLE_EVENT_ENEMY_DOWN:
                    BATTLE_UPDATE_ENEMY_EVENT(g_Battle.enemy_count > g_Battle.living_enemy_count);
                    break;
                case BATTLE_EVENT_LAST_ENEMY:
                    BATTLE_UPDATE_ENEMY_EVENT(g_Battle.living_enemy_count == 1);
                    break;
                case BATTLE_EVENT_HP_OVER_HALF:
                    BATTLE_UPDATE_ENEMY_EVENT(enemy->hp > enemy->stats.max_hp / 2);
                    break;
                case BATTLE_EVENT_AP_OVER_HALF:
                    BATTLE_UPDATE_ENEMY_EVENT(enemy->ap > enemy->stats.max_ap / 2);
                    break;
                case BATTLE_EVENT_ROUND_2:
                    BATTLE_UPDATE_ENEMY_EVENT(g_Battle.round == 2);
                    break;
                case BATTLE_EVENT_ROUND_10:
                    BATTLE_UPDATE_ENEMY_EVENT(g_Battle.round == 10);
                    break;
                case BATTLE_EVENT_OUTLEVELED:
                    BATTLE_UPDATE_ENEMY_EVENT((s32)g_Game.members[0].chr.level - enemy->level >= 6);
                    break;
                case BATTLE_EVENT_EVEN_ROUND:
                    BATTLE_UPDATE_ENEMY_EVENT((g_Battle.round & 1) == 0);
                    break;
                case BATTLE_EVENT_ODD_ROUND:
                    BATTLE_UPDATE_ENEMY_EVENT((g_Battle.round & 1) != 0);
                    break;
                case BATTLE_EVENT_THIRD_ROUND:
                    BATTLE_UPDATE_ENEMY_EVENT(g_Battle.round % 3 == 0);
                    break;
                case BATTLE_EVENT_NOT_THIRD_ROUND:
                    BATTLE_UPDATE_ENEMY_EVENT(g_Battle.round % 3 != 0);
                    break;
                case BATTLE_EVENT_ONE_MEMBER_LEFT:
                    BATTLE_UPDATE_ENEMY_EVENT(g_Battle.living_party_count == 1);
                    break;
                case BATTLE_EVENT_NOT_ONE_MEMBER_LEFT:
                    BATTLE_UPDATE_ENEMY_EVENT(g_Battle.living_party_count != 1);
                    break;
                case BATTLE_EVENT_NO_ENEMY_DOWN:
                    BATTLE_UPDATE_ENEMY_EVENT(g_Battle.living_enemy_count == g_Battle.enemy_count);
                    break;
                case BATTLE_EVENT_NOT_LAST_ENEMY:
                    BATTLE_UPDATE_ENEMY_EVENT(g_Battle.living_enemy_count != 1);
                    break;
                case BATTLE_EVENT_OTHERS_TRIGGERED:
                    BATTLE_UPDATE_ENEMY_EVENT(Battle_OtherEventsTriggered(i, enemy_slot));
                    break;
                case 39:
                    BATTLE_UPDATE_ENEMY_EVENT(g_Battle.enemy_event_selector == 1);
                    break;
            }
        }
    }
    Battle_MergeEnemyPanels();
}

#undef BATTLE_UPDATE_ENEMY_EVENT

/* func_8009C794 */
MATCH static u8 Battle_OtherEventsTriggered(s32 skip_index, s32 enemy_slot) {
    u8* slot;
    u8* battler;
    s32 enemy;
    s32 count;
    u8  index;

    count = 0;
    enemy = enemy_slot & BYTE_MASK;
    do {
        index = (count & BYTE_MASK);
        if (index != (skip_index & BYTE_MASK)) {
            slot    = (u8*)&ENCOUNTER_ENEMIES[g_BattleEnemyBattlers[enemy].type];
            battler = slot + index * 0x10u;
            if (battler[0x34] == BATTLE_EVENT_NONE) {
                return 0;
            }
            if (Battle_EnemyEventTriggered(&g_BattleEnemyBattlers[enemy], index) == 0) {
                return 0;
            }
        }
        count++;
    } while ((count & BYTE_MASK) < 4U);
    return 1;
}

/* func_8009C868 */
MATCH static u8 Battle_EnemyEventTriggered(volatile EnemyBattler* enemy, s32 bit_index) {
    return ((enemy->triggered_events >> bit_index) & 0x1U);
}

/* func_8009C87C */
MATCH static void Battle_SetEnemyEventTriggered(EnemyBattler* enemy, s32 bit, u8 set) {
    u8 mask;

    mask = BIT(bit);
    if (set != 0) {
        enemy->triggered_events |= mask;
    } else {
        enemy->triggered_events &= ~mask;
    }
}

/* FAKE: the second sample of the action-type byte is a non-volatile read through
 * g_BattleActionType_nv. Retail issues a separate %hi/%lo load for it; the
 * canonical g_Battle.action_type shares the first sample's `lui` and is 12 bytes shorter.
 */

/* func_8009C8AC */
MATCH static u8 Battle_ActionHasElement(u16 required_mask) {
    u32 action_type;
    u32 slot;

    if (g_BattleCurrentEnemy->turn.hp_change == 0)
        return false;

    action_type = LOBU(g_Battle.action_type);
    if (action_type == BATTLE_ACTION_ABILITY) {
        if (g_AbilityTraits[g_Battle.action_id].mask & required_mask)
            return true;
        action_type = g_BattleActionType_nv;
    }
    if (action_type == BATTLE_ACTION_ATTACK) {
        slot = LOBU(g_Battle.active_battler);
        if (!BATTLER_IS_PLAYER(slot))
            return false;
        if (required_mask & ELEM_DEATH)
            return false;
        if (g_Weapons[g_Game.members[slot].chr.equip.weapon].element & required_mask)
            return true;
    }
    return false;
}

static u8 s_gap_80096800[BATTLE_RODATA_GAP_BYTES] = {
    0x11,
    0x00,
    0x00,
    0x00,
};
