/* The event slots and the messages queued by scripts. */
#include "battle_03.h"
#include "hooks/online.h"

static u8 Battle_IsEventIdle(u8 event_type);

/* func_801DE43C */
MATCH void Battle_UpdateEvents(void) {
    StepHandlers5    handlers;
    u8               group;
    s8               event_slot;
    BattleEventSlot* slot;

    handlers                     = g_BattleEvents;
    g_Battle.outcome.event_flags = 0u;
    for (group = 0u; group < 2u; group++) {
        for (event_slot = 0; event_slot < (s32)ARRAY_COUNT(g_BattleEventSlots); event_slot++) {
            slot                 = &g_BattleEventSlots[event_slot];
            g_BattleCurrentEvent = slot;
            if ((slot->active != 0u) && (slot->group == group) &&
                ((slot->event_type & g_Battle.outcome.event_flags) == 0u)) {
                g_ScratchPad.cells.bytes[0] = event_slot;
                handlers.steps[slot->event_type]();
            }
        }
    }
}

/* func_801DE560 */
MATCH void Battle_QueueEvent(u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload) {
    u8 index;
    u8 active;

    index = 2u;
    while (index < ARRAY_COUNT(g_BattleEventSlots)) {
        active = g_BattleEventSlots[index].active;
        if (active == 0u) {
            g_BattleEventSlots[index].active     = active | 0x1u;
            g_BattleEventSlots[index].event_type = event_type;
            g_BattleEventSlots[index].value      = event_value;
            g_BattleEventSlots[index].group      = group;
            g_BattleEventSlots[index].timer      = timer;
            g_BattleEventSlots[index].payload    = payload;
            g_BattleEventSlots[index].text_style = 0u;
            return;
        }
        index += 1u;
    }
}

/* func_801DE60C */
MATCH void Battle_SetSlotEvent(u32 slot, u8 event_type, u8 event_value, u8 group, u8 timer, u8* payload) {
    u8 active;

    slot &= BYTE_MASK;
    active                              = g_BattleEventSlots[slot].active;
    g_BattleEventSlots[slot].event_type = event_type;
    g_BattleEventSlots[slot].value      = event_value;
    g_BattleEventSlots[slot].group      = group;
    g_BattleEventSlots[slot].text_style = 0;
    g_BattleEventSlots[slot].active     = active | 1;
    g_BattleEventSlots[slot].timer      = timer;
    g_BattleEventSlots[slot].payload    = payload;
}

/* func_801DE690 */
MATCH void Battle_EventNoOp(void) {
}

/* func_801DE698 */
MATCH void Battle_RunMessageEvent(void) {
    BattleEventSlot* work;
    u8*              mask;
    u16              count;

    work = g_BattleCurrentEvent;
    if (work->timer != GAME_NONE) {
        mask = &g_Battle.outcome.event_flags;
        *mask |= work->event_type;
        count       = work->timer - 1;
        work->timer = count;
        if (count == 0) {
            work->active = 0;
            *mask &= ~g_BattleCurrentEvent->event_type;
            if ((Battle_IsEventIdle(1) & BYTE_MASK) != 0) {
                g_BattleMessageState = 0;
            }
            return;
        }
    }
    g_UIPanelTasks[4].v.vars[2] = g_ScratchPad.cells.bytes[0];
}

/* func_801DE754 */
MATCH void Battle_RunBannerEvent(void) {
    BattleEventSlot* event;
    BattleEventSlot* current;

    event = g_BattleCurrentEvent;
    g_Battle.outcome.event_flags |= event->event_type;
    if (event->timer != GAME_NONE) {
        event->timer--;
    }
    /* Reusing event changes the timer reload base from v1 to a1 at +0x44. */
    current = g_BattleCurrentEvent;
    if (current->timer == 0u) {
        current->active = 0;
        if (Battle_IsEventIdle(4) != 0u) {
            g_UIPanelTasks[0].state = 2;
        }
    } else {
        g_UIPanelTasks[0].v.vars[2] = g_ScratchPad.cells.bytes[0];
    }
}

/* func_801DE7FC */
MATCH void Battle_EventEndNoOp(void) {
}

/* func_801DE804 */
MATCH void Battle_ClearEventSlots(void) {
    u8 index;

    for (index = 0; index < ARRAY_COUNT(g_BattleEventSlots); index++) {
        g_BattleEventSlots[index].active     = 0;
        g_BattleEventSlots[index].event_type = 0;
        g_BattleEventSlots[index].value      = 0;
    }
}

/* func_801DE858 */
MATCH static u8 Battle_IsEventIdle(u8 event_type) {
    u8 index;

    for (index = 0; index < ARRAY_COUNT(g_BattleEventSlots); index++) {
        if (g_BattleEventSlots[index].active && g_BattleEventSlots[index].event_type == event_type) {
            return false;
        }
    }
    return true;
}

/* func_801DE8C0 */
MATCH void Battle_AddMessage(u8 index, u8 record_type, u8* text) {
    u8 cursor;

    g_BattleMessages[g_BattleMessageWriteIndex].flags       = index;
    g_BattleMessages[g_BattleMessageWriteIndex].record_type = record_type;
    cursor                                                  = g_BattleMessageWriteIndex;
    g_BattleMessages[cursor].text                           = text;
    g_BattleMessageWriteIndex                               = (cursor + 1u) & (ARRAY_COUNT(g_BattleMessages) - 1);
}

/* func_801DE92C */
MATCH u8 Battle_HasPendingMessages(void) {
    BATTLE_HAS_PENDING_MESSAGES_BODY();
}

/* func_801DE94C */
MATCH void Battle_SetTextActionName(u32 action_index, s8 queue_type) {
    SYS_CopyString(g_TextVariables[15], s_BattleActionNames[action_index & BYTE_MASK], 12u);
    g_BattleEventSlots[0].value = queue_type;
}

/* func_801DE9A8 */
MATCH void Battle_SetTextPartyName(u32 party_slot) {
    SYS_CopyString(g_TextVariables[0],
                   g_SaveData.characters[HOOK_ONLINE_RECORD_SLOT(party_slot & BYTE_MASK, g_CharSlot[g_Game.members[party_slot & BYTE_MASK].chr.character_id])].name,
                   CHARACTER_NAME_LENGTH);
}

/* func_801DEA18 */
MATCH void Battle_SetTextEnemyName(u32 enemy_index) {
    SYS_CopyString(g_TextVariables[0], ENEMY_COMBATANT(enemy_index & BYTE_MASK).name, 8u);
}

/* func_801DEA64 */
MATCH void Battle_ShowMessage(PartyMember* member) {
    u8* table;

    table = g_TextVariables[15];
    SYS_CopyString(table, member->chr.name, CHARACTER_NAME_LENGTH);
    if (g_Battle.preemptive_turn_active != 0u) {
        strcat((char*)table, (char*)s_BattleActionNames[1]);
    }
    Battle_SetSlotEvent(0u, 1u, 1u, 0u, GAME_NONE, table);
}

static inline void Battle_QueueVictorySE(u8 sound) {
    Battle_SetSlotEvent(0, 2, 0, 0, GAME_NONE, UI_MessageGetText(sound));
}

#define BATTLE_VICTORY_ROUND_COUNT  3
#define BATTLE_VICTORY_CHOICE_COUNT 2

/* func_801DEAE0 */
MATCH void Battle_PlayVictorySE(void) {
    struct {
        u8 ids[BATTLE_VICTORY_CHOICE_COUNT];
    } sounds[BATTLE_VICTORY_ROUND_COUNT];

    memcpy(sounds, s_BattleSEIds, sizeof(sounds));
    switch (g_Battle.round) {
        case 1:
            Battle_QueueVictorySE(sounds[0].ids[RANDOM_MASK(1)]);
            break;
        /* Combining round zero with default changes beq to bne at +0x40. */
        case 0:
            Battle_QueueVictorySE(sounds[2].ids[RANDOM_MASK(1)]);
            break;
        case 2:
        case 3:
        case 4:
            Battle_QueueVictorySE(sounds[1].ids[RANDOM_MASK(1)]);
            break;
        default:
            Battle_QueueVictorySE(sounds[2].ids[RANDOM_MASK(1)]);
            break;
    }
}

/* func_801DEBC4 */
MATCH void Battle_QueueScriptMessage(u32 script_index, u32 event_index) {
    u16 event_id;

    event_id = g_BattleEventMessageIds[script_index & BYTE_MASK][event_index & BYTE_MASK];
    Battle_QueueEvent(2u, 0u, 0u, 45u, UI_MessageGetText(event_id));
}

/* func_801DEC28 */
MATCH static void Battle_CopyTextPadded(u8* out, u8* text, s32 width, u32 max_chars) {
    u8  used   = 0;
    u8  length = max_chars & BYTE_MASK;
    u8* start  = text;
    u8  pad;

    while (used < length && *text++) {
        used++;
    }
    pad = (((width & BYTE_MASK) - used) / 2) + (used & 1);
    while (pad) {
        *++out = 0xFF;
        pad--;
    }

    text = start;
    for (used = 0; used < (max_chars & BYTE_MASK) && *text; used++) {
        *out++ = *text++;
    }
    *out = 0;
}
