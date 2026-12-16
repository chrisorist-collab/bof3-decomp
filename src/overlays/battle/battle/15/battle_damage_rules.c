/* The damage rules: action damage, resistances, heals, and the status add and cure. */
#include "battle_15.h"
#include "hooks/mods.h"

static s16  Battle_GetElementDamage(u8 battler_index, u16 element_mask);
static bool Battle_LacksAccessory(s32 battler_index, s32 compare_value);
static u8   Battle_LacksHelmet(s32 battler_index, s32 compare_value);

/* scales an attack's base damage by the battle damage rate and
 * variance percents, applies the active element rule modifier, a random
 * damage roll percent, and halving/voiding status flags of the target
 * battler before returning the final s16 damage.
 */
/* func_800A2880 */
MATCH s16 Battle_RollActionDamage(u8 unused, u8 battler_index, u16 base_value, u8 element_flag) {
    u32 rate_scale;
    u32 rate_variance;
    s32 scale;
    s32 damage;
    s32 multiplier;
    s32 rule_mask;
    s16 element_mod;
    u32 roll;
    rate_scale = g_BattleCalcStats[1].intelligence;
    scale      = (rate_scale + 100) * 100;
    damage     = (base_value * scale) / 100u;

    rate_variance = g_BattleCalcStats[0].intelligence;
    multiplier    = PERCENT_FULL - (rate_variance / 5);
    if (multiplier < 50) {
        multiplier = 50;
    }
    damage    = (damage * multiplier) / 100u;
    rule_mask = g_AbilityTraits[g_Battle.action_id].mask & ELEM_ALL;
    if (rule_mask != 0) {
        if (element_flag != 0) {
            element_mod = Battle_GetElementDamage(battler_index, rule_mask);
        } else {
            element_mod = Battle_SumElementDamage(battler_index, rule_mask);
        }
        damage = (damage * element_mod) / PERCENT_FULL;
    }

    roll   = RANDOM_MASK(7);
    damage = (damage * g_BattleDamageRates[roll]) / 10000;

    if ((BATTLER_IS_PLAYER(g_Battle.target)) && (g_SaveData.party.formation == 2) && (damage > 0)) {
        damage -= damage >> 2;
    }

    if (BATTLER_IS_PLAYER(battler_index)) {
        if (g_Game.members[battler_index].u.turn.action_flags.value & BATTLER_ACTION_DAMAGE_HALVED) {
            damage /= 2;
        }
        if (g_Game.members[battler_index].u.turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            damage = 0;
        }
    } else {
        if (g_BattleEnemyBattlers[battler_index - 3u].turn.action_flags.value & BATTLER_ACTION_DAMAGE_HALVED) {
            damage /= 2;
        }
        if (g_BattleEnemyBattlers[battler_index - 3u].turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            damage = 0;
        }
    }

    return damage;
}

/* func_800A2AE0 */
MATCH s16 Battle_SumElementDamage(u8 battler_index, u16 element_mask) {
    s32 result = 0;
    u8  element_index;

    if (BATTLER_IS_PLAYER(battler_index)) {
        if (element_mask & ELEM_FIRE) {
            element_index = g_Game.members[battler_index].chr.stats.resistances[0];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_FROST) {
            element_index = g_Game.members[battler_index].chr.stats.resistances[1];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_ELECTRIC) {
            element_index = g_Game.members[battler_index].chr.stats.resistances[2];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_EARTH) {
            element_index = g_Game.members[battler_index].chr.stats.resistances[3];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_WIND) {
            element_index = g_Game.members[battler_index].chr.stats.resistances[4];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
    } else {
        if (element_mask & ELEM_FIRE) {
            element_index = ENEMY_COMBATANT(battler_index).stats.resistances[0];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_FROST) {
            element_index = ENEMY_COMBATANT(battler_index).stats.resistances[1];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_ELECTRIC) {
            element_index = ENEMY_COMBATANT(battler_index).stats.resistances[2];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_EARTH) {
            element_index = ENEMY_COMBATANT(battler_index).stats.resistances[3];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
        if (element_mask & ELEM_WIND) {
            element_index = ENEMY_COMBATANT(battler_index).stats.resistances[4];
            result += (s16)g_BattleDamageRates[8u + element_index];
        }
    }

    return result;
}

/* Battler element rows: the resistance byte at +0x00 (Battle_CalcHeal) is
 * followed by the element-slot bytes the 0x1C0 element mask selects. */

/* func_800A2D70 */
MATCH static s16 Battle_GetElementResistance(u8 battler_index, u16 element_mask) {
    s32 value = 0;

    if (BATTLER_IS_PLAYER(battler_index)) {
        if (element_mask & ELEM_PSIONIC) {
            value = g_BattleElementHitRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_PSIONIC]];
        }
        if (element_mask & ELEM_STATUS) {
            value = g_BattleElementHitRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_STATUS]];
        }
        if (element_mask & ELEM_DEATH) {
            value = g_BattleElementHitRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_DEATH]];
        }
    } else {
        if (element_mask & ELEM_PSIONIC) {
            value = g_BattleElementHitRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_PSIONIC]];
        }
        if (element_mask & ELEM_STATUS) {
            value = g_BattleElementHitRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_STATUS]];
        }
        if (element_mask & ELEM_DEATH) {
            value = g_BattleElementHitRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_DEATH]];
        }
    }

    if ((element_mask & (ELEM_PSIONIC | ELEM_STATUS | ELEM_DEATH)) == 0) {
        value = 0xFFFF; /* no element selected: -1 once truncated to s16. */
    }
    return value;
}

/* Battler element rows: the resistance byte at +0x00 (Battle_CalcHeal) is
 * followed by the element-slot bytes the 0x1C0 element mask selects. */

/* func_800A2EF0 */
MATCH static s16 Battle_GetElementDamage(u8 battler_index, u16 element_mask) {
    s32 value = 0;

    if (BATTLER_IS_PLAYER(battler_index)) {
        if (element_mask & ELEM_PSIONIC) {
            value = g_BattleElementDamageRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_PSIONIC]];
        }
        if (element_mask & ELEM_STATUS) {
            value = g_BattleElementDamageRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_STATUS]];
        }
        if (element_mask & ELEM_DEATH) {
            value = g_BattleElementDamageRates[g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_DEATH]];
        }
    } else {
        if (element_mask & ELEM_PSIONIC) {
            value = g_BattleElementDamageRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_PSIONIC]];
        }
        if (element_mask & ELEM_STATUS) {
            value = g_BattleElementDamageRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_STATUS]];
        }
        if (element_mask & ELEM_DEATH) {
            value = g_BattleElementDamageRates[ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_DEATH]];
        }
    }
    return value;
}

/* Player flag rows (stride 0x140) and enemy flag rows (stride 0x118) hold the
 * byte read here at record offset 0. */

/* func_800A3060 */
MATCH static s16 Battle_GetRuleResistance(u8 battler_index, u16 rule_mask) {
    u8  index;
    s32 value;

    value = 0;
    if (BATTLER_IS_PLAYER(battler_index)) {
        if (rule_mask & 0x20u) {
            index = g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_HOLY];
            value = g_BattleHolyHitRates[index];
        }
    } else if (rule_mask & 0x20u) {
        index = ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_HOLY];
        value = g_BattleHolyHitRates[index];
    }
    return value;
}

/* Player flag rows (stride 0x140) and enemy flag rows (stride 0x118) hold the
 * battler's heal-resistance byte at record offset 0. */

/* Selection-type flag table: the power byte at +0 of each 0x14-byte record. */

/* func_800A30E8 */
MATCH s32 Battle_CalcHeal(u8 unused, u8 battler_index) {
    u8  power;
    u8  resistance;
    u32 rate;
    s32 scale;
    s32 damage;

    rate   = g_BattleCalcStats[1].intelligence + 100;
    power  = g_Abilities[g_Battle.action_id].power;
    scale  = rate * 100;
    damage = (power * scale) / 100u;

    if (BATTLER_IS_PLAYER(battler_index)) {
        resistance = g_Game.members[battler_index].chr.stats.resistances[RES_INDEX_HOLY];
    } else {
        resistance = ENEMY_COMBATANT(battler_index).stats.resistances[RES_INDEX_HOLY];
    }

    damage = (damage * g_BattleHealRates[resistance]) / 10000;
    return (s16)-damage;
}

/* Applies the status bits named by status_mask to one battler (players below 3,
 * enemies from 3): each bit is set in g_Battle.pending_status unless the battler already has
 * it or a blocking status, then the merged word is stored back and published. */
/* func_800A31E0 */
MATCH void Battle_AddStatus(u8 battler_index, u16 status_mask) {
    u16  status;
    u8   slot;
    u32  merged;
    u16* acc;

    status_mask = HOOK_VALUE(HOOK_STATUS, status_mask, battler_index);
    if (battler_index < 3) {
        status = g_Game.members[battler_index].chr.status;
    } else {
        status = ENEMY_COMBATANT(battler_index).status;
    }
    if ((status_mask & STATUS_POISONED) && !(status & STATUS_POISONED)) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_POISONED;
    }
    if ((status_mask & STATUS_UNK_0) && !(status & STATUS_UNK_0)) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_UNK_0;
    }
    if ((status_mask & STATUS_UNK_1) && !(status & STATUS_UNK_1)) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_UNK_1;
    }
    if (status_mask & STATUS_SLEEPING) {
        if (Battle_LacksAccessory(battler_index, 6) & BYTE_MASK) {
            if (!(status & (STATUS_EGG | STATUS_SLEEPING))) {
                Battle_CureStatus(battler_index, 0x38);
                acc = &g_Battle.pending_status;
                *acc |= STATUS_SLEEPING;
                Battle_RestoreQueuedItem(battler_index);
                Battle_CancelTurn(battler_index);
            }
        }
    }
    if ((status_mask & STATUS_CONFUSED) && (Battle_LacksAccessory(battler_index, 8) & BYTE_MASK) &&
        !(status & (STATUS_EGG | STATUS_SLEEPING | STATUS_CONFUSED | STATUS_PARALYZED))) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_CONFUSED;
        Battle_RestoreQueuedItem(battler_index);
        g_BattleEffects[battler_index].arg.sway = 0;
        if (battler_index < 3) {
            g_Game.members[battler_index].u.turn.command.type = BATTLE_COMMAND_EXAMINE;
            g_Game.members[battler_index].u.turn.damage_flags.volatile_value &= ~2;
            g_Game.members[battler_index].u.turn.action_flags.volatile_value &= ~4;
        } else {
            ENEMY_COMBATANT(battler_index).turn.command.type = BATTLE_COMMAND_EXAMINE;
            ENEMY_COMBATANT(battler_index).turn.damage_flags.value &= ~2;
        }
    }
    if ((status_mask & STATUS_BLIND) && (Battle_LacksAccessory(battler_index, 9) & BYTE_MASK) &&
        (Battle_LacksHelmet(battler_index, 0x2B) & BYTE_MASK) &&
        !(status & (STATUS_EGG | STATUS_BLIND | STATUS_PARALYZED))) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_BLIND;
    }
    if ((status_mask & STATUS_SILENCED) && !(status & (STATUS_EGG | STATUS_SILENCED | STATUS_PARALYZED))) {
        acc = &g_Battle.pending_status;
        *acc |= STATUS_SILENCED;
    }
    if ((status_mask & STATUS_PARALYZED) && !(status & (STATUS_EGG | STATUS_PARALYZED))) {
        Battle_CureStatus(battler_index, 0x38);
        acc = &g_Battle.pending_status;
        *acc |= STATUS_PARALYZED;
        Battle_RestoreQueuedItem(battler_index);
        Battle_CancelTurn(battler_index);
    }
    if ((status_mask & STATUS_EGG) && !(status & STATUS_EGG)) {
        Battle_CureStatus(battler_index, 0x7E);
        acc = &g_Battle.pending_status;
        *acc |= STATUS_EGG;
        Battle_RestoreQueuedItem(battler_index);
        Battle_CancelTurn(battler_index);
    }
    slot = battler_index;
    if (BATTLER_IS_PLAYER(slot)) {
        GFX_PaletteFreeFadeTarget(&g_Game.members[slot].header.flags);
        merged                          = g_Game.members[slot].chr.status;
        merged                          = merged | g_Battle.pending_status;
        g_Game.members[slot].chr.status = merged;
    } else {
        GFX_PaletteFreeFadeTarget(&ENEMY_COMBATANT(slot).header);
        merged                       = ENEMY_COMBATANT(slot).status | g_Battle.pending_status;
        ENEMY_COMBATANT(slot).status = merged;
    }
    Battle_StartStatusFade(merged);
}

/* @returns whether the bytes at offsets 0x86/0x87 of g_Game.current select
 * compare_value (masked); only checks when (battler_index & 0xFF) < 3.
 */
/* func_800A3638 */
MATCH static bool Battle_LacksAccessory(s32 battler_index, s32 compare_value) {
    volatile u8* entry;
    s32          compare_byte;

    compare_byte = compare_value & BYTE_MASK;
    if ((battler_index & BYTE_MASK) < 3U) {
        entry = (u8*)(g_Game.current);
        if (*(entry + 0x86) == compare_byte || *(entry + 0x87) == compare_byte) {
            return false;
        }
    }
    return true;
}

/* func_800A3688 */
MATCH static s32 Battle_LacksArmor(s32 battler_index, s32 compare_value) {
    return Battle_CompareStatusByte(battler_index, compare_value, 0x85);
}

/* func_800A36BC */
MATCH static u8 Battle_LacksHelmet(s32 battler_index, s32 compare_value) {
    return Battle_CompareStatusByte(battler_index, compare_value, 0x84);
}

/* Non-volatile scratchpad work cell (0x1F800044), read/saved/restored around
 * the update exactly as the loader expects. */

/* Applies the battler's status masks, updates shared defense values when the
 * magic-defense bit changes, and restores the active work pointer. */
/* func_800A36F0 */
MATCH u16 Battle_CureStatus(u8 battler_index, u16 status_mask) {
    u16  status;
    uptr saved_work;

    if (BATTLER_IS_PLAYER(battler_index)) {
        status = g_Game.members[battler_index].chr.status;
    } else {
        status = ENEMY_COMBATANT(battler_index).status;
    }

    if (status_mask & STATUS_KO) {
        status &= ~STATUS_KO;
    }
    if (status_mask & STATUS_POISONED) {
        status &= ~STATUS_POISONED;
    }
    if (status_mask & STATUS_UNK_0) {
        status &= ~STATUS_UNK_0;
    }
    if (status_mask & STATUS_UNK_1) {
        status &= ~STATUS_UNK_1;
    }
    if (status_mask & STATUS_PARALYZED) {
        status &= ~STATUS_PARALYZED;
    }
    if (status_mask & STATUS_SLEEPING) {
        status &= ~STATUS_SLEEPING;
    }
    if (status_mask & STATUS_BLIND) {
        status &= ~STATUS_BLIND;
    }
    if (status_mask & STATUS_SILENCED) {
        status &= ~STATUS_SILENCED;
    }
    if (status_mask & STATUS_EGG) {
        status &= ~STATUS_EGG;
    }

    if ((status_mask & STATUS_CONFUSED) && (status & STATUS_CONFUSED)) {
        u32 slot;

        status &= ~STATUS_CONFUSED;
        slot = battler_index;
        if (BATTLER_IS_PLAYER(battler_index)) {
            g_Game.members[slot].pos.x.fixed = g_BattleEffects[slot].pos.x.fixed;
            g_Game.members[slot].pos.y.fixed = g_BattleEffects[slot].pos.y.fixed;
            g_Game.members[slot].pos.z.fixed = g_BattleEffects[slot].pos.z.fixed;
        } else {
            ENEMY_COMBATANT(slot).pos.x.fixed = g_BattleEffects[slot].pos.x.fixed;
            ENEMY_COMBATANT(slot).pos.y.fixed = g_BattleEffects[slot].pos.y.fixed;
            ENEMY_COMBATANT(slot).pos.z.fixed = g_BattleEffects[slot].pos.z.fixed;
        }
    }

    if (BATTLER_IS_PLAYER(battler_index)) {
        volatile u8* battler;
        battler = (u8*)(&g_Game.members[battler_index]);
        GFX_PaletteFreeFadeTarget((void*)battler);
        saved_work                               = g_BattleWorkCell;
        g_Game.members[battler_index].chr.status = status;
        g_BattleWorkCell                         = (uptr)battler;
        Battle_StartStatusFade(g_Game.members[battler_index].chr.status);
    } else {
        volatile u8* battler;
        battler = (u8*)&ENEMY_COMBATANT(battler_index);
        GFX_PaletteFreeFadeTarget((void*)battler);
        saved_work                            = g_BattleWorkCell;
        ENEMY_COMBATANT(battler_index).status = status;
        g_BattleWorkCell                      = (uptr)battler;
        Battle_StartStatusFade(ENEMY_COMBATANT(battler_index).status);
    }

    g_BattleWorkCell = saved_work;
    return status;
}

/* Local weak bindings (same mechanism as symbols.c) so the diff link step
 * resolves the semantic names; they do not affect compilation. */

/* func_800A39B4 */
MATCH void Battle_AddStatClamped(s16 delta, u8 stat_index) {
    s8* record;
    s8  stat;
    s32 total;
    s8  clamped;

    /* FAKE: volatile-drop cell read. */
    record = (s8*)g_Battle.target_record + stat_index;
    stat   = record[0x14];
    total  = stat + delta;
    if (total >= 51) {
        clamped = 0x32;
    } else if (total < -25) {
        clamped = -0x19;
    } else {
        clamped = (delta + stat);
    }
    /* FAKE: statement boundary keeps the retail register order and schedule. */
    do {
        record[0x14] = clamped;
    } while (0);
}

s16 Battle_GetElementResistance(u8 battler_index, u16 element_mask);

/* func_800A3A10 */
MATCH u8 Battle_PickAbility(u8 battler_index, u8 selection_type) {
    return Battle_RollHitForSelection(selection_type, Battle_GetElementResistance);
}

s16 Battle_GetElementResistance(u8 battler_index, u16 element_mask);

/* func_800A3B6C */
MATCH u8 Battle_RollElementHit(u8 battler_index, u8 selection_type, u16 input_mask) {
    s32 rate;
    s32 threshold;
    s32 roll_seed;
    s16 temp;
    u8  ret;

    roll_seed = LOHU(g_BattleCalcStats[1].intelligence);
    threshold = (roll_seed / 5) + BATTLE_HIT_THRESHOLD_BASE;
    if (threshold >= BATTLE_HIT_THRESHOLD_MAX + 1) {
        threshold = BATTLE_HIT_THRESHOLD_MAX;
    }
    rate = LOHU(g_BattleCalcStats[0].intelligence);
    rate = BATTLE_HIT_RATE_BASE - (rate / 5);
    CLAMP_MIN(rate, BATTLE_HIT_RATE_MIN);
    temp = Battle_GetElementResistance((selection_type & BYTE_MASK), (input_mask & ELEM_ALL));
    if (temp == -1) {
        ret = 0;
    } else {
        ret = (RANDOM_PERCENT()) >= ((threshold * rate * temp) / 10000);
    }
    return ret;
}

s16 Battle_GetRuleResistance(u8 battler_index, u16 rule_mask);

/* func_800A3C9C */
MATCH u8 Battle_RollKyrieHit(u8 battler_index, u8 selection_type) {
    return Battle_RollHitForSelection(selection_type, Battle_GetRuleResistance);
}

s16 Battle_GetElementResistance(u8 battler_index, u16 element_mask);

/* func_800A3DF8 */
MATCH u8 Battle_RollStatusHit(u8 battler_index, u8 selection_type) {
    s32 rate;
    s32 threshold;
    s32 roll_seed;
    s16 temp;
    u8  ret;

    roll_seed = LOHU(g_BattleCalcStats[1].intelligence);
    threshold = (roll_seed / 5) + BATTLE_HIT_THRESHOLD_BASE;
    if (threshold >= BATTLE_HIT_THRESHOLD_MAX + 1) {
        threshold = BATTLE_HIT_THRESHOLD_MAX;
    }
    rate = LOHU(g_BattleCalcStats[0].intelligence);
    rate = BATTLE_HIT_RATE_BASE - (rate / 5);
    CLAMP_MIN(rate, BATTLE_HIT_RATE_MIN);
    temp = Battle_GetElementResistance((selection_type & BYTE_MASK), ELEM_STATUS);
    if (temp == -1) {
        ret = 0;
    } else {
        ret = (RANDOM_PERCENT()) >= ((threshold * rate * temp) / 10000);
    }
    return ret;
}

/* FAKE: LOBU reads the volatile g_Battle.target as a plain byte; the volatile load
 * would need an extra mask for the index arithmetic. */

/* sets the battler-dirty flag, then marks the active battler's
 * damage-status row present and clears its pending-select bit: player rows
 * below index 3, enemy rows above.
 */
/* func_800A3F28 */
MATCH void Battle_MarkDamageApplied(void) {
    u32           battler_index;
    volatile u16* battle_flags;
    u16           flag;

    battle_flags  = &g_Battle.flags;
    flag          = *battle_flags;
    battler_index = LOBU(g_Battle.target);
    *battle_flags = flag | BATTLE_STATE_DAMAGE_APPLIED;
    if (BATTLER_IS_PLAYER(battler_index)) {
        g_Game.members[battler_index].u.turn.damage_flags.volatile_value |= BATTLER_DAMAGE_ROW_PRESENT;
        g_Game.members[g_Battle.target].u.turn.target_flags &= ~BATTLE_HIT_HP;
    } else {
        ENEMY_COMBATANT(battler_index).turn.damage_flags.volatile_value |= BATTLER_DAMAGE_ROW_PRESENT;
        ENEMY_COMBATANT(g_Battle.target).turn.target_flags &= ~0x1u;
    }
}

/* func_800A403C */
MATCH u8 Battle_ApplyStatChange(u8 stat_index) {
    u16 index;
    u8  saved;

    Battle_MarkDamageApplied();
    saved = stat_index;
    if (Battle_PickAbility(g_BattleActiveBattler, g_BattleTarget) != 0) {
        return 1;
    }
    index = g_BattleActionId;
    /* kept: the volatile table read changes the retail register schedule. */
    Battle_AddStatClamped((s8)((Ability*)g_Abilities)[index].power, saved);
    Battle_RescaleStats(g_Battle.target);
    return 0;
}

/* func_800A40D0 */
MATCH u8 Battle_AddAbilityStat(u8 stat_index) {
    u16 index;

    if (Battle_PickAbility(g_BattleActiveBattler, g_BattleTarget) != 0) {
        return true;
    }
    index = g_BattleActionId;
    /* kept: the volatile table read changes the retail register schedule. */
    Battle_AddStatClamped((s8)((Ability*)g_Abilities)[index].power, stat_index);
    Battle_RescaleStats(g_Battle.target);
    return false;
}

/* func_800A4160 */
MATCH static s32 Battle_AddStatDirect(s32 stat_index, s32 delta) {
    u8 type;

    type = stat_index;
    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) != 0) {
        return 1;
    }
    Battle_AddStatClamped((s8)delta, type);
    Battle_RescaleStats(g_Battle.target);
    return 0;
}

/* func_800A41D8 */
MATCH u8 Battle_InflictStatus(s32 status_mask) {
    Battle_MarkDamageApplied();
    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        Battle_AddStatus(g_Battle.target, status_mask);
        return 0;
    }
    return 1;
}

/* func_800A4238 */
MATCH u8 Battle_TryAddStatus(s32 status_mask) {
    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        Battle_AddStatus(g_Battle.target, status_mask);
        return false;
    }
    return true;
}

/* func_800A4294 */
MATCH s16 Battle_RollHPDamage(s32 divisor) {
    u32 mode;
    u16 base;
    u16 type_mask;
    s32 mod;
    u16 element_mask;
    u32 battler;

    mode = g_Battle.active_battler;
    if (mode < 3u) {
        base = g_Game.members[mode].chr.hp;
    } else {
        base = ENEMY_COMBATANT(mode).hp;
    }
    type_mask    = g_AbilityTraits[g_Battle.action_id].mask;
    mod          = 100;
    element_mask = type_mask & ELEM_ALL;
    if ((type_mask & (ELEM_FIRE | ELEM_FROST | ELEM_ELECTRIC | ELEM_EARTH | ELEM_WIND)) != 0u) {
        mod = Battle_SumElementDamage(g_Battle.target, element_mask);
    }
    mod     = (((base / divisor) * g_BattleDamageVariance[RANDOM_MASK(7)]) * mod) / 10000;
    battler = g_Battle.target;
    base    = BATTLER_IS_PLAYER(battler);
    if (base) {
        if (g_Game.members[battler].u.turn.damage_flags.volatile_value & BATTLER_DAMAGE_IMMUNE) {
            return 0;
        }
    } else {
        if (ENEMY_COMBATANT(battler).turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            return 0;
        }
    }
    return mod;
}

/* resets the stats of the first three battlers from the template at 0x801EBEF0: hit points
 * scaled down by fatigue, the other stats raised by the template, resistances copied.
 */
/* func_800A4458 */
MATCH void Battle_ResetPartyStats(void) {
    BattleStatDisplayTemplate* tpl;
    PartyMember*               work;
    u8                         slot;
    s16                        template_hp;
    s16                        max_hp;
    s16                        stat;
    u8                         res;

    slot = 0;
    tpl  = &g_BattleStatDisplayTemplate;

    do {
        if (g_Game.members[slot].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM) {
            template_hp = tpl->max_hp;
            max_hp      = template_hp - ((template_hp * g_Game.members[slot].chr.fatigue + 5) / 10);
            work        = &g_Game.members[slot];

            work->chr.base.max_hp                 = max_hp;
            stat                                  = g_Game.members[slot].chr.base.power;
            g_Game.members[slot].chr.stats.max_hp = max_hp;

            stat                                 = stat + tpl->power;
            work->chr.base.power                 = stat;
            g_Game.members[slot].chr.stats.power = stat;

            stat                                   = g_Game.members[slot].chr.base.defense + tpl->defense;
            work->chr.base.defense                 = stat;
            g_Game.members[slot].chr.stats.defense = stat;

            stat                                   = g_Game.members[slot].chr.base.agility + tpl->agility;
            work->chr.base.agility                 = stat;
            g_Game.members[slot].chr.stats.agility = stat;

            stat                        = g_Game.members[slot].chr.base.intelligence + tpl->intelligence;
            work->chr.base.intelligence = stat;
            g_Game.members[slot].chr.stats.intelligence = stat;

            res                                           = tpl->resistances[0];
            work->chr.base.resistances[0]                 = res;
            g_Game.members[slot].chr.stats.resistances[0] = res;
            res                                           = tpl->resistances[1];
            work->chr.base.resistances[1]                 = res;
            g_Game.members[slot].chr.stats.resistances[1] = res;
            res                                           = tpl->resistances[2];
            work->chr.base.resistances[2]                 = res;
            g_Game.members[slot].chr.stats.resistances[2] = res;
            res                                           = tpl->resistances[3];
            work->chr.base.resistances[3]                 = res;
            g_Game.members[slot].chr.stats.resistances[3] = res;
            res                                           = tpl->resistances[4];
            work->chr.base.resistances[4]                 = res;
            g_Game.members[slot].chr.stats.resistances[4] = res;
            res                                           = tpl->resistances[5];
            work->chr.base.resistances[5]                 = res;
            g_Game.members[slot].chr.stats.resistances[5] = res;
            res                                           = tpl->resistances[6];
            work->chr.base.resistances[6]                 = res;
            g_Game.members[slot].chr.stats.resistances[6] = res;
            res                                           = tpl->resistances[7];
            work->chr.base.resistances[7]                 = res;
            g_Game.members[slot].chr.stats.resistances[7] = res;
            res                                           = tpl->resistances[8];
            work->chr.base.resistances[8]                 = res;
            g_Game.members[slot].chr.stats.resistances[8] = res;
        }
        slot++;
    } while (BATTLER_IS_PLAYER(slot));
}

/* D_800B492C */
u16 g_BattleDamageRates[BATTLE_DAMAGE_RATE_COUNT] = {0x0055, 0x005A, 0x005F, 0x0064, 0x0069, 0x006E, 0x0073, 0x0078,
                                                     0x012C, 0x00C8, 0x0064, 0x004B, 0x0032, 0x0019, 0x0000, 0xFF9C};
/* D_800B494C */
s16 g_BattleElementHitRates[BATTLE_RESISTANCE_RATE_COUNT]    = {0xFFFF, 0x0096, 0x0064, 0x004B,
                                                                0x0032, 0x0019, 0x0000, 0x0000};
/* D_800B495C */
s16 g_BattleElementDamageRates[BATTLE_RESISTANCE_RATE_COUNT] = {0x012C, 0x00C8, 0x0064, 0x004B,
                                                                0x0032, 0x0019, 0x0000, 0xFF9C};
/* D_800B496C */
s16 g_BattleHolyHitRates[BATTLE_RESISTANCE_RATE_COUNT]       = {0xFFFF, 0x00C8, 0x0064, 0x0032,
                                                                0x0019, 0x0000, 0x0000, 0x0000};
/* D_800B497C */
s16 g_BattleHealRates[BATTLE_RESISTANCE_RATE_COUNT] = {0xFED4, 0xFF38, 0xFF9C, 0x0000, 0x0032, 0x0064, 0x00C8, 0x0190};
/* D_800B498C */
s16 g_BattleDamageVariance[BATTLE_DAMAGE_VARIANCE_COUNT] = {0x0055, 0x005A, 0x005F, 0x0064,
                                                            0x0069, 0x006E, 0x0073, 0x0078};
