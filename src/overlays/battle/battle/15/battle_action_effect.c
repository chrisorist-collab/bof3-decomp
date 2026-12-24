/* The effect steps that follow the effect dispatch. */
#include "battle_15.h"
#include "hooks/online.h"

#define BATTLE_DAMAGE_DELAY_TICKS 60

static void Battle_DamageDelayStart(void);
static void Battle_DamageDelayWait(void);

/* func_800ADE6C */
MATCH void Battle_CommandGridIconUpdate(void) {
    PartyMember* work;
    BattleSlot*  entries;
    BattleSlot*  entry;
    s32          slot;

    if ((g_UIPanelTasks[19].active & 0x1) == 0) {
        SELF(PartyMember)->header.mode = 2;
        SELF(PartyMember)->header.step = 0;
        return;
    }
    if ((s16)g_UIPanelTasks[19].u.addr.cells[7] != g_UIPanelTasks[19].u.battle.row_base) {
        SELF(PartyMember)->header.mode = 0;
        return;
    }
    work                 = SELF(PartyMember);
    work->screen_x.value = g_UIPanelTasks[19].pos.vx + (work->timer * 22 + 0x44);
    work->screen_y.value = g_UIPanelTasks[19].pos.vy + (work->arg.count * 32 + 0x22);
    entries              = g_GeneCombos;
    entry                = &entries[g_UIPanelTasks[19].u.battle.row_base + work->arg.count];
    slot                 = (&entry->slot_00)[work->timer];
    if (slot != GAME_NONE) {
        Script_Request(slot);
        /* FAKE: opaque slot so CSE cannot fold the second test. */
        FAKE_OPAQUE(slot);
    }
    if (slot != GAME_NONE) {
        Script_AnimStepLoop();
        Area_AddActor();
    }
}

/* func_800ADF9C */
MATCH void Battle_CommandGridIconEnd(void) {
    Effect_Reset();
}

/* func_800ADFBC */
MATCH void Battle_RunActionEffect(void) {
    if (g_Battle.flags & BATTLE_STATE_AP_PAID) {
#ifdef BOF3_GODOT_ONLINE
        Online_BattleTrace("effect", SELF(PartyMember)->slot, SELF(PartyMember)->header.mode, SELF(PartyMember)->header.step);
#endif
        g_BattleSelections[SELF(PartyMember)->slot].callback();
    }
}

/* func_800AE014 */
MATCH void Battle_UpdateDamageDelay(void) {
    Callback handlers[BATTLE_DAMAGE_DELAY_MODE_COUNT] = {Battle_DamageDelayStart, Battle_DamageDelayWait};

    handlers[SELF(Actor)->header.mode]();
}

/* Start the countdown on the same actor that runs Battle_DamageDelayWait. */
/* func_800AE06C */
MATCH static void Battle_DamageDelayStart(void) {
    SELF(Actor)->timer = BATTLE_DAMAGE_DELAY_TICKS;
    SELF(Actor)->header.mode++;
}

/* Main-executable battle-selection cell consumed by the countdown arm. */

/* func_800AE09C */
MATCH static void Battle_DamageDelayWait(void) {
    u8 count;

    count = SELF(Actor)->timer;
    if (count == 0) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    } else {
        SELF(Actor)->timer = count - 1;
    }
}

/* func_800AE108 */
MATCH void Battle_StartActionEffect(s32 battler_index, PartyMember* work_ptr) {
    s32           linked_slot;
    PartyMember*  work_cell;
    s32           queued_slot;
    u8            action_id;
    volatile u16* active_index;

    work_cell     = work_ptr;
    action_id     = battler_index;
    active_index  = &g_Battle.action_id;
    *active_index = action_id & BYTE_MASK;
    queued_slot =
        Battle_AllocEffect(BATTLE_EFFECT_MODE_ACTION, g_BattleActionSelection[action_id & BYTE_MASK]) & BYTE_MASK;
    g_BattleEffects[queued_slot].target.party = work_cell;
    if (g_AbilityTraits[*active_index].mask & 0x1000) {
        linked_slot                                = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 67U) & BYTE_MASK;
        g_BattleEffects[linked_slot].target.effect = &g_BattleEffects[queued_slot];
        g_BattleEffects[linked_slot].param.vars    = action_id;
    }
}

/* D_800B6510 */
u8 g_BattleActionSelection[BATTLE_ACTION_SELECTION_COUNT] = {
    0x00, 0x01, 0x2A, 0x03, 0x58, 0x62, 0x6D, 0x2A, 0x2A, 0x33, 0x09, 0x44, 0x47, 0x32, 0x37, 0x04, 0x3A, 0x2B,
    0x05, 0x06, 0x08, 0x21, 0x35, 0x09, 0x09, 0x09, 0x51, 0x19, 0x2A, 0x64, 0x1D, 0x1D, 0x2C, 0x2D, 0x20, 0x20,
    0x1B, 0x1B, 0x79, 0x4E, 0x4F, 0x50, 0x51, 0x6E, 0x60, 0x3D, 0x3E, 0x3F, 0x29, 0x63, 0x1F, 0x1F, 0x6B, 0x86,
    0x38, 0x41, 0x70, 0x54, 0x52, 0x53, 0x27, 0x2A, 0x5F, 0x8F, 0x4D, 0x46, 0x11, 0x12, 0x28, 0x4B, 0x2C, 0x2D,
    0x71, 0x2F, 0x72, 0x2E, 0x1E, 0x1E, 0x0F, 0x34, 0x1B, 0x55, 0x20, 0x5E, 0x20, 0x20, 0x1C, 0x30, 0x1D, 0x1D,
    0x1D, 0x15, 0x31, 0x67, 0x14, 0x16, 0x66, 0x13, 0x25, 0x24, 0x0D, 0x1A, 0x45, 0x39, 0x0E, 0x40, 0x68, 0x18,
    0x19, 0x0C, 0x26, 0x1B, 0x1B, 0x0A, 0x0B, 0x73, 0x3B, 0x49, 0x3C, 0x36, 0x10, 0x7A, 0x4A, 0x4C, 0x7C, 0x7D,
    0x7F, 0x7E, 0x80, 0x91, 0x8D, 0x90, 0x8B, 0x81, 0x82, 0x83, 0x84, 0x65, 0x76, 0x7B, 0x1B, 0x44, 0x2A, 0x42,
    0x43, 0x95, 0x96, 0x1B, 0x1B, 0x6A, 0x48, 0x56, 0x49, 0x6E, 0x23, 0x62, 0x5C, 0x5D, 0x59, 0x78, 0x69, 0x6F,
    0x74, 0x4E, 0x2A, 0x2A, 0x5A, 0x5B, 0x75, 0x61, 0x2A, 0x2B, 0x17, 0x22, 0x2C, 0x2D, 0x71, 0x2F, 0x72, 0x2E,
    0x1E, 0x1E, 0x0F, 0x34, 0x20, 0x5E, 0x20, 0x20, 0x1C, 0x30, 0x1D, 0x1D, 0x1D, 0x15, 0x31, 0x67, 0x14, 0x16,
    0x66, 0x13, 0x25, 0x24, 0x0D, 0x1A, 0x45, 0x39, 0x0E, 0x40, 0x68, 0x18, 0x19, 0x0C, 0x26, 0x94, 0x1B, 0x73,
    0x57, 0x6C, 0x8E, 0x8A, 0x88, 0x92, 0x85, 0x89, 0x89, 0x8C, 0x87, 0x93, 0x00, 0x00, 0x00, 0x00,
};
