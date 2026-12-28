/* The battle loop: the mode and step dispatch, the reset, the opening panels and the intro. */
#include "battle_03.h"
#include "hooks/online.h"

static void Battle_DispatchMode(void);

static void Battle_DispatchEntrance(void);

static void Battle_DispatchMode(void);
static void Battle_DispatchEntrance(void);
static void Battle_Reset(void);

/* func_801D1014 */
MATCH void Battle_Update(void) {
    s32 status = g_Battle.flags;

    PORT(if (!HOOK_ONLINE_BATTLE_PAD_BEGIN(g_BattleEffects)) return;)
    if (HOOK_ONLINE_BATTLE_CAN_DISPATCH(!(status & BATTLE_STATE_WINDOW_BUSY) &&
        ((g_UIPanelTasks[0].active == 0) || (g_Battle.phase.mode == BATTLE_MODE_RESULT)) &&
        ((g_Battle.outcome.event_flags & 0x2) == 0 || (g_Battle.phase.mode == BATTLE_MODE_RESULT)))) {
        if (HOOK_ONLINE_BATTLE_DISPATCH(g_BattleEffects)) Battle_DispatchMode();
    }
    Battle_UpdateParty();
    Battle_UpdateEnemies();
    Battle_UpdateEvents();
    Camera_Update();
    Battle_UpdateEffects();
    Battle_UpdatePartyActors();
    Battle_UpdateEnemyActors();
    if (BATTLE_IS_SCRIPTED()) {
        Area_QueueActors();
    } else {
        Area_QueueBattleActors();
    }
    Area_UpdateParty();
    Actor_DispatchAll();
    GFX_PaletteUpdateAnimations();
    Actor_PaletteFadesApply();
    UI_PanelUpdateTasks();
    PORT(HOOK_ONLINE_RT_DRAW_HUD();)
    Area_SceneDraw();
    HOOK_ONLINE_BATTLE_PAD_END();
}

/* func_801D112C */
MATCH static void Battle_DispatchMode(void) {
    ModeHandlers6 handlers;

    handlers = g_BattleModeHandlers;
    if (BATTLE_IS_SCRIPTED()) {
        if (g_Battle.phase.mode != BATTLE_MODE_ENTRANCE) {
            g_Battle.boss_event_hook(BOSS_EVENT_TICK);
        }
    }
    handlers.modes[g_Battle.phase.mode]();
}

#define BATTLE_ENTRANCE_PHASE_COUNT 2

/* func_801D11D8 */
MATCH void Battle_DispatchStep(void) {
    Callback handlers[BATTLE_ENTRANCE_PHASE_COUNT] = {Battle_Reset, Battle_DispatchEntrance};

    handlers[g_Battle.phase.step]();
}

/* Resets the battle: clears the battle state, the living player
 * count and the per-slot rows, then hands the first live battler the work
 * pointer.
 */
/* func_801D1228 */
MATCH static void Battle_Reset(void) {
    u8*  living_count;
    u8*  count_ptr;
    u16* mirror;
    u16* stage;
    u8   slot;
    u8   index;

    Battle_ClearEventSlots();
    slot          = 0;
    living_count  = &g_Battle.living_party_count;
    *living_count = 0;
    if (g_Battle.party_count != 0) {
        count_ptr = living_count;
        do {
            if (!(Battle_SlotIsBlocked(slot & BYTE_MASK) & BYTE_MASK)) {
                *count_ptr += 1;
            }
            slot += 1;
        } while ((u32)(slot & BYTE_MASK) < (u8)g_Battle.party_count);
    }
    g_BattleMessageSlot           = g_Game.members;
    g_Battle.panel_widths[0]      = 8;
    g_Battle.selection            = 0;
    g_Battle.cursor.panel_entry   = 0;
    g_BattleGeneColumn            = 0;
    g_Battle.panel_slot           = 0;
    g_Battle.flags                = 0;
    g_Battle.outcome.result       = 0;
    g_BattleRound                 = 1;
    g_Battle.outcome.reward_zenny = 0;
    g_Battle.outcome.reward_exp   = 0;
    g_Battle.outcome.attempts     = 0;
    g_Battle.boss_flags           = 0;
    g_BattlePreemptiveTurnActive  = 0;
    g_Battle.pending_status       = 0;
    g_Battle.outcome.drop_count   = 0;
    g_BattlePendingSlotFlags      = 0;
    g_Battle.influence_target     = 0;
    g_Battle.influence_battler    = 0;
    g_Battle.action_lock          = 0;
    g_Battle.enemy_event_selector = 0;
    g_Battle.selection_latch      = 0;
    g_Battle.dragon_form          = 0;
    g_AreaCameraHeightDelta       = 0;
    Battle_InitEncounter();
    Battle_ClearEffectSlots();
    Battle_SpawnActorEffects();
    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        if (ACTOR_IN_USE(g_Game.members[slot])) {
            g_Game.members[slot].chr.base = g_Game.members[slot].chr.stats;
            if (g_Game.members[slot].chr.hp < (u32)(g_Game.members[slot].chr.stats.max_hp >> 2)) {
                g_Game.members[slot].chr.status = g_Game.members[slot].chr.status | STATUS_LOW_HP;
            } else {
                g_Game.members[slot].chr.status = g_Game.members[slot].chr.status & ~STATUS_LOW_HP;
            }
            g_Game.members[slot].u.turn.damage_flags.value          = 0;
            g_Game.members[slot].u.turn.action_flags.volatile_value = 0;
            g_Game.members[slot].u.turn.command.type                = BATTLE_COMMAND_EXAMINE;
            g_Game.members[slot].u.turn.counter                     = 0;
            g_Game.members[slot].charge_counter                     = 0;
            g_Game.members[slot].status_counter                     = 0;
            g_Game.members[slot].focus_counter                      = 0;
            g_Game.members[slot].meditation_counter                 = 0;
            for (index = 0; index < 8; index++) {
                g_Game.members[slot].status.stat_multipliers[index] = 0;
            }
        }
    }
    Battle_ApplyFormationStats();
    for (slot = 0; slot < PARTY_SLOT_COUNT; slot++) {
        if (ACTOR_IN_USE(g_Game.members[slot])) {
            g_Game.members[slot].chr.stats = g_Game.members[slot].chr.base;
        }
    }
    for (slot = 0; slot < 0x10; slot++) {
        mirror              = GAME_PALETTE_MIRROR_U16;
        stage               = (u16*)GAME_PALETTE_STAGE;
        mirror[0xF0 + slot] = stage[0xF0 + slot];
    }
    GFX_PaletteCopy(0x1A);
    GFX_PaletteCopy(0x1B);
    for (slot = 0; slot < 0xB; slot++) {
        if (slot < 3) {
            if (ACTOR_IN_USE(g_Game.members[slot])) {
                SELF_SET(&g_Game.members[slot]);
                goto found; /* joins the shared work-pointer exit */
            }
        } else if (!(Battle_SlotIsBlocked(slot) & BYTE_MASK) && (g_Battle.encounter != BATTLE_ENC_ELDER)) {
            SELF_SET(&ENEMY_COMBATANT(slot));
        found: /* the live battler's work pointer */
            GFX_PaletteUploadRows();
        }
    }
    if (BATTLE_IS_RANDOM()) {
        EMI_ArchiveLoad(g_GameArea.area_id + EMI_SLOT_ENEMY);
        slot = 0;
    }
    for (slot = 0; slot < 0x10; slot++) {
        g_Battle.unk_84[slot] = 0;
    }
    if (BATTLE_IS_SCRIPTED()) {
        g_Battle.boss_event_hook(BOSS_EVENT_BATTLE_RESET);
    }
    g_Battle.phase.step += 1;
}

/* Copies the four entrance sub-step words at 0x801D0C1C to the stack
 * and dispatches the entry the sub-step byte 0x801462E2 selects.
 */
/* func_801D17C4 */
MATCH static void Battle_DispatchEntrance(void) {
    StepHandlers4 handlers;

    handlers = g_BattleEntrances;
    handlers.steps[g_Battle.phase.sub_step]();
}

/* Reserves the battle stage's selection panel entries and fills one ring record per active battler
 * from its stage tables.
 */
/* func_801D1828 */
MATCH void Battle_OpenPanels(void) {
    u8* group;
    u8  slot;
    u8  battler;
    u8  first;
    u8* counter;
    s16 panel_x;
    s16 panel_y;

    g_BattleMessageReadIndex     = 0;
    g_BattleMessageWriteIndex    = 0;
    slot                         = UI_PanelOpenTask(0x14, 3) & BYTE_MASK;
    g_BattlePanels[slot].mode_00 = 7;
    g_BattlePanels[slot].x_02    = 0x14;
    g_BattlePanels[slot].state   = 0;
    g_BattlePanels[slot].y_04    = -0x16;
    group                        = &g_Battle.outcome.surprise;
    if (*group == 1) {
        Battle_AddMessage(2, 0x30, UI_MessageGetText(BATTLE_TEXT_INITIATIVE_PARTY));
    }
    if (*group == 2) {
        Battle_AddMessage(2, 0x30, UI_MessageGetText(BATTLE_TEXT_INITIATIVE_OPPONENT));
    }
    for (battler = 0; battler < BATTLE_PARTY_CHARACTERS_COUNT; battler++) {
        if (ACTOR_IN_USE(g_Game.members[battler])) {
            UI_PanelOpenTask((battler + MENU_PANEL_BATTLER_FIRST) & BYTE_MASK, 3);
            g_BattlePanels[MENU_PANEL_BATTLER_FIRST + battler].mode_00 = 5;
            g_BattlePanels[MENU_PANEL_BATTLER_FIRST + battler].state   = 0;
            first                                                      = g_Game.members[battler].facing;
            panel_x = g_Game.members[battler].screen_x.value +
                      g_BattlePanelOffsets[g_Game.members[battler].chr.character_id][first].x;
            panel_x = g_BattlePanelScrollOffsetsX[(g_Battle.scroll_dir & 0xFE) ^ 0x2] + panel_x;
            g_BattlePanels[MENU_PANEL_BATTLER_FIRST + battler].x_02 = panel_x;
            /* The y lookup reloads the row bytes; the x store may have changed them. */
            panel_y = g_Game.members[battler].screen_y.value +
                      g_BattlePanelOffsets[g_Game.members[battler].chr.character_id][g_Game.members[battler].facing].y +
                      0xC;
            g_BattlePanels[MENU_PANEL_BATTLER_FIRST + battler].battler = battler;
            g_BattlePanels[MENU_PANEL_BATTLER_FIRST + battler].w       = 0;
            g_BattlePanels[MENU_PANEL_BATTLER_FIRST + battler].h       = 0;
            g_BattlePanels[MENU_PANEL_BATTLER_FIRST + battler].y_04    = panel_y;
        }
    }
    Battle_OpenPartyPanel(0);
    Battle_PlaceEnemyPanels();
    counter = &g_Battle.phase.sub_step;
    *counter += 1;
}

/* func_801D1AB4 */
MATCH void Battle_WaitForUI(void) {
    u8* counter;

    if (g_UIPanelTasks[1].state == 1) {
        /* Retail materialises &g_Battle.phase.sub_step once and reads and writes the
         * sub-step byte through it; a direct `+= 1` repeats lui. */
        counter = &g_Battle.phase.sub_step;
        *counter += 1;
    }
}

/* func_801D1AE8 */
MATCH void Battle_InitPanels(void) {
    s32 i;
    s32 index;
    u8* counter;

    Battle_OpenMenuPanel(0);
    i = 0;
    if (g_Battle.outcome.surprise >= 2u) {
        g_UIPanelTasks[2].state = 2u;
        do {
            index                        = i & BYTE_MASK;
            g_Battle.panel_widths[index] = 0;
            i += 1;
        } while ((i & BYTE_MASK) < 7u);
    } else {
        do {
            index                        = i & BYTE_MASK;
            g_Battle.panel_widths[index] = 0x10;
            i += 1;
        } while ((i & BYTE_MASK) < 7u);
    }
    /* Retail keeps the sub-step byte's address in a register for the increment;
     * a direct `+= 1` repeats lui. */
    counter = &g_Battle.phase.sub_step;
    *counter += 1;
}

/* func_801D1B94 */
MATCH void Battle_EnterIntro(void) {
    u8* value;
    u8  mode;
    u8* counter;

    /* Retail materialises &g_Battle.outcome.surprise once and reloads the group byte where the
     * source reads it twice; a scalar read repeats lui. */
    value = &g_BattleOutcome.surprise;
    if (((*value >= 2) || (g_UIPanelTasks[2].state == 1)) && ((Battle_HasPendingMessages() & BYTE_MASK) == 0) &&
        (EMI_IsReady() != 0)) {
        mode = 2;
        if (*value < 2) {
            mode = 1;
        }
        Battle_OpenCommandLabelPanel(mode);
        Battle_OpenEventMessagePanel(2);
        /* Retail keeps the mode byte's address in a register for the increment;
         * a direct `+= 1` repeats lui. */
        counter                 = &g_Battle.phase.mode;
        g_Battle.phase.step     = 0;
        g_Battle.phase.sub_step = 0;
        *counter += 1;
    }
}

/* Overlay head .data, 0x801D0F20..0x801D1014: the panel, preview and
 * result handler tables the overlay dispatches through. */

/* 0x801D0F20 */
/* D_801D0F20 */
StepHandlers3 g_BattleScreenFlashStepHandlers = {
    Battle_StartScreenFlash,
    Battle_RaiseScreenFlash,
    Battle_LowerScreenFlash,
};

/* 0x801D0F2C */
/* D_801D0F2C */
StepHandlers3 g_BattleScreenFadeStepHandlers = {
    Battle_StartScreenFade,
    Battle_RaiseScreenFade,
    Battle_HoldScreenFade,
};

/* 0x801D0F38 */
/* D_801D0F38 */
StepHandlers3 g_BattleScreenEffectModeStepHandlers = {
    Battle_StartScreenEffect,
    Battle_ScreenFlashWaitAnim,
    Battle_ScreenFlashCountdown,
};

/* 0x801D0F44 */
/* D_801D0F44 */
StepHandlers5 g_BattleAilmentActorStepHandlers = {
    Battle_WaitAilment,     Battle_StartAilmentActor, Battle_RestartAilmentActor,
    Battle_RunAilmentActor, Battle_WaitAilmentEffect,
};

/* 0x801D0F58 */
/* D_801D0F58 */
StepHandlers5 g_BattleAilmentModeStepHandlers = {
    Battle_GhostStart, Battle_GhostWait, Battle_GhostLoad, Battle_GhostApply, Battle_GhostGrow,
};

/* 0x801D0F6C */
/* D_801D0F6C */
StepHandlers5 g_BattleFormChangeStepHandlers = {
    Battle_StartFormChange,    Battle_WaitFormChange, Battle_StartCharacterLoad,
    Battle_RebuildFormBattler, Battle_EndFormChange,
};

/* 0x801D0F80 */
/* D_801D0F80 */
ModeHandlers8 g_BattlePanelModeHandlers = {
    Battle_UpdatePartyPanel, Battle_UpdateMenuRowsPanel, Battle_UpdateCommandLabelPanel, Battle_UpdateEventMessagePanel,
    Battle_UpdateEnemyPanel, Battle_UpdateMemberPanel,   Battle_UpdateEventPanel,        Battle_UpdateMessagePanel,
};

/* 0x801D0FA0 */
/* D_801D0FA0 */
StepHandlers3 g_BattlePartyPanelStepHandlers = {
    Battle_SlideInPartyPanel,
    Battle_HoldPartyPanel,
    Battle_DoNothing,
};

/* 0x801D0FAC */
/* D_801D0FAC */
StepHandlers3 g_BattleMenuRowsPanelStepHandlers = {
    Battle_DrawMenuPanels,
    Battle_AnimatePanels,
    Battle_DoNothing,
};

/* 0x801D0FB8 */
/* D_801D0FB8 */
StepHandlers3 g_BattleCommandLabelStepHandlers = {
    Battle_DoNothing,
    Battle_DrawCommandLabelPanel,
    Battle_DoNothing,
};

/* 0x801D0FC4 */
/* D_801D0FC4 */
StepHandlers3 g_BattleEventMessageStepHandlers = {
    Battle_EventMessageIdle,
    Battle_DrawEventPanelMessage,
    Battle_DoNothing,
};

/* 0x801D0FD0 */
/* D_801D0FD0 */
PORT(const)
Callback g_BattleEnemyPanelStepHandlers[BATTLE_ENEMY_PANEL_STEP_COUNT] = {
    Battle_StartEnemyPanel,
    Battle_ShowEnemyPanel,
    Battle_PlaceEnemyPanel,
    Battle_DoNothing,
};

/* 0x801D0FE0 */
/* D_801D0FE0 */
StepHandlers3 g_BattleMemberPanelStepHandlers = {
    Battle_SetPanelGauges,
    Battle_ShowMemberPanel,
    Battle_MovePanel,
};

/* 0x801D0FEC */
/* D_801D0FEC */
BattlePanelTaskStepHandlers g_BattlePanelTaskForwarders = {
    (BattlePanelTaskCallback)Battle_StepGaugeScale,
    (BattlePanelTaskCallback)Battle_DrainGaugeBar,
    (BattlePanelTaskCallback)Battle_FillGaugeBar,
};

/* 0x801D0FF8 */
/* D_801D0FF8 */
StepHandlers3 g_BattleEventPanelStepHandlers = {
    Battle_SlideInEventPanel,
    Battle_EventPanelHold,
    Battle_SlideOutEventPanel,
};

/* 0x801D1004 */
/* D_801D1004 */
StepHandlers4 g_BattleMessagePanelStepHandlers = {
    Battle_WaitMessage,
    Battle_SlideInMessagePanel,
    Battle_HoldMessagePanel,
    Battle_SlideOutMessagePanel,
};
