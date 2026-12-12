/* The equip command: choosing the slot and the item, the preview and the menu panels. */
#include "battle_15.h"

static void Battle_InitEquipUsePanel(void);
static void Battle_InitEquipChangePanel(void);
static void Battle_PreviewEquipment(void);
static void Battle_ApplyEquipment(void);

/* func_80099364 */
MATCH void Battle_ChooseEquipAction(void) {
    u8* option;
    u8* choice;
    u8  mode;

    option                                        = &g_UIPanelTasks[21].v.selection.cursor;
    g_BattleMessages[(D_801EC328 - 1) & 0xF].text = UI_MessageGetText(*option == 0 ? 0x2F : 0x31);
    if (g_UIPanelTasks[21].state == 0) {
        g_UIPanelTasks[19].active = 1;
        g_UIPanelTasks[19].pos.vx = g_UIPanelTasks[21].pos.vx + *option * 48;
        g_UIPanelTasks[19].pos.vy = g_UIPanelTasks[21].pos.vy + 4;
    } else {
        g_UIPanelTasks[19].active = 0;
    }
    choice  = &g_UIPanelTasks[21].v.selection.selected;
    *choice = 0xFF;
    if ((g_PadStates[0].pressed & (PADLleft | PADLright)) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
        g_UIPanelTasks[21].v.selection.cursor ^= 1;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0) {
        g_UIPanelTasks[21].active = 0;
        g_UIPanelTasks[4].active  = 1;
        g_Battle.phase.sub_step   = 2;
        g_Battle.ui_step          = 1;
    } else if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        *choice = g_UIPanelTasks[21].v.selection.cursor;
        if (g_UIPanelTasks[21].v.selection.cursor == 0) {
            Battle_InitEquipUsePanel();
            g_Battle.ui_mode += 3;
        } else {
            Battle_InitEquipChangePanel();
            mode                              = g_Battle.ui_mode;
            g_UIPanelTasks[17].v.equip.slot   = g_BattleEquipSlot;
            g_UIPanelTasks[17].v.equip.member = g_UIPanelTasks[18].v.selection.member;
            g_Battle.ui_mode                  = mode + 1;
        }
    } else if ((g_PadStates[0].pressed & PADLdown) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_UIPanelTasks[21].active = 0;
        g_UIPanelTasks[4].active  = 1;
        g_Battle.phase.sub_step   = 2;
        g_Battle.ui_step          = 1;
    }
}

static bool Battle_Unequip(void);

/* func_80099568 */
MATCH void Battle_SelectEquipSlot(void) {
    /* FAKE: stack_scratch reserves the retail 0x28 frame; no instruction
     * references it — keep the slot so the frame layout matches. */
    u8            stack_scratch[40];
    volatile u16* input;
    u8*           counter;
    u8            cursor_value;
    u8            selection_value;
    u8            counter_value;
    u16           held;
    s32           trigger;

    (void)stack_scratch;
    if (g_BattlePanelMode == 0) {
        D_801485DC = 1;
        D_801485E0 = D_801485BC + 6;
        D_801485E2 = D_801485BE + (g_BattleEquipSlot * 13 + 0x57);
    } else {
        D_801485DC = 0;
    }
    g_BattleMessages[((D_801EC328 - 1) & 0xF)].text = UI_MessageGetText(D_8014862E == 0 ? 0x30 : 0x32);
    input                                           = &g_PadStates[0].pressed;
    trigger                                         = INPUT_REPEATED(*input, (PADLup | PADLdown));
    held                                            = *input;
    if ((held & g_InputMasks[BATTLE_INPUT_CANCEL]) != 0u) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_BattlePanelMode                = 1;
        g_BattleChoicePhase              = 3;
        g_BattleChoicePanel.items.active = 1;
        D_80148594                       = 0;
        g_UIPanelTasks[21].active        = 0;
        g_UIPanelTasks[4].active         = 1;
        D_801485DC                       = 0;
        g_Battle.ui_step                 = 1;
        g_Battle.ui_mode                 = 0;
        g_UIPanelTasks[16].pos.vx        = D_80148598;
        g_UIPanelTasks[16].pos.vy        = D_8014859A;
        return;
    }
    if ((held & PADRleft) != 0u) {
        if ((Battle_Unequip() & BYTE_MASK) != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        return;
    }
    if ((held & g_InputMasks[BATTLE_INPUT_CONFIRM]) != 0u) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        cursor_value                            = g_UIPanelTasks[17].v.equip.first;
        g_UIPanelTasks[17].v.equip.category     = ITEM_CATEGORY_ITEM;
        g_UIPanelTasks[17].flags                = 0;
        D_80148654                              = 0;
        counter                                 = (u8*)&g_Battle.ui_mode;
        counter_value                           = *counter + 1;
        selection_value                         = g_BattleEquipSlot;
        g_BattleListCursor                      = cursor_value;
        g_UIPanelTasks[18].v.selection.selected = selection_value;
        *counter                                = counter_value;
        return;
    }
    if ((trigger & PADLup) != 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_BattleEquipSlot = g_BattleEquipSlot - 1;
        if ((s8)g_BattleEquipSlot < 0) {
            g_BattleEquipSlot = 5;
        }
    }
    if ((trigger & PADLdown) != 0) {
        u8* equip_slot;

        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        equip_slot = &g_BattleEquipSlot;
        *equip_slot += 1;
        if ((s8)*equip_slot >= 6) {
            *equip_slot = 0;
        }
    }
    g_UIPanelTasks[17].v.equip.slot = g_BattleEquipSlot;
}

/* Runs the equipment choice list: moves the cursor by row or page, shows the item description and applies or cancels the choice. */
/* func_80099830 */
MATCH void Battle_SelectEquipChoice(void) {
    u16*           pad_state;
    MenuPanelTask* panel;
    s32            buttons;
    u8             old_cursor;
    u8             item_id;
    u8             first_row;
    u8             last_row;
    u8             next;

    if (g_UIPanelTasks[17].state == 0) {
        g_UIPanelTasks[19].active = 1;
        g_UIPanelTasks[19].pos.vx = g_UIPanelTasks[17].pos.vx + 7;
        g_UIPanelTasks[19].pos.vy =
            (u16)(g_UIPanelTasks[17].pos.vy +
                  ((g_UIPanelTasks[17].v.equip.cursor - g_UIPanelTasks[17].v.equip.first) * 13 + 26));
    } else {
        g_UIPanelTasks[19].active = 0;
    }
    pad_state = &g_PadStates[0].pressed;
    INPUT_REPEATED(*pad_state, (INPUT_DIRECTIONAL | PADL1 | PADR1));
    panel      = &g_UIPanelTasks[17];
    buttons    = INPUT_REPEATED(*pad_state, (PADLup | PADLdown | PADL1 | PADR1));
    old_cursor = g_UIPanelTasks[17].v.equip.cursor;
    if (buttons & PADLup) {
        if (old_cursor != 0) {
            g_UIPanelTasks[17].v.equip.cursor = old_cursor - 1;
        }
        if (g_UIPanelTasks[17].v.equip.cursor < g_UIPanelTasks[17].v.equip.first) {
            g_UIPanelTasks[17].u.addr.unk_10 = 0xF0;
        }
    } else if (buttons & PADLdown) {
        if (old_cursor < 0x7F) {
            g_UIPanelTasks[17].v.equip.cursor = old_cursor + 1;
        }
        if (g_UIPanelTasks[17].v.equip.cursor >= g_UIPanelTasks[17].v.equip.first + 7) {
            g_UIPanelTasks[17].u.addr.unk_10 = 0x10;
        }
    } else if (buttons & PADL1) {
        first_row = g_UIPanelTasks[17].v.equip.first;
        if (first_row == 0) {
            g_UIPanelTasks[17].v.equip.cursor = 0;
        } else if (first_row < 7) {
            g_UIPanelTasks[17].v.equip.cursor = old_cursor - first_row;
            g_UIPanelTasks[17].v.equip.first  = 0;
        } else {
            g_UIPanelTasks[17].v.equip.cursor = old_cursor - 7;
            g_UIPanelTasks[17].v.equip.first  = first_row - 7;
        }
    } else if (buttons & PADR1) {
        last_row = g_UIPanelTasks[17].v.equip.first;
        if (last_row == 0x79) {
            g_UIPanelTasks[17].v.equip.cursor = 0x7F;
        } else if (last_row >= 0x73) {
            next                              = old_cursor + 0x79;
            g_UIPanelTasks[17].v.equip.cursor = next - last_row;
            g_UIPanelTasks[17].v.equip.first  = 0x79;
        } else {
            g_UIPanelTasks[17].v.equip.cursor = old_cursor + 7;
            g_UIPanelTasks[17].v.equip.first  = last_row + 7;
        }
    }
    if (old_cursor != panel->v.equip.cursor) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
    }
    item_id = g_UIPanelTasks[17].flags;
    g_BattleMessages[((D_801EC328 - 1) & 0xF)].text =
        UI_MessageGetText(Item_GetDescription(g_UIPanelTasks[17].v.equip.category, item_id) & HALF_MASK);
    pad_state = &g_PadStates[0].pressed;
    if (*pad_state & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        goto equip_exit; /* cancel and a confirmed choice share the panel exit */
    }
    Battle_PreviewEquipment();
    if (*pad_state & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        if (item_id != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            Battle_ApplyEquipment();
        equip_exit:
            g_UIPanelTasks[17].v.equip.cursor       = 0xFF;
            g_UIPanelTasks[18].v.selection.selected = GAME_NONE;
            g_UIPanelTasks[18].flags                = 1;
            g_Battle.ui_mode -= 1;
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
    }
}

/* The command ring holds sixteen handles. */
#define BATTLE_RING_SLOT_MASK 0xF

/* Runs the equipment slot list: steps the slot cursor with wrap, queues the chosen item for the active member or backs out to the command ring. */
/* func_80099B74 */
MATCH void Battle_SelectEquipItem(void) {
    s32  repeated;
    u16* pad_state;
    u16  pressed;
    u16  choice;
    u8   unused[0x28]; /* 40 bytes of frame the function never touches */

    if (g_UIPanelTasks[18].state == 0) {
        g_UIPanelTasks[19].active = 1;
        g_UIPanelTasks[19].pos.vx = g_UIPanelTasks[18].pos.vx + 6;
        g_UIPanelTasks[19].pos.vy =
            (u16)(g_UIPanelTasks[18].pos.vy + ((g_UIPanelTasks[18].v.selection.cursor * 0xD) + 0x57));
    } else {
        g_UIPanelTasks[19].active = 0;
    }
    g_BattleMessages[((D_801EC328 - 1) & BATTLE_RING_SLOT_MASK)].text =
        UI_MessageGetText(g_UIPanelTasks[21].v.selection.cursor == 0 ? 0x30 : 0x32);
    pad_state = &g_PadStates[0].pressed;
    repeated  = INPUT_REPEATED(*pad_state, (PADLup | PADLdown));
    pressed   = *pad_state;
    if (pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_UIPanelTasks[18].state  = 1;
        g_UIPanelTasks[16].state  = 3;
        g_UIPanelTasks[21].active = 0;
        g_UIPanelTasks[4].active  = 1;
        g_UIPanelTasks[19].active = 0;
        g_Battle.ui_step          = 1;
        g_Battle.ui_mode          = 0;
        return;
    }
    if (pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        if (g_BattleTargetCursorCol != 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
            g_Game.members[g_BattleMessageSlot->slot].u.turn.damage_flags.value |= BATTLER_DAMAGE_UNK_14;
            g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id = g_BattleTargetCursorCol;
            /* g_BattleTargetCursorCol is this panel cell. */
            choice                                                      = g_UIPanelTasks[18].u.battle.cursor;
            g_BattleActorTurn->command.id                               = choice;
            g_BattleMessages[((D_801EC328 - 1) & BATTLE_RING_SLOT_MASK)].text =
                UI_MessageGetText(Item_GetDescription(choice >> 8, choice & BYTE_MASK) & HALF_MASK);
            g_UIPanelTasks[18].state  = 1;
            g_UIPanelTasks[17].state  = 2;
            g_UIPanelTasks[19].active = 0;
            g_UIPanelTasks[21].active = 0;
            g_UIPanelTasks[4].active  = 1;
            g_Battle.ui_step          = 7;
        } else {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
        }
    }
    if (repeated & PADLup) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_UIPanelTasks[18].v.selection.cursor--;
        if ((s8)g_UIPanelTasks[18].v.selection.cursor < 0) {
            g_UIPanelTasks[18].v.selection.cursor = 5;
        }
    }
    if (repeated & PADLdown) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 0));
        g_UIPanelTasks[18].v.selection.cursor++;
        if ((s8)g_UIPanelTasks[18].v.selection.cursor >= 6) {
            g_UIPanelTasks[18].v.selection.cursor = 0;
        }
    }
}

/* func_80099E80 */
MATCH void Battle_RouteEquipItem(void) {
    u16 packed;
    s32 flags;

    packed = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    flags  = Item_GetFlags(packed >> 8, packed & BYTE_MASK);
    if ((flags & ITEM_SHOW_ANIMATION) != 0) {
        if ((flags & ITEM_STORY_ITEM) != 0) {
            g_Battle.ui_step = 9;
        } else {
            g_Battle.ui_step = 8;
        }
        g_Battle.ui_mode = 0;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 3));
        return;
    }
    if ((flags & ITEM_USABLE_MENU) != 0) {
        g_BattleActorTurn->command.target = BATTLE_TARGET_BOTH_SIDES;
    } else if ((flags & ITEM_STORY_ITEM) != 0) {
        if ((flags & ITEM_SHOW_NAME) != 0) {
            g_BattleActorTurn->command.target = BATTLE_TARGET_ENEMY_SIDE;
        } else {
            g_BattleActorTurn->command.target = BATTLE_TARGET_PARTY_SIDE;
        }
    } else {
        g_BattleActorTurn->command.target = g_BattleMessageSlot->slot;
    }
    g_Battle.ui_step = 8;
    g_Battle.ui_mode = 3;
}

/* func_80099F90 */
MATCH void Battle_UpdateEquipItemMode(void) {
    g_BattleEquipItemModeHandlers[g_Battle.ui_mode]();
}

/* func_80099FCC */
MATCH static void Battle_SetEquipTarget(void) {
    u16 packed;
    u32 flags;

    packed = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    flags  = Item_GetFlags(packed >> 8, packed & BYTE_MASK);
    if ((flags & ITEM_SHOW_NAME) != 0) {
        g_BattleActorTurn->command.target = Battle_TargetNext(3);
        g_Battle.ui_mode                  = 1;
    } else {
        if (Battle_ReturnTrue() != 0u) {
            g_BattleActorTurn->command.target = 0u;
        } else {
            g_BattleActorTurn->command.target = Battle_TargetNext(0);
        }
        g_Battle.ui_mode = 2;
    }
    g_InputRepeatButtons     = 0;
    g_Battle.selection_latch = 1;
}

MATCH static void func_8009A0A4(void) {
    s32          buttons;
    u16          type_index;
    volatile u8* dest;
    u8           value;

    type_index = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        g_Battle.ui_mode = 4;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        g_Battle.ui_mode = 3;
        return;
    }
    buttons = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (buttons & (PADLup | PADLdown)) {
        if (Item_GetFlags(type_index >> 8, type_index & BYTE_MASK) & ITEM_USABLE_MENU) {
            if (Battle_ReturnTrue() & BYTE_MASK) {
                g_BattleActorTurn->command.target = 0;
            } else {
                g_BattleActorTurn->command.target = Battle_TargetNext(0);
            }
            dest  = &g_Battle.ui_mode;
            value = *dest + 1;
            *dest = value;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            return;
        }
    }
    if ((buttons & PADLright) != 0) {
        g_BattleActorTurn->command.target =
            Battle_TargetNext(Battle_WrapTargetIndex(g_Battle.enemy_count + 2, 3, ACTOR_TARGET_STEP(+1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (buttons & PADLleft) {
        g_BattleActorTurn->command.target =
            Battle_TargetPrev(Battle_WrapTargetIndex(g_Battle.enemy_count + 2, 3, ACTOR_TARGET_STEP(-1)) & BYTE_MASK);
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

MATCH static void func_8009A254(void) {
    u16 slot_data;
    s32 input;

    /* First word of the record of the slot that owns the message panel. */
    slot_data = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        g_Battle.ui_mode = 4;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        g_Battle.ui_mode = 3;
        return;
    }
    input = INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL);
    if (input & (PADLup | PADLdown)) {
        if (Item_GetFlags(slot_data >> 8, slot_data & BYTE_MASK) & ITEM_USABLE_MENU) {
            g_BattleActorTurn->command.target = Battle_TargetNext(3);
            {
                u8* state = (u8*)&g_Battle.ui_mode;

                *state -= 1;
            }
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
            return;
        }
    }
    if (input & PADLright) {
        if (Battle_ReturnTrue() & BYTE_MASK) {
            g_BattleActorTurn->command.target =
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(+1));
        } else {
            g_BattleActorTurn->command.target = Battle_TargetNext(
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(+1)) & BYTE_MASK);
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    if (input & PADLleft) {
        if (Battle_ReturnTrue() & BYTE_MASK) {
            g_BattleActorTurn->command.target =
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(-1));
        } else {
            g_BattleActorTurn->command.target = Battle_TargetPrev(
                Battle_WrapTargetIndex(g_Battle.party_count - 1, 0, ACTOR_TARGET_STEP(-1)) & BYTE_MASK);
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* func_8009A468 */
MATCH static void Battle_ConfirmEquipItem(void) {
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
    g_Battle.selection_latch        = 0;
    g_BattleActorTurn->command.type = BATTLE_COMMAND_ITEM;

    g_BattleMessageSlot->header.mode = 2;
    g_Battle.command_count += 1u;
    g_BattleMessages[((D_801EC328 - 1) & 0xF)].record_type = 1u;
    Battle_ClearMenuPanels();
    g_Battle.phase.step     = 1;
    g_Battle.phase.sub_step = 0;
    g_Battle.ui_step        = 0;
    g_Battle.ui_mode        = 0;
}

/* func_8009A518 */
MATCH static void Battle_CancelEquipItem(void) {
    u8 mode;

    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
    Battle_ShowMessage(g_BattleMessageSlot);
    mode                      = 2;
    g_Battle.selection_latch  = 0;
    g_BattleChoicePhase       = mode;
    /* g_UIPanelTasks[16].pos.vx stays an address symbol here: a g_UIPanelTasks[16] view changes the code. */
    g_UIPanelTasks[16].pos.vx = -200;
    g_Battle.phase.step       = 4;
    g_Battle.phase.sub_step   = mode;
    g_Battle.ui_step          = 1;
    g_Battle.ui_mode          = 0;
}

/* func_8009A590 */
MATCH void Battle_UpdateEquipCommandMode(void) {
    g_BattleEquipCommandModeHandlers[g_Battle.ui_mode]();
}

/* func_8009A5CC */
MATCH static void Battle_SetItemCommandTarget(void) {
    u16 packed;
    u32 flags;

    packed = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    flags  = Item_GetFlags(packed >> 8, packed & BYTE_MASK);
    if ((flags & ITEM_SHOW_NAME) != 0) {
        g_BattleActorTurn->command.target = BATTLE_TARGET_ENEMY_SIDE;
    } else {
        g_BattleActorTurn->command.target = BATTLE_TARGET_PARTY_SIDE;
    }
    g_Battle.ui_mode         = 1;
    g_InputRepeatButtons     = 0;
    g_Battle.selection_latch = 1;
}

MATCH static void func_8009A664(void) {
    u16 entry;

    entry = g_Game.members[g_BattleMessageSlot->slot].u.turn.command.id;
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) {
        g_Battle.ui_mode = 3;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        g_Battle.ui_mode = 2;
        return;
    }
    if ((INPUT_REPEATED(g_PadStates[0].pressed, INPUT_DIRECTIONAL) & INPUT_DIRECTIONAL) &&
        (Item_GetFlags(entry >> 8, entry & BYTE_MASK) & ITEM_USABLE_MENU)) {
        g_BattleActorTurn->command.target ^= BATTLE_TARGET_BOTH_SIDES;
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
}

/* Applies the equipment chosen in the item list: moves the six slots through Item_Remove and Item_Add and rebuilds the stats. */
/* func_8009A744 */
MATCH static void Battle_ApplyEquipment(void) {
    u8* slots[6];
    u8* record;
    u8* cell;
    u8  character_index;
    u8  value;
    u32 i;
    u32 slot;
    u32 member_offset;
    u32 party_slot;

    record =
        (u8*)&g_SaveData
            .characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][g_UIPanelTasks[18].v.selection.member]]];
    slots[0] = record + 0xE;
    slots[1] = record + 0xF;
    slots[2] = record + 0x10;
    slots[3] = record + 0x11;
    slots[4] = record + 0x12;
    slots[5] = record + 0x13;
    for (i = 0; (u8)i < 6; i++) {
        slot  = (u8)i;
        value = s_BattleEquipment[slot];
        if (value != 0 && value != *slots[slot]) {
            Item_Remove(D_800B44B0[slot], value, 1, 0);
            Item_Add(D_800B44B0[slot], *slots[slot], 1, 0);
            *slots[slot] = s_BattleEquipment[slot];
        }
    }
    Char_RebuildStats((Character*)record);
    {
        u8* count = &g_BattlePartyCount;

        i = 0;
        if (*count != 0) {
            do {
                party_slot = (u8)i;
                if (sizeof(PartyMember) == BATTLE_PARTY_STRIDE) {
                    member_offset = party_slot << 2;
                    member_offset += party_slot;
                    member_offset <<= 6;
                } else {
                    member_offset = party_slot * sizeof(PartyMember);
                }
                record = (u8*)g_Game.members[0].chr.name + member_offset;
                character_index =
                    g_Game.members[0].chr.name[member_offset + (DECOMP_OFFSETOF(PartyMember, character_index) -
                                                                DECOMP_OFFSETOF(PartyMember, chr.name))];
                cell                                       = (u8*)&g_SaveData.characters[character_index];
                ((Character*)record)->equip.weapon         = ((Character*)cell)->equip.weapon;
                ((Character*)record)->equip.shield         = ((Character*)cell)->equip.shield;
                ((Character*)record)->equip.helmet         = ((Character*)cell)->equip.helmet;
                ((Character*)record)->equip.armor          = ((Character*)cell)->equip.armor;
                ((Character*)record)->equip.accessories[0] = ((Character*)cell)->equip.accessories[0];
                ((Character*)record)->equip.accessories[1] = ((Character*)cell)->equip.accessories[1];
                memcpy(record + 0x3C, cell + 0x1C, 0x10);
                memcpy(record + 0x4C, cell + 0x2C, 0x10);
                i++;
            } while ((u8)i < *count);
        }
    }
    Battle_ApplyFormationStats();
    {
        u8* dest_base = (u8*)&g_Game.members[0].chr.stats;
        u8* src_base  = dest_base + 0x20;

        i = 0;
        do {
            member_offset = (u8)i * sizeof(PartyMember);
            if (ACTOR_IN_USE(g_Game.members[(u8)i])) {
                memcpy((u8*)(member_offset + (uptr)dest_base), (u8*)(member_offset + (uptr)src_base), 0x20);
            }
            i++;
        } while ((u8)i < PARTY_SLOT_COUNT);
    }
    i = 0;
    Battle_ResetPartyStats();
    if (g_BattlePartyCount != 0) {
        do {
            Battle_RescaleStats((u8)i);
            i++;
        } while ((u8)i < g_BattlePartyCount);
    }
}

/* func_8009AAE8 */
MATCH static void Battle_PreviewEquipment(void) {
    s32 bit_index;
    s32 record;
    u8  save_buffer;
    u32 select_bit;

    save_buffer = g_UIPanelTasks[17].flags;
    select_bit  = g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][g_UIPanelTasks[18].v.selection.member]];
    if (((Item_GetEquipability(g_UIPanelTasks[17].v.equip.category, save_buffer) & BYTE_MASK) >> select_bit) & 0x1) {
        g_UIPanelTasks[18].flags = 0;
        bit_index                = select_bit & BYTE_MASK;
    } else {
        g_UIPanelTasks[18].flags = 1;
        bit_index                = select_bit & BYTE_MASK;
    }
    record                               = bit_index;
    s_BattleEquipment[0]                 = g_SaveData.characters[record].equip.weapon;
    s_BattleEquipment[1]                 = g_SaveData.characters[record].equip.shield;
    s_BattleEquipment[2]                 = g_SaveData.characters[record].equip.helmet;
    s_BattleEquipment[3]                 = g_SaveData.characters[record].equip.armor;
    s_BattleEquipment[4]                 = g_SaveData.characters[record].equip.accessories[0];
    s_BattleEquipment[5]                 = g_SaveData.characters[record].equip.accessories[1];
    s_BattleEquipment[g_BattleEquipSlot] = save_buffer;
}

/* Ends the battle selection: hands the chosen slot to the sound request, clears it, then copies the battler
 * work records and resets the effect slots. */
/* func_8009AC18 */
MATCH static bool Battle_Unequip(void) {
    u8* slots[6];
    u8* record;
    u8* cell;
    u8  character_index;
    u32 i;
    u32 member_offset;
    u32 party_slot;
    record =
        (u8*)&g_SaveData
            .characters[g_CharSlot[g_SaveData.party.order[PARTY_ORDER_BATTLE][g_UIPanelTasks[18].v.selection.member]]];
    slots[0] = record + 0xE;
    slots[1] = record + 0xF;
    slots[2] = record + 0x10;
    slots[3] = record + 0x11;
    slots[4] = record + 0x12;
    slots[5] = record + 0x13;
    if ((*slots[g_BattleEquipSlot] == 0) || (g_BattleEquipSlot == 0)) {
        return 0;
    }
    Item_Add(D_800B44B8[g_BattleEquipSlot], *slots[g_BattleEquipSlot], 1, 0);
    *slots[g_BattleEquipSlot] = 0;
    Char_RebuildStats((Character*)record);
    {
        u8* count = &g_BattlePartyCount;

        i = 0;
        if (*count != 0) {
            do {
                party_slot = (u8)i;
                if (sizeof(PartyMember) == BATTLE_PARTY_STRIDE) {
                    member_offset = party_slot << 2;
                    member_offset += party_slot;
                    member_offset <<= 6;
                } else {
                    member_offset = party_slot * sizeof(PartyMember);
                }
                record = (u8*)g_Game.members[0].chr.name + member_offset;
                character_index =
                    g_Game.members[0].chr.name[member_offset + (DECOMP_OFFSETOF(PartyMember, character_index) -
                                                                DECOMP_OFFSETOF(PartyMember, chr.name))];
                cell                                       = (u8*)&g_SaveData.characters[character_index];
                ((Character*)record)->equip.weapon         = ((Character*)cell)->equip.weapon;
                ((Character*)record)->equip.shield         = ((Character*)cell)->equip.shield;
                ((Character*)record)->equip.helmet         = ((Character*)cell)->equip.helmet;
                ((Character*)record)->equip.armor          = ((Character*)cell)->equip.armor;
                ((Character*)record)->equip.accessories[0] = ((Character*)cell)->equip.accessories[0];
                ((Character*)record)->equip.accessories[1] = ((Character*)cell)->equip.accessories[1];
                memcpy(record + 0x3C, cell + 0x1C, 0x20);
                i++;
            } while ((u8)i < *count);
        }
    }
    Battle_ApplyFormationStats();
    {
        u8* dest_base = (u8*)&g_Game.members[0].chr.stats;
        u8* src_base  = dest_base + 0x20;

        i = 0;
        do {
            member_offset = (u8)i * sizeof(PartyMember);
            if (ACTOR_IN_USE(g_Game.members[(u8)i])) {
                memcpy((u8*)(member_offset + (uptr)dest_base), (u8*)(member_offset + (uptr)src_base), 0x20);
            }
            i++;
        } while ((u8)i < PARTY_SLOT_COUNT);
    }
    i = 0;
    Battle_ResetPartyStats();
    if (g_BattlePartyCount != 0) {
        do {
            Battle_RescaleStats((u8)i);
            i++;
        } while ((u8)i < g_BattlePartyCount);
    }
    return 1;
}

/* func_8009AF7C */
MATCH u8 Battle_ReturnTrue(void) {
    return true;
}

/* func_8009AF84 */
MATCH void Battle_InitItemPanel(void) {
    MenuChoicePanel* panel;

    panel               = &g_BattleChoicePanel.items;
    panel->active       = 1;
    panel->panel        = 8;
    panel->state        = 2;
    panel->mode         = 1;
    panel->flags        = 0;
    panel->drawn_cursor = GAME_NONE;
    panel->type         = 2;
    panel->pos.vx       = -0xAA;
    panel->group        = D_801454FD;
    panel->message_id   = 0;
    panel->pos.vy       = 0x3F;
    panel->group_first  = D_801454FE;
    panel->group_cursor = D_801454FF;
    panel += 3;
    panel->active = 0;
    panel->panel  = 8;
    panel->mode   = 0;
}

/* Opens the equipment panel (panel task 18) and its list panel (panel task 17), keeping the choice panel's position. */
/* func_8009B03C */
MATCH static void Battle_InitEquipChangePanel(void) {
    MenuPanelTask* panel;
    PartyMember*   member;
    u16            saved_x;
    u16            saved_y;

    panel                       = &g_UIPanelTasks[18];
    panel->active               = 1;
    member                      = g_BattleMessageSlot;
    panel->panel                = 8;
    panel->mode                 = 3;
    panel->state                = 2;
    panel->v.selection.cursor   = 0;
    panel->v.selection.selected = GAME_NONE;
    panel->v.selection.member   = member->slot;
    D_801485D8                  = &s_BattleEquipment[0];
    panel->pos.vx               = -0xAA;
    panel->flags                = 1;
    panel->pos.vy               = 0x3F;
    panel--;
    panel->active                    = 1;
    saved_x                          = g_UIPanelTasks[16].pos.vx;
    panel->state                     = 1;
    saved_y                          = g_UIPanelTasks[16].pos.vy;
    panel->mode                      = 4;
    panel->panel                     = 8;
    panel->v.selection.member        = 0;
    panel->v.selection.cursor        = 0;
    panel->v.selection.selected      = 0;
    panel->v.vars[0]                 = 0;
    panel->flags                     = 0;
    panel->v.vars[1]                 = 0;
    g_BattleChoicePanel.items.active = 0;
    g_BattleChoicePanel.items.pos.vx = SCREEN_WIDTH;
    panel->pos.vx                    = saved_x;
    panel->pos.vy                    = saved_y;
    D_80148656                       = member->slot;
}

/* func_8009B160 */
MATCH static void Battle_InitEquipUsePanel(void) {
    u8           one;
    u8           eight;
    PartyMember* member;
    u8           three;
    u8           entry_index;
    u8           tail_index;

    /* FAKE: without this block, li v0,8 replaces li a0,1 at +0x00. */
    do {
        one    = 1;
        eight  = 8;
        member = g_BattleMessageSlot;
        three  = 3;
    } while (0);

    g_UIPanelTasks[18].panel                = eight;
    g_UIPanelTasks[18].active               = one;
    g_UIPanelTasks[18].mode                 = three;
    g_BattlePanelMode                       = three;
    g_BattleEquipSlot                       = 0;
    g_UIPanelTasks[18].v.selection.selected = GAME_NONE;
    entry_index                             = member->slot;
    D_801485D8                              = &s_BattleEquipment[0];
    g_UIPanelTasks[18].pos.vx               = -0xAA;
    g_UIPanelTasks[18].pos.vy               = 0x3F;
    g_UIPanelTasks[18].flags                = one;
    g_BattleChoicePhase                     = 4;
    g_UIPanelTasks[18].v.selection.member   = entry_index;
    tail_index                              = member->slot;
    g_UIPanelTasks[18].flags                = three;
    D_80148656                              = tail_index;
}

/* func_8009B20C */
MATCH void Battle_ClearMenuPanels(void) {
    u8  i;
    u8* base;
    u8* panel;

    i    = 0x10;
    base = (u8*)g_UIPanelTasks;
    do {
        panel            = (u8*)(i * sizeof(MenuPanelTask) + (uptr)base);
        g_UIPanelCurrent = (MenuPanelTask*)panel;
        i += 1;
        UI_PanelClear();
    } while (i < 20);
}

/* D_800B448C */
Callback g_BattleEquipItemModeHandlers[5]    = {Battle_SetEquipTarget, func_8009A0A4, func_8009A254,
                                                Battle_ConfirmEquipItem, Battle_CancelEquipItem};
/* D_800B44A0 */
Callback g_BattleEquipCommandModeHandlers[4] = {Battle_SetItemCommandTarget, func_8009A664, Battle_ConfirmEquipItem,
                                                Battle_CancelEquipItem};
u8       D_800B44B0[16]                      = {
    0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x00, 0x00, 0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x00, 0x00,
};
