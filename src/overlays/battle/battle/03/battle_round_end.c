/* The end of a round: countdowns, status damage, and the messages that report them. */
#include "battle_03.h"
#include "hooks/online.h"

static void Battle_TickCountdowns(void);
static u8   Battle_GetActionLock(u8 battler_index);
static u8   Battle_EndRound(void);
static u8   Battle_HatchEggMembers(void);
static u8   Battle_RecoverPartySleep(void);
static u8   Battle_RecoverEnemySleep(void);
static u8   Battle_RecoverPartyConfusion(void);
static u8   Battle_RecoverEnemyConfusion(void);
static u8   Battle_ApplyPartyPoison(void);
static u8   Battle_ApplyTurnDamage(void);
static u8   Battle_StepBattlers(void);

static void Battle_UpdateRoundEnd(void);

/* Overlay head .data, 0x801D0C00..0x801D0C2C: the mode-handler table and
 * the entrance table the battle state machine copies to its stack. */

/* D_801D0C00 */
u32 g_BattleOverlayHeader = 16;

/* 0x801D0C04 */
/* D_801D0C04 */
ModeHandlers6 g_BattleModeHandlers = {
    Battle_DispatchStep, Battle_UpdateCommands, Battle_UpdateTurnSetup,
    Battle_UpdateTurns,  Battle_UpdateRoundEnd, Battle_UpdateResult,
};

/* 0x801D0C1C */
/* D_801D0C1C */
StepHandlers4 g_BattleEntrances = {
    Battle_OpenPanels,
    Battle_WaitForUI,
    Battle_InitPanels,
    Battle_EnterIntro,
};

/* func_801D3F6C */
MATCH void Battle_EndEffectLoad(void) {
    if (EMI_IsReady() != 0) {
        if (BATTLE_IS_SCRIPTED()) {
            g_Battle.boss_event_hook(BOSS_EVENT_EFFECTS_LOADED);
        }
        g_Battle.phase.step     = 3;
        g_Battle.phase.sub_step = 0;
        g_Battle.flags &= ~BATTLE_STATE_EFFECT_LOADING;
        GFX_PaletteCopy(26);
    }
}

/* func_801D3FEC */
MATCH void Battle_RunTurnLearn(void) {
    g_BattleTurnLearnSubStepHandlers[g_Battle.phase.sub_step]();
}

/* with the setup flag set and no pending slot, asks the selection helper for a state and advances the
 * selection stage to it, clearing the state byte when the helper accepts.
 */
/* func_801D4028 */
MATCH void Battle_TurnLearnTest(void) {
    u8 next;

    if ((g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) != 0) {
        if (g_BattlePendingSlotFlags == 0) {
            if ((Battle_LearnSkill() & BYTE_MASK) != 0) {
                g_Battle.selection = 0;
                next               = g_Battle.phase.sub_step + 1;
            } else {
                next = 2;
            }
            g_Battle.phase.sub_step = next;
        }
    }
}

/* scans the first three battle action slots and, per type mask bit 0x200, clears the slot's 0x8 flag and
 * appends a selection-ring record (the 0x24 ability name for the flagged type, else the 0x23 resource); when all are
 * past it advances the phase byte.
 */
/* func_801D409C */
MATCH void Battle_TurnLearnMessage(void) {
    u8*                     selection;
    u8*                     enemy_index;
    const volatile Ability* abilities;
    BattleAction*           action_ref;
    u16                     mask;
    u8                      index;
    s32                     clear_flag;
    u8*                     phase_byte;

    if (g_BattleMessageActive != 0) {
        return;
    }

    selection = &g_Battle.selection;
    if (*selection < 3) {
        clear_flag  = ~8;
        enemy_index = selection + 0x8F;
        abilities   = g_Abilities;
        do {
            (*selection)++;
            action_ref = g_Battle.action;
            mask       = g_AbilityTraits[action_ref->ability_id].mask;
            if (mask & 0x200) {
                if (!(g_Game.members[*selection - 1].u.turn.damage_flags.value & BATTLER_DAMAGE_LEARNING)) {
                    continue;
                }
                g_Game.members[*selection - 1].u.turn.damage_flags.value &= clear_flag;
                Battle_SetTextPartyName((u8)(*selection - 1));
                for (index = 0; index < 32; index++) {
                    g_TextVariable1[index] = 0;
                }
                for (index = 0; index < 12; index++) {
                    g_TextVariable1[index] = abilities[ENEMY_COMBATANT(*enemy_index).turn.command.id].name[index];
                }
                Battle_AddMessage(1, 0, UI_MessageGetText(BATTLE_TEXT_LEARNED));
                return;
            }
            if (g_Game.members[*selection - 1].u.turn.damage_flags.value & BATTLER_DAMAGE_LEARNING) {
                g_Game.members[*selection - 1].u.turn.damage_flags.value &= clear_flag;
                Battle_AddMessage(1, 0, UI_MessageGetText(BATTLE_TEXT_CANT_LEARN));
                return;
            }
        } while (g_Battle.selection < 3);
    }
    phase_byte  = &g_Battle.phase.sub_step;
    *phase_byte = *phase_byte + 1;
}

/* func_801D42B4 */
MATCH void Battle_TurnEnemyMessages(void) {
    u8 i;

    if (g_BattleMessageActive == 0) {
        if (g_BattleEnemyMessageCount != 0) {
            for (i = 0; i < 32; i++) {
                g_TextVariables[0][i] = 0;
            }
            for (i = 0; i < ENEMY_NAME_LENGTH; i++) {
                g_TextVariables[0][i] =
                    g_BattleEnemyBattlers[g_BattleEnemyMessages[g_BattleEnemyMessageCount - 1].owner_index].name[i];
            }
            Battle_AddMessage(1, 0, UI_MessageGetText(g_BattleEnemyMessages[g_BattleEnemyMessageCount - 1].panel_id));
            g_BattleEnemyMessageCount -= 1;
        } else {
            g_Battle.phase.step     = 4;
            g_Battle.phase.sub_step = 0;
        }
    }
}

/* Restarts the round step; for a pending reprisal, swaps the acting and saved
 * battler blocks, copies the actor's stats and queues its message.
 */
/* func_801D43EC */
MATCH void Battle_TurnEnd(void) {
    BattleActorSlot saved;
    u16*            battle_flags;
    u8              index;
    s32             flags;
    s32             slot;

    battle_flags = &g_Battle.flags;
    if ((*battle_flags & 4) && g_BattlePendingSlotFlags == 0) {
        *battle_flags &= 0xD7FB;
        g_Battle.phase.step     = 0;
        g_Battle.phase.sub_step = 0;
        if (BATTLE_IS_SCRIPTED()) {
            g_Battle.boss_event_hook(BOSS_EVENT_RESTART_BEGIN);
        }
        if (g_Battle.outcome.result != 0) {
            g_Battle.phase.mode = BATTLE_MODE_ROUND_END;
            g_Battle.phase.step = 2;
            return;
        }
        Battle_ResetFocusCounter();
        if (*battle_flags & BATTLE_STATE_REPRISAL_DONE) {
            *battle_flags &= ~BATTLE_STATE_REPRISAL_DONE;
        }
        if (*battle_flags & BATTLE_STATE_REPRISAL_PENDING) {
            BATTLE_SWAP_ACTOR_SLOTS(g_Battle, saved);
            g_Battle.action_type = BATTLE_ACTION_ATTACK;
            index                = g_Battle.active_battler;
            if (index < 3) {
                flags                = g_Game.members[index].u.turn.damage_flags.value;
                g_BattleCalcStats[1] = g_Game.members[index].chr.stats;
            } else {
                slot                 = index - 3;
                flags                = g_BattleEnemyBattlers[slot].turn.damage_flags.value;
                g_BattleCalcStats[1] = g_BattleEnemyBattlers[slot].stats;
            }
            Battle_QueueEvent(1, 0, 0, 0xF,
                              (flags & BATTLER_DAMAGE_REPRISAL) ? s_BattleActionNames[11] : s_BattleActionNames[6]);
            g_BattleMessageState    = 1;
            g_Battle.phase.step     = 0;
            g_Battle.phase.sub_step = 1;
        }
        if (BATTLE_IS_SCRIPTED()) {
            g_Battle.boss_event_hook(BOSS_EVENT_RESTART_END);
        }
    }
}

/* Current battler slot index (local slots 0-2, enemy slots from 3). */

/* clears paired local/enemy flag bits and associated countdown bytes
 * for the current battler, except under two specific global mode/type
 * combinations.
 */
/* func_801D4850 */
MATCH void Battle_ResetFocusCounter(void) {
    u32 clr;

    if (((LOBU(g_Battle.action_type)) != BATTLE_ACTION_ABILITY) || (g_Battle.action_id != ABILITY_FOCUS)) {
        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            {
                u32 flags = BATTLE_ACTIVE_PARTY.u.turn.action_flags.value & BATTLER_ACTION_POWER_BOOST;
                clr       = 0xFFFFFFBFu;

                if (flags != 0u) {
                    BATTLE_ACTIVE_PARTY.focus_counter = 0u;
                    BATTLE_ACTIVE_PARTY.u.turn.action_flags.value &= clr;
                }
            }
        } else {
            {
                u32 flags =
                    ENEMY_COMBATANT(g_Battle.active_battler).turn.action_flags.value & BATTLER_ACTION_POWER_BOOST;
                clr = 0xFFFFFFBFu;

                if (flags != 0u) {
                    /* FAKE: retail keeps the enemy index in v1. */
                    FAKE_REG(u32, eindex, "v1");

                    ENEMY_COMBATANT(g_Battle.active_battler).focus_counter = 0u;
                    eindex                                                 = g_Battle.active_battler;
                    ENEMY_COMBATANT(eindex).turn.action_flags.value &= clr;
                }
            }
        }
    }

    if (((LOBU(g_Battle.action_type)) != BATTLE_ACTION_ABILITY) || (g_Battle.action_id != ABILITY_MEDITATION)) {
        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            {
                u32 flags = BATTLE_ACTIVE_PARTY.u.turn.action_flags.value & BATTLER_ACTION_MEDITATION;
                clr       = 0xFFFFFF7Fu;

                if (flags != 0u) {
                    BATTLE_ACTIVE_PARTY.meditation_counter = 0u;
                    BATTLE_ACTIVE_PARTY.u.turn.action_flags.value &= clr;
                }
            }
        } else {
            {
                u32 flags =
                    ENEMY_COMBATANT(g_Battle.active_battler).turn.action_flags.value & BATTLER_ACTION_MEDITATION;
                clr = 0xFFFFFF7Fu;

                if (flags != 0u) {
                    /* FAKE: retail keeps the enemy index in v1. */
                    FAKE_REG(u32, eindex, "v1");

                    ENEMY_COMBATANT(g_Battle.active_battler).meditation_counter = 0u;
                    eindex                                                      = g_Battle.active_battler;
                    ENEMY_COMBATANT(eindex).turn.action_flags.value &= clr;
                }
            }
        }
    }
}

/* func_801D4AC0 */
MATCH static void Battle_UpdateRoundEnd(void) {
    g_BattleRoundEndStepHandlers[g_Battle.phase.step]();
}

/* func_801D4AFC */
MATCH void Battle_RunRoundEndBegin(void) {
    g_BattleRoundEndBeginSubStepHandlers[g_Battle.phase.sub_step]();
}

/* Advances battle state, clears the suppression flag on the battler and enemy rows, and updates the scene counter. */

/* func_801D4B38 */
MATCH void Battle_RoundEndStartRound(void) {
    u8  action;
    u8  i;
    u8  slot;
    u8* state;

    state = (u8*)&g_BattlePreemptiveTurnActive;
    if (*state == 0 && g_Battle.action_lock == 0) {
        action = Battle_FlagPreemptiveTurns();
        switch (action) {
            case 0:
                *state = 0;
                break;
            case 3:
                if (g_Battle.outcome.surprise == 2) {
                    *state = 2;
                    g_Battle.phase.sub_step += 1;
                    return;
                }
                *state = 3;
                g_Battle.phase.sub_step += 1;
                return;
            case 1:
                if (g_Battle.outcome.surprise == 2) {
                    *state = 0;
                    g_Battle.phase.sub_step += 1;
                    break;
                }
                *state = 1;
                g_Battle.phase.sub_step += 1;
                return;
            case 2:
                *state = 2;
                g_Battle.phase.sub_step += 1;
                return;
        }
    }
    for (i = 0; i < 2; i++) {
        g_Game.members[i].u.turn.action_flags.volatile_value &= 0xFFFF7FFF;
    }
    for (slot = 3; slot < 10; slot++) {
        ENEMY_COMBATANT(slot).turn.action_flags.volatile_value &= ~BATTLER_ACTION_PREEMPTIVE_TURN;
    }
    g_BattlePreemptiveTurnActive = 0;
    g_BattleRound += 1;
    Battle_TickCountdowns();
    g_Battle.phase.sub_step = 0;
    g_Battle.phase.step += 1;
}

/* advances the battler-local countdown bytes and, when the global suppression countdown expires, clears the
 * shared 0x10 flag across all available battlers. FAKE: each countdown byte is read through a copy; the extra
 * temporary steers global-alloc so the scaled index keeps a0 and the count keeps v1.
 */
/* func_801D4D44 */
MATCH static void Battle_TickCountdowns(void) {
    u8                     index;
    u32                    clr;
    u32                    enemy_index;
    volatile PartyMember*  local_table;
    volatile EnemyBattler* enemy_table;

    index       = 0u;
    local_table = g_Game.members;
    do {
        if (Battle_GetActionLock(index) == 0u) {
            if ((g_Game.members[index].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM_QUEUED) != 0u) {
                u8 loaded = g_Game.members[index].charge_counter;
                u8 count  = loaded;
                if (count < 6u) {
                    count += 1u;
                    local_table[index].charge_counter = count;
                }
            }
            if (HAS_STATUS(g_Game.members[index], STATUS_EGG)) {
                u8 loaded = g_Game.members[index].status_counter;
                u8 count  = loaded;
                if (count < 6u) {
                    count += 1u;
                    local_table[index].status_counter = count;
                }
            }
            if ((g_Game.members[index].u.turn.action_flags.value & BATTLER_ACTION_CHARGING) != 0u) {
                u8 loaded = g_Game.members[index].charge_counter;
                u8 count  = loaded;
                if (count < 3u) {
                    count += 1u;
                    local_table[index].charge_counter = count;
                }
            }
        }
        index += 1u;
    } while (index < 3u);

    index       = 3u;
    enemy_table = g_BattleEnemyBattlers;
    do {
        if (Battle_GetActionLock(index) == 0u) {
            enemy_index = index - 3u;
            if ((g_BattleEnemyBattlers[enemy_index].turn.action_flags.value & BATTLER_ACTION_CHARGING) != 0u) {
                u8 loaded = g_BattleEnemyBattlers[enemy_index].berserk_counter;
                u8 count  = loaded;
                if (count < 3u) {
                    count += 1u;
                    enemy_table[enemy_index].berserk_counter = count;
                }
            }
        }
        index += 1u;
    } while (index < 11u);

    {
        /* FAKE: volatile-drop pointer keeps the countdown cell address
         * in one register across the read and the write. */
        u8* countdown = (u8*)&g_Battle.action_lock;
        u8  count     = *countdown;

        if (count != 0u) {
            *countdown = count - 1u;
            if (--count == 0u) {
                index = 0u;
                clr   = 0xFFFFFFEFu;
                do {
                    if (Battle_SlotIsBlocked(index) == 0u) {
                        g_Game.members[index].u.turn.action_flags.value &= clr;
                    }
                    index += 1u;
                } while (index < 3u);

                index = 3u;
                clr   = 0xFFFFFFEFu;
                do {
                    if (Battle_SlotIsBlocked(index) == 0u) {
                        ENEMY_COMBATANT(index).turn.action_flags.value &= clr;
                    }
                    index += 1u;
                } while (index < 11u);
            }
        }
    }
}

/* func_801D5008 */
MATCH void Battle_RoundEndAdvance(void) {
    u8* state = &g_Battle.phase.sub_step;
    *state    = *state + 1;
}

/* func_801D5024 */
MATCH void Battle_RoundEndStatuses(void) {
    switch (g_Battle.phase.sub_step) {
        case BATTLE_ROUND_END_CHARGE_EXPIRE: {
            u8* counter = &g_Battle.phase.sub_step;

            *counter += 1;
            if (Battle_EndRound() != 0) {
                return;
            }
            *counter += 1;
        }
        /* fall through */
        case BATTLE_ROUND_END_OVUM_HATCH: {
            u8* counter = &g_Battle.phase.sub_step;

            *counter += 1;
            if (Battle_HatchEggMembers() != 0) {
                return;
            }
        }
        /* fall through */
        case BATTLE_ROUND_END_PARTY_WAKE: {
            u8* counter = &g_Battle.phase.sub_step;

            *counter += 1;
            if (Battle_RecoverPartySleep() != 0) {
                return;
            }
        }
        /* fall through */
        case BATTLE_ROUND_END_ENEMY_WAKE: {
            u8* counter = &g_Battle.phase.sub_step;

            *counter += 1;
            if (Battle_RecoverEnemySleep() != 0) {
                return;
            }
        }
        /* fall through */
        case BATTLE_ROUND_END_PARTY_CLARITY: {
            u8* counter = &g_Battle.phase.sub_step;

            *counter += 1;
            if (Battle_RecoverPartyConfusion() != 0) {
                return;
            }
        }
        /* fall through */
        case BATTLE_ROUND_END_ENEMY_CLARITY: {
            u8* counter = &g_Battle.phase.sub_step;

            *counter += 1;
            if (Battle_RecoverEnemyConfusion() != 0) {
                return;
            }
        }
        /* fall through */
        case BATTLE_ROUND_END_POISON: {
            u8* counter = &g_Battle.phase.sub_step;

            *counter += 1;
            if (Battle_ApplyPartyPoison() != 0) {
                return;
            }
            *counter += 1;
        }
        /* fall through */
        case BATTLE_ROUND_END_REGEN: {
            u8* counter = &g_Battle.phase.sub_step;

            *counter += 1;
            if (Battle_ApplyTurnDamage() != 0) {
                return;
            }
            *counter += 1;
        }
        /* fall through */
        case BATTLE_ROUND_END_DRAGON_AP: {
            u8* counter = &g_Battle.phase.sub_step;

            *counter += 1;
            if (Battle_StepBattlers() != 0) {
                return;
            }
            *counter += 1;
            goto advance; /* shared tail with BATTLE_ROUND_END_DONE */
        }
        case BATTLE_ROUND_END_WAIT_CHARGE:
        case BATTLE_ROUND_END_WAIT_POISON:
        case BATTLE_ROUND_END_WAIT_REGEN:
        case BATTLE_ROUND_END_WAIT_DRAGON_AP: {
            u8  counter;
            u16 battle_flags;

            if (g_BattlePendingSlotFlags == 0) {
                counter      = g_BattleSubStep;
                battle_flags = g_BattleState;
                counter += 1;
                battle_flags &= 0xFFFB;
                g_Battle.flags          = battle_flags;
                g_Battle.phase.sub_step = counter;
            }
            return;
        }
        case BATTLE_ROUND_END_DONE:
        advance:
            g_BattleSubStep = 0;
            {
                u8* step;

                step = &g_Battle.phase.step;
                *step += 1;
            }
            return;
    }
}

/* Ends the round for every sprite slot whose 0x4000 flag is set and whose state reached 3: clears the slot
 * flags, arms the 0x11/6/5 action bytes and opens the round-result overlay. */
/* func_801D527C */
MATCH static u8 Battle_EndRound(void) {
    s32 count;
    u8  slot;

    count = 0;
    for (slot = 0; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
        if (Battle_GetActionLock(slot) == 0) {
            if ((g_Game.members[slot].u.turn.action_flags.value & BATTLER_ACTION_CHARGING) &&
                (g_Game.members[slot].charge_counter == 3)) {
                count++;
                g_Game.members[slot].header.mode         = 6;
                g_Game.members[slot].header.step         = 5;
                g_Game.members[slot].u.turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
                g_Game.members[slot].charge_counter      = 0;
                g_Game.members[slot].pick.vars           = 0;
                g_Game.members[slot].sub.sub_step        = 0;
                g_Game.members[slot].u.turn.action_flags.value &= ~BATTLER_ACTION_CHARGING;
                g_Game.members[slot].u.turn.hp_change = g_Game.members[slot].chr.hp;
                Battle_SetSlotPending(slot);
            }
        }
    }
    for (slot = 3; slot < 11; slot++) {
        if (Battle_GetActionLock(slot) == 0) {
            /* Retail reads past the party. Use the enemy counter advanced by Battle_TickCountdowns. */
            if ((ENEMY_COMBATANT(slot).turn.action_flags.value & BATTLER_ACTION_CHARGING) &&
                ((PORT(!BATTLER_IS_PLAYER(slot) ? ENEMY_COMBATANT(slot).berserk_counter :) g_Game.members[slot]
                      .charge_counter) == 3)) {
                count++;
                ENEMY_COMBATANT(slot).header.mode       = 6;
                ENEMY_COMBATANT(slot).header.step       = 5;
                ENEMY_COMBATANT(slot).turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
                ENEMY_COMBATANT(slot).berserk_counter   = 0;
                ENEMY_COMBATANT(slot).pick              = 0;
                ENEMY_COMBATANT(slot).sub_step          = 0;
                ENEMY_COMBATANT(slot).turn.action_flags.value &= ~BATTLER_ACTION_CHARGING;
                ENEMY_COMBATANT(slot).turn.hp_change = ENEMY_COMBATANT(slot).hp;
                Battle_SetSlotPending(slot);
            }
        }
    }
    if (count & BYTE_MASK) {
        Battle_OpenPanel();
        Battle_QueueEvent(2, 0, 0, 45, UI_MessageGetText(BATTLE_TEXT_BERSERK_PENALTY));
        return true;
    }
    return false;
}

/* func_801D54F8 */
MATCH static u8 Battle_HatchEggMembers(void) {
    u8 index;
    u8 count;
    u8 last_index;

    count      = 0u;
    last_index = 0u;
    for (index = 0u; index < BATTLE_PARTY_CHARACTERS_COUNT; index++) {
        if ((Battle_GetActionLock(index) == 0u) && (HAS_STATUS(g_Game.members[index], STATUS_EGG)) &&
            (g_Game.members[index].status_counter == 5u)) {
            last_index = index;
            count += 1u;
            g_Game.members[index].status_counter = 0u;
            g_Game.members[index].chr.hp         = g_Game.members[index].chr.stats.max_hp;
            g_Game.members[index].chr.ap         = g_Game.members[index].chr.stats.max_ap;
            g_Game.members[index].chr.willpower  = g_Game.members[index].chr.stats.willpower;
            Battle_CureStatus(index, 0x8FFu);
        }
    }

    if (count != 0u) {
        u32 event_id;
        u8* text;

        Battle_OpenPanel();
        event_id = 0x2Cu;
        if (count == 1u) {
            Battle_SetTextPartyName(last_index);
            event_id = 0x2Bu;
        }
        text = UI_MessageGetText(event_id);
        Battle_QueueEvent(2u, 0u, 0u, 45u, text);
        return true;
    }

    return false;
}

static inline u8 Battle_RecoverPartyStatus(u16 status_bit, u32 multi_msg, u32 single_msg) {
    u8 index;
    u8 count;
    u8 last_index;

    count      = 0u;
    last_index = 0u;
    for (index = 0u; index < BATTLE_PARTY_CHARACTERS_COUNT; index++) {
        if ((Battle_GetActionLock(index) == 0u) && (HAS_STATUS(g_Game.members[index], status_bit))) {
            if (Battle_RollStatusRecovery(index) != 0u) {
                last_index                           = index;
                g_Game.members[index].u.turn.counter = 0u;
                g_Game.members[index].chr.status &= ~status_bit;
                count += 1u;
            } else {
                g_Game.members[index].u.turn.counter += 1u;
            }
        }
    }

    if (count != 0u) {
        u32 event_id;
        u8* text;

        Battle_OpenPanel();
        event_id = multi_msg;
        if (count == 1u) {
            Battle_SetTextPartyName(last_index);
            event_id = single_msg;
        }
        text = UI_MessageGetText(event_id);
        Battle_QueueEvent(2u, 0u, 0u, 45u, text);
        return true;
    }

    return false;
}

static inline u8 Battle_RecoverEnemyStatus(u16 status_bit, u32 multi_msg, u32 single_msg) {
    u8 index;
    u8 count;
    u8 last_index;

    count      = 0u;
    last_index = 0u;
    for (index = 3u; index < 11u; index++) {
        if ((Battle_GetActionLock(index) == 0u) && ((ENEMY_COMBATANT(index).status & status_bit) != 0u)) {
            if (Battle_RollStatusRecovery(index) != 0u) {
                last_index                          = index;
                ENEMY_COMBATANT(index).turn.counter = 0u;
                ENEMY_COMBATANT(index).status &= ~status_bit;
                count += 1u;
            } else {
                ENEMY_COMBATANT(index).turn.counter += 1u;
            }
        }
    }

    if (count != 0u) {
        u32 event_id;
        u8* text;

        Battle_OpenPanel();
        event_id = multi_msg;
        if (count == 1u) {
            Battle_SetTextEnemyName(last_index);
            event_id = single_msg;
        }
        text = UI_MessageGetText(event_id);
        Battle_QueueEvent(2u, 0u, 0u, 45u, text);
        return true;
    }

    return false;
}

/* func_801D5658 */
MATCH static u8 Battle_RecoverPartySleep(void) {
    return Battle_RecoverPartyStatus(STATUS_SLEEPING, 0x26u, 0x25u);
}

/* func_801D57AC */
MATCH static u8 Battle_RecoverEnemySleep(void) {
    return Battle_RecoverEnemyStatus(STATUS_SLEEPING, 0x27u, 0x25u);
}

/* func_801D590C */
MATCH static u8 Battle_RecoverPartyConfusion(void) {
    return Battle_RecoverPartyStatus(STATUS_CONFUSED, 0x29u, 0x28u);
}

/* func_801D5A60 */
MATCH static u8 Battle_RecoverEnemyConfusion(void) {
    return Battle_RecoverEnemyStatus(STATUS_CONFUSED, 0x2Au, 0x28u);
}

/* resets one local/enemy `0x80` path, zeroes saved values, rebuilds
 * the followup state bytes, and queues the common event when needed.
 */
/* func_801D5BC0 */
MATCH static u8 Battle_ApplyPartyPoison(void) {
    u8 index;
    u8 count;

    count = 0u;
    for (index = 0u; index < BATTLE_PARTY_CHARACTERS_COUNT; index++) {
        if ((Battle_GetActionLock(index) == 0u) && (HAS_STATUS(g_Game.members[index], STATUS_POISONED))) {
            g_Game.members[index].u.turn.ap_change = 0u;
            g_Game.members[index].u.turn.hp_change = 0u;
            Battle_SetPoisonDamage(index);
            count += 1u;
            g_Game.members[index].header.mode         = 6u;
            g_Game.members[index].header.step         = 5u;
            g_Game.members[index].pick.vars           = 0u;
            g_Game.members[index].sub.sub_step        = 0u;
            g_Game.members[index].u.turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
            Battle_SetSlotPending(index);
        }
    }

    for (index = 3u; index < 11u; index++) {
        if ((Battle_GetActionLock(index) == 0u) && ((ENEMY_COMBATANT(index).status & STATUS_POISONED) != 0u)) {
            ENEMY_COMBATANT(index).turn.ap_change = 0u;
            ENEMY_COMBATANT(index).turn.hp_change = 0u;
            Battle_SetPoisonDamage(index);
            count += 1u;
            ENEMY_COMBATANT(index).header.mode       = 6u;
            ENEMY_COMBATANT(index).header.step       = 5u;
            ENEMY_COMBATANT(index).pick              = 0u;
            ENEMY_COMBATANT(index).sub_step          = 0u;
            ENEMY_COMBATANT(index).turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
            Battle_SetSlotPending(index);
        }
    }

    if (count != 0u) {
        Battle_OpenPanel();
        Battle_QueueEvent(2u, 0u, 0u, 45u, UI_MessageGetText(BATTLE_TEXT_POISON_DAMAGE));
        return true;
    }

    return false;
}

/* sums the per-turn hit point change of each living party member (modes, equipment, accessories, status bit 1)
 * and arms the follow-up state for every battler whose change is non-zero; living enemies with status bit 1 take half
 * of their max HP. Returns whether D_801463C2 is set.
 */
/* func_801D5DCC */
MATCH static u8 Battle_ApplyTurnDamage(void) {
    u8  slot;
    s16 delta;

    for (slot = 0; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
        if (!(Battle_GetActionLock(slot) & BYTE_MASK)) {
            g_Game.members[slot].u.turn.hp_change = 0;
            g_Game.members[slot].u.turn.ap_change = 0;
            /* FAKE: keeps the mode byte load after the two stores (the scheduler hoists it above them). */
            FAKE_BARRIER();
            if (g_SaveData.party.formation == 5) {
                g_Game.members[slot].u.turn.hp_change -= 1;
            }
            if (g_Game.members[slot].chr.character_id == CHAR_ID_PECO) {
                g_Game.members[slot].u.turn.hp_change -= (g_Game.members[slot].chr.stats.max_hp + 10) / 20;
            }
            if (g_Game.members[slot].chr.character_id == CHAR_ID_RYU_ADULT ||
                g_Game.members[slot].chr.character_id == CHAR_ID_RYU_YOUNG) {
                if (g_Game.members[slot].u.turn.action_flags.volatile_value & BATTLER_ACTION_DRAGON_FORM) {
                    if (g_Battle.dragon_form == 0x12) {
                        g_Game.members[slot].u.turn.hp_change -= (g_Game.members[slot].chr.stats.max_hp + 10) / 20;
                    }
                }
            }
            if (g_Game.members[slot].chr.equip.weapon == WEAPON_BEAST_SPEAR) {
                delta = g_Game.members[slot].u.turn.hp_change + (g_Game.members[slot].chr.stats.max_hp + 10) / 20;
                g_Game.members[slot].u.turn.hp_change = delta;
                if (delta >= g_Game.members[slot].chr.hp) {
                    g_Game.members[slot].u.turn.hp_change = g_Game.members[slot].chr.hp - 1;
                }
            }
            if (g_Game.members[slot].chr.equip.armor == ARMOR_LIFE_ARMOR) {
                g_Game.members[slot].u.turn.hp_change -= 1;
            }
            if (g_Game.members[slot].chr.equip.accessories[0] == ACCESSORY_CUPIDS_LYRE) {
                g_Game.members[slot].u.turn.hp_change -= 1;
            }
            if (g_Game.members[slot].chr.equip.accessories[1] == ACCESSORY_CUPIDS_LYRE) {
                g_Game.members[slot].u.turn.hp_change -= 1;
            }
            if (g_Game.members[slot].chr.equip.accessories[0] == ACCESSORY_IVORY_CHARM) {
                g_Game.members[slot].u.turn.hp_change -= 1;
            }
            if (g_Game.members[slot].chr.equip.accessories[1] == ACCESSORY_IVORY_CHARM) {
                g_Game.members[slot].u.turn.hp_change -= 1;
            }
            if (HAS_STATUS(g_Game.members[slot], 1)) {
                g_Game.members[slot].u.turn.hp_change -= g_Game.members[slot].chr.stats.max_hp >> 1;
            }
            if ((s16)g_Game.members[slot].u.turn.hp_change != 0) {
                g_Game.members[slot].header.mode         = 6;
                g_Game.members[slot].header.step         = 5;
                g_Game.members[slot].pick.vars           = 0;
                g_Game.members[slot].sub.sub_step        = 0;
                g_Game.members[slot].u.turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
                Battle_SetSlotPending(slot);
            }
        }
    }
    for (slot = 3; slot < COMBATANT_COUNT; slot++) {
        if (!(Battle_GetActionLock(slot) & BYTE_MASK)) {
            if (ENEMY_COMBATANT(slot).status & STATUS_UNK_0) {
                ENEMY_COMBATANT(slot).header.mode       = 6;
                ENEMY_COMBATANT(slot).header.step       = 5;
                ENEMY_COMBATANT(slot).pick              = 0;
                ENEMY_COMBATANT(slot).sub_step          = 0;
                ENEMY_COMBATANT(slot).turn.target_flags = BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED;
                ENEMY_COMBATANT(slot).turn.hp_change    = -(ENEMY_COMBATANT(slot).stats.max_hp >> 1);
                Battle_SetSlotPending(slot);
            }
        }
    }
    return g_BattlePendingSlotFlags != 0;
}

/* steps the three local battler rows: each active row's countdown
 * is compared with half the party size, then either its action is queued or
 * the countdown is reduced and its state advanced.
 */
/* func_801D62D8 */
MATCH static u8 Battle_StepBattlers(void) {
    s32 count;
    u8  index;
    s32 step;
    u32 flags;
    u16 countdown;

    count = 0;
    index = 0;
    do {
        if (!(Battle_GetActionLock(index) & BYTE_MASK)) {
            flags = g_Game.members[index].u.turn.action_flags.volatile_value;
            if (flags & 0x2) {
                if (flags & 0x20) {
                    /* retail shares this clear block */
                    goto clear;
                }
                countdown = g_Game.members[index].chr.ap;
                if ((s32)countdown < ((s32)(*g_BattleGeneAPCost + 1) >> 1)) {
                    g_Game.members[index].header.mode  = 6;
                    g_Game.members[index].header.step  = 4;
                    g_Game.members[index].sub.sub_step = 4;
                    Battle_SetSlotPending(index);
                    count += 1;
                } else {
                    g_Game.members[index].u.turn.hp_change = 0;
                    g_Game.members[index].u.turn.ap_change = 0;
                    g_Game.members[index].chr.ap -= (*g_BattleGeneAPCost + 1) >> 1;
                    step                                   = (*g_BattleGeneAPCost + 1) >> 1;
                    g_Game.members[index].u.turn.ap_change = step;
                    if (step != 0) {
                        g_Game.members[index].header.step         = 5;
                        g_Game.members[index].header.mode         = 6;
                        g_Game.members[index].pick.vars           = 0;
                        g_Game.members[index].sub.sub_step        = 0;
                        g_Game.members[index].u.turn.target_flags = BATTLE_HIT_AP;
                        Battle_SetSlotPending(index);
                        count += 1;
                    }
                }
            } else {
            clear:
                g_Game.members[index].u.turn.action_flags.volatile_value &= ~BATTLER_ACTION_UNK_5;
            }
        }
        index += 1;
    } while ((index & BYTE_MASK) < 3);
    return g_BattlePendingSlotFlags != 0;
}

/* func_801D64C4 */
MATCH static u8 Battle_GetActionLock(u8 battler_index) {
    u16 flags;

    if (BATTLER_IS_PLAYER(battler_index)) {
        if (g_Battle.action_lock != 0u) {
            flags = g_Game.members[battler_index].u.turn.action_flags.volatile_value;
            if ((flags & 0x10u) == 0u) {
                return 1u;
            }
        }
    } else {
        if (g_Battle.action_lock != 0u) {
            flags = ENEMY_COMBATANT(battler_index).turn.action_flags.volatile_value;
            if ((flags & 0x10u) == 0u) {
                return 1u;
            }
        }
    }

    return Battle_SlotIsBlocked(battler_index) != 0u;
}

/* waits until the eight reserved voice statuses are clear, then either performs the
 * configured reset or reinitialises the panel rows, stream slot and first three battler slots and clears the battle
 * bits.
 */
/* func_801D656C */
MATCH void Battle_WaitVoiceSlots(void) {
    u8 i;

    PORT(s32 voice_wait = HOOK_ONLINE_BATTLE_VOICE_WAIT();)
    PORT(if (voice_wait > 0) return;)
    if (SEAM_EXPR(1, voice_wait < 0)) {
        for (i = SND_RESERVED_VOICE_FIRST; i < SND_VOICE_COUNT; i++) {
            if (g_SndVoiceStatus[i] != 0) {
                return;
            }
        }
    }
    if (BATTLE_IS_SCRIPTED() && g_Battle.boss_event_hook(BOSS_EVENT_TURN_END) == BOSS_EVENT_PENDING) {
        return;
    }
    if (g_Battle.outcome.result != 0) {
        g_UIPanelTasks[1].active  = 0;
        g_UIPanelTasks[4].active  = 0;
        g_UIPanelTailBytes[0]     = 0;
        g_UIPanelTasks[12].active = 0;
        g_UIPanelTasks[11].active = 0;
        g_UIPanelTasks[10].active = 0;
        g_UIPanelTasks[9].active  = 0;
        g_UIPanelTasks[8].active  = 0;
        g_UIPanelTasks[7].active  = 0;
        g_UIPanelTasks[6].active  = 0;
        g_UIPanelTasks[5].active  = 0;
        g_Battle.phase.mode       = BATTLE_MODE_RESULT;
        g_Battle.phase.step       = 0;
        g_Battle.flags &= ~BATTLE_STATE_COMMAND_ARMED;
    } else {
        if (!(g_Battle.flags & BATTLE_STATE_COMMAND_ARMED)) {
            for (i = 1; i < 7; i++) {
                g_Battle.panel_widths[i] = 0;
            }
            g_Battle.panel_widths[0] = 8;
            g_Battle.panel_slot      = 0;
            EMI_ArchiveLoad(EMI_SLOT_COMN_SE);
        }
        Battle_ClearTurnRecords();
        for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
            if (!Battle_SlotIsBlocked(i)) {
                g_Game.members[i].header.mode = 2;
            }
        }
        g_Battle.outcome.surprise = 0;
        BATTLE_SET_PHASE(BATTLE_MODE_COMMANDS, 0);
        g_Battle.flags &= 0xFFF7;
    }
}


#ifdef BOF3_GODOT_ONLINE
/* Real-time uses the exact native status/gear rules on an individual clock
 * (120 native ticks in the initial balance pass), without running the global
 * round-end state machine. The HP-change actor still applies the result. */
MOD_HELPER int OnlineRt_NativePeriodic(unsigned slot,unsigned passive){
    BattleTurn *turn;
    u16 *status;
    s16 delta=0;
    if(slot>=COMBATANT_COUNT||Battle_GetActionLock((u8)slot))return 0;
    if(slot<3){turn=&g_Game.members[slot].u.turn;status=&g_Game.members[slot].chr.status;}
    else{turn=&ENEMY_COMBATANT(slot).turn;status=&ENEMY_COMBATANT(slot).status;}
    if(!passive){
        /* Per-actor counterpart of native Battle_TickCountdowns and
         * Battle_EndRound. Charge/Berserk expiry applies the retail lethal HP
         * change through the normal reaction step, rather than a fake KO. */
        if(turn->action_flags.value&BATTLER_ACTION_CHARGING){
            if(slot<3){
                PartyMember *p=&g_Game.members[slot];
                if(p->charge_counter<3)++p->charge_counter;
                if(p->charge_counter==3){
                    p->charge_counter=0;turn->action_flags.value&=~BATTLER_ACTION_CHARGING;
                    return p->chr.hp;
                }
            }else{
                EnemyBattler *e=&ENEMY_COMBATANT(slot);
                if(e->berserk_counter<3)++e->berserk_counter;
                if(e->berserk_counter==3){
                    e->berserk_counter=0;turn->action_flags.value&=~BATTLER_ACTION_CHARGING;
                    return e->hp;
                }
            }
        }
        if(slot<3&&(*status&STATUS_EGG)){
            PartyMember *p=&g_Game.members[slot];
            if(p->status_counter<6)++p->status_counter;
            if(p->status_counter==5){
                p->status_counter=0;p->chr.hp=p->chr.stats.max_hp;p->chr.ap=p->chr.stats.max_ap;
                p->chr.willpower=p->chr.stats.willpower;Battle_CureStatus(slot,0x8ffu);
            }
        }
        if(*status&STATUS_SLEEPING){
            if(Battle_RollStatusRecovery(slot)){turn->counter=0;*status&=~STATUS_SLEEPING;}
            else if(turn->counter<255)turn->counter++;
        }
        if(*status&STATUS_CONFUSED){
            if(Battle_RollStatusRecovery(slot)){turn->counter=0;*status&=~STATUS_CONFUSED;}
            else if(turn->counter<255)turn->counter++;
        }
        if(*status&STATUS_POISONED){
            turn->hp_change=0;Battle_SetPoisonDamage(slot);return turn->hp_change;
        }
        return 0;
    }
    if(slot<3){
        Character *c=&g_Game.members[slot].chr;
        if(g_SaveData.party.formation==5)delta--;
        if(c->character_id==CHAR_ID_PECO)delta-=(c->stats.max_hp+10)/20;
        if((c->character_id==CHAR_ID_RYU_ADULT||c->character_id==CHAR_ID_RYU_YOUNG)&&
           (turn->action_flags.value&BATTLER_ACTION_DRAGON_FORM)&&g_Battle.dragon_form==0x12)delta-=(c->stats.max_hp+10)/20;
        if(c->equip.weapon==WEAPON_BEAST_SPEAR){delta+=(c->stats.max_hp+10)/20;if(delta>=c->hp)delta=c->hp-1;}
        if(c->equip.armor==ARMOR_LIFE_ARMOR)delta--;
        if(c->equip.accessories[0]==ACCESSORY_CUPIDS_LYRE)delta--;
        if(c->equip.accessories[1]==ACCESSORY_CUPIDS_LYRE)delta--;
        if(c->equip.accessories[0]==ACCESSORY_IVORY_CHARM)delta--;
        if(c->equip.accessories[1]==ACCESSORY_IVORY_CHARM)delta--;
        if(*status&STATUS_UNK_0)delta-=c->stats.max_hp>>1;
    }else if(*status&STATUS_UNK_0)delta=-(ENEMY_COMBATANT(slot).stats.max_hp>>1);
    return delta;
}
#endif
