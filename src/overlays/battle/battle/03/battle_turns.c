/* The turn setup: the turn order, the messages of a turn and the commit of a command. */
#include "battle_03.h"
#include "hooks/online.h"

/* func_801D2740 */
MATCH void Battle_UpdateTurnSetup(void) {
    g_BattleTurnSetupStepHandlers[g_Battle.phase.step]();
}

/* func_801D277C */
MATCH void Battle_TurnSetupBegin(void) {
    u32  index;
    u8   slot;
    u16  rank;
    u32  flags;
    u16* half_flags;

    Battle_BuildTurnOrder();
    index = 0;
    if ((g_Battle.flags & BATTLE_STATE_COMMAND_ARMED) == 0) {
        g_BattleMessageState = 2;
    }
    g_UIPanelTasks[3].state      = 2;
    g_UIPanelTasks[2].state      = 2;
    g_BattleEventSlots[0].active = 0;
    for (; (index & BYTE_MASK) < BATTLE_PARTY_CHARACTERS_COUNT; index++) {
        slot = index;
        if ((Battle_SlotIsBlocked(slot) & BYTE_MASK) != 0) {
            continue;
        }
        if (g_Game.members[slot].u.turn.command.type != BATTLE_COMMAND_ITEM) {
            continue;
        }
        rank = g_Game.members[slot].u.turn.command.id;
        if ((rank >> 8) == 0) {
            continue;
        }
        flags = g_Game.members[slot].u.turn.damage_flags.value;
        if (!(flags & BATTLER_DAMAGE_UNK_14)) {
            Battle_RestoreItem(g_Game.members[slot].u.turn.choice, rank);
        } else {
            g_Game.members[slot].u.turn.damage_flags.value = flags & ~BATTLER_DAMAGE_UNK_14;
        }
    }
    half_flags = &g_Battle.flags;
    *half_flags |= 8;
    Battle_RunEnemyEvents();
    if ((*half_flags & BATTLE_STATE_COMMAND_ARMED) == 0) {
        EMI_ArchiveLoad(EMI_SLOT_BATL_SE);
    }
    g_Battle.phase.step += 1;
}

/* func_801D28E8 */
MATCH void Battle_TurnSetupEnemyMessages(void) {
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
            u8* step;

            step = &g_Battle.phase.step;
            *step += 1;
        }
    }
}

/* func_801D2A24 */
MATCH void Battle_TurnSetupWait(void) {
    u16 count;

    if (EMI_IsReady() != 0) {
        if ((g_Battle.flags & BATTLE_STATE_COMMAND_ARMED) == 0) {
            count                 = g_Battle.step_counter;
            g_Battle.step_counter = count - 1;
            if (count != 0) {
                return;
            }
        }
        g_Battle.step_counter = 0;
        g_Battle.phase.step   = 0;
        g_Battle.phase.mode += 1;
    }
}

/* func_801D2AA8 */
MATCH void Battle_UpdateTurns(void) {
    g_BattleTurnsStepHandlers[g_Battle.phase.step]();
    if ((g_PadStates[0].held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.flags &= ~BATTLE_STATE_COMMAND_ARMED;
    }
}

/* func_801D2B1C */
MATCH void Battle_RunTurnNext(void) {
    g_BattleTurnNextSubStepHandlers[g_Battle.phase.sub_step]();
}

/* Advances the battle actor: takes the next actor from the turn table, writes the panel rows of
 * the actor and of its target, and copies the actor's stats into the damage-calculation pair.
 */
/* func_801D2B58 */
MATCH void Battle_TurnNextPick(void) {
    PartyMember*  actor;
    BattleAction* action;
    u8            id;
    u8            target;
    s32           index;
    s32           enemy;
    s32           target_enemy;
    s8            dx;
    s8            dy;

    while (g_Battle.turn_cursor < g_Battle.turn_count) {
        if (g_Battle.turn_order[g_Battle.turn_cursor] == 0xFF) {
            g_Battle.turn_cursor++;
            continue;
        }
        id = g_Battle.turn_order[g_Battle.turn_cursor];

        PORT(HOOK_ONLINE_BATTLE_SEED_EVENT(ONLINE_BATTLE_RANDOM_ACTION);)
        if (id < 3) {
            Battle_CommitCommand(id);
        } else {
            Battle_ChooseEnemyAction(id - 3);
        }
        g_Battle.active_battler = id;

        if (id < 3) {
            /* FAKE: keeps the g_Game.members[0].u.turn.command.target base hoisted in s4 ahead of g_Game.members[0] in s5. */
            action                = (BattleAction*)&g_Game.members[id].u.turn.command.target;
            g_Battle.active_actor = &g_Game.members[id];
            /* FAKE: prevents sched1 from hoisting the aliased g_BattleActiveActor load above the g_Battle.active_actor store. */
            FAKE_BARRIER();
            actor                        = g_BattleActiveActor;
            g_Battle.action              = (BattleAction*)&g_Game.members[id].u.turn.command.target;
            dx                           = g_BattlePanelOffsets[g_Game.members[id].chr.character_id][actor->facing].x;
            g_Battle.active_screen_x     = actor->screen_x.value + dx;
            index                        = actor->facing * 2 + g_Game.members[id].chr.character_id * 8;
            dy                           = g_BattlePanelOffsetsY[(u16)index];
            g_Battle.active_screen_y     = actor->screen_y.value + dy;
            g_Battle.active_screen_depth = actor->depth;
            g_BattleCalcStats[1]         = g_Game.members[id].chr.stats;
        } else {
            g_Battle.action              = (BattleAction*)&ENEMY_COMBATANT(id).turn.command.target;
            g_Battle.active_actor        = (PartyMember*)&ENEMY_COMBATANT(id);
            enemy                        = id - 3;
            actor                        = g_BattleActiveActor;
            g_Battle.active_screen_x     = actor->screen_x.value + g_BattleEnemyBattlers[enemy].panel_offset_x;
            dy                           = g_BattleEnemyBattlers[enemy].panel_offset_y;
            g_Battle.active_screen_y     = actor->screen_y.value + dy;
            g_Battle.active_screen_depth = actor->depth;
            g_BattleCalcStats[1]         = g_BattleEnemyBattlers[enemy].stats;
        }

        target = g_Battle.target_selector;
        if (target < 3) {
            g_Battle.selected_actor = &g_Game.members[target];
            /* FAKE: prevents sched1 from hoisting the aliased g_BattleSelectedActor load above the g_Battle.selected_actor store. */
            FAKE_BARRIER();
            actor                    = g_BattleSelectedActor;
            g_Battle.active_turn     = (BattleTurn*)&g_Game.members[target].u.turn.command.target;
            dx                       = g_BattlePanelOffsets[g_Game.members[target].chr.character_id][actor->facing].x;
            g_Battle.target_screen_x = actor->screen_x.value + dx;
            index                    = actor->facing * 2 + g_Game.members[target].chr.character_id * 8;
            dy                       = g_BattlePanelOffsetsY[(u16)index];
            g_Battle.target_screen_y = actor->screen_y.value + dy;
            g_Battle.target_screen_depth = actor->depth;
        } else
#ifdef AVOID_UB
            /* Retail indexes g_BattleEnemyBattlers[target - 3] even when target_selector carries a non-single-target flag (e.g. 0x40). */
            if ((u32)(target - BATTLE_PARTY_CHARACTERS_COUNT) < 8U)
#endif
            {
                g_Battle.selected_actor  = (PartyMember*)&ENEMY_COMBATANT(target);
                g_Battle.active_turn     = (BattleTurn*)&ENEMY_COMBATANT(target).turn.command.target;
                target_enemy             = target - 3;
                actor                    = g_BattleSelectedActor;
                g_Battle.target_screen_x = actor->screen_x.value + g_BattleEnemyBattlers[target_enemy].panel_offset_x;
                dy                       = g_BattleEnemyBattlers[target_enemy].panel_offset_y;
                g_Battle.target_screen_y = actor->screen_y.value + dy;
                g_Battle.target_screen_depth = actor->depth;
            }
        g_Battle.phase.sub_step++;
        g_Battle.turn_cursor++;
        return;
    }
    g_Battle.phase.mode = BATTLE_MODE_ROUND_END;
    g_Battle.phase.step = 0;
}

/* func_801D2FC0 */
MATCH void Battle_TurnNextStart(void) {
    if (BATTLE_IS_SCRIPTED()) {
        g_Battle.boss_event_hook(BOSS_EVENT_ACTION_START);
    }
    g_Battle.phase.step     = 1;
    g_Battle.phase.sub_step = g_Battle.action_type;
}

/* func_801D3014 */
MATCH void Battle_RunTurnAction(void) {
    g_BattleTurnActionSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D3050 */
MATCH void Battle_TurnActionPass(void) {
    volatile u8* battler;
    u8           i;

    Battle_ResetFocusCounter();
    if (g_Battle.phase.sub_step == 2 && !BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        for (i = 0; i < 32; i++) {
            g_TextVariables[0][i] = 0;
        }
        i       = 0;
        battler = &g_Battle.active_battler;
        do {
            s32 enemy_slot;

            enemy_slot            = *battler - 3;
            g_TextVariables[0][i] = g_BattleEnemyBattlers[enemy_slot].name[i];
            i++;
        } while (i < 8);
        Battle_OpenPanel();
        Battle_QueueEvent(2, 0, 0, 45, UI_MessageGetText(BATTLE_TEXT_TURN_VALUE));
    }
    BATTLE_SET_PHASE(BATTLE_MODE_TURNS, 0);
}

/* func_801D3168 */
MATCH void Battle_TurnActionAttack(void) {
    Battle_SetSlotPending(g_Battle.active_battler);
    g_BattleActiveActor->header.mode = 4;
    BATTLE_SET_PHASE(BATTLE_MODE_TURNS, 2);
}

/* func_801D31C0 */
MATCH void Battle_RunTurnActionEscape(void) {
    g_BattleTurnEscapeStepHandlers[g_Battle.ui_step]();
}

/* func_801D31FC */
MATCH void Battle_TurnEscapeStart(void) {
    Battle_ResetFocusCounter();
    Battle_QueueEvent(1, 0, 0, 30, s_BattleActionNames[10]);
    g_BattleMessageState = 1;
    Battle_SetSlotPending(g_Battle.active_battler);
    g_BattleActiveActor->header.mode = 9;
    g_Battle.ui_step += 1;
}

/* func_801D3280 */
MATCH void Battle_TurnEscapeWait(void) {
    if (g_Battle.pending_slot_flags == 0) {
        g_Battle.phase.step     = 3;
        g_Battle.phase.sub_step = 0;
        g_Battle.ui_step        = 0;
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
    }
}

/* func_801D32C8 */
MATCH void Battle_RunTurnActionAbility(void) {
    g_BattleTurnAbilityStepHandlers[g_Battle.ui_step]();
}


#ifdef BOF3_GODOT_ONLINE
/* Native command routing crosses the retail overlay dispatch seam here. */
MOD_HELPER unsigned OnlineRt_NativeForcedTarget(unsigned slot){
    Battle_CommitCommand(slot);
    return g_Battle.target_selector;
}
#endif
