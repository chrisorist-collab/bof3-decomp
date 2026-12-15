/* The command phase: the command menu, its panel and the party member order. */
#include "battle_03.h"

/* func_801D1C54 */
MATCH void Battle_UpdateCommands(void) {
    g_BattleCommandStepHandlers[g_Battle.phase.step]();
}

/* func_801D1C90 */
MATCH void Battle_StartCommands(void) {
    s32 index = 0;
    Battle_ClearTurnRecords();
    Battle_BuildCommandOrder();
    g_Battle.command_count = index;
    if (g_Battle.flags & BATTLE_STATE_COMMAND_ARMED) {
        Battle_QueueAttackCommands();
        g_Battle.phase.mode = BATTLE_MODE_TURN_SETUP;
        return;
    }
    Battle_StartBattlerGhosts();
    g_Battle.phase.step++;
}

/* Starts the next queued battler: walks the live battler cursors, arms the
 * first one whose row is idle and queues its action step. */
/* func_801D1D10 */
MATCH void Battle_NextCommandMember(void) {
    /* Direct member and step stores add a second base and move the branch at +0x18. */
    enum {
        COUNT           = DECOMP_OFFSETOF(BattleState, command_count),
        SELECTION       = DECOMP_OFFSETOF(BattleState, selection),
        MEMBER_DISTANCE = COUNT - DECOMP_OFFSETOF(BattleState, member_index),
        STEP_DISTANCE   = COUNT - DECOMP_OFFSETOF(BattleState, phase.step),
        MODE_DISTANCE   = SELECTION - DECOMP_OFFSETOF(BattleState, phase.mode),
        PHASE_DISTANCE  = SELECTION - DECOMP_OFFSETOF(BattleState, phase.step)
    };

    u8* state;
    s8* cursor;
    s8* slot;
    u8  mode;
    u8  index;

    if (EMI_IsReady() != 0) {
        cursor = (s8*)&g_Battle + COUNT;
        if (*cursor == 0) {
            g_PadStates[0].held = 0;
        }
        if (*cursor < BATTLE_PARTY_CHARACTERS_COUNT) {
            slot = cursor;
            for (; *slot < BATTLE_PARTY_CHARACTERS_COUNT; (*slot)++) {
                index = g_Battle.command_order[*slot];
                if (index != GAME_NONE) {
                    slot[-MEMBER_DISTANCE] = index;
                    if (!HAS_STATUS(g_Game.members[index], STATUS_CONFUSED) &&
                        !(g_Game.members[index].u.turn.action_flags.value &
                          (BATTLER_ACTION_DRAGON_FORM_QUEUED | BATTLER_ACTION_CHARGING |
                           BATTLER_ACTION_DRAGON_FORM_BERSERK))) {
                        g_BattleMessageSlot = &g_Game.members[index];
                        g_BattleActorTurn   = &g_Game.members[index].u.turn;
                        Battle_ShowMessage(&g_Game.members[index]);
                        slot[-STEP_DISTANCE] += 1;
                        g_UIPanelTasks[4].state = 1;
                        g_UIPanelTasks[3].state = 1;
                        g_UIPanelTasks[2].state = 1;
                        return;
                    }
                }
            }
        }
        state = (u8*)&g_Battle + SELECTION;
        /* FAKE: folding this base adds two instructions and moves the branch at +0x18. */
        FAKE_OPAQUE(state);
        *state                   = 0;
        g_Battle.cursor.gene.row = 0;
        mode                     = state[-MODE_DISTANCE];
        g_Battle.step_counter    = 0xE;
        state[-PHASE_DISTANCE]   = 0;
        state[-MODE_DISTANCE]    = mode + 1;
    }
}

/* Reads the pad on the command menu: cancel steps back to the previous member's command,
 * confirm or a second press of the same entry opens it, select opens the party panels. */
/* func_801D1E8C */
MATCH void Battle_ReadCommandMenu(void) {
    PartyMember* member;
    u32          damage_flags;
    s8           count;
    s8           i;

    if (g_Battle.selection != 0) {
        g_Battle.selection--;
    }
    if ((g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) && ((s8)g_Battle.command_count != 0)) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 6));
        g_Battle.phase.step -= 1;
        count                  = g_Battle.command_count - 1;
        g_Battle.command_count = count;
        member                 = &g_Game.members[g_Battle.command_order[count]];
        g_BattleMessageSlot    = member;
        member->header.mode    = 2;
        member->u.turn.action_flags.value &= ~BATTLER_ACTION_ABILITY_ALT_POSE;
        if (g_BattleMessageSlot->u.turn.command.type == BATTLE_COMMAND_ITEM) {
            damage_flags = g_BattleMessageSlot->u.turn.damage_flags.value;
            if (!(damage_flags & BATTLER_DAMAGE_UNK_14)) {
                Battle_RestoreItem(g_BattleMessageSlot->u.turn.choice, g_BattleMessageSlot->u.turn.command.id);
            } else {
                g_BattleMessageSlot->u.turn.damage_flags.value = damage_flags & ~BATTLER_DAMAGE_UNK_14;
            }
        }
        g_BattleMessageSlot->u.turn.damage_flags.value = 0;
        g_BattleMessageSlot->u.turn.command.type       = BATTLE_COMMAND_EXAMINE;
        return;
    }
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CONFIRM]) {
        if (((u32)(g_Battle.panel_slot - 2) < 2U) &&
            (g_BattleActorTurn->action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 7));
            return;
        }
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_UIPanelTasks[3].state = 2;
        g_UIPanelTasks[2].state = 2;
        g_Battle.phase.step += 2;
        g_Battle.phase.sub_step = g_Battle.panel_slot;
        return;
    }
    if (g_PadStates[0].held & PADselect) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 4));
        g_UIPanelTasks[2].state = 2;
        g_UIPanelTasks[1].state = 2;
        g_UIPanelTasks[3].state = 2;
        Battle_DrawPanels(g_UIPanelTasks[2].pos.vx, g_UIPanelTasks[2].pos.vy);
        Battle_DrawCommandLabel((u32)g_Battle.panel_slot);
        Battle_DrawPartyPanel((s32)g_UIPanelTasks[1].pos.vx, (s32)g_UIPanelTasks[1].pos.vy);
        g_Battle.phase.step += 1;
        return;
    }
    if (g_PadStates[0].held & (INPUT_DIRECTIONAL | PADL1 | PADR1)) {
        for (i = 5; i >= 0; i--) {
            if (g_PadStates[0].held & g_BattleCommandButtons[i]) {
                if (g_PadStates[0].pressed & g_BattleCommandButtons[i]) {
                    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
                    if (g_Battle.cursor.panel_entry == i + 1) {
                        if (g_Battle.selection != 0) {
                            if ((u8)(i - 1) < 2 &&
                                (g_BattleActorTurn->action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
                                g_Battle.selection          = 0;
                                g_Battle.cursor.panel_entry = 0;
                                return;
                            }
                            g_UIPanelTasks[2].state = g_UIPanelTasks[3].state = 2;
                            g_Battle.phase.step += 2;
                            g_Battle.phase.sub_step = g_Battle.panel_slot = i + 1;
                            g_Battle.selection                            = 0;
                            g_Battle.cursor.panel_entry                   = 0;
                            return;
                        }
                    }
                    g_Battle.selection          = 8;
                    g_Battle.cursor.panel_entry = i + 1;
                }
                g_Battle.panel_slot = i + 1;
            }
        }
        return;
    }
    if (g_Battle.panel_slot != 0) {
        g_Battle.panel_slot = 0;
    }
}

/* func_801D22AC */
MATCH void Battle_UpdateCommandPanel(void) {
    g_BattleCommandPanelSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D22E8 */
MATCH void Battle_ShrinkCommandPanel(void) {
    u8 width;

    width = g_Battle.panel_widths[g_Battle.panel_slot];
    if (width != 0) {
        g_Battle.panel_widths[g_Battle.panel_slot] = width - 2;
    } else {
        g_Battle.phase.sub_step += 1;
    }
    Battle_DrawCommandLabel(g_Battle.panel_slot);
    Battle_DrawPartyPanel(g_UIPanelTasks[1].pos.vx, g_UIPanelTasks[1].pos.vy);
    Battle_DrawPanels(g_UIPanelTasks[2].pos.vx, g_UIPanelTasks[2].pos.vy);
}

/* The entrance row table. Each row holds the sprite pair's byte offsets. */

/* primes the battle entrance row state, then steps each of the seven
 * entrance rows through its handler and its entrance sprite pair.
 */
/* func_801D238C */
MATCH void Battle_DrawEntrances(void) {
    u8 panel_index;

    if ((g_PadStates[0].held & PADselect) == 0) {
        g_UIPanelTasks[2].state = 1;
        g_UIPanelTasks[1].state = 1;
        g_UIPanelTasks[3].state = 1;
        g_Battle.phase.sub_step++;
    }
    Battle_DrawPartyPanel(g_UIPanelTasks[1].pos.vx, g_UIPanelTasks[1].pos.vy);
    Battle_DrawDimOverlay();
    for (panel_index = 0; panel_index < 7; panel_index++) {
        Battle_DrawCommandLabel(panel_index);
        UI_IconDrawCell(panel_index, s_BattlePanelOffsets[panel_index][0] + 0x88,
                        s_BattlePanelOffsets[panel_index][1] + 0x58, BATTLE_PANEL_SIZE, BATTLE_PANEL_SIZE,
                        GFX_COLOR_NEUTRAL);
    }
}

/* func_801D2480 */
MATCH void Battle_GrowCommandPanel(void) {
    u8 width;

    width = g_Battle.panel_widths[g_Battle.panel_slot];
    if (width < 8u) {
        g_Battle.panel_widths[g_Battle.panel_slot] = width + 4;
    } else {
        g_Battle.phase.step     = 2;
        g_Battle.phase.sub_step = 0;
    }
}

/* func_801D24D4 */
MATCH void Battle_RunCommand(void) {
    Battle_UpdateBlink();
    g_BattleRunCommandSubStepHandlers[g_Battle.phase.sub_step]();
}

/* func_801D251C */
MATCH void Battle_StartDefend(void) {
    /* Direct increment changes lui a0 to lui v1 at +0x50. */
    u8* count = &g_Battle.command_count;

    g_BattleActorTurn->command.type   = BATTLE_COMMAND_DEFEND;
    g_BattleActorTurn->command.target = g_BattleMessageSlot->slot;
    g_BattleActorTurn->damage_flags.value |= BATTLER_DAMAGE_DEFENDING;
    g_BattleMessageSlot->header.mode = 2;
    g_Battle.phase.step              = 1;
    g_Battle.phase.sub_step          = 0;
    g_Battle.ui_step                 = 0;
    (*count)++;
}

/* counts every queued attacker's item action, marks each battler
 * the overlay still holds, gates the selection flag and starts the overlay's
 * stream slot.
 */
/* func_801D25A0 */
MATCH void Battle_ArmCommands(void) {
    s32  i;
    u8   rank;
    u16* flags;

    g_BattleMessageState = 2;
    i                    = 0;
    if ((s8)g_Battle.command_count > 0) {
        do {
            rank = g_Battle.command_order[i & BYTE_MASK];
            if ((rank != GAME_NONE) && ((Battle_SlotIsBlocked(rank) & BYTE_MASK) == 0)) {
                if (g_Game.members[rank].u.turn.command.type == BATTLE_COMMAND_ITEM) {
                    Battle_RestoreItem(g_Game.members[rank].u.turn.choice, g_Game.members[rank].u.turn.command.id);
                }
            }
            i += 1;
        } while ((i & BYTE_MASK) < (s8)g_Battle.command_count);
    }
    i = 0;
    if (g_Battle.party_count != 0) {
        do {
            if (((Battle_SlotIsBlocked(i & BYTE_MASK) & BYTE_MASK) == 0) &&
                ((g_Battle.action_lock == 0) || ((g_Game.members[i & BYTE_MASK].u.turn.action_flags.value &
                                                  BATTLER_ACTION_SUPPRESSION_EXEMPT) != 0))) {
                g_Game.members[i & BYTE_MASK].header.mode = 2;
            }
            i += 1;
        } while ((u32)(i & BYTE_MASK) < g_Battle.party_count);
    }
    BATTLE_RAISE_STATE(BATTLE_STATE_COMMAND_ARMED);
    EMI_ArchiveLoad(EMI_SLOT_BATL_SE);
    g_Battle.phase.step     = 0;
    g_Battle.phase.sub_step = 0;
}
