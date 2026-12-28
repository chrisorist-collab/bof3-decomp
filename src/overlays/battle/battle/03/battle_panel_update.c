/* The battle panels: party, enemy, member, event and message panels. */
#include "battle_03.h"
#include "platform/seams.h"
#include "hooks/online.h"

#define BATTLE_BAR_SCALE_MAX 55

static u8   Battle_CountMessageChars(u8* message);
static void Battle_DispatchPanelTaskStep(void* panel_arg0, void* panel_arg1, void* panel_arg2, void* panel_arg3,
                                         void* panel_arg4, void* panel_arg5, void* panel_arg6, u8* selector);
static void Battle_LightPanel(void);
static void Battle_DimPanel(void);
static void Battle_DrawMessagePanel(void);
static u8   Battle_AdvanceMessage(void);

/* func_801E9074 */
MATCH void Battle_UpdatePanel(void) {
    ModeHandlers8 handlers;

    handlers = g_BattlePanelModeHandlers;
    handlers.modes[g_UIPanelCurrent->mode]();
}

/* func_801E90FC */
MATCH void Battle_UpdatePartyPanel(void) {
    StepHandlers3 handlers;

    handlers = g_BattlePartyPanelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_801E915C */
MATCH void Battle_SlideInPartyPanel(void) {
    MenuPanelTask* panel;
    s16            y;

    panel = g_UIPanelCurrent;
    y     = panel->pos.vy;
    if (y < 0xC9) {
        panel->pos.vy = 200;
        panel->state += 1;
    } else {
        panel->pos.vy = (y - 4);
    }
    Battle_DrawPartyPanel(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
}

/* func_801E91CC */
MATCH void Battle_HoldPartyPanel(void) {
    MenuPanelTask* panel = g_UIPanelCurrent;

    Battle_DrawPartyPanel(panel->pos.vx, panel->pos.vy);
}

/* func_801E91FC */
MATCH void Battle_UpdateMenuRowsPanel(void) {
    StepHandlers3 handlers;

    handlers = g_BattleMenuRowsPanelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_801E925C */
MATCH static void Battle_PanelAdvanceState(void) {
    g_UIPanelCurrent->state += 1;
}

/* Per-panel (x, y) offsets of the five panels. */

/* draws the five panels at the panel position plus the per-panel offsets, then ages the panel widths or
 * advances the panel state when the first panel width has run out.
 */
/* func_801E927C */
MATCH void Battle_DrawMenuPanels(void) {
    u8 i;
    u8 size;
    u8 xoff;
    u8 yoff;

    for (i = 0; i < 5; i++) {
        size = g_Battle.panel_widths[i];
        xoff = s_BattlePanelOffsets[i].x;
        yoff = s_BattlePanelOffsets[i].y;
#ifdef BOF3_GODOT_ONLINE
        if (!OnlineRt_HideNativeHud())
#endif
        UI_IconDrawCell(i, (u16)((size >> 1) + (g_UIPanelCurrent->pos.vx + xoff)),
                        (u16)((size >> 1) + (g_UIPanelCurrent->pos.vy + yoff)), (u8)(16 - size), (u8)(16 - size),
                        GFX_COLOR_NEUTRAL);
    }
    i = 0;
    if (g_Battle.panel_widths[0] == 0) {
        g_UIPanelCurrent->state++;
    } else {
        do {
            g_Battle.panel_widths[i]--;
            i++;
        } while (i < 7);
    }
}

/* func_801E9390 */
MATCH void Battle_AnimatePanels(void) {
    u8*            mode;
    s32            i;
    s32            index;
    u8             grow;
    u8             decay;
    MenuPanelTask* task;

    i    = 0;
    /* Retail materialises &g_Battle.panel_slot once before the loop and reloads the
     * byte on every iteration; a plain scalar read repeats lui plus the load. */
    mode = &g_Battle.panel_slot;
    do {
        index = i & BYTE_MASK;
        if (*mode == index) {
            grow = g_Battle.panel_widths[index];
            if (grow < 8u) {
                g_Battle.panel_widths[index] = grow + 2;
            }
        } else {
            decay = g_Battle.panel_widths[index];
            if (decay != 0) {
                g_Battle.panel_widths[index] = decay - 2;
            }
        }
        i += 1;
    } while ((i & BYTE_MASK) < 7u);
    task = g_UIPanelCurrent;
    Battle_DrawPanels(task->pos.vx, task->pos.vy);
}

/* func_801E943C */
MATCH void Battle_UpdateCommandLabelPanel(void) {
    StepHandlers3 handlers;

    handlers = g_BattleCommandLabelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_801E949C */
MATCH void Battle_DrawCommandLabelPanel(void) {
#ifdef BOF3_GODOT_ONLINE
    if (OnlineRt_HideNativeHud()) return;
#endif
    if (g_BattlePanelOff == 0) {
        Battle_DrawCommandLabel(g_Battle.panel_slot);
    }
}

/* func_801E94D0 */
MATCH void Battle_UpdateEventMessagePanel(void) {
    StepHandlers3 handlers;

    handlers = g_BattleEventMessageStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
}

/* func_801E9530 */
MATCH void Battle_EventMessageIdle(void) {
}

/* func_801E9538 */
MATCH void Battle_DrawEventPanelMessage(void) {
    u8 index;
    u8 count;

    index = g_UIPanelCurrent->v.gauge.slot;
    /* ONLINE actions may queue a message after the native event update.
     * The panel selector from the previous tick is then stale. Resolve the
     * live queued message, not an unrelated (possibly uninitialized) slot. */
#ifdef BOF3_GODOT_ONLINE
    if (OnlineRt_Active()) {
        unsigned i;
        if (index >= ARRAY_COUNT(g_BattleEventSlots) ||
            !g_BattleEventSlots[index].active ||
            g_BattleEventSlots[index].event_type != 1 ||
            !g_BattleEventSlots[index].payload) {
            for (i = 0; i < ARRAY_COUNT(g_BattleEventSlots); ++i) {
                if (g_BattleEventSlots[i].active &&
                    g_BattleEventSlots[i].event_type == 1 &&
                    g_BattleEventSlots[i].payload) break;
            }
            if (i == ARRAY_COUNT(g_BattleEventSlots)) return;
            index = (u8)i;
            g_UIPanelCurrent->v.gauge.slot = index;
        }
    }
#endif
    count = Battle_CountMessageChars(g_BattleEventSlots[index].payload);
    Battle_DrawEventPanelFrame(g_UIPanelCurrent->pos.vx - 0x10, g_UIPanelCurrent->pos.vy);
    index = g_UIPanelCurrent->v.gauge.slot;
    UI_TextDraw((g_UIPanelCurrent->pos.vx - count * 4 + 38), (g_UIPanelCurrent->pos.vy + 3),
                g_BattleEventSlots[index].text_style, 18u, g_BattleEventSlots[index].payload);
}

/* func_801E960C */
MATCH void Battle_UpdateEnemyPanel(void) {
    enum {
        ENEMY_HP     = DECOMP_OFFSETOF(EnemyBattler, hp) - DECOMP_OFFSETOF(EnemyBattler, name),
        ENEMY_MAX_HP = DECOMP_OFFSETOF(EnemyBattler, stats.max_hp) - DECOMP_OFFSETOF(EnemyBattler, name)
    };

    MenuPanelTask* panel;
    u32            slot;
    u8*            record;
    Callback       handlers[BATTLE_ENEMY_PANEL_STEP_COUNT];

    memcpy(handlers, g_BattleEnemyPanelStepHandlers, sizeof(handlers));

    handlers[g_UIPanelCurrent->state]();

    panel  = g_UIPanelCurrent;
    /* The enemy record starts at name. Direct hp and max_hp addresses change
     * the base adjustment at +0x8C from -724 to -840. */
    record = (u8*)&ENEMY_COMBATANT(panel->v.gauge.slot) + DECOMP_OFFSETOF(EnemyBattler, name);
    Battle_DispatchPanelTaskStep(&panel->v.gauge.hp_bar, record + ENEMY_MAX_HP, &panel->u.battle.max_hp,
                                 &panel->u.battle.hp, record + ENEMY_HP, &panel->flags, &panel->u.battle.pad_08[0],
                                 &panel->v.gauge.w);

    if (Battle_SlotIsBlocked(g_UIPanelCurrent->v.gauge.slot) != 0 && g_UIPanelCurrent->flags == 0) {
        g_UIPanelCurrent->state = 3;
    }

    slot = g_UIPanelCurrent->v.gauge.slot - BATTLE_PARTY_CHARACTERS_COUNT;
    if (g_BattleEnemyBattlers[slot].hp < (g_BattleEnemyBattlers[slot].stats.max_hp >> 2)) {
        g_BattleEnemyBattlers[slot].status |= STATUS_LOW_HP;
    } else {
        g_BattleEnemyBattlers[slot].status &= ~STATUS_LOW_HP;
    }
}

/* func_801E97A8 */
MATCH void Battle_StartEnemyPanel(void) {
    MenuPanelTask* task;

    g_UIPanelCurrent->v.gauge.hp_bar = (ENEMY_COMBATANT(g_UIPanelCurrent->v.gauge.slot).hp * BATTLE_BAR_SCALE_MAX /
                                        ENEMY_COMBATANT(g_UIPanelCurrent->v.gauge.slot).stats.max_hp);
    if (ENEMY_COMBATANT(g_UIPanelCurrent->v.gauge.slot).hp != 0 && g_UIPanelCurrent->v.gauge.hp_bar == 0) {
        g_UIPanelCurrent->v.gauge.hp_bar = 1;
    }
    task                  = g_UIPanelCurrent;
    task->u.battle.hp     = ENEMY_COMBATANT(task->v.gauge.slot).hp;
    task->u.battle.max_hp = ENEMY_COMBATANT(task->v.gauge.slot).stats.max_hp;
    task->flags           = 0;
    g_UIPanelCurrent->state += 1;
}

/* func_801E9910 */
MATCH void Battle_ShowEnemyPanel(void) {
    MenuPanelTask* panel;

    panel = g_UIPanelCurrent;
    Battle_DrawEnemyNamePanel(panel->pos.vx, panel->pos.vy, panel->v.gauge.slot);
    if (g_Battle.selection_latch != 0u) {
        if (g_BattleActorTurn->command.target == g_UIPanelCurrent->v.gauge.slot) {
            Battle_LightPanel();
        }
        if ((g_BattleActorTurn->command.target & BATTLE_TARGET_ENEMY_SIDE) != 0u) {
            Battle_LightPanel();
        }
    }
}

/* positions the panel task from the selected enemy record's base and
 * value offsets, draws it, then drops the panel when the active selection slot
 * disagrees with the panel's slot.
 */
/* func_801E99AC */
MATCH void Battle_PlaceEnemyPanel(void) {
    MenuPanelTask* panel;
    u8             enemy_slot;
    s32            base;
    u8             type;
    s32            adj;
    u16            y;
    u8             slot;

    panel         = g_UIPanelCurrent;
    enemy_slot    = panel->v.gauge.slot - BATTLE_PARTY_CHARACTERS_COUNT;
    base          = g_BattleEnemyBattlers[enemy_slot].screen_x + g_BattleEnemyBattlers[enemy_slot].panel_offset_x;
    type          = g_BattleEnemyBattlers[enemy_slot].facing;
    adj           = ((type == 0) || (type == 3)) ? g_BattlePanelScrollOffsetsX[0] : g_BattlePanelScrollOffsetsX[2];
    panel->pos.vx = base + adj;
    /* FAKE: without the barrier the first address load uses a3 instead of a2. */
    FAKE_BARRIER();
    y = g_BattleEnemyBattlers[enemy_slot].screen_y + g_BattleEnemyBattlers[enemy_slot].panel_offset_y + 0xC;
    g_UIPanelCurrent->pos.vy = y;
    Battle_DrawEnemyPanel(g_UIPanelCurrent->pos.vx, (s16)y, g_UIPanelCurrent->v.gauge.slot);
    if (g_Battle.selection_latch != 0) {
        slot = g_BattleActorTurn->command.target;
        if ((slot & BATTLE_TARGET_BOTH_SIDES) == 0) {
            if (slot == g_UIPanelCurrent->v.gauge.slot) {
                return;
            }
        } else if ((slot & BATTLE_TARGET_ENEMY_SIDE) != 0) {
            return;
        }
    }
    Battle_DimPanel();
}

/* func_801E9B18 */
MATCH void Battle_UpdateMemberPanel(void) {
    StepHandlers3 handlers;
    u32           slot;
    Character*    member;

    handlers = g_BattleMemberPanelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
    member = &g_Game.members[g_UIPanelCurrent->v.gauge.slot].chr;
    Battle_DispatchPanelTaskStep(&g_UIPanelCurrent->v.gauge.hp_bar, &member->stats.max_hp,
                                 &g_UIPanelCurrent->u.battle.max_hp, &g_UIPanelCurrent->u.battle.hp, &member->hp,
                                 &g_UIPanelCurrent->flags, &g_UIPanelCurrent->u.battle.pad_08[0],
                                 &g_UIPanelCurrent->v.gauge.w);
    member = &g_Game.members[g_UIPanelCurrent->v.gauge.slot].chr;
    Battle_DispatchPanelTaskStep(&g_UIPanelCurrent->v.gauge.ap_bar, &member->stats.max_ap,
                                 &g_UIPanelCurrent->u.battle.max_ap, &g_UIPanelCurrent->u.battle.ap, &member->ap,
                                 &g_UIPanelCurrent->ap_extra_bar, &g_UIPanelCurrent->u.battle.pad_08[1],
                                 &g_UIPanelCurrent->v.gauge.h);

    slot = g_UIPanelCurrent->v.gauge.slot;
    if (g_Game.members[slot].chr.hp < (g_Game.members[slot].chr.stats.max_hp >> 2)) {
        g_Game.members[slot].chr.status |= STATUS_LOW_HP;
    } else {
        g_Game.members[slot].chr.status &= ~STATUS_LOW_HP;
    }
}

/* loads the active menu panel's gauge fraction and caps for both
 * bars from its entry, clamping each to one, and advances the panel.
 */
/* func_801E9CA8 */
MATCH void Battle_SetPanelGauges(void) {
    MenuPanelTask* p1;
    MenuPanelTask* p2;
    MenuPanelTask* p3;
    MenuPanelTask* p4;
    u32            slot;

    p1                 = g_UIPanelCurrent;
    p1->v.gauge.hp_bar = Seam_SafeDiv(g_Game.members[p1->v.gauge.slot].chr.hp * BATTLE_BAR_SCALE_MAX,
                                      g_Game.members[p1->v.gauge.slot].chr.stats.max_hp);
    p2                 = g_UIPanelCurrent;
    slot               = p2->v.gauge.slot;
    if (g_Game.members[slot].chr.hp != 0) {
        if (p2->v.gauge.hp_bar == 0) {
            p2->v.gauge.hp_bar = 1;
            p2                 = g_UIPanelCurrent;
            slot               = p2->v.gauge.slot;
        }
    }
    p2->u.battle.hp     = g_Game.members[slot].chr.hp;
    p2->u.battle.max_hp = g_Game.members[p2->v.gauge.slot].chr.stats.max_hp;
    p2->flags           = 0;
    p3                  = g_UIPanelCurrent;
    slot                = p3->v.gauge.slot;
    if (g_Game.members[slot].chr.stats.max_ap != 0) {
        p3->v.gauge.ap_bar =
            (g_Game.members[slot].chr.ap * BATTLE_BAR_SCALE_MAX) / g_Game.members[slot].chr.stats.max_ap;
        p4   = g_UIPanelCurrent;
        slot = p4->v.gauge.slot;
        if (g_Game.members[slot].chr.ap != 0) {
            if (p4->v.gauge.ap_bar == 0) {
                p4->v.gauge.ap_bar = 1;
            }
        }
    } else {
        p3->v.gauge.ap_bar = 0;
    }
    p4                  = g_UIPanelCurrent;
    slot                = p4->v.gauge.slot;
    p4->u.battle.ap     = g_Game.members[slot].chr.ap;
    p4->u.battle.max_ap = g_Game.members[p4->v.gauge.slot].chr.stats.max_ap;
    p4->ap_extra_bar    = 0;
    g_UIPanelCurrent->state += 1;
}

/* func_801E9F18 */
MATCH void Battle_ShowMemberPanel(void) {
    if ((g_Battle.selection_latch != 0) &&
        (((Battle_SlotIsBlocked(g_UIPanelCurrent->v.gauge.slot) & BYTE_MASK) == 0) ||
         (Battle_AbilityAllowsAnyTarget() & BYTE_MASK) || (Battle_ReturnTrue() & BYTE_MASK))) {
        if (g_BattleActorTurn->command.target == g_UIPanelCurrent->v.gauge.slot) {
            Battle_LightPanel();
        }
        if ((g_BattleActorTurn->command.target & BATTLE_TARGET_PARTY_SIDE) != 0) {
            Battle_LightPanel();
        }
    }
}

/* positions the active menu panel from its entry's script offsets and
 * the cursor state, then either reports the hit to the script handler or walks
 * the panel one state down.
 */
/* func_801E9FDC */
MATCH void Battle_MovePanel(void) {
    MenuPanelTask* panel;
    u8             index;
    u8             facing;
    u8             character_id;
    u8             flags;

    panel         = g_UIPanelCurrent;
    index         = panel->v.gauge.slot;
    facing        = g_Game.members[index].facing;
    character_id  = g_Game.members[index].chr.character_id;
    panel->pos.vx = g_Game.members[index].screen_x.signed_value + g_BattlePanelOffsets[character_id][facing].x +
                    (facing == 0 || facing == 3 ? g_BattlePanelScrollOffsetsX[0] : g_BattlePanelScrollOffsetsX[2]);

    g_UIPanelCurrent->pos.vy = g_Game.members[g_UIPanelCurrent->v.gauge.slot].screen_y.value +
                               g_BattlePanelOffsets[character_id][facing].y + 12;

    if (g_Battle.selection_latch != 0) {
        flags = g_BattleActorTurn->command.target;
        if ((flags & BATTLE_TARGET_BOTH_SIDES) == 0) {
            if (flags != g_UIPanelCurrent->v.gauge.slot) {
                g_UIPanelCurrent->layer = 0;
                g_UIPanelCurrent->state -= 1;
                return;
            }
        } else if ((flags & BATTLE_TARGET_PARTY_SIDE) == 0) {
            g_UIPanelCurrent->layer = 0;
            g_UIPanelCurrent->state -= 1;
            return;
        }
    } else {
        g_UIPanelCurrent->layer = 0;
        g_UIPanelCurrent->state -= 1;
        return;
    }
    Battle_DrawMemberPanel(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy, g_UIPanelCurrent->v.gauge.slot);
}

/* func_801EA174 */
MATCH static void Battle_LightPanel(void) {
    g_UIPanelCurrent->layer = 1u;
    g_UIPanelCurrent->state = (g_UIPanelCurrent->state + 1u);
}

/* func_801EA1A4 */
MATCH static void Battle_DimPanel(void) {
    MenuPanelTask* task;
    MenuPanelTask* task2;
    u16            value_10;
    u16            value_12;

    task         = g_UIPanelCurrent;
    value_10     = task->u.addr.cells[0];
    value_12     = task->u.addr.cells[1];
    task->layer  = 0u;
    task2        = g_UIPanelCurrent;
    task->pos.vx = value_10;
    task->pos.vy = value_12;
    task2->state = (task2->state - 1u);
}

/* func_801EA1E0 */
MATCH static void Battle_DispatchPanelTaskStep(void* panel_arg0, void* panel_arg1, void* panel_arg2, void* panel_arg3,
                                               void* panel_arg4, void* panel_arg5, void* panel_arg6, u8* selector) {
    BattlePanelTaskStepHandlers local;

    local = g_BattlePanelTaskForwarders;
    local.steps[*selector](panel_arg0, panel_arg1, panel_arg2, panel_arg3, panel_arg4, panel_arg5, panel_arg6,
                           selector);
}

/* The scale byte that marks a full bar. */
#define BATTLE_BAR_SCALE_FULL 0x38
/* Each step of the bar animation covers this many scale steps. */
#define BATTLE_BAR_STEP_SHIFT 4
/* The step count is rounded up to this many scale steps. */
#define BATTLE_BAR_STEP_ROUND 0xF

/* func_801EA254 */
MATCH void Battle_StepGaugeScale(u8* scale, s16* max_value, s16* last_max, s16* value, s16* target, u8* delta,
                                 s16* steps, s8* direction) {
    if (*last_max != *max_value) {
        if (*target >= *max_value) {
            *target = *max_value;
        }
        if (*value == *target) {
            *scale = (*value * BATTLE_BAR_SCALE_MAX / *max_value);
            if (*target != 0 && *scale == 0) {
                *scale = 1;
            }
        } else {
            *scale = (*value * BATTLE_BAR_SCALE_MAX / *max_value);
            if (*scale >= BATTLE_BAR_SCALE_FULL) {
                *scale = BATTLE_BAR_SCALE_MAX;
                *value = *target;
            }
        }
        *last_max = *max_value;
    }
    if (*value > *target) {
        if (*target == 0) {
            *delta = *scale;
            *scale = 0;
        } else {
            g_ScratchPad.cells.bytes[0] = *scale;
            *scale                      = (*target * BATTLE_BAR_SCALE_MAX / *max_value);
            if (*target != 0 && *scale == 0) {
                *scale = 1;
            }
            *delta = g_ScratchPad.cells.bytes[0] - *scale;
        }
        *steps     = *delta >> BATTLE_BAR_STEP_SHIFT;
        *direction = 1;
    } else if (*value < *target) {
        s32 step;

        step = (*target * BATTLE_BAR_SCALE_MAX / *max_value) - (*value * BATTLE_BAR_SCALE_MAX / *max_value);
        if (step < 0) {
            step += BATTLE_BAR_STEP_ROUND;
        }
        *steps     = step >> BATTLE_BAR_STEP_SHIFT;
        *direction = 2;
    } else {
        return;
    }
    if (*steps == 0) {
        *steps = 1;
    }
    *value = *target;
}

/* func_801EA530 */
MATCH void Battle_DrainGaugeBar(u8* active_flag, void* unused_a, void* unused_b, void* unused_c, s16* share, u8* budget,
                                s16* counter, u8* clear_flag) {
    s16 counter_value;
    u8  budget_value;

    counter_value = *counter;
    budget_value  = *budget;
    if (counter_value < budget_value) {
        *budget = budget_value - counter_value;
    } else {
        *budget     = 0u;
        *clear_flag = 0u;
    }
    if ((*share != 0) && (*active_flag == 0u)) {
        *active_flag = 1u;
    }
}

/* func_801EA59C */
MATCH void Battle_FillGaugeBar(u8* counter, s16* budget_max, void* unused_a, void* unused_b, s16* share, u8* budget,
                               s16* step, u8* clear_flag) {
    s32 limit;
    s16 step_value;
    u8  counter_value;

    limit         = (*share * BATTLE_BAR_SCALE_MAX) / *budget_max;
    step_value    = *step;
    counter_value = *counter;
    if (counter_value < (limit - step_value)) {
        *counter = step_value + counter_value;
    } else {
        *counter    = limit;
        *clear_flag = 0u;
    }
    if ((*share != 0) && (*counter == 0u)) {
        *counter = 1u;
    }
}

/* func_801EA650 */
MATCH void Battle_UpdateEventPanel(void) {
    StepHandlers3 handlers;
    u8            index;

    handlers = g_BattleEventPanelStepHandlers;
    handlers.steps[g_UIPanelCurrent->state]();
    Battle_DrawMessagePanelFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
    index = g_UIPanelCurrent->v.gauge.slot;
    UI_TextDraw((g_UIPanelCurrent->pos.vx + 4), (g_UIPanelCurrent->pos.vy + 3), g_BattleEventSlots[index].text_style,
                TEXT_LENGTH_MAX, g_BattleEventSlots[index].payload);
}

/* func_801EA728 */
MATCH void Battle_SlideInEventPanel(void) {
    MenuPanelTask* panel = g_UIPanelCurrent;
    s16            state = panel->pos.vy;

    if (state == 0x12) {
        panel->state++;
    } else {
        panel->pos.vy = state + 8;
    }
}

/* func_801EA76C */
MATCH void Battle_EventPanelHold(void) {
}

/* func_801EA774 */
MATCH void Battle_SlideOutEventPanel(void) {
    MenuPanelTask* panel = g_UIPanelCurrent;
    s16            state = panel->pos.vy;

    if (state == -0x16) {
        u8* gate = &g_Battle.outcome.event_flags;

        *gate &= ~g_BattleCurrentEvent->event_type;
        UI_PanelClear();
    } else {
        panel->pos.vy = state - 8;
    }
}

/* func_801EA7DC */
MATCH void Battle_UpdateMessagePanel(void) {
    StepHandlers4 table = g_BattleMessagePanelStepHandlers;

    table.steps[g_UIPanelCurrent->state]();
}

/* func_801EA848 */
MATCH void Battle_WaitMessage(void) {
    if (g_BattleMessageWriteIndex != g_BattleMessageReadIndex) {
        g_UIPanelCurrent->state++;
        g_BattleMessageActive = 1;
    }
}

/* func_801EA894 */
MATCH void Battle_SlideInMessagePanel(void) {
    MenuPanelTask* panel;
    s16            state;

    panel                 = g_UIPanelCurrent;
    g_BattleMessageActive = 1u;
    state                 = panel->pos.vy;
    if (state == 0x12) {
        panel->state++;
    } else {
        panel->pos.vy = state + 8;
    }
    Battle_DrawMessagePanel();
}

/* func_801EA8F4 */
MATCH void Battle_HoldMessagePanel(void) {
    s32 slot;
    u8  value;
    s8  next;

    Battle_DrawMessagePanel();
    if (((g_BattleMessages[g_BattleMessageReadIndex].flags & 0x1) != 0) && (g_PadStates[0].pressed != 0) &&
        ((Battle_AdvanceMessage() & BYTE_MASK) != 0)) {
        g_UIPanelCurrent->state = 3;
    }
    slot = g_BattleMessageReadIndex;
    if ((g_BattleMessages[slot].flags & 0x2) != 0) {
        value = g_BattleMessages[slot].record_type;
        if ((value & BYTE_MASK) != GAME_NONE) {
            next                               = value - 1;
            g_BattleMessages[slot].record_type = next;
            if (((next & BYTE_MASK) == 0) && ((Battle_AdvanceMessage() & BYTE_MASK) != 0)) {
                g_UIPanelCurrent->state = 3;
            }
        }
    }
}

/* func_801EA9FC */
MATCH void Battle_SlideOutMessagePanel(void) {
    s16 y;

    y = g_UIPanelCurrent->pos.vy;
    if (y == -22) {
        g_BattleMessageActive   = 0;
        g_UIPanelCurrent->state = 0;
    } else {
        g_UIPanelCurrent->pos.vy = y - 8;
    }
    Battle_DrawMessagePanelFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
    UI_TextDraw((g_UIPanelCurrent->pos.vx + 4), (g_UIPanelCurrent->pos.vy + 3), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                g_BattleMessages[((g_BattleMessageReadIndex - 1) & 0xF)].text);
}

/* func_801EAAB8 */
MATCH static void Battle_DrawMessagePanel(void) {
    Battle_DrawMessagePanelFrame(g_UIPanelCurrent->pos.vx, g_UIPanelCurrent->pos.vy);
    UI_TextDraw((g_UIPanelCurrent->pos.vx + 4u), (g_UIPanelCurrent->pos.vy + 3u), UI_TEXT_NORMAL, TEXT_LENGTH_MAX,
                g_BattleMessages[g_BattleMessageReadIndex].text);
}

/* func_801EAB38 */
MATCH static u8 Battle_AdvanceMessage(void) {
    BATTLE_ADVANCE_MESSAGE_BODY();
}

/* func_801EAB64 */
MATCH void Battle_DoNothing(void) {
}

/* func_801EAB6C */
MATCH static u8 Battle_CountMessageChars(u8* message) {
    u8  count;
    u32 code;

    count = 0;
    code  = *message;
    while (code != 0u) {
        if (((code - 0x12u) < 2u) || (code == 0x15u)) {
            message += 1;
        }
        message += 1;
        count += 1;
        code = *message;
    }
    return count;
}
