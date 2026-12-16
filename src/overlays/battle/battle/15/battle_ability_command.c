/* The ability command: choosing the ability and its target. */
#include "battle_15.h"

static void Battle_InitAbilityPanel(void);
static bool Battle_IsAbilityLocked(void);

/* func_80096F00 */
MATCH void Battle_UpdateAbilityCommand(void) {
    g_BattleAbilityCommandStepHandlers[g_Battle.ui_step]();
}

/* func_80096F3C */
MATCH static void Battle_UpdateAbilityCommandMode(void) {
    g_BattleAbilityCommandStepHandlers[g_Battle.ui_mode + 6u]();
}

/* func_80096F78 */
MATCH static void Battle_ShowAbilityMessage(void) {
    u8* temp;

    BATTLE_SHOW_COMMAND_MESSAGE();
}

/* func_80096FBC */
MATCH static void Battle_SetCommandType(void) {
    u32 flags;
    u8  stage;
    u8  message_slot;

    g_BattleActorTurn->command.type = BATTLE_COMMAND_ABILITY;
    Battle_InitAbilityPanel();
    flags = g_BattleActorTurn->action_flags.value;
    if (flags & BATTLER_ACTION_DRAGON_FORM) {
        if (!(flags & BATTLER_ACTION_DRAGON_FORM_CONTROLLED)) {
            g_BattleChoicePanel.abilities.ability_type = 2u;
        }
    }
    stage            = g_BattleUIStep;
    message_slot     = g_BattleMessageSlot->slot;
    g_Battle.ui_mode = 0u;
    g_Battle.ui_step = (stage + 1u);
    D_80148656       = message_slot;
}

/* Group index/cursor pair inside the primary battle-selection scratch block. */
typedef struct BattleSelectionGroup {
    u8 index;
    u8 cursor;
} BattleSelectionGroup;

/* func_8009704C */
MATCH static void Battle_ChooseAbility(void) {
    u8*                   phase;
    BattleAbilityPanel*   sel;
    BattleSelectionGroup* group;
    u8*                   message;
    u8*                   entry;
    s32                   trigger;
    s32                   ring_index;
    u8*                   handle;
    u8                    type;
    s32                   cursor;
    u16                   pressed;

    phase = &g_BattleChoicePanel.abilities.state;
    if (*phase != 0) {
        return;
    }
    pressed    = g_PadStates[0].pressed;
    sel        = (BattleAbilityPanel*)(phase - DECOMP_OFFSETOF(BattleAbilityPanel, state));
    D_801485DC = 1u;
    D_801485E0 = g_UIPanelTasks[16].pos.vx + 7u;
    D_801485E2 = g_UIPanelTasks[16].pos.vy + ((g_UIPanelTasks[16].v.abilities.cursor - sel->first_row) * 13 + 0x1A);
    /* FAKE: keep the button mask in the call's delay slot, after the position stores. */
    FAKE_OPAQUE(pressed);
    trigger = INPUT_REPEATED(pressed, INPUT_DIRECTIONAL | PADL1 | PADR1);
    if ((g_BattleActorTurn->action_flags.value &
         (BATTLER_ACTION_DRAGON_FORM | BATTLER_ACTION_DRAGON_FORM_CONTROLLED)) != (u32)BATTLER_ACTION_DRAGON_FORM) {
        if ((trigger & PADLleft) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_UIPanelTasks[16].v.abilities.tabs = 0x32u;
            if ((s8)--g_UIPanelTasks[16].v.abilities.ability_type < 0) {
                g_UIPanelTasks[16].v.abilities.ability_type = 3u;
            }
        } else if ((trigger & PADLright) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            g_UIPanelTasks[16].v.abilities.tabs = 0x31u;
            if (++g_UIPanelTasks[16].v.abilities.ability_type >= 4u) {
                g_UIPanelTasks[16].v.abilities.ability_type = 0u;
            }
        }
    }
    cursor = sel->cursor;
    if ((trigger & PADLup) != 0) {
        if (cursor != 0) {
            sel->cursor = cursor - 1;
        }
        if ((s32)sel->cursor < sel->first_row) {
            sel->scroll = 0xF0;
        }
    } else if ((trigger & PADLdown) != 0) {
        if (cursor < 9u) {
            sel->cursor = cursor + 1;
        }
        if ((s32)sel->cursor >= sel->first_row + 7) {
            sel->scroll = 0x10;
        }
    } else if ((trigger & 4) != 0) {
        s16 base = sel->first_row;

        if (base == 0) {
            sel->cursor = 0;
        } else if (base < 7) {
            sel->cursor    = cursor - base;
            sel->first_row = 0;
        } else {
            sel->cursor    = cursor - 7;
            sel->first_row = (u16)sel->first_row - 7;
        }
    } else if ((trigger & 8) != 0) {
        s16 base = sel->first_row;

        if (base == 3) {
            sel->cursor = 9;
        } else if (base >= -3) {
            sel->cursor    = cursor - (base - 3);
            sel->first_row = 3;
        } else {
            sel->cursor    = cursor + 7;
            sel->first_row = (u16)sel->first_row + 7;
        }
    }
    if (cursor != sel->cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    message = &D_80148656;
    /* FAKE: materialize the message address before the group address. */
    FAKE_ORDER_FENCE();
    group = (BattleSelectionGroup*)&g_BattleChoicePanel.abilities.ability_type;
    /* FAKE: keep the group pointer across Party_GetAbilities so the cursor load uses it. */
    FAKE_OPAQUE(group);
    entry                             = Party_GetAbilities(message[0], group->index, 1);
    type                              = entry[group->cursor];
    handle                            = UI_MessageGetText(*(u16*)(D_801CA71E + type * 0x14));
    ring_index                        = (g_BattleMessageWriteIndex - 1) & 0xF;
    g_BattleMessages[ring_index].text = handle;
    if ((s16)g_UIPanelTasks[16].u.addr.cells[1] != 0) {
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_BattleChoicePhase                                                         = 1u;
        D_801485DC                                                                  = 0u;
        g_BattleMessages[ring_index].record_type                                    = 1u;
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][0] = group->index;
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][1] =
            g_UIPanelTasks[16].u.addr.cells[0];
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][2] = group->cursor;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_Battle.ui_step += 1;
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        BattleTurn* turn;

        if ((Battle_IsAbilityLocked() & BYTE_MASK) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][0] = group->index;
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][1] =
            g_UIPanelTasks[16].u.addr.cells[0];
        g_SaveData.battle_ability_cursors[g_UIPanelTasks[16].v.abilities.member][2] = group->cursor;
        entry                               = Party_GetAbilities(message[0], group->index, 1);
        turn                                = g_BattleActorTurn;
        turn->command.id                    = entry[group->cursor];
        g_BattleChoicePanel.abilities.state = 1u;
        g_UIPanelTasks[19].active           = 0u;
        if (turn->command.id == 0x97u) {
            g_BattleMessageState              = 2u;
            g_BattleActorTurn->command.target = g_BattleMessageSlot->slot;
            g_Battle.phase.sub_step           = 7u;
            g_Battle.ui_step                  = 0u;
            return;
        }
        g_Battle.ui_step = 3u;
    }
}

/* reports whether the current character may select the type stored in
 * the active selection-scratch entry.
 */
/* func_80097574 */
MATCH static bool Battle_IsAbilityLocked(void) {
    u8* slot = &D_80148656;
    u8* entry;

    entry = Party_GetAbilities(*slot, g_UIPanelTasks[16].v.abilities.ability_type, 1);
    return (Char_CanUseAbility(2, *slot, entry[g_UIPanelTasks[16].v.abilities.cursor]) & BYTE_MASK) == 0;
}

/* func_800975D4 */
MATCH static void Battle_ResetAbilitySelection(void) {
    Battle_ResetSelectionState();
}

/* func_8009761C */
MATCH static void Battle_RouteAbilityTarget(void) {
    u8* entry;
    u8  flags;

    entry = Party_GetAbilities(D_80148656, g_UIPanelTasks[16].v.abilities.ability_type, 1);
    flags = g_Abilities[entry[g_UIPanelTasks[16].v.abilities.cursor]].targeting_flags;
    if ((flags & ABILITY_TARGET_FLAG_SELECT) != 0u) {
        if ((flags & ABILITY_TARGET_FLAG_ALL) != 0u) {
            g_Battle.ui_step = 5u;
        } else {
            g_Battle.ui_step = 4u;
        }
        return;
    }
    if ((flags & ABILITY_TARGET_FLAG_BOTH_SIDES) != 0u) {
        g_BattleActorTurn->command.target = BATTLE_TARGET_BOTH_SIDES;
    } else if ((flags & ABILITY_TARGET_FLAG_ALL) != 0u) {
        if ((flags & ABILITY_TARGET_FLAG_OPPONENT) != 0u) {
            g_BattleActorTurn->command.target = BATTLE_TARGET_ENEMY_SIDE;
        } else {
            g_BattleActorTurn->command.target = BATTLE_TARGET_PARTY_SIDE;
        }
    } else {
        g_BattleActorTurn->command.target = g_BattleMessageSlot->slot;
    }
    g_Battle.ui_step = 4u;
    g_Battle.ui_mode = 3u;
}

/* func_8009773C */
MATCH static void Battle_UpdateAbilityCommandSubstate(void) {
    g_BattleAbilityCommandStepHandlers[g_Battle.ui_mode + 8u]();
}

/* func_80097778 */
MATCH static void Battle_SetCommandId(void) {
    u16 type;

    type = g_BattleActorTurn->command.id;
    if ((g_Abilities[type].targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(3);
        g_Battle.ui_mode                  = 1u;
    } else {
        if (Battle_AbilityAllowsAnyTarget() != 0u) {
            g_BattleActorTurn->command.target = 0u;
        } else {
            g_BattleActorTurn->command.target = Battle_TargetNext(0);
        }
        g_Battle.ui_mode = 2u;
    }
    g_InputRepeatButtons     = 0u;
    g_Battle.selection_latch = 1u;
}

/* func_80097844 */
MATCH static void Battle_SelectAbilityEnemyTarget(void) {
    u16 held;
    s32 trigger;
    u8* message;
    u8* entry;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 4u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 3u;
        return;
    }
    message = &D_80148656;
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    entry   = Party_GetAbilities(message[0], g_UIPanelTasks[16].v.abilities.ability_type, 1);
    if ((g_Abilities[entry[g_UIPanelTasks[16].v.abilities.cursor]].targeting_flags & ABILITY_TARGET_FLAG_BOTH_SIDES) !=
            0u &&
        (trigger & (PADLup | PADLdown)) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(0);
        g_Battle.ui_mode += 1u;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        return;
    }
    if ((trigger & PADLright) != 0) {
        g_BattleActorTurn->command.target =
            Battle_TargetNext(Battle_WrapTargetIndex(g_Battle.enemy_count + 2, 3, ACTOR_TARGET_STEP(+1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if ((trigger & PADLleft) != 0) {
        g_BattleActorTurn->command.target =
            Battle_TargetPrev(Battle_WrapTargetIndex(g_Battle.enemy_count + 2, 3, ACTOR_TARGET_STEP(-1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* func_800979E4 */
MATCH static void Battle_SelectAbilityPartyTarget(void) {
    u16 held;
    s32 trigger;
    u8* message;
    u8* entry;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 4u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 3u;
        return;
    }
    message = &D_80148656;
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    entry   = Party_GetAbilities(message[0], g_UIPanelTasks[16].v.abilities.ability_type, 1);
    if ((g_Abilities[entry[g_UIPanelTasks[16].v.abilities.cursor]].targeting_flags & ABILITY_TARGET_FLAG_BOTH_SIDES) !=
            0u &&
        (trigger & (PADLup | PADLdown)) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(3);
        g_Battle.ui_mode -= 1u;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        return;
    }
    if ((trigger & PADLright) != 0) {
        if (Battle_AbilityAllowsAnyTarget() != 0u) {
            g_BattleActorTurn->command.target =
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(+1));
        } else {
            g_BattleActorTurn->command.target = Battle_TargetNext(
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(+1)) & BYTE_MASK);
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if ((trigger & PADLleft) != 0) {
        if (Battle_AbilityAllowsAnyTarget() != 0u) {
            g_BattleActorTurn->command.target =
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(-1));
        } else {
            g_BattleActorTurn->command.target = Battle_TargetPrev(
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(-1)) & BYTE_MASK);
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* func_80097C0C */
MATCH static void Battle_ResetSelectionLatch(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    g_Battle.selection_latch         = 0;
    g_BattleActorTurn->command.type  = BATTLE_COMMAND_ABILITY;
    g_BattleMessageSlot->header.mode = 2;

    g_Battle.command_count += 1u;
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].record_type = 1u;
    Battle_ClearMenuPanels();
    g_Battle.phase.step     = 1;
    g_Battle.phase.sub_step = 0;
    g_Battle.ui_step        = 0;
    g_Battle.ui_mode        = 0;
}

/* func_80097CBC */
MATCH static void Battle_SetPhaseStep(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    Battle_ShowMessage(g_BattleMessageSlot);
    g_Battle.phase.step      = 4u;
    g_Battle.selection_latch = 0u;

    g_Battle.phase.sub_step = 1u;
    g_Battle.ui_step        = 0u;
    g_Battle.ui_mode        = 1u;
}

/* func_80097D1C */
MATCH static void Battle_UpdateExamineCommandMode(void) {
    g_BattleAbilityCommandStepHandlers[g_Battle.ui_mode + 13]();
}

/* func_80097D58 */
MATCH static void Battle_SetAbilityTargetSide(void) {
    u16 type;

    type = g_BattleActorTurn->command.id;
    if ((g_Abilities[type].targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) != 0) {
        g_BattleActorTurn->command.target = BATTLE_TARGET_ENEMY_SIDE;
    } else {
        g_BattleActorTurn->command.target = BATTLE_TARGET_PARTY_SIDE;
    }
    g_Battle.ui_mode         = 1;
    g_InputRepeatButtons     = 0;
    g_Battle.selection_latch = 1;
}

/* func_80097DC0 */
MATCH static void Battle_ToggleAbilityTargetSide(void) {
    u16 held;
    u8* message;
    u8* entry;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 3u;
    } else if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 2u;
    } else if ((INPUT_REPEATED(held, INPUT_DIRECTIONAL) & INPUT_DIRECTIONAL) != 0) {
        message = &D_80148656;
        entry   = Party_GetAbilities(message[0], g_UIPanelTasks[16].v.abilities.ability_type, 1);
        if ((g_Abilities[entry[g_UIPanelTasks[16].v.abilities.cursor]].targeting_flags &
             ABILITY_TARGET_FLAG_BOTH_SIDES) != 0u) {
            g_BattleActorTurn->command.target ^= BATTLE_TARGET_BOTH_SIDES;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        }
    }
}

/* func_80097EB8 */
MATCH u8 Battle_AbilityAllowsAnyTarget(void) {
    return true;
}

/* func_80097EC0 */
MATCH static void Battle_InitAbilityPanel(void) {
    BattleAbilityPanel* panel;
    BattleTurn*         actor_turn;
    u32                 flags;
    u8                  entry_index;
    u8                  cursor;
    u8                  tail;

    panel               = &g_BattleChoicePanel.abilities;
    panel->active       = 1;
    panel->panel        = 8;
    panel->mode         = 2;
    panel->state        = 2;
    entry_index         = g_BattleMessageSlot->slot;
    actor_turn          = g_BattleActorTurn;
    panel->member       = entry_index;
    panel->ability_type = g_SaveData.battle_ability_cursors[entry_index][0];
    panel->first_row    = g_SaveData.battle_ability_cursors[entry_index][1];
    cursor              = g_SaveData.battle_ability_cursors[entry_index][2];
    panel->drawn_cursor = GAME_NONE;
    panel->type         = 2;
    panel->tabs         = 0;
    panel->cursor       = cursor;
    flags               = actor_turn->action_flags.value;
    if ((flags & 0x20002) != 2) {
        panel->tab_switchable = 0;
    } else {
        panel->tab_switchable = flags & 2;
    }
    panel->pos.vx             = 0x140;
    panel->pos.vy             = 0x3F;
    tail                      = g_BattleMessageSlot->slot;
    g_UIPanelTasks[19].active = 0;
    g_UIPanelTasks[19].panel  = 8;
    g_UIPanelTasks[19].mode   = 0;
    D_80148656                = tail;
}

/* Opens the battle choice panel (panel task 16) and its cursor frame (panel task 19). */
/* func_80097FE8 */
MATCH void Battle_OpenChoicePanel(void) {
    BattleAbilityPanel* panel;
    PartyMember*        message_slot;
    BattleTurn*         actor_turn;
    u32                 flags;
    u8                  entry_index;
    u8                  eight;

    panel                 = &g_BattleChoicePanel.abilities;
    panel->active         = 1;
    eight                 = 8;
    panel->panel          = eight;
    panel->mode           = 2;
    panel->state          = 2;
    message_slot          = g_BattleMessageSlot;
    panel->ability_type   = 2;
    entry_index           = message_slot->slot;
    actor_turn            = g_BattleActorTurn;
    panel->drawn_cursor   = GAME_NONE;
    panel->type           = 2;
    panel->tabs           = 0;
    panel->member         = entry_index;
    flags                 = actor_turn->action_flags.value;
    panel->pos.vx         = 0x140;
    panel->pos.vy         = 0x3F;
    panel->tab_switchable = flags & 2;
    D_80148656            = message_slot->slot;
    panel += 3;
    panel->active = 0;
    panel->panel  = eight;
    panel->mode   = 0;
}

/* D_800B43D4 */
Callback g_BattleAbilityCommandStepHandlers[17] = {Battle_UpdateAbilityCommandMode,
                                                   Battle_ChooseAbility,
                                                   Battle_ResetAbilitySelection,
                                                   Battle_RouteAbilityTarget,
                                                   Battle_UpdateAbilityCommandSubstate,
                                                   Battle_UpdateExamineCommandMode,
                                                   Battle_ShowAbilityMessage,
                                                   Battle_SetCommandType,
                                                   Battle_SetCommandId,
                                                   Battle_SelectAbilityEnemyTarget,
                                                   Battle_SelectAbilityPartyTarget,
                                                   Battle_ResetSelectionLatch,
                                                   Battle_SetPhaseStep,
                                                   Battle_SetAbilityTargetSide,
                                                   Battle_ToggleAbilityTargetSide,
                                                   Battle_ResetSelectionLatch,
                                                   Battle_SetPhaseStep};
