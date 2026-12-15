/* The item command: choosing the item and its target. */
#include "battle_15.h"

/* func_8009834C */
MATCH void Battle_UpdateItemCommand(void) {
    g_BattleItemCommandStepHandlers[g_Battle.ui_step]();
}

/* func_80098388 */
MATCH static void Battle_UpdateItemCommandMode(void) {
    g_BattleItemCommandStepHandlers[g_Battle.ui_mode + 10]();
}

/* func_800983C4 */
MATCH static void Battle_ShowItemMessage(void) {
    u8* temp;

    BATTLE_SHOW_COMMAND_MESSAGE();
}

/* func_80098408 */
MATCH static void Battle_StartItemCommand(void) {
    BattleTurn* actor_turn;

    actor_turn               = g_BattleActorTurn;
    actor_turn->command.type = BATTLE_COMMAND_ITEM;
    Battle_InitItemPanel();
    g_Battle.ui_mode = 0u;
    g_Battle.ui_step = g_Battle.ui_step + 1u;
}

/* Drives the primary battle-selection panel: seeds the scroll band, reads the 0xF00C triggers (group cycle,
 * cursor walk, page up and down over seven-entry pages), restages the ring handle, then commits the selection,
 * opens the confirm prompt or pages the group entry. The selection work is a MenuChoicePanel; the confirm gate and
 * the commit group are read through the global, not the panel pointer, because the original reloads them by
 * absolute address after the pointer is dead.
 */
/* D_8014857A stays an address symbol at the cursor steps: a g_UIPanelTasks[16] view changes the code. */
/* func_80098450 */
MATCH static void Battle_SelectItem(void) {
    MenuChoicePanel* panel;
    s32              trigger;
    u8               old_cursor;
    u32              slot;
    u8*              handle;
    u32              value;

    if (g_BattleChoicePanel.items.state != 0u) {
        return;
    }
    slot = g_BattleMessageSlot->slot;
    g_Game.members[slot].u.turn.damage_flags.volatile_value &= 0xBFFFu;
    if (g_BattleChoicePanel.items.state == 0u) {
        D_801485DC = 1u;
        D_801485E0 = (g_UIPanelTasks[16].pos.vx + 7);
        D_801485E2 = (g_UIPanelTasks[16].pos.vy +
                      ((g_UIPanelTasks[16].v.items.cursor - g_UIPanelTasks[16].v.items.first) * 0xD + 0x1A));
    }
    panel   = &g_BattleChoicePanel.items;
    trigger = INPUT_REPEATED(g_PadStates[0].pressed, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    if ((trigger & PADLleft) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[16].u.message.id = 0x32;
        D_8014857A -= 1;
        if ((s8)D_8014857A < 0) {
            g_UIPanelTasks[16].v.items.group = ITEM_CATEGORY_ACCESSORY;
        }
    } else if ((trigger & PADLright) != 0) {
        g_UIPanelTasks[16].u.message.id = 0x31;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        D_8014857A += 1;
        if (D_8014857A >= 4u) {
            g_UIPanelTasks[16].v.items.group = ITEM_CATEGORY_ITEM;
        }
    }
    old_cursor = panel->group_cursor;
    if ((trigger & PADLup) != 0) {
        if (old_cursor != 0u) {
            panel->group_cursor = (old_cursor - 1);
        }
        if (panel->group_cursor < panel->group_first) {
            panel->confirm_timer = MENU_LIST_SCROLL_UP_STEP;
        }
    } else if ((trigger & PADLdown) != 0) {
        if (old_cursor < 0x7Fu) {
            panel->group_cursor = (old_cursor + 1);
        }
        if (panel->group_first + 7 <= panel->group_cursor) {
            panel->confirm_timer = MENU_LIST_SCROLL_DOWN_STEP;
        }
    } else if ((trigger & PADL1) != 0) {
        if (panel->group_first == 0u) {
            panel->group_cursor = 0u;
        } else if (panel->group_first < 7u) {
            panel->group_cursor = (old_cursor - panel->group_first);
            panel->group_first  = 0u;
        } else {
            panel->group_cursor = (old_cursor - 7);
            panel->group_first -= 7;
        }
    } else if ((trigger & PADR1) != 0) {
        if (panel->group_first == 0x79u) {
            panel->group_cursor = 0x7Fu;
        } else if (panel->group_first >= 0x73u) {
            panel->group_cursor = (old_cursor + (0x79 - panel->group_first));
            panel->group_first  = 0x79u;
        } else {
            panel->group_cursor = (old_cursor + 7);
            panel->group_first += 7;
        }
    }
    if (old_cursor != panel->group_cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    handle = UI_MessageGetText(
        Item_GetDescription(g_UIPanelTasks[16].v.items.group,
                            g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]) &
        HALF_MASK);
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].text = handle;
    if (g_BattleChoicePanel.items.confirm_timer != 0) {
        return;
    }
    if ((trigger & PADLup) != 0 && old_cursor == 0u) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        D_80148625       = 8u;
        D_80148626       = 5u;
        D_80148624       = 1u;
        D_8014862F       = 0xFFu;
        g_Battle.ui_step = 6u;
        D_8014862E       = 0u;
        D_801483C0       = 0u;
        D_80148628       = (g_UIPanelTasks[16].pos.vx + 0x20);
        D_8014862A       = (g_UIPanelTasks[16].pos.vy - 0x16);
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_BattleChoicePhase                                                   = 1u;
        D_801485DC                                                            = 0u;
        g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].record_type = 1u;
        D_801454FD                                                            = g_UIPanelTasks[16].v.items.group;
        D_801454FE                                                            = g_UIPanelTasks[16].v.items.first;
        D_801454FF                                                            = g_UIPanelTasks[16].v.items.cursor;
        g_BattleMessageSlot->u.turn.command.type                              = BATTLE_COMMAND_EXAMINE;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_Battle.ui_step += 1u;
        return;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        value = g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor] +
                (g_UIPanelTasks[16].v.items.group << 8);
        g_BattleActorTurn->command.id = value;
        if ((Item_PassesTest(g_UIPanelTasks[16].v.items.type, CHAR_ID_RYU_YOUNG, g_BattleChoicePanel.items.group,
                             value) &
             BYTE_MASK) == 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        D_801454FD = D_8014857A;
        D_801454FE = g_UIPanelTasks[16].v.items.first;
        D_801454FF = g_UIPanelTasks[16].v.items.cursor;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        g_BattleChoicePhase = 1u;
        D_801485DC          = 0u;
        g_Battle.ui_step    = 3u;
    }
}

/* func_800989B4 */
MATCH static void Battle_ResetItemSelection(void) {
    Battle_ResetSelectionState();
}

/* func_800989FC */
MATCH static void Battle_RouteItemTarget(void) {
    u32 flags;

    flags = Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                          g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]);
    if ((flags & ITEM_SHOW_ANIMATION) != 0u) {
        if ((flags & ITEM_STORY_ITEM) != 0u) {
            g_Battle.ui_step = 5u;
        } else {
            g_Battle.ui_step = 4u;
        }
        return;
    }
    if ((flags & ITEM_USABLE_MENU) != 0u) {
        g_BattleActorTurn->command.target = BATTLE_TARGET_BOTH_SIDES;
    } else if ((flags & ITEM_STORY_ITEM) != 0u) {
        if ((flags & ITEM_SHOW_NAME) != 0u) {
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

/* func_80098B08 */
MATCH static void Battle_UpdateItemTargetMode(void) {
    g_BattleItemTargetModeHandlers[g_Battle.ui_mode]();
}

/* func_80098B44 */
MATCH static void Battle_StartItemTarget(void) {
    u32 flags;

    flags = Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                          g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]);
    if ((flags & ITEM_SHOW_NAME) != 0u) {
        g_BattleActorTurn->command.target = Battle_TargetNext(3);
        g_Battle.ui_mode                  = 1u;
    } else if (Battle_ReturnTrue() != 0u) {
        g_BattleActorTurn->command.target = 0u;
        g_Battle.ui_mode                  = 2u;
    } else {
        g_BattleActorTurn->command.target = Battle_TargetNext(0);
        g_Battle.ui_mode                  = 2u;
    }
    g_InputRepeatButtons     = 0;
    g_Battle.selection_latch = 1u;
}

/* func_80098C18 */
MATCH static void Battle_SelectItemEnemyTarget(void) {
    u16 held;
    s32 trigger;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 4u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 3u;
        return;
    }
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    if ((trigger & (PADLup | PADLdown)) != 0) {
        if ((Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                           g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]) &
             ITEM_USABLE_MENU) != 0u) {
            if (Battle_ReturnTrue() != 0u) {
                g_BattleActorTurn->command.target = 0u;
            } else {
                g_BattleActorTurn->command.target = Battle_TargetNext(0);
            }
            /* FAKE: byte pointer access keeps the address in a register so the
             * store merges into the shared SND_SEPlay delay slot. */
            g_Battle.ui_mode += 1;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            return;
        }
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

/* applies battle-selection cursor input: a held confirm/cancel pair jumps to a selection phase, a flagged
 * secondary-panel entry consumes the 0x5000 triggers, and the D-pad scrolls the active slot with the move cue.
 */
/* func_80098DC4 */
MATCH static void Battle_SelectItemPartyTarget(void) {
    u16 held;
    s32 trigger;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 4u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 3u;
        return;
    }
    trigger = INPUT_REPEATED(held, INPUT_DIRECTIONAL);
    if ((trigger & (PADLup | PADLdown)) != 0) {
        if ((Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                           g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]) &
             ITEM_USABLE_MENU) != 0u) {
            g_BattleActorTurn->command.target = Battle_TargetNext(3);
            g_Battle.ui_mode -= 1u;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            return;
        }
    }
    if ((trigger & PADLright) != 0) {
        if ((Battle_ReturnTrue() & BYTE_MASK) != 0u) {
            g_BattleActorTurn->command.target =
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(+1));
        } else {
            g_BattleActorTurn->command.target = Battle_TargetNext(
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(+1)) & BYTE_MASK);
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if ((trigger & PADLleft) != 0) {
        if ((Battle_ReturnTrue() & BYTE_MASK) != 0u) {
            g_BattleActorTurn->command.target =
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(-1));
        } else {
            g_BattleActorTurn->command.target = Battle_TargetPrev(
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(-1)) & BYTE_MASK);
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* func_80098FD4 */
MATCH static void Battle_ConfirmItem(void) {
    u8* cursor;
    u8* group;

    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    cursor                           = &g_UIPanelTasks[16].v.items.cursor;
    group                            = cursor - 2;
    g_Battle.selection_latch         = 0u;
    g_BattleActorTurn->command.type  = BATTLE_COMMAND_ITEM;
    g_BattleMessageSlot->header.mode = 2u;

    g_Battle.command_count += 1u;
    g_BattleMessages[((g_BattleMessageWriteIndex - 1) & 0xF)].record_type = 1u;
    g_BattleActorTurn->choice                                             = *cursor;
    if (g_ItemCategoryCounts[*group][*cursor] >= 2u) {
        g_ItemCategoryCounts[*group][*cursor] -= 1u;
    } else {
        /* FAKE: block boundary keeps the group read base-relative off the cursor la. */
        FAKE_ORDER_FENCE();
        g_ItemCategoryIds[*group][*cursor]    = 0;
        g_ItemCategoryCounts[*group][*cursor] = 0;
    }
    Battle_ClearMenuPanels();
    g_Battle.phase.step     = 1u;
    g_Battle.phase.sub_step = 0u;
    g_Battle.ui_step        = 0u;
    g_Battle.ui_mode        = 0u;
}

/* func_80099114 */
MATCH static void Battle_CancelItem(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    Battle_ShowMessage(g_BattleMessageSlot);
    g_Battle.phase.step      = 4u;
    g_Battle.phase.sub_step  = 2u;
    g_Battle.selection_latch = 0u;

    g_Battle.ui_step = 0u;
    g_Battle.ui_mode = 1u;
}

/* func_80099178 */
MATCH static void Battle_UpdateItemTargetSideMode(void) {
    g_BattleItemTargetSideModeHandlers[g_Battle.ui_mode]();
}

/* func_800991B4 */
MATCH static void Battle_SetItemTargetSide(void) {
    if (Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                      g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]) &
        ITEM_SHOW_NAME) {
        g_BattleActorTurn->command.target = BATTLE_TARGET_ENEMY_SIDE;
    } else {
        g_BattleActorTurn->command.target = BATTLE_TARGET_PARTY_SIDE;
    }
    g_Battle.ui_mode         = 1;
    g_InputRepeatButtons     = 0;
    g_Battle.selection_latch = 1;
}

/* func_80099248 */
MATCH static void Battle_ToggleItemTargetSide(void) {
    u16 held;

    held = g_PadStates[0].pressed;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        g_Battle.ui_mode = 3u;
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        g_Battle.ui_mode = 2u;
        return;
    }
    if ((INPUT_REPEATED(held, INPUT_DIRECTIONAL) & INPUT_DIRECTIONAL) == 0) {
        return;
    }
    if ((Item_GetFlags(g_UIPanelTasks[16].v.items.group,
                       g_ItemCategoryIds[g_UIPanelTasks[16].v.items.group][g_UIPanelTasks[16].v.items.cursor]) &
         ITEM_USABLE_MENU) != 0u) {
        g_BattleActorTurn->command.target ^= BATTLE_TARGET_BOTH_SIDES;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* func_80099328 */
MATCH static void Battle_UpdateEquipChoiceMode(void) {
    g_BattleEquipChoiceModeHandlers[g_Battle.ui_mode]();
}

/* D_800B4428 */
Callback g_BattleItemCommandStepHandlers[12] = {
    Battle_UpdateItemCommandMode,  Battle_SelectItem,           Battle_ResetItemSelection,
    Battle_RouteItemTarget,        Battle_UpdateItemTargetMode, Battle_UpdateItemTargetSideMode,
    Battle_UpdateEquipChoiceMode,  Battle_RouteEquipItem,       Battle_UpdateEquipItemMode,
    Battle_UpdateEquipCommandMode, Battle_ShowItemMessage,      Battle_StartItemCommand};
/* D_800B4458 */
Callback g_BattleItemTargetModeHandlers[5]     = {Battle_StartItemTarget, Battle_SelectItemEnemyTarget,
                                                  Battle_SelectItemPartyTarget, Battle_ConfirmItem, Battle_CancelItem};
/* D_800B446C */
Callback g_BattleItemTargetSideModeHandlers[4] = {Battle_SetItemTargetSide, Battle_ToggleItemTargetSide,
                                                  Battle_ConfirmItem, Battle_CancelItem};
/* D_800B447C */
Callback g_BattleEquipChoiceModeHandlers[4]    = {Battle_ChooseEquipAction, Battle_SelectEquipSlot,
                                                  Battle_SelectEquipChoice, Battle_SelectEquipItem};
