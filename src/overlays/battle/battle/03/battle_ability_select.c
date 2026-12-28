/* The ability and target selection of the command phase. */
#include "battle_03.h"
#include "platform/seams.h"
#include "hooks/online.h"

static u8 Battle_PickTarget(void);

/* resolves the selected ability action, draws its panel and either
 * starts the confirm step or queues the failure cues.
 */
/* func_801D3304 */
MATCH void Battle_SelectAbility(void) {
    u16 ap;
    u16 status;
    u16 action;

    {
        u16* battle_half;

        battle_half  = (u16*)&g_Battle.action_id;
        *battle_half = g_Battle.action->ability_id;
        if (Battle_CanUseAbilityOnTarget() & BYTE_MASK) {
            Battle_CancelTurn(g_Battle.active_battler);
            PORT(if (BATTLER_IS_PLAYER(g_Battle.active_battler))) {
                BATTLE_ACTIVE_PARTY.header.mode = 2;
                BATTLE_ACTIVE_PARTY.header.step = 0;
            }
            BATTLE_SET_PHASE(BATTLE_MODE_TURNS, 0);
            return;
        }
        if (*battle_half != ABILITY_ACCESSION) {
            /* a plain store: the volatile one blocks the func_801501E4 delay-slot fill */
            LOBU(g_BattleMessageState) = 1;
            SYS_CopyString((u8*)&g_TextVariable14, (u8*)&g_Abilities[*battle_half], 12);
            Battle_QueueEvent(1, 1, 0, 60, (u8*)&g_TextVariable14);
        }
    }
    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        ap     = BATTLE_ACTIVE_PARTY.chr.ap;
        status = BATTLE_ACTIVE_PARTY.chr.status;
    } else {
        ap     = ENEMY_COMBATANT(g_Battle.active_battler).ap;
        status = ENEMY_COMBATANT(g_Battle.active_battler).status;
    }
    if ((status & STATUS_SILENCED) != 0 &&
        (g_AbilityTraits[LOHU(g_Battle.action_id)].mask & (ABILITY_SILENCEABLE << 8))) {
        Battle_OpenPanel();
        Battle_QueueEvent(2, 0, 0, 45, UI_MessageGetText(BATTLE_TEXT_CANT_USE_MAGIC));
        g_Battle.phase.step     = 0;
        g_Battle.phase.sub_step = 0;
        return;
    }
    action = g_Battle.action_id;
    if (action != ABILITY_ACCESSION) {
        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            g_Battle.ap_cost = Char_AbilityGetCost(BATTLE_ACTIVE_PARTY.slot, action & BYTE_MASK, 1);
        } else {
            g_Battle.ap_cost =
                Char_AbilityGetCost(ENEMY_COMBATANT(g_Battle.active_battler).slot, action & BYTE_MASK, 1);
        }
    } else {
        HOOK_ONLINE_BATTLE_GENES(g_Battle.active_battler);
        g_Battle.ap_cost = g_BattleGeneAPCost[0];
    }
    if (ap < g_Battle.ap_cost) {
        Battle_OpenPanel();
        Battle_QueueEvent(2, 0, 0, 45, UI_MessageGetText(BATTLE_TEXT_NOT_ENOUGH_AP));
        g_Battle.phase.step     = 0;
        g_Battle.phase.sub_step = 0;
        return;
    }
    g_Battle.selection = 0;
    if (!(Battle_PickLearner() & BYTE_MASK)) {
        g_Battle.flags |= BATTLE_STATE_UNK_5;
    }
    g_Battle.ui_step += 1;
}

/* Non-volatile view of the battle mode word (0x801463C0): ram.h declares it
 * volatile, and a volatile 16-bit load cannot be narrowed to the byte the
 * slot-selection call takes. */

/* starts a battle: clears the 0x20 setup flag, records the battle
 * mode, resolves the battler record of the random type (party records for types
 * 0-2, enemy records for 3+) and copies its position words into the 0x80146386
 * pair.
 */
/* func_801D3624 */
MATCH void Battle_TurnAbilityLoad(void) {
    u16* setup_flags;
    /* FAKE: allocator tie, record pointer in a1. */
    FAKE_REG(PartyMember*, work, "a1");
    u32 enemy_offset;
    u8  type_index;
    u16 mode;
    s32 type;

    setup_flags = &g_Battle.flags;
    if ((*setup_flags & BATTLE_STATE_UNK_5) == 0) {
        return;
    }

    *setup_flags &= ~BATTLE_STATE_UNK_5;
    g_BattleActiveActor->header.mode = 7;
    g_BattleActiveActor->header.step = 0;
    Battle_SetSlotPending(g_Battle.active_battler);
    mode                 = g_Battle.action_id;
    g_Battle.last_action = mode;
    if ((u16)(mode - ABILITY_RECALL) < 2 || mode == ABILITY_TRUMP) {
        type                     = Battle_PickTarget();
        type_index               = type;
        g_Battle.target_selector = type;
        Seam_GuardMissingBattleTarget(type_index, GAME_NONE, g_Battle.active_battler, Battle_ClearSlotPending,
                                      Battle_CancelTurn, &g_BattleActiveActor->header.mode,
                                      BATTLER_IS_PLAYER(g_Battle.active_battler), &g_BattleActiveActor->header.step,
                                      &g_Battle.phase.mode, BATTLE_MODE_TURNS, &g_Battle.phase.step,
                                      &g_Battle.phase.sub_step, &g_Battle.ui_step);
        Seam_GuardBattleEffectTarget(type_index, COMBATANT_COUNT, LOBU(g_Battle.action_id), Battle_LoadSelectionEffect,
                                     &g_Battle.ui_step);
        if (type_index < BATTLE_PARTY_CHARACTERS_COUNT) {
            work                    = &g_Game.members[type_index];
            g_Battle.selected_actor = work;
            /* Retail builds this pointer as base + 0x118 + row * 0x140. */
            g_Battle.active_turn    = &g_Game.members[type_index].u.turn;
            g_Battle.target_screen_x =
                work->screen_x.value +
                g_BattlePanelOffsets[g_Game.members[type_index].chr.character_id][work->facing].x;
            g_Battle.target_screen_y =
                work->screen_y.value +
                g_BattlePanelOffsets[g_Game.members[type_index].chr.character_id][work->facing].y;
        } else {
            work                     = (PartyMember*)&ENEMY_COMBATANT(type_index);
            g_Battle.active_turn     = &ENEMY_COMBATANT(type_index).turn;
            g_Battle.selected_actor  = work;
            g_Battle.target_screen_x = work->screen_x.value + ENEMY_COMBATANT(type_index).panel_offset_x;
            g_Battle.target_screen_y = work->screen_y.value + ENEMY_COMBATANT(type_index).panel_offset_y;
        }
        g_Battle.target_screen_depth = work->depth;
    }
    Battle_LoadSelectionEffect((LOBU(g_Battle.action_id)));
    g_Battle.ui_step += 1;
}

/* func_801D3844 */
MATCH static u8 Battle_PickTarget(void) {
    u16* state;
    u8   type;
    u8   targeting_flags;
    u16  selected_type;

    state = (u16*)&g_Battle.action_id;

    if (*state == ABILITY_RECALL) {
        type = g_BattleRecallAbilities[RANDOM_MASK(0x1Fu)];
    } else {
        type = 0u;
    }

    if ((*state == ABILITY_MAGIC_SHUFFLE) || (*state == ABILITY_TRUMP)) {
        type = g_BattleMagicShuffleAbilities[RANDOM_MASK(0x1Fu)];
    }

    targeting_flags             = g_Abilities[type].targeting_flags;
    selected_type               = type;
    g_Battle.action_id          = selected_type;
    g_Battle.action->ability_id = selected_type;

    if (targeting_flags & ABILITY_TARGET_FLAG_ALL) {
        if (targeting_flags & ABILITY_TARGET_FLAG_BOTH_SIDES) {
            if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
                return BATTLE_TARGET_BOTH_SIDES;
            }
        }

        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                return BATTLE_TARGET_ENEMY_SIDE;
            }
            return BATTLE_TARGET_PARTY_SIDE;
        }

        if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
            return BATTLE_TARGET_PARTY_SIDE;
        }
        return BATTLE_TARGET_ENEMY_SIDE;
    }

    if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
        return g_Battle.active_battler;
    }

    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
            return Battle_PickRandomEnemySlot();
        }
    } else if (!(targeting_flags & ABILITY_TARGET_FLAG_OPPONENT)) {
        return Battle_PickRandomEnemySlot();
    }

    return Battle_PickRandomLivingSlot();
}

#ifdef BOF3_GODOT_ONLINE
/* Preserve the retail random-ability table and target RNG. The realtime
 * caster retains the original command's AP cost and recovery deadline. */
MOD_HELPER u32 OnlineRt_NativeRandomAbility(void) {
    u8 target = Battle_PickTarget();
    return ((u32)g_Battle.action_id << 8) | target;
}
#endif

/* once the overlay loader is ready, starts the selection sound from the pending slot's type byte and the
 * panel record, arms the panel state bytes and clears the scene stage counter.
 */
/* func_801D39BC */
MATCH void Battle_TurnAbilityStart(void) {
    if (EMI_IsReady() != 0) {
        Battle_StartActionEffect((u8)g_Battle.action->ability_id, g_BattleActiveActor);
        BATTLE_SET_PHASE_UI(BATTLE_MODE_TURNS, 2);
    }
}

/* func_801D3A28 */
MATCH void Battle_RunTurnActionItem(void) {
    g_BattleTurnItemStepHandlers[g_Battle.ui_step]();
}

/* arms the queued selection from the pending slot: when already resolved it seeds the active battler's work
 * record and advances the panel state, otherwise it resolves the selection resource and queues the 30-frame event.
 */
/* func_801D3A64 */
MATCH void Battle_TurnItemName(void) {
    u16 packed;

    g_Battle.action_id = g_Battle.action->ability_id;
    if ((Battle_CanUseItemOnTarget() & BYTE_MASK) != 0) {
        Battle_RestoreQueuedItem(g_Battle.active_battler);
        Battle_CancelTurn(g_Battle.active_battler);
        PORT(if (BATTLER_IS_PLAYER(g_Battle.active_battler))) {
            BATTLE_ACTIVE_PARTY.header.mode = 2;
            BATTLE_ACTIVE_PARTY.header.step = 0;
        }
        BATTLE_SET_PHASE(BATTLE_MODE_TURNS, 0);
        return;
    }
    packed = g_Battle.action->ability_id;
    SYS_CopyString((u8*)&g_TextVariable14, Item_GetRecord(packed >> 8, packed & BYTE_MASK), 12);
    Battle_QueueEvent(1, 1, 0, 30, (u8*)&g_TextVariable14);
    g_Battle.selection   = 0;
    g_BattleMessageState = 1;
    g_Battle.ui_step += 1;
}

/* func_801D3BB4 */
MATCH void Battle_TurnItemLoad(void) {
    g_BattleActiveActor->header.mode = 0xC;
    Battle_SetSlotPending(g_Battle.active_battler);
    Battle_LoadItemSelectionEffect(g_Battle.action->ability_id);
    g_Battle.ui_step += 1;
}

/* once the overlay loader is ready, starts the selection sound from the pending slot's 16-bit value and the
 * panel record, arms the panel state bytes and clears the scene stage counter.
 */
/* func_801D3C1C */
MATCH void Battle_TurnItemStart(void) {
    if (EMI_IsReady() != 0) {
        Battle_AllocActionEffect(g_Battle.action->ability_id, g_BattleActiveActor);
        BATTLE_SET_PHASE_UI(BATTLE_MODE_TURNS, 2);
    }
}

/* func_801D3C88 */
MATCH void Battle_RunTurnEffect(void) {
    g_BattleTurnEffectSubStepHandlers[g_Battle.phase.sub_step]();
}

/* resets the action step of every queued battler and every overlay
 * slot that is still claimed, then arms the escape timer while nothing else
 * holds the phase.
 */
/* func_801D3CC4 */
MATCH void Battle_TurnEffectPlay(void) {
    u8 i;

    for (i = 0; (i & BYTE_MASK) < BATTLE_PARTY_CHARACTERS_COUNT; i += 1) {
        if (((g_Game.members[i].u.turn.damage_flags.value & BATTLER_DAMAGE_TAKEN) != 0) &&
            (g_Game.members[i].header.mode != 6)) {
            g_Game.members[i].header.mode  = 6;
            g_Game.members[i].header.step  = 0;
            g_Game.members[i].sub.sub_step = 0;
            g_Game.members[i].pick.vars    = 0;
            Battle_SetSlotPending(i);
        }
    }
    for (i = 3; (i & BYTE_MASK) < COMBATANT_COUNT; i += 1) {
        if (((ENEMY_COMBATANT(i).turn.damage_flags.value & BATTLER_DAMAGE_TAKEN) != 0) &&
            (ENEMY_COMBATANT(i).header.mode != 6)) {
            ENEMY_COMBATANT(i).header.mode = 6;
            ENEMY_COMBATANT(i).header.step = 0;
            ENEMY_COMBATANT(i).sub_step    = 0;
            ENEMY_COMBATANT(i).pick        = 0;
            Battle_SetSlotPending(i);
        }
    }
    if (((Battle_AnyDamagePending() & BYTE_MASK) == 0) && (g_Battle.pending_slot_flags == 0) &&
        ((g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) != 0)) {
        g_Battle.phase.sub_step += 1;
    }
}

/* func_801D3E80 */
MATCH void Battle_TurnEffectKeyOff(void) {
    s32 voice;
    u16 selection;
    u32 entry_index;
    u8* counter;

    for (voice = 16; (voice & BYTE_MASK) < 24u; voice++) {
        SsUtKeyOffV(voice & BYTE_MASK);
    }

    if (LOBU(g_Battle.action_type) == BATTLE_ACTION_ABILITY) {
        entry_index = g_BattleActionSelection[g_Battle.action_id];
        /* mode 4 shares the stream-entry test below */
        goto check_entry;
    }
    if (LOBU(g_Battle.action_type) == BATTLE_ACTION_ITEM) {
        selection   = g_Battle.action->ability_id;
        entry_index = g_BattleItemSelectionRows[selection >> 8][selection & BYTE_MASK];
    check_entry:
        if (g_BattleSelections[entry_index].id != 0xFFFFu) {
            EMI_ArchiveLoad(EMI_SLOT_BATL_RET);
        }
    }
    counter = &g_Battle.phase.sub_step;
    *counter += 1u;
}
