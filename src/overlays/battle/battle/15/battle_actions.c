/* The action queue: queueing and committing a command, the random picks and the action sound. */
#include "battle_15.h"

static u8   Battle_PickRandomPartySlot(u8 excluded_slot);
static u8   Battle_PickRandomTarget(u8 excluded_slot);
static void Battle_PickBerserkTarget(s32 battler_index);
static bool Battle_IsReviveAbility(u8 battler_index);
static bool Battle_IsReviveItem(s32 type_index);

/* queues one battler action: allocates a queued slot, points it at
 *           the local or enemy work record, stores the signed magnitude and
 *           sets the action state from the target's flag byte.
 */
/* func_800AAC88 */
MATCH void Battle_QueueAction(s16 amount, u8 battler_index) {
    u8 action_slot;
    u8 target_flags;

    action_slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 1);

    g_BattleEffects[action_slot].param.vars = 0;

    if (battler_index < 3u) {
        g_BattleEffects[action_slot].target.party = &g_Game.members[battler_index];
        target_flags                              = g_Game.members[battler_index].u.turn.target_flags;
    } else {
        g_BattleEffects[action_slot].target.enemy = &ENEMY_COMBATANT(battler_index);
        target_flags                              = ENEMY_COMBATANT(battler_index).turn.target_flags;
    }

    if (amount < 0) {
        g_BattleEffects[action_slot].target_index.target_index = ABS(amount);
        g_BattleEffects[action_slot].palette                   = 6u;
    } else {
        g_BattleEffects[action_slot].target_index.target_index = amount;
        g_BattleEffects[action_slot].palette                   = 0u;
    }

    if (!(target_flags & BATTLE_HIT_HP)) {
        g_BattleEffects[action_slot].detail.label = 4u;
        return;
    }
    if (!(target_flags & BATTLE_HIT_HP_LANDED)) {
        if (target_flags & BATTLE_HIT_HP_MAX) {
            g_BattleEffects[action_slot].palette      = 6u;
            g_BattleEffects[action_slot].detail.label = 2u;
            return;
        }
    }
    if (amount != 0) {
        g_BattleEffects[action_slot].detail.label = 0u;
        return;
    }
    if (!(target_flags & BATTLE_HIT_HP_LANDED)) {
        g_BattleEffects[action_slot].detail.label = 3u;
        return;
    }
    g_BattleEffects[action_slot].detail.label = 0u;
}

/* allocates a queued battle-action slot, binds it to a battler,
 * records the signed target index, and selects the action mode from the
 * battler's status flags.
 */

/* func_800AAEBC */
MATCH void Battle_QueueActionEffect(s16 target_index, u8 battler_index) {
    u8 action_slot;
    u8 target_flags;

    action_slot                             = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 1);
    g_BattleEffects[action_slot].param.vars = 1u;

    if (BATTLER_IS_PLAYER(battler_index)) {
        g_BattleEffects[action_slot].target.party = &g_Game.members[battler_index];
        target_flags                              = g_Game.members[battler_index].u.turn.target_flags;
    } else {
        g_BattleEffects[action_slot].target.enemy = &ENEMY_COMBATANT(battler_index);
        target_flags                              = ENEMY_COMBATANT(battler_index).turn.target_flags;
    }

    if (target_index < 0) {
        g_BattleEffects[action_slot].target_index.target_index = ABS(target_index);
        g_BattleEffects[action_slot].palette                   = 1u;
    } else {
        g_BattleEffects[action_slot].target_index.target_index = target_index;
        g_BattleEffects[action_slot].palette                   = 2u;
    }

    if (!(target_flags & BATTLE_HIT_AP)) {
        g_BattleEffects[action_slot].detail.label = 4u;
        return;
    }
    if (target_flags & BATTLE_HIT_AP_LANDED) {
        g_BattleEffects[action_slot].detail.label = 0u;
    } else if (target_flags & BATTLE_HIT_AP_MAX) {
        g_BattleEffects[action_slot].palette      = 1u;
        g_BattleEffects[action_slot].detail.label = 2u;
        return;
    } else {
        g_BattleEffects[action_slot].detail.label = 0u;
    }
}

/* Commits a party battler's queued command: retargets when the battler cannot act on it, then
 * fills g_Battle.action_type and g_Battle.target_selector for the action handler. */
/* func_800AB0B8 */
MATCH void Battle_CommitCommand(s32 battler) {
    BattleTurn* turn;
    u8*         battle_flags;
    s32         target;

    turn = &g_Game.members[(u8)battler].u.turn;
    /* FAKE: the loop weights keep the turn pointer live in the retail register. */
    do {
        g_Battle.action_type = turn->command.type;
    } while (0);
    if ((g_Game.members[(u8)battler].chr.status & STATUS_CONFUSED) ||
        (g_Game.members[(u8)battler].u.turn.action_flags.value &
         (BATTLER_ACTION_CHARGING | BATTLER_ACTION_DRAGON_FORM_BERSERK)) ||
        (g_Game.members[(u8)battler].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED)) {
        if (Battle_CheckInfluenceTarget((u8)battler) != 0) {
            if (g_Game.members[(u8)battler].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED) {
                goto after_retarget;
            }
            if ((rand() & 7) >= 3 && g_Battle.living_party_count != 1) {
                g_Battle.target_selector = Battle_PickRandomPartySlot((u8)battler);
            } else {
                g_Battle.target_selector = Battle_TargetNext((rand() & 7) + 3);
            }
        }
        do {
            turn->command.type = BATTLE_COMMAND_ATTACK;
        } while (0);
        g_Battle.action_type = BATTLE_COMMAND_ATTACK;
        return;
    }
after_retarget:
    if (turn->action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED) {
        Battle_PickBerserkTarget((u8)battler);
        return;
    }
    battle_flags = (u8*)&g_Battle.flags;
    if (*(u16*)battle_flags & BATTLE_STATE_COMMAND_ARMED) {
        Battle_PickTopLevelEnemy();
        return;
    }
    target = turn->command.target;
    if (target & BATTLE_TARGET_BOTH_SIDES) {
        g_Battle.target_selector = target;
        return;
    }
    switch (turn->command.type) {
        case BATTLE_COMMAND_EXAMINE:
        case BATTLE_COMMAND_ATTACK:
            battler = target;
            /* FAKE: keep the target in the saved battler register before passing it. */
            FAKE_OPAQUE(battler);
            if (Battle_SlotIsBlocked(battler) != 0) {
                goto reject_target;
                case BATTLE_COMMAND_ABILITY:
                    if (Battle_SlotIsBlocked(target) == 0) {
                        break;
                    }
                    if ((u8)Battle_IsReviveAbility((u8)battler) != 0) {
                        break;
                    }
                    if (turn->command.target >= BATTLE_PARTY_CHARACTERS_COUNT) {
                        goto select_enemy;
                    }
                    if (g_Abilities[turn->command.id].targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                        goto reject_target;
                    }
                    if (g_Battle.living_party_count != 1) {
                        g_Battle.target_selector = Battle_PickRandomPartySlot((u8)battler);
                        return;
                    }
            }
            g_Battle.target_selector = battler;
            return;

        select_enemy:
            g_Battle.target_selector = Battle_TargetNext(turn->command.target);
            return;

        reject_target:
            Battle_PickTopLevelEnemy();
            return;
        case BATTLE_COMMAND_ITEM:
            if (Battle_SlotIsBlocked(target) == 0) {
                break;
            }
            if ((u8)Battle_IsReviveItem((u8)battler) != 0) {
                break;
            }
            if (turn->command.target < BATTLE_PARTY_CHARACTERS_COUNT) {
                if (Item_GetFlags(turn->command.id >> 8, turn->command.id & 0xFF) & ITEM_SHOW_NAME) {
                    Battle_PickTopLevelEnemy();
                    return;
                }
                if (turn->command.target < BATTLE_PARTY_CHARACTERS_COUNT) {
                    if (g_Battle.living_party_count != 1) {
                        /* FAKE: keep the random call before the single-party selector store. */
                        do {
                            g_Battle.target_selector = Battle_PickRandomPartySlot((u8)battler);
                        } while (0);
                    } else {
                        battle_flags +=
                            DECOMP_OFFSETOF(BattleState, target_selector) - DECOMP_OFFSETOF(BattleState, flags);
                        *battle_flags = battler;
                    }
                } else if (g_Battle.living_enemy_count != 1) {
                    g_Battle.target_selector = Battle_PickRandomTarget(turn->command.target);
                } else {
                    g_Battle.target_selector = Battle_TargetNext(turn->command.target);
                }
            } else {
                g_Battle.target_selector = Battle_TargetNext(turn->command.target);
            }
            return;
        default:
            return;
    }
    /* FAKE: the loop weight keeps the original target load on the shared store path. */
    do {
        do {
            g_Battle.target_selector = turn->command.target;
        } while (0);
    } while (0);
}

/* func_800AB470 */
MATCH static bool Battle_IsReviveAbility(u8 battler_index) {
    u16 command_id;

    command_id = g_Game.members[battler_index].u.turn.command.id;
    if (command_id == 0x4C)
        return 1;
    if (command_id == 0x4D)
        return 1;
    if (command_id != 0xB4)
        return command_id == 0xB5;
    return 1;
}

/* @returns 1 if the value at the type_index row in D_80145FAA equals 0xE or
 * 0x128.
 */
/* func_800AB4BC */
MATCH static bool Battle_IsReviveItem(s32 type_index) {
    u16 command_id;

    command_id = g_Game.members[type_index & BYTE_MASK].u.turn.command.id;
    if (command_id != 0xE)
        return command_id == 0x128;
    return 1;
}

/* picks the next frontend cursor id: on a half-or-higher 1-in-8
 * roll (unless the living-player count is 1) it advances the blocked-entry
 * list through Battle_PickRandomPartySlot, otherwise it rolls 3..10 through Battle_TargetNext,
 * then stores the chosen id at g_Battle.target_selector.
 */
/* func_800AB4F8 */
MATCH static void Battle_PickEnemyTarget(s32 excluded_id) {
    u8 result;

    if ((RANDOM_MASK(7) >= 4) && (g_Battle.living_party_count != 1)) {
        result = Battle_PickRandomPartySlot(excluded_id & BYTE_MASK);
    } else {
        result = Battle_TargetNext(RANDOM_MASK(7) + 3);
    }
    g_Battle.target_selector = result;
}

/* func_800AB570 */
MATCH static void Battle_PickBerserkTarget(s32 battler_index) {
    u8 index;
    u8 charge;
    u8 target;

    index  = battler_index & BYTE_MASK;
    charge = g_Game.members[index].charge_counter;
    if ((s8)g_Game.members[index].charge_counter >= 6) {
        charge = 5;
    }
    if ((RANDOM_MOD(20)) < (s8)charge && g_Battle.living_party_count != 1) {
        target = Battle_PickRandomPartySlot(index);
    } else {
        target = Battle_TargetNext(RANDOM_MASK(7) + 3);
    }
    g_Battle.target_selector                  = target;
    g_Game.members[index].u.turn.command.type = BATTLE_COMMAND_ATTACK;
    g_Battle.action_type                      = BATTLE_ACTION_ATTACK;
}

/* func_800AB68C */
MATCH static u8 Battle_PickRandomPartySlot(u8 excluded_slot) {
    u8  choices[8];
    u8  count;
    u8  slot;
    s32 random_value;

    count = 0u;
    for (slot = 0u; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
        if ((Battle_SlotIsBlocked(slot) == 0u) && (excluded_slot != slot)) {
            choices[count] = slot;
            count += 1u;
        }
    }

    PORT(if (count == 0u) { return excluded_slot; })
    random_value = rand();

    return choices[random_value % count];
}

#include "overlays/battle/battle/Battle_PickRandomTarget.h"

/* Cue id table: seven SE ids per battle-event flag bit 7. */
/* Player cue index tables. */
/* Enemy cue rows: one 0x118-byte row per enemy slot, cue index at +0. */

/* Queues the current battler's battle SE id from the event flag row.
 */
/* func_800AB834 */
MATCH void Battle_PlayActionSound(void) {
    u8 row;
    u8 battler;

    row     = LOBU(g_Battle.flags) >> 7;
    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        SND_SEPlay(g_BattleAttackSounds[LOBU(g_Battle.flags) >> 7]
                                       [D_801C90ED[g_Game.members[battler].chr.equip.weapon * 0x18]]);
    } else {
        /* FAKE: the out-of-range all-ones mask is an identity, but its overflow flag
         * stops fold from distributing (battler - 3) * 0x118, so the index is
         * subtracted before the multiply as in retail; found by trying rewrites; pure-C
         * best 94.55% (slot local), plain spelling 67.27%. */
        SND_SEPlay(g_BattleAttackSounds[row][ENEMY_COMBATANT(battler).hit_sound_id]);
    }
}

/* Queues a battler action record from the local or enemy work entry and copies its target offsets and stage id. */
/* func_800AB910 */
MATCH void Battle_StartHitEffect(void) {
    PartyMember* work;
    PartyMember* current;
    u8           slot;
    u8           target;

    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 3);
    g_BattleEffects[slot].target.party = SELF(PartyMember);
    target                             = g_Battle.active_battler;
    if ((u32)target < 3) {
        if (((BattleTurn*)g_Battle.active_turn)->damage_flags.value & 2) {
            g_BattleEffects[slot].detail.sound = 7;
        } else {
            g_BattleEffects[slot].detail.sound = g_Weapons[g_Game.members[target].chr.equip.weapon].sound;
        }
    } else {
        if (((BattleTurn*)g_Battle.active_turn)->damage_flags.value & 2) {
            g_BattleEffects[slot].detail.sound = 7;
        } else {
            g_BattleEffects[slot].detail.sound = ENEMY_COMBATANT(target).hit_sound_id;
        }
    }
    work = SELF(PartyMember);
    if ((u32)work->slot < 3) {
        current = g_Game.current;
        g_BattleEffects[slot].screen_x =
            work->screen_x.value + g_BattlePanelOffsets[current->chr.character_id][work->facing].x;
        g_BattleEffects[slot].screen_y =
            work->screen_y.value + g_BattlePanelOffsets[current->chr.character_id][work->facing].y;
        g_BattleEffects[slot].depth  = work->depth;
        g_BattleEffects[slot].facing = g_Game.members[work->slot].facing;
    } else {
        g_BattleEffects[slot].screen_x = work->screen_x.value + g_BattleCurrentEnemy->panel_offset_x;
        g_BattleEffects[slot].screen_y = work->screen_y.value + g_BattleCurrentEnemy->panel_offset_y;
        g_BattleEffects[slot].depth    = work->depth;
        g_BattleEffects[slot].facing   = ENEMY_COMBATANT(work->slot).facing;
    }
}

/* func_800ABBA4 */
MATCH void Battle_InitEncounter(void) {
    if (BATTLE_IS_SCRIPTED()) {
        Battle_LoadScriptedEncounter();
        return;
    }
    Battle_InitEnemies();
}
