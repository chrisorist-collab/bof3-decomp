/* The spell effects: the casts, the fixed damage and heal effects. */
#include "battle_15.h"
#include "hooks/online.h"
#include "platform/seams.h"

/* func_8009EA30 */
MATCH void Battle_CastBlind(void) {
    Battle_ApplyHalfDamageAnim(0x8);
}

/* func_8009EA8C */
MATCH void Battle_DealHalfWeaponDamage(void) {
    s16 saved_value;
    saved_value = Battle_CalcDamage(g_Battle.active_battler, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON) >> 1;
    g_Battle.target_record->hp_change = saved_value;
}

/* func_8009EACC */
MATCH void Battle_CastSnap(void) {
    volatile u16* flags;
    s16           result;
    u32           saved_value;

    flags = &g_BattleState;
    /* FAKE: the block holds these two stores in place. */
    do {
        *flags |= BATTLE_STATE_DAMAGE_APPLIED;
        saved_value = g_BattleActiveBattler;
    } while (0);
    result                            = Battle_CalcDamage(saved_value, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = (result >> 1) + 1;
}

/* func_8009EB28 */
MATCH void Battle_CastAirRaid(void) {
    volatile u16* flagp;
    volatile u8*  battlerp;
    volatile u16* scaledp;
    u16           flag;
    u32           battler;
    u16           base;
    /* FAKE: retail keeps the loaded scaled halfword in v0. */
    FAKE_REG(s32, scaled, "v0");
    /* FAKE: retail keeps the shift result in v1. */
    FAKE_REG(s32, shifted, "v1");
    u8  battler_check;
    u8  selection;
    s16 value;

    flagp   = &g_Battle.flags;
    flag    = *flagp;
    battler = g_Battle.active_battler;
    *flagp  = flag | BATTLE_STATE_DAMAGE_APPLIED;
    if (BATTLER_IS_PLAYER(battler)) {
        base                       = g_Game.members[battler].chr.stats.power;
        g_BattleCalcStats[1].power = base;
    } else {
        /* FAKE: retail computes the enemy row index in v0, the row offset in v1. */
        FAKE_REG(u32, enemy, "v0") = battler - 3;
        base                       = g_BattleEnemyBattlers[enemy].stats.power;
        g_BattleCalcStats[1].power = base;
    }
    battlerp                          = &g_Battle.active_battler;
    battler_check                     = *battlerp;
    scaledp                           = &g_BattleCalcStats[1].power;
    scaled                            = *scaledp;
    shifted                           = scaled >> 2;
    selection                         = g_Battle.target;
    *scaledp                          = scaled + shifted;
    value                             = Battle_CalcDamage(battler_check, selection, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = value;
    if (value != 0 && (Battle_PickAbility(*battlerp, g_Battle.target) & BYTE_MASK) == 0) {
        Battle_RestoreQueuedItem(g_Battle.target);
        Battle_CancelTurn(g_Battle.target);
    }
}

/* func_8009EC48 */
MATCH void Battle_CastShadowwalk(void) {
    volatile u16* p_flag;
    u16           flag;
    u16           saved;
    u32           slot;
    u8            slot_arg;
    u8            type_arg;

    slot = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(slot)) {
        saved = g_Game.members[slot].chr.status & STATUS_BLIND;
        g_Game.members[slot].chr.status &= ~STATUS_BLIND;
    } else {
        saved = ENEMY_COMBATANT(slot).status & STATUS_BLIND;
        ENEMY_COMBATANT(slot).status &= ~STATUS_BLIND;
    }
    p_flag                        = &g_BattleState;
    flag                          = *p_flag;
    g_BattleCalcStats[1].accuracy = 0x64;
    *p_flag                       = flag | BATTLE_STATE_CRITICAL;
    /* FAKE: statement boundary keeps the retail register order and schedule. */
    do {
        slot_arg = g_BattleActiveBattler;
    } while (0);
    type_arg                          = g_BattleTarget;
    g_Battle.target_record->hp_change = Battle_CalcDamage(slot_arg, type_arg, BATTLE_ELEMENT_FROM_WEAPON);
    slot                              = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(slot)) {
        g_Game.members[slot].chr.status |= saved;
        return;
    }
    ENEMY_COMBATANT(slot).status |= saved;
}

/* func_8009EDB4 */
MATCH void Battle_CastCharge(void) {
    volatile u16* flags;
    u16           flag_value;
    u32           action;
    s32           slot;
    s32           enemy_slot;
    u8            battler_index;
    u8            selection_type;
    s16           result;
    u16           raw;
    u8            level;

    flags      = &g_Battle.flags;
    flag_value = *flags;
    /* FAKE: non-volatile alias of g_Battle.active_battler; the volatile read emits an andi
     * after lbu that retail does not carry. */
    slot       = g_Battle.active_battler;
    *flags     = flag_value | BATTLE_STATE_DAMAGE_APPLIED;
    if (slot < 3u) {
        action = g_SaveData.characters[HOOK_ONLINE_RECORD_SLOT(slot, g_CharSlot[g_Game.members[slot].chr.character_id])].base.power;
    } else {
        enemy_slot = slot - 3;
        action     = g_BattleEnemyBattlers[enemy_slot].base.power;
    }
    raw = g_BattleCalcStats[1].agility;
    if (((raw >> 1) + 0x1E) >= 0x65) {
        level                         = 0x64;
        g_BattleCalcStats[1].accuracy = level;
    } else {
        level                         = ((raw >> 1) + 0x1E);
        g_BattleCalcStats[1].accuracy = level;
    }
    g_BattleCalcStats[1].power = 0;
    Char_AddStat(&g_BattleCalcStats[1].power, action + g_BattleCalcStats[1].defense);
    battler_index                     = g_Battle.active_battler;
    selection_type                    = g_Battle.target;
    result                            = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = result;
}

/* func_8009EECC */
MATCH void Battle_CastChill(void) {
    g_Battle.target_record->hp_change = Battle_RollActionDamage(g_Battle.active_battler, g_Battle.target, 0x14, 0);
}

/* @calls Battle_ApplyStatChange with argument 3
 */
/* func_8009EF08 */
MATCH void Battle_ChangeIntelligence(void) {
    Battle_ApplyStatChange(3);
}

/* on a 1-in-4 roll sets the panel event flag and kicks off the
 *           effect call for the active pair, storing the returned id;
 *           otherwise marks the panel record and runs the fallback effect
 *           path.
 * FAKE: the volatile halfword load keeps the argument load ahead of it, and the
 * plain store lets the halfword write fill the call delay slot.
 */
/* func_8009EF28 */
MATCH void Battle_CastRiskyBlow(void) {
    u16 flag_value;
    /* FAKE: pin the halfword address to v0. */
    FAKE_REG(volatile u16*, half, "v0");
    BattleTurn* record;
    u16         updated;
    u8          battler_index;
    u8          selection_type;

    if (RANDOM_MASK(0x7F) < 0x20) {
        battler_index  = g_BattleActiveBattler;
        half           = (u16*)&g_Battle.flags;
        flag_value     = *half;
        selection_type = g_Battle.target;
        updated        = flag_value | BATTLE_STATE_CRITICAL;
        *(u16*)half    = updated;
        g_Battle.target_record->hp_change =
            Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
        return;
    }
    record               = g_Battle.target_record;
    record->target_flags = 1;
    Battle_QueueAction(0, g_Battle.target);
    Battle_MarkDamageApplied();
}

/* func_8009EFB8 */
MATCH void Battle_DealActionElementDamage(void) {
    u16 index;
    u8  battler_index;
    u16 mask;
    u8  selection_type;

    index                             = g_Battle.action_id;
    battler_index                     = g_Battle.active_battler;
    mask                              = g_AbilityTraits[index].mask & ELEM_ALL;
    selection_type                    = g_Battle.target;
    g_Battle.target_record->hp_change = Battle_CalcDamage(battler_index, selection_type, mask);
}

/* Non-volatile view of the selected battler index (0x80146374): battle_15.h
 * declares it volatile, whose byte load cannot feed the index arithmetic
 * without an extra mask. */

/* FAKE: the call arguments are read into locals first and the barrier keeps the
 * 0xFFFF materialization out of the load-delay path, so it lands in the jal
 * delay slot as retail has it.
 */
/* func_8009F010 */
MATCH void Battle_CastMindSword(void) {
    /* FAKE: retail keeps the enemy row index in v0. */
    FAKE_REG(s32, enemy_index, "v0");
    u8  index;
    u16 value;
    u8  battler_index;
    u8  selection_type;
    s16 selection;

    index = LOBU(g_Battle.active_battler);
    if (index < 3) {
        value = g_Game.members[index].chr.stats.intelligence;
    } else {
        enemy_index = index - 3;
        value       = g_BattleEnemyBattlers[enemy_index].stats.intelligence;
    }
    g_BattleCalcAttackerPower = value;
    battler_index             = g_BattleActiveBattler;
    selection_type            = g_Battle.target;
    /* FAKE: keeps the 0xFFFF load in the jal delay slot. */
    FAKE_ORDER_FENCE();
    selection                         = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = selection;
}

/* func_8009F0A4 */
MATCH void Battle_CastFlyingKick(void) {
    volatile u16* flags;
    u16           flag_value;
    u32           action;
    s32           slot;
    s32           enemy_slot;
    u8            battler_index;
    u8            selection_type;
    s16           result;
    u16           raw;
    u8            level;

    flags      = &g_Battle.flags;
    flag_value = *flags;
    /* FAKE: non-volatile alias of g_Battle.active_battler; the volatile read emits an andi
     * after lbu that retail does not carry. */
    slot       = g_Battle.active_battler;
    *flags     = flag_value | BATTLE_STATE_DAMAGE_APPLIED;
    if (slot < 3u) {
        action = g_SaveData.characters[HOOK_ONLINE_RECORD_SLOT(slot, g_CharSlot[g_Game.members[slot].chr.character_id])].base.power;
    } else {
        enemy_slot = slot - 3;
        action     = g_BattleEnemyBattlers[enemy_slot].base.power;
    }
    raw = g_BattleCalcStats[1].agility;
    if (((raw >> 1) + 0x1E) >= 0x65) {
        level                         = 0x64;
        g_BattleCalcStats[1].accuracy = level;
    } else {
        level                         = ((raw >> 1) + 0x1E);
        g_BattleCalcStats[1].accuracy = level;
    }
    g_BattleCalcStats[1].power = 0;
    Char_AddStat(&g_BattleCalcStats[1].power, action + g_BattleCalcStats[1].agility);
    battler_index                     = g_Battle.active_battler;
    selection_type                    = g_Battle.target;
    result                            = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = result;
}

/* FAKE: the call arguments are read into locals first and the barrier keeps the
 * type-0x20 materialization out of the load-delay path, so it lands in the jal
 * delay slot as retail has it.
 */
/* func_8009F1BC */
MATCH void Battle_CastAura(void) {
    u8  battler;
    u16 value;
    u8  battler_index;
    u8  selection_type;
    s16 res;

    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        value = g_Game.members[battler].chr.stats.power * 2;
    } else {
        value = ENEMY_COMBATANT(battler).stats.power * 2;
    }
    g_BattleCalcAttackerPower = value;
    battler_index             = g_BattleActiveBattler;
    selection_type            = g_Battle.target;
    /* FAKE: keeps the type-0x20 materialization in the jal delay slot. */
    FAKE_ORDER_FENCE();
    res                               = Battle_CalcDamage(battler_index, selection_type, ELEM_HOLY);
    g_Battle.target_record->hp_change = res;
}

/* @calls Battle_InflictStatus with argument 0x10
 */
/* func_8009F258 */
MATCH void Battle_InflictSilence(void) {
    Battle_InflictStatus(STATUS_SILENCED);
}

/* func_8009F278 */
MATCH void Battle_CastQuake(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_QUAKE;
    Battle_ApplyAbilityDamage();
}

/* func_8009F2B0 */
MATCH void Battle_CastTyphoon(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_TYPHOON;
    Battle_ApplyAbilityDamage();
}

/* func_8009F2E8 */
MATCH void Battle_CastLightning(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_LIGHTNING;
    Battle_ApplyAbilityDamage();
}

/* runs the shared panel update and sets the 0x200 flag on the
 * selected entry's flags_04: the local battler record while the
 * local count g_Battle.active_battler is under 3, otherwise the enemy battler row.
 */
/* func_8009F320 */
MATCH void Battle_HalveDamage(void) {
    Battle_MarkDamageApplied();

    if (BATTLER_IS_PLAYER(SEAM_EXPR(g_Battle.active_battler, g_Battle.target))) {
        g_Game.members[g_Battle.target].u.turn.action_flags.value |= BATTLER_ACTION_DAMAGE_HALVED;
        return;
    }

    ENEMY_COMBATANT(g_Battle.target).turn.action_flags.value |= BATTLER_ACTION_DAMAGE_HALVED;
}

/* func_8009F3DC */
MATCH void Battle_CastMight(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_MIGHT;
    Battle_ApplyStatChange(0);
}

/* func_8009F414 */
MATCH void Battle_CastInferno(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_INFERNO;
    Battle_ApplyAbilityDamage();
}

/* func_8009F44C */
MATCH void Battle_CastBlizzard(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_BLIZZARD;
    Battle_ApplyAbilityDamage();
}

/* func_8009F484 */
MATCH void Battle_CastSirocco(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_SIROCCO;
    Battle_ApplyAbilityDamage();
}

/* func_8009F4BC */
MATCH void Battle_CastFlare(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_FLARE;
    Battle_ApplyAbilityDamage();
}

/* func_8009F4F4 */
MATCH void Battle_CastProtect(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_PROTECT;
    Battle_ApplyStatChange(1);
}

/* func_8009F52C */
MATCH void Battle_CastWeaken(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_WEAKEN;
    Battle_ApplyStatChange(1);
}

/* func_8009F564 */
MATCH void Battle_CastFireblast(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_FIREBLAST;
    Battle_ApplyAbilityDamage();
}

/* func_8009F59C */
MATCH void Battle_CastCyclone(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_CYCLONE;
    Battle_ApplyAbilityDamage();
}

/* func_8009F5D4 */
MATCH void Battle_CastSilence(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_SILENCE;
    Battle_InflictStatus(STATUS_SILENCED);
}

/* func_8009F60C */
MATCH void Battle_CastJolt(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_JOLT;
    Battle_ApplyAbilityDamage();
}

/* func_8009F644 */
MATCH void Battle_CastHeal(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_HEAL;
    Battle_ApplyHeal();
}

/* func_8009F67C */
MATCH void Battle_CastSimoon(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_SIMOON;
    Battle_ApplyAbilityDamage();
}

/* func_8009F6B4 */
MATCH void Battle_CastBarrier(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_BARRIER;
    Battle_HalveDamage();
}

/* func_8009F6EC */
MATCH void Battle_CastBonebreak(void) {
    volatile u16* flags;
    s16           result;
    u16           flag_value;
    u32           battler_index;

    flags                        = &g_BattleState;
    flag_value                   = *flags;
    g_BattleCalcStats[0].defense = 0;
    /* FAKE: the block holds these two stores in place. */
    do {
        *flags        = flag_value | BATTLE_STATE_DAMAGE_APPLIED;
        battler_index = g_BattleActiveBattler;
    } while (0);
    result                            = Battle_CalcDamage(battler_index, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = (result * 2);
    g_SaveData.bonebreak_timer.hours  = 5;
}

/* func_8009F758 */
MATCH void Battle_DealQuarterWeaponDamage(void) {
    if (g_Battle.action_type == BATTLE_ACTION_ABILITY && g_Battle.action_id == ABILITY_MIGHTY_CHOP) {
        g_Battle.flags |= BATTLE_STATE_DAMAGE_APPLIED;
    }
    LOH(g_BattleCalcStats[0].defense) = 0;
    g_Battle.target_record->hp_change =
        (Battle_CalcDamage(g_Battle.active_battler, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON) / 4);
}

/* func_8009F7EC */
MATCH void Battle_ThirdHPDamage(void) {
    g_Battle.target_record->hp_change = Battle_RollHPDamage(3);
}

/* func_8009F814 */
MATCH void Battle_FullHPDamage(void) {
    g_Battle.target_record->hp_change = Battle_RollHPDamage(1);
}

/* func_8009F83C */
MATCH void Battle_HalfHPDamage(void) {
    g_Battle.target_record->hp_change = Battle_RollHPDamage(2);
}

/* func_8009F864 */
MATCH void Battle_InflictParalysis(void) {
    Battle_InflictStatus(STATUS_PARALYZED);
}

/* func_8009F884 */
MATCH void Battle_CastFrostStrike(void) {
    u8  mode;
    u16 base;
    u16 flags;
    s16 record;
    u8  battler_index;
    u8  selection_type;

    mode = LOBU(g_Battle.target);
    if (mode < 3u) {
        base  = g_Game.members[mode].chr.hp;
        flags = g_Game.members[mode].chr.status;
    } else {
        base  = ENEMY_COMBATANT(mode).hp;
        flags = ENEMY_COMBATANT(mode).status;
    }
    battler_index                                    = g_Battle.active_battler;
    selection_type                                   = g_Battle.target;
    ((BattleTurn*)g_Battle.target_record)->hp_change = Battle_CalcDamage(battler_index, selection_type, ELEM_FROST);
    record                                           = g_Battle.target_record->hp_change;
    if (record < base && !(flags & STATUS_SLEEPING) && record != 0) {
        Battle_TryAddStatus(STATUS_SLEEPING);
    }
}

/* func_8009F978 */
MATCH void Battle_InflictBlindness(void) {
    Battle_InflictStatus(STATUS_BLIND);
}

/* @calls Battle_InflictStatus with argument 0x80
 */
/* func_8009F998 */
MATCH void Battle_InflictPoison(void) {
    Battle_InflictStatus(STATUS_POISONED);
}

/* func_8009F9B8 */
MATCH void Battle_CastHowling(void) {
    Battle_MarkDamageApplied();
    Battle_TryAddStatus(STATUS_CONFUSED);
}

/* func_8009F9E0 */
MATCH void Battle_CastRest(void) {
    BattleTurn* ptr;

    g_Battle.target_record->target_flags |= BATTLE_HIT_AP;
    g_Battle.target_record->hp_change = -5;
    ptr                               = g_Battle.target_record;
    ptr->ap_change                    = -1;
}

/* func_8009FA20 */
MATCH void Battle_DealMultiHitDamage(void) {
    u8  battler;
    u16 value;
    /* FAKE: retail keeps the enemy index in v0 and the scaled row offset in v1. */
    FAKE_REG(u32, enemy_index, "v0");
    u8  battler_index;
    u8  selection_type;
    s16 res;

    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        value                      = g_Game.members[battler].chr.stats.power;
        g_BattleCalcStats[1].power = value;
    } else {
        enemy_index                = battler - 3u;
        value                      = g_BattleEnemyBattlers[enemy_index].stats.power;
        g_BattleCalcStats[1].power = value;
    }
    g_BattleCalcStats[1].power        = g_BattleCalcStats[1].power * 80 / PERCENT_FULL;
    battler_index                     = g_Battle.active_battler;
    selection_type                    = g_Battle.target;
    res                               = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = res;
}

/* func_8009FAE4 */
MATCH void Battle_CastInfluence(void) {
    volatile u16* flags;
    u16           value;
    u8            a;
    u8            b;

    flags                      = &g_Battle.flags;
    value                      = *flags;
    a                          = g_Battle.active_battler;
    b                          = g_Battle.target_selector;
    *flags                     = value | BATTLE_STATE_INFLUENCE;
    g_Battle.influence_battler = a;
    g_Battle.influence_target  = b;
    Battle_MarkDamageApplied();
}

/* Rebuilds the target's stats, then refreshes every party member's equipment, stats and battle scaling. */
/* func_8009FB38 */
MATCH void Battle_CastWeretiger(void) {
    Character* chr;
    u8*        dest;
    u8*        count;
    u8         battler;
    u8         index;

    Battle_MarkDamageApplied();
    battler = g_Battle.target;
    if (battler < 3) {
        dest = (u8*)&g_SaveData.characters[g_Game.members[battler].character_index];
        Char_RebuildStats((Character*)dest);
        index = 0;
        if (g_Battle.party_count != 0) {
            u8* rows;

            rows = g_Game.members[0].chr.name;
            do {
                s32 offset;

                offset     = index * sizeof(PartyMember);
                chr        = &g_SaveData.characters[g_Game.members[index].character_index];
                dest       = (u8*)(offset + (uptr)rows);
                dest[0x0E] = chr->equip.weapon;
                dest[0x0F] = chr->equip.shield;
                dest[0x10] = chr->equip.helmet;
                dest[0x11] = chr->equip.armor;
                dest[0x12] = chr->equip.accessories[0];
                dest[0x13] = chr->equip.accessories[1];
                memcpy(dest + 0x3C, &chr->stats, sizeof(Stats));
                index++;
            } while (index < g_Battle.party_count);
        }
        Battle_ApplyFormationStats();
        count = &g_Battle.party_count;
        index = 0;
        if (*count != 0) {
            do {
                BATTLE_COPY_MEMBER_BASE_STATS(index);
                index++;
            } while (index < *count);
        }
        Battle_ResetPartyStats();
        index = 0;
        if (g_Battle.party_count != 0) {
            do {
                Battle_RescaleStats(index);
                index++;
            } while (index < g_Battle.party_count);
        }
    }
}

/* func_8009FE10 */
MATCH void Battle_CastSnooze(void) {
    Battle_AddStatus(g_Battle.target, STATUS_SLEEPING);
    g_Battle.target_record->target_flags |= BATTLE_HIT_AP;
    g_Battle.target_record->hp_change = -0x14;
    g_Battle.target_record->ap_change = -4;
}

/* Sets the panel task's x half to -1. */
/* func_8009FE70 */
MATCH void Battle_Heal1HP(void) {
    g_Battle.target_record->hp_change = -1;
}

/* Sets the panel task's x half to -80. */
/* func_8009FE84 */
MATCH void Battle_Heal80HP(void) {
    g_Battle.target_record->hp_change = -80;
}

/* Sets the panel task's x half to -240. */
/* func_8009FE98 */
MATCH void Battle_Heal240HP(void) {
    g_Battle.target_record->hp_change = -240;
}

/* Sets the panel task's unk_08 byte to 2 and its y half to -5. */
/* func_8009FEAC */
MATCH void Battle_Heal5AP(void) {
    g_Battle.target_record->target_flags = 2;
    g_Battle.target_record->ap_change    = -5;
}

/* Sets the panel task's unk_08 byte to 2 and its y half to -40. */
/* func_8009FED0 */
MATCH void Battle_Heal40AP(void) {
    g_Battle.target_record->target_flags = 2;
    g_Battle.target_record->ap_change    = -0x28;
}

/* func_8009FEF4 */
MATCH void Battle_UseAngler(void) {
    BattleTurn* record;
    s16         value;

    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_QUAKE;
    value                = Battle_RollActionDamage(g_Battle.active_battler, g_Battle.target, g_QuakeAbilityPower, 0);
    ((BattleTurn*)g_Battle.target_record)->hp_change = value;
    record                                           = g_Battle.target_record;
    record->hp_change                                = (s16)(u16)record->hp_change / 2;
}

/* func_8009FF7C */
MATCH void Battle_CastMyollnir(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_MYOLLNIR;
    Battle_ApplyAbilityDamage();
}

/* func_8009FFB4 */
MATCH void Battle_FullRestore(void) {
    Battle_CureStatus(g_Battle.target, STATUS_AILMENT_MASK);
    Battle_HealFullHP();
}

/* Sets the panel task's x half to -5. */
/* func_8009FFE4 */
MATCH void Battle_Heal5HP(void) {
    g_Battle.target_record->hp_change = -5;
}

/* func_8009FFF8 */
MATCH void Battle_DoNothing(void) {
}
