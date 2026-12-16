/* The ability effects: rewards, reprisal, always hits, damage immunity and death. */
#include "battle_15.h"
#include "hooks/mods.h"

/* func_800A0000 */
MATCH void Battle_CastCharm(void) {
    s32 index;
    u8  flags;

    Battle_MarkDamageApplied();
    index = g_Battle.target - 3;
    if (g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].rate != 0) {
        flags = g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].flags;
        if (!(flags & 0x1)) {
            g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].flags = flags | 0x1;
            g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].rate += 2;
        }
    }
    if (g_BattleEnemyBattlers[index & BYTE_MASK].drops[1].rate != 0) {
        flags = g_BattleEnemyBattlers[index & BYTE_MASK].drops[1].flags;
        if (!(flags & 0x1)) {
            g_BattleEnemyBattlers[index & BYTE_MASK].drops[0x1].flags = flags | 1;
            g_BattleEnemyBattlers[index & BYTE_MASK].drops[1].rate += 1;
        }
    }
    if (g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].rate >= 8U) {
        g_BattleEnemyBattlers[index & BYTE_MASK].drops[0].rate = 7;
    }
    if (g_BattleEnemyBattlers[index & BYTE_MASK].drops[1].rate >= 8U) {
        g_BattleEnemyBattlers[index & BYTE_MASK].drops[1].rate = 7;
    }
}

/* func_800A0188 */
MATCH void Battle_CastBackhand(void) {
    BattleTurn* record;
    u8          mode;
    u16         base;

    g_Battle.target_record->hp_change =
        Battle_CalcDamage(g_Battle.active_battler, g_Battle.target, BATTLE_ELEMENT_FROM_WEAPON);
    mode = LOBU(g_Battle.target);
    if (mode < 3u) {
        base = g_Game.members[mode].chr.hp;
    } else {
        base = ENEMY_COMBATANT(mode).hp;
    }
    record = *(BattleTurn**)&g_Battle.target_record;
    if (record->hp_change >= (s16)base) {
        record->hp_change = (base - 1);
    }
}

/* func_800A0244 */
MATCH void Battle_CastTsunami(void) {
    u8  battler;
    u16 base;

    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        battler = LOBU(g_Battle.target);
        if (BATTLER_IS_PLAYER(battler)) {
            base = g_Game.members[battler].chr.hp;
        } else {
            base = ENEMY_COMBATANT(battler).hp;
        }
        g_Battle.target_record->hp_change = (base >> 1);
    }
}

/* when the active battler has no pending action flag, clears its
 * rule counter (for the first three battlers) and refreshes the shared battle
 * display unless the input-mask query succeeds; otherwise marks the g_Battle.target_record
 * record as selected.
 */
/* func_800A02E8 */
MATCH void Battle_CastOvum(void) {
    u32 battler;

    battler = g_Battle.target;
    if ((g_Game.members[battler].u.turn.action_flags.value &
         (BATTLER_ACTION_DRAGON_FORM_QUEUED | BATTLER_ACTION_DRAGON_FORM)) == 0u) {
        if (BATTLER_IS_PLAYER(battler)) {
            g_Game.members[battler].status_counter = 0u;
        }
        if (Battle_TryAddStatus(STATUS_EGG) == 0u) {
            Battle_MarkDamageApplied();
            return;
        }
    }
    g_Battle.target_record->target_flags = 1;
}

/* func_800A0378 */
MATCH void Battle_InflictInstantDeath(void) {
    u32 mode;
    u16 base;
    u8  flag;

    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        mode = g_Battle.target;
        if (mode < 3u) {
            base = g_Game.members[mode].chr.hp;
        } else {
            base = ENEMY_COMBATANT(mode).hp;
        }
        g_Battle.target_record->hp_change = base;
    } else {
        flag                                 = 1;
        g_Battle.target_record->target_flags = flag;
    }
}

/* func_800A042C */
MATCH void Battle_CastJump(void) {
    u8  battler;
    u16 value;
    u8  battler_index;
    u8  target_selector;
    /* FAKE: the retail enemy row index is in v0 and the offset chain in v1. */
    FAKE_REG(u32, enemy_index, "v0");

    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        value = g_Game.members[battler].chr.stats.power;
    } else {
        enemy_index = battler - 3u;
        value       = g_BattleEnemyBattlers[enemy_index].stats.power;
    }
    g_BattleCalcAttackerPower = value;
    switch
        RANDOM_MASK(3) {
            case 0:
                LOHU(g_BattleCalcAttackerPower) >>= 1;
                break;
            case 1:
                LOHU(g_BattleCalcAttackerPower) = LOHU(g_BattleCalcAttackerPower);
                break;
            case 2:
                LOHU(g_BattleCalcAttackerPower) += LOHU(g_BattleCalcAttackerPower) >> 1;
                break;
            default:
                LOHU(g_BattleCalcAttackerPower) *= 2;
                break;
        }
    battler_index                     = g_Battle.active_battler;
    target_selector                   = g_Battle.target;
    g_Battle.target_record->hp_change = Battle_CalcDamage(battler_index, target_selector, 0xFFFFU);
}

/* func_800A0564 */
MATCH void Battle_CastDouse(void) {
    Battle_SetSelectionFlag(0x2000u);
}

/* func_800A0660 */
MATCH void Battle_CastTarget(void) {
    u8* battler;
    u8  type;
    u16 saved;
    u32 slot;

    slot = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(slot)) {
        saved = g_Game.members[slot].chr.status & STATUS_BLIND;
        g_Game.members[slot].chr.status &= ~STATUS_BLIND;
    } else {
        saved = ENEMY_COMBATANT(slot).status & STATUS_BLIND;
        ENEMY_COMBATANT(slot).status &= ~STATUS_BLIND;
    }
    battler                           = (u8*)&g_Battle.active_battler;
    g_BattleCalcStats[1].accuracy     = 0x64;
    slot                              = *battler;
    type                              = g_Battle.target;
    g_Battle.target_record->hp_change = Battle_CalcDamage(slot, type, BATTLE_ELEMENT_FROM_WEAPON) / 2;
    slot                              = *battler;
    if (BATTLER_IS_PLAYER(slot)) {
        g_Game.members[slot].chr.status |= saved;
        return;
    }
    ENEMY_COMBATANT(slot).status |= saved;
}

/* Enemy work halfword pair at +0x84 (stride 0x118, indexed by slot - 3). */

/* doubles the two selected enemy-row halfwords and clamps them to
 * 0xFFFF; it re-reads the selector before storing the second result.
 */
/* func_800A07D0 */
MATCH void Battle_DoubleRewards(void) {
    BattleTargetSelection* ctx;
    s32                    first_doubled;
    s32                    second_doubled;
    u16                    first;
    u16                    second;
    u32                    index;

    Battle_MarkDamageApplied();
    ctx           = (BattleTargetSelection*)&g_Battle.target;
    index         = ctx->sel - 3u;
    first         = g_BattleEnemyBattlers[index].zenny;
    second        = g_BattleEnemyBattlers[index].exp;
    first_doubled = first * 2;
    first         = first_doubled;
    if (first_doubled > 0xFFFF) {
        first = 0xFFFF;
    }
    second_doubled = second * 2;
    second         = second_doubled;
    if (second_doubled > 0xFFFF) {
        second = 0xFFFF;
    }
    g_BattleEnemyBattlers[index].zenny       = first;
    g_BattleEnemyBattlers[ctx->sel - 3u].exp = second;
}

/* func_800A0898 */
MATCH void Battle_CastIntimidate(void) {
    BattleTurn* record;

    ((BattleTurn*)g_Battle.target_record)->hp_change = 0;
    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        Battle_MarkDamageApplied();
        Battle_RestoreQueuedItem(g_Battle.target);
        Battle_CancelTurn(g_Battle.target);
        return;
    }
    /* FAKE: volatile-drop cell read keeps the constant load ahead of
     * the pointer load, so the branch delay slot takes it. */
    record               = *(BattleTurn**)&g_Battle.target_record;
    record->target_flags = 1;
}

/* sets flag bit 0x10 on the player row named by g_Battle.target, marks
 * the battle sub-state byte 4, then walks selection slots from
 * g_Battle.turn_cursor-1 up to g_Battle.turn_count: each slot byte that is not
 * 0xFF is sent to Battle_RestoreQueuedItem and marked 0xFF.
 */
/* func_800A0920 */
MATCH void Battle_StopTurns(void) {
    s32 base;
    u32 slot;

    Battle_MarkDamageApplied();
    g_Game.members[g_Battle.target].u.turn.action_flags.volatile_value |= BATTLER_ACTION_SUPPRESSION_EXEMPT;
    base                 = g_Battle.turn_cursor - 1;
    g_Battle.action_lock = 4;
    slot                 = base & BYTE_MASK;
    if (g_Battle.turn_count >= slot) {
        do {
            if (g_Battle.turn_order[slot] != GAME_NONE) {
                Battle_RestoreQueuedItem(slot);
                g_Battle.turn_order[slot] = GAME_NONE;
            }
            base += 1;
            slot = base & BYTE_MASK;
        } while (g_Battle.turn_count >= slot);
    }
}

/* func_800A0A04 */
MATCH void Battle_CastWardOfLight(void) {
    Battle_MarkDamageApplied();
    Battle_AddStatClamped(0xA, 4);
    Battle_RescaleStats(g_Battle.target);
}

/* Non-volatile view of the active battler index (0x80146374): battle_15.h
 * declares it volatile, whose byte load cannot feed the index arithmetic
 * without an extra mask. */

/* func_800A0A40 */
MATCH void Battle_CastTimedBlow(void) {
    volatile u16* battle_flags;
    u16           flag;
    u32           battler_index;

    battle_flags  = &g_Battle.flags;
    flag          = *battle_flags;
    battler_index = g_Battle.active_battler;
    *battle_flags = flag | BATTLE_STATE_DAMAGE_APPLIED;
    if (BATTLER_IS_PLAYER(battler_index)) {
        u16 base;

        /* FAKE: the destination slot is volatile: without it the scheduler sinks
         * the store past the volatile index reload and the load-delay `nop` the
         * original emits disappears. */
        base                                             = g_Game.members[battler_index].chr.hp;
        /* FAKE: volatile-drop keeps the original load and store order. */
        ((BattleTurn*)g_Battle.target_record)->hp_change = base - 1;
        BATTLE_ACTIVE_PARTY.chr.hp                       = 1;
    } else {
        u16 base;

        base                                             = ENEMY_COMBATANT(battler_index).hp;
        /* FAKE: volatile-drop keeps the original load and store order. */
        ((BattleTurn*)g_Battle.target_record)->hp_change = base - 1;
        ENEMY_COMBATANT(g_Battle.active_battler).hp      = 1;
    }
}

/* func_800A0B2C */
MATCH void Battle_CastSacrifice(void) {
    u8          battler;
    u16         base;
    BattleTurn* record;

    if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
        battler = LOBU(g_Battle.target);
        if (BATTLER_IS_PLAYER(battler)) {
            base = g_Game.members[battler].chr.hp;
        } else {
            base = ENEMY_COMBATANT(battler).hp;
        }
        if (base == 1u) {
            g_Battle.target_record->hp_change = 0;
            return;
        }
        record                           = *(BattleTurn**)&g_Battle.target_record;
        /* FAKE: volatile-drop cell read keeps the decrement ahead of the pointer
         * load, as the shipped code orders them. */
        ((BattleTurn*)record)->hp_change = (base - 1);
    }
}

/* func_800A0BF4 */
MATCH void Battle_CastCure(void) {
    ((BattleTurn*)g_Battle.target_record)->hp_change = Battle_CalcHeal(g_Battle.active_battler, g_Battle.target);
    Battle_CureStatus(g_Battle.target, STATUS_AILMENT_MASK);
}

/* Sets the panel task's unk_08 byte to 2 and its y half to -10. */
/* func_800A0C44 */
MATCH void Battle_CastTransfer(void) {
    g_Battle.target_record->target_flags = 2;
    g_Battle.target_record->ap_change    = -10;
}

/* sums the weighted affinity of each battle slot and stores the
 *           clamped result in the active record's halfword field.
 */
/* func_800A0C68 */
MATCH void Battle_CastSuperCombo(void) {
    /* FAKE: retail reserves 8 stack bytes that no statement uses. */
    FAKE_STACK_PADS(u8, 8);
    u8* p;
    u8* base;
    s32 total;
    FAKE_REG(u8, i, "s2");
    s32 weight;
    /* FAKE: pin the divided increment to retail v0. */
    FAKE_REG(s32, value, "v0");

    p     = (u8*)&g_Battle.super_combo_hits;
    i     = 0;
    total = 0;
    if (*p != 0) {
        base = p - 0x62;
        do {
            weight = 3;
            if (i < 7) {
                weight = g_BattleSuperComboWeights[i];
            }
            value = (Battle_CalcDamage(base[0], base[0x20], BATTLE_ELEMENT_FROM_WEAPON) * weight) / 10;
            total += value;
            i++;
        } while (i < base[0x62]);
    }
    if (total >= HOOK_VALUE(HOOK_LIMIT_DAMAGE, 9999) + 1) {
        total = HOOK_VALUE(HOOK_LIMIT_DAMAGE, 9999);
    }
    if (total < -HOOK_VALUE(HOOK_LIMIT_DAMAGE, 9999)) {
        total = -HOOK_VALUE(HOOK_LIMIT_DAMAGE, 9999);
    }
    g_Battle.target_record->hp_change = total;
}

/* resolves the battler's base value, applies the shared damage
 * helper, subtracts the selected record's first halfword and clamps the result
 * at zero.
 */
/* FAKE: _nv weak views avoid the andi and hoist the loads out of the prologue. */
/* FAKE: a second symbol forces the separate %hi/%lo load retail has. */

/* func_800A0D64 */
MATCH void Battle_CastMagicBall(void) {
    s32         index;
    u8          base_value;
    u8          battler;
    BattleTurn* record;

    index      = g_Battle.action_id;
    /* kept: the volatile table read changes the retail register schedule. */
    base_value = ((Ability*)g_Abilities)[index].power;
    g_Battle.target_record->hp_change =
        Battle_RollActionDamage(g_BattleActiveBattler_nv, g_BattleTarget_nv, base_value, 0);
    /* FAKE: keeps the record store ahead of the selector read. */
    FAKE_ORDER_FENCE();
    battler = g_BattleTarget_nv;
    if (BATTLER_IS_PLAYER(battler)) {
        g_Battle.target_record->hp_change -= g_Game.members[battler].chr.stats.defense;
    } else {
        g_Battle.target_record->hp_change -= ENEMY_COMBATANT(battler).stats.defense;
    }
    record = g_Battle.target_record;
    CLAMP_MIN(record->hp_change, 0);
}

/* func_800A0E68 */
MATCH void Battle_CastBoneDance(void) {
    Battle_ApplyHalfDamageAnim(0x20);
}

/* A party actor's fatigue rises below 5 and the party stats are rebuilt; an enemy actor loses a tenth of its
 * encounter HP from its max HP. Then, unless the target resists, the HP change leaves the target at 1 HP.
 */
/* func_800A0EC4 */
MATCH void Battle_CastDisembowel(void) {
    Character* member_chr;
    s32        record_index;
    u8         i;
    Character* cell;
    u8         timer;
    u16        max_hp;
    u16        tenth;
    u16        value;

    if (g_Battle.active_battler < 3) {
        record_index = g_Game.members[g_Battle.active_battler].character_index;
        timer        = g_SaveData.characters[record_index].fatigue;
        if (timer < 5) {
            g_SaveData.characters[record_index].fatigue = timer + 1;
            g_Game.members[g_Battle.active_battler].chr.fatigue += 1;
        }
        Char_RebuildStats(&g_SaveData.characters[g_Game.members[g_Battle.active_battler].character_index]);
        for (i = 0; i < g_Battle.party_count; i++) {
            member_chr                       = &g_Game.members[i].chr;
            cell                             = &g_SaveData.characters[g_Game.members[i].character_index];
            member_chr->equip.weapon         = cell->equip.weapon;
            member_chr->equip.shield         = cell->equip.shield;
            member_chr->equip.helmet         = cell->equip.helmet;
            member_chr->equip.armor          = cell->equip.armor;
            member_chr->equip.accessories[0] = cell->equip.accessories[0];
            member_chr->equip.accessories[1] = cell->equip.accessories[1];
            member_chr->base                 = cell->stats;
        }
        Battle_ApplyFormationStats();
        for (i = 0; i < g_Battle.party_count; i++) {
            g_Game.members[i].chr.stats = g_Game.members[i].chr.base;
        }
        Battle_ResetPartyStats();
        for (i = 0; i < g_Battle.party_count; i++) {
            Battle_RescaleStats(i);
        }
    } else {
        max_hp = ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp;
        if (max_hp != 0xFFFF) {
            tenth = ENCOUNTER_ENEMIES[ENEMY_COMBATANT(g_Battle.active_battler).type].hp / 10;
            if (tenth < max_hp) {
                ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp = max_hp - tenth;
                ENEMY_COMBATANT(g_Battle.active_battler).base.max_hp -=
                    ENCOUNTER_ENEMIES[ENEMY_COMBATANT(g_Battle.active_battler).type].hp / 10;
                if (ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp <
                    ENEMY_COMBATANT(g_Battle.active_battler).hp) {
                    ENEMY_COMBATANT(g_Battle.active_battler).hp = ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp;
                }
            }
        }
    }
    if (!(u8)Battle_PickAbility(g_Battle.active_battler, g_Battle.target)) {
        if (g_Battle.target < 3) {
            member_chr = &g_Game.members[g_Battle.target].chr;
            value      = member_chr->hp;
        } else {
            value = ENEMY_COMBATANT(g_Battle.target).hp;
        }
        g_Battle.target_record->hp_change = value - 1;
    }
}

/* sets bit 0x8000 in the damage status row for the active battler.
 */
/* func_800A1414 */
MATCH void Battle_GrantReprisal(void) {
    u32 battler;

    Battle_MarkDamageApplied();
    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        g_Game.members[battler].u.turn.damage_flags.value |= BATTLER_DAMAGE_REPRISAL;
        return;
    }
    ENEMY_COMBATANT(battler).turn.damage_flags.value |= BATTLER_DAMAGE_REPRISAL;
}

/* sets the selection-suppress bit for the active battler and
 *           advances its pending-count byte while below two.
 */
/* func_800A14B4 */
MATCH void Battle_CastFocus(void) {
    volatile u8* p;
    u32          slot;
    u32          index;
    u32          count;
    u32          next;
    u32          enemy_index;

    Battle_MarkDamageApplied();
    p    = &g_Battle.active_battler;
    slot = LOBU(p[0]);
    if (BATTLER_IS_PLAYER(slot)) {
        g_Game.members[slot].u.turn.action_flags.volatile_value |= BATTLER_ACTION_POWER_BOOST;
        index = *p * sizeof(PartyMember);
        count = (&g_Game.members[0].focus_counter)[index];
        if (count < 2u) {
            next                                      = count + 1;
            (&g_Game.members[0].focus_counter)[index] = next;
        }
    } else {
        ENEMY_COMBATANT(slot).turn.action_flags.value |= BATTLER_ACTION_POWER_BOOST;
        enemy_index = *p - 3u;
        count       = g_BattleEnemyBattlers[enemy_index].focus_counter;
        if (count < 2u) {
            next                                             = count + 1;
            g_BattleEnemyBattlers[enemy_index].focus_counter = next;
        }
    }
}

/* sets flag bit 0x80 and increments the battler counter while below two.
 */
/* func_800A15DC */
MATCH void Battle_CastMeditation(void) {
    u32          player_index;
    s32          enemy_index;
    u8           counter;
    volatile u8* active_battler;
    u32          battler;

    Battle_MarkDamageApplied();
    active_battler = &g_Battle.active_battler;
    if ((battler = LOBU(*active_battler)) < 3U) {
        g_Game.members[battler].u.turn.action_flags.value |= BATTLER_ACTION_MEDITATION;
        player_index = *active_battler;
        counter      = g_Game.members[player_index].meditation_counter;
        if (counter < 2U) {
            g_Game.members[player_index].meditation_counter = counter + 1;
        }
    } else {
        ENEMY_COMBATANT(battler).turn.action_flags.value |= BATTLER_ACTION_MEDITATION;
        enemy_index = *active_battler - 3;
        counter     = g_BattleEnemyBattlers[enemy_index].meditation_counter;
        if (counter < 2U) {
            g_BattleEnemyBattlers[enemy_index].meditation_counter = counter + 1;
        }
    }
}

/* sets bit 0x100 in the damage status row for the active battler.
 */
/* func_800A1704 */
MATCH void Battle_GrantAlwaysHits(void) {
    u8 battler;

    Battle_MarkDamageApplied();
    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        g_Game.members[battler].u.turn.action_flags.value |= BATTLER_ACTION_ALWAYS_HITS;
        return;
    }
    ENEMY_COMBATANT(battler).turn.action_flags.value |= BATTLER_ACTION_ALWAYS_HITS;
}

/* gcc 2.7.2 treats a union member as an aggregate access, so the slot byte
 * is reloaded after each row store, as in retail. */
#define ACTIVE_BATTLER (((BattleTargetSelection*)&g_Battle.target)->sel)

/* clears the active battler's eight status bytes and its status flag bits, then
 * passes that battler to Battle_RescaleStats.
 */
/* func_800A17A4 */
MATCH void Battle_CastSanctuary(void) {
    u8 i;

    Battle_MarkDamageApplied();
    if (BATTLER_IS_PLAYER(ACTIVE_BATTLER)) {
        for (i = 0; i < 8; i++) {
            D_80145FB4[ACTIVE_BATTLER].pad_08[i] = 0;
        }
        g_Game.members[ACTIVE_BATTLER].u.turn.damage_flags.volatile_value &=
            ~(BATTLER_DAMAGE_REPRISAL | BATTLER_DAMAGE_IMMUNE);
        g_Game.members[ACTIVE_BATTLER].u.turn.action_flags.volatile_value &= 0xFFFBC43F;
        Battle_RescaleStats(ACTIVE_BATTLER);
    } else {
        for (i = 0; i < ENEMY_STAT_MULTIPLIER_COUNT; i++) {
            ENEMY_COMBATANT(ACTIVE_BATTLER).stat_multipliers[i] = 0;
        }
        ENEMY_COMBATANT(ACTIVE_BATTLER).turn.damage_flags.value &= ~(BATTLER_DAMAGE_REPRISAL | BATTLER_DAMAGE_IMMUNE);
        ENEMY_COMBATANT(ACTIVE_BATTLER).turn.action_flags.value &= 0xFFFBC43F;
        Battle_RescaleStats(ACTIVE_BATTLER);
    }
}

/* func_800A1978 */
MATCH void Battle_CastTornado(void) {
    u32 mode;
    u16 base;

    if RANDOM_MASK (1) {
        if (Battle_PickAbility(g_Battle.active_battler, g_Battle.target) == 0) {
            mode = g_Battle.target;
            if (mode < 3u) {
                base = g_Game.members[mode].chr.hp;
            } else {
                base = ENEMY_COMBATANT(mode).hp;
            }
            g_Battle.target_record->hp_change = base - 1;
        }
    }
}

/* sets bit 0x10000 in the damage status row for the active battler.
 */
/* func_800A1A30 */
MATCH void Battle_GrantDamageImmunity(void) {
    u32 battler;

    Battle_MarkDamageApplied();
    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        g_Game.members[battler].u.turn.damage_flags.value |= BATTLER_DAMAGE_IMMUNE;
        return;
    }
    ENEMY_COMBATANT(battler).turn.damage_flags.value |= BATTLER_DAMAGE_IMMUNE;
}

/* func_800A1AD0 */
MATCH void Battle_CastDepress(void) {
    u16 index;

    g_Battle.target_record->target_flags = 2;
    /* FAKE: the block keeps this statement in place; without it the match is 88.89%. */
    do {
        index = g_BattleActionId;
        ;
    } while (0);
    g_Battle.target_record->ap_change =
        Battle_RollActionDamage(g_BattleActiveBattler, *(u8*)(void*)&g_Battle.target, g_Abilities[index].power, 1);
}

/* func_800A1B38 */
MATCH void Battle_CastKyrie(void) {
    u8 battler;

    if (Battle_RollKyrieHit(g_Battle.active_battler, g_Battle.target) == 0) {
        battler = LOBU(g_Battle.target);
        if (BATTLER_IS_PLAYER(battler)) {
            g_Battle.target_record->hp_change = g_Game.members[battler].chr.hp;
        } else {
            g_Battle.target_record->hp_change = ENEMY_COMBATANT(battler).hp;
        }
    }
}

/* func_800A1BE4 */
MATCH void Battle_CastFullHPBreath(void) {
    Battle_SelectionDelta(1);
}

/* INFERRED: the +0x00 flag word and 0x140-byte row match Battle_SelectStepRule. */

/* calls Battle_MarkDamageApplied. When the selection index is below 3, sets
 * flag 0x400 in each active player row and then clears it from the row
 * selected by the current selection index.
 */
/* func_800A1CB4 */
MATCH void Battle_CastMonopolize(void) {
    u8 slot;

    Battle_MarkDamageApplied();

    /* FAKE: retail reads g_Battle.party_count/target via BattleSelectionState; host reads g_Battle fields directly. */
    if (BATTLER_IS_PLAYER(FAKE(g_BattleSelectionState.selection_index) PORT(g_Battle.target))) {
        if (FAKE(g_BattleSelectionState.active_count) PORT(g_Battle.party_count) != 0u) {
            slot = 0;
            do {
                g_Game.members[slot].u.turn.action_flags.value |= BATTLER_ACTION_SELECT_EXCLUDED;
                slot++;
            } while (slot < FAKE(g_BattleSelectionState.active_count) PORT(g_Battle.party_count));
        }
        g_Game.members[g_Battle.target].u.turn.action_flags.value &= ~BATTLER_ACTION_SELECT_EXCLUDED;
    }
}

/* The target index selects one of three party members. */
#define BATTLE_ACTIVE_MEMBER_COUNT 3
/* Fatigue rises only below this value. */
#define BATTLE_TIMER_MAX           9

/* Raises the target member's fatigue below the cap, rebuilds its stats, then refreshes every member's equipment and
 * stat blocks and the formation bonuses before the target's max HP goes out as the HP change.
 */
/* func_800A1D84 */
MATCH void Battle_UseMandrake(void) {
    Character* member_chr;
    s32        record_index;
    u8         i;
    Character* cell;
    u8         timer;

    if (g_Battle.target < BATTLE_ACTIVE_MEMBER_COUNT) {
        record_index = g_Game.members[g_Battle.target].character_index;
        timer        = g_SaveData.characters[record_index].fatigue;
        if (timer < BATTLE_TIMER_MAX) {
            g_SaveData.characters[record_index].fatigue = timer + 1;
            g_Game.members[g_Battle.target].chr.fatigue += 1;
        }
        Char_RebuildStats(&g_SaveData.characters[g_Game.members[g_Battle.target].character_index]);
        for (i = 0; i < g_Battle.party_count; i++) {
            member_chr                       = &g_Game.members[i].chr;
            cell                             = &g_SaveData.characters[g_Game.members[i].character_index];
            member_chr->equip.weapon         = cell->equip.weapon;
            member_chr->equip.shield         = cell->equip.shield;
            member_chr->equip.helmet         = cell->equip.helmet;
            member_chr->equip.armor          = cell->equip.armor;
            member_chr->equip.accessories[0] = cell->equip.accessories[0];
            member_chr->equip.accessories[1] = cell->equip.accessories[1];
            member_chr->base                 = cell->stats;
        }
        Battle_ApplyFormationStats();
        for (i = 0; i < g_Battle.party_count; i++) {
            g_Game.members[i].chr.stats = g_Game.members[i].chr.base;
        }
        Battle_ResetPartyStats();
        for (i = 0; i < g_Battle.party_count; i++) {
            Battle_RescaleStats(i);
        }
        member_chr                        = &g_Game.members[g_Battle.target].chr;
        g_Battle.target_record->hp_change = -(s16)member_chr->stats.max_hp;
    }
}

/* sets bit 0x1000 in the damage status row's +0x04 flag word for the
 * active battler, then forwards the selection state to Battle_RescaleStats.
 */
/* func_800A2120 */
MATCH void Battle_CastLastResort(void) {
    u32 battler;

    Battle_MarkDamageApplied();
    battler = LOBU(g_Battle.active_battler);
    if (BATTLER_IS_PLAYER(battler)) {
        g_Game.members[battler].u.turn.action_flags.value |= BATTLER_ACTION_SELECTION_BONUS;
    } else {
        ENEMY_COMBATANT(battler).turn.action_flags.value |= BATTLER_ACTION_SELECTION_BONUS;
    }
    Battle_RescaleStats(g_Battle.target);
}

/* func_800A21D0 */
MATCH void Battle_CastGloom(void) {
    Battle_SetSelectionFlag(0x800u);
}

/* func_800A22CC */
MATCH void Battle_CastBerserk(void) {
    volatile u8* battler_index_cell;
    u32          battler_index;

    Battle_MarkDamageApplied();
    battler_index_cell = &g_Battle.active_battler;
    battler_index      = LOBU(*battler_index_cell);
    if (BATTLER_IS_PLAYER(battler_index)) {
        g_Game.members[battler_index].u.turn.action_flags.volatile_value |= BATTLER_ACTION_CHARGING;
        g_Game.members[*battler_index_cell].charge_counter = 0;
    } else {
        ENEMY_COMBATANT(battler_index).turn.action_flags.value |= BATTLER_ACTION_CHARGING;
        ENEMY_COMBATANT(*battler_index_cell).berserk_counter = 0;
    }
    Battle_RescaleStats(g_Battle.target);
}

/* func_800A23CC */
MATCH void Battle_CastVenom(void) {
    Battle_MarkDamageApplied();
    Battle_TryAddStatus(STATUS_CONFUSED);
    Battle_TryAddStatus(STATUS_POISONED);
    Battle_TryAddStatus(STATUS_BLIND);
}

/* func_800A2404 */
MATCH void Battle_CastDeath(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_DEATH;
    Battle_InflictInstantDeath();
}

/* func_800A243C */
MATCH void Battle_CastDragonBreath(void) {
    Battle_SelectionDelta(2);
}

/* func_800A250C */
MATCH void Battle_InflictInkBlindness(void) {
    u8 battler_index;
    u8 selection_type;

    Battle_MarkDamageApplied();
    battler_index = g_BattleActiveBattler;
    /* FAKE: statement boundary keeps the retail register order and schedule. */
    do {
        selection_type = g_BattleTarget;
    } while (0);
    if (Battle_RollElementHit(battler_index, selection_type, 0x80) == 0) {
        Battle_AddStatus(g_Battle.target, STATUS_BLIND);
    }
}

/* func_800A2560 */
MATCH void Battle_LeechPowerDrain(void) {
    g_Battle.action_type = BATTLE_ACTION_ABILITY;
    g_Battle.action_id   = ABILITY_LEECH_POWER;
    Battle_DrainAP();
}

/* func_800A2598 */
MATCH void Battle_CastDemonbane(void) {
    BattleTurn* record;
    s32         slot;
    u8          mode;

    mode = LOBU(g_Battle.target);
    if (mode < 3u) {
        g_Battle.target_record->hp_change =
            Battle_CalcDamage(g_Battle.active_battler, mode, BATTLE_ELEMENT_FROM_WEAPON);
    } else {
        g_Battle.target_record->hp_change =
            Battle_CalcDamage(g_Battle.active_battler, mode, BATTLE_ELEMENT_FROM_WEAPON);
        slot = LOBU(g_Battle.target);
        slot -= 3;
        if (g_BattleEnemyBattlers[slot].enemy_id.byte.family == ENEMY_FAMILY_DEMON) {
            record = *(BattleTurn**)&g_Battle.target_record;
            record->hp_change *= 2;
        }
    }
}

/* func_800A2668 */
MATCH void Battle_CastParalyzer(void) {
    volatile u8* battler;
    u8           battler_index;
    u8           selection_type;
    s32          half;

    battler       = &g_BattleActiveBattler;
    battler_index = *battler;
    /* FAKE: statement boundary keeps the retail register order and schedule. */
    do {
        selection_type = g_BattleTarget;
    } while (0);
    half = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON) / 2;
    g_Battle.target_record->hp_change = half;
    if (half != 0 && Battle_PickAbility(*battler, g_Battle.target) == 0) {
        Battle_TryAddStatus(STATUS_PARALYZED);
    }
}

/* clears the 0x40000 selection flag on every free slot's damage-status
 * row (player rows 0-2, enemy rows indexed by slot-3 up to 10), then sets the
 * same flag on the active battler's row.
 */
/* func_800A26F0 */
MATCH void Battle_CastNoting(void) {
    u8 slot;

    Battle_MarkDamageApplied();
    for (slot = 0u; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
        if ((Battle_SlotIsBlocked(slot) & BYTE_MASK) == 0u) {
            g_Game.members[g_Battle.target].u.turn.action_flags.value &= ~BATTLER_ACTION_SELECTED;
        }
    }

    for (slot = 3u; slot < 11u; slot++) {
        if ((Battle_SlotIsBlocked(slot) & BYTE_MASK) == 0u) {
            ENEMY_COMBATANT(g_Battle.target).turn.action_flags.value &= ~BATTLER_ACTION_SELECTED;
        }
    }

    if (LOBU(g_Battle.target) < 3u) {
        g_Game.members[LOBU(g_Battle.target)].u.turn.action_flags.value |= BATTLER_ACTION_SELECTED;
        return;
    }
    ENEMY_COMBATANT(LOBU(g_Battle.target)).turn.action_flags.value |= BATTLER_ACTION_SELECTED;
}
