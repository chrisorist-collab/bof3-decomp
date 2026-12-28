/* The queued hit and the recovery effects: heal, cure, drain, revive and the status inflictions. */
#include "battle_15.h"

/* Applies the queued hit's HP and AP changes to the target and runs the hit's effect handler. */
/* func_8009D198 */
MATCH void Battle_ApplyQueuedHit(void) {
    u8  effect;
    u16 action_word;

    if (BATTLER_IS_PLAYER(g_Battle.target)) {
        g_Game.members[g_Battle.target].u.turn.target_flags |=
            BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED | BATTLE_HIT_AP_LANDED;
    } else {
        ENEMY_COMBATANT(g_Battle.target).turn.target_flags |=
            BATTLE_HIT_HP | BATTLE_HIT_HP_LANDED | BATTLE_HIT_AP_LANDED;
    }

    if (g_Battle.action_type != BATTLE_ACTION_ABILITY || g_Battle.action_id != ABILITY_MEDITATION) {
        if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
            if (g_Game.members[g_Battle.active_battler].u.turn.action_flags.value & BATTLER_ACTION_MEDITATION) {
                {
                    volatile u16* p = &g_BattleCalcStats[1].intelligence;
                    *p              = *p * (g_Game.members[g_Battle.active_battler].meditation_counter + 1);
                }
                g_Game.members[g_Battle.active_battler].meditation_counter = 0;
                g_Game.members[g_Battle.active_battler].u.turn.action_flags.value &= ~BATTLER_ACTION_MEDITATION;
            }
        } else if (ENEMY_COMBATANT(g_Battle.active_battler).turn.action_flags.value & BATTLER_ACTION_MEDITATION) {
            {
                volatile u16* p = &g_BattleCalcStats[1].intelligence;
                *p              = *p * (ENEMY_COMBATANT(g_Battle.active_battler).meditation_counter + 1);
            }
            ENEMY_COMBATANT(g_Battle.active_battler).meditation_counter = 0;
            ENEMY_COMBATANT(g_Battle.active_battler).turn.action_flags.value &= ~BATTLER_ACTION_MEDITATION;
        }
    }

    if (g_Battle.action_type == BATTLE_ACTION_ABILITY) {
        effect = g_BattleAbilityEffectIds[(u16)g_Battle.action_id];
    } else {
        action_word = g_Battle.action->ability_id;
        effect      = g_BattleCategoryEffectIds[action_word >> 8][(u8)action_word];
    }
    g_BattleItemEffects[effect]();

    if (BATTLER_IS_PLAYER(g_Battle.target)) {
        if (g_Game.members[g_Battle.target].u.turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            g_Battle.target_record->hp_change = 0;
            g_Battle.target_record->ap_change = 0;
        }
    } else if (ENEMY_COMBATANT(g_Battle.target).turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
        g_Battle.target_record->hp_change = 0;
        g_Battle.target_record->ap_change = 0;
    }

    if (g_Battle.target_record->hp_change >= 10000) {
        g_Battle.target_record->hp_change = 9999;
    }
    CLAMP_MIN(g_Battle.target_record->hp_change, -9999);
    if (g_Battle.target_record->hp_change != 0) {
        if (BATTLER_IS_PLAYER(g_Battle.target)) {
            if (g_Battle.target_record->hp_change > 0) {
                if (g_Battle.target_record->hp_change < g_Game.members[g_Battle.target].chr.hp) {
                    g_Game.members[g_Battle.target].chr.hp -= g_Battle.target_record->hp_change;
                } else {
                    if (g_Battle.target_record->hp_change - g_Game.members[g_Battle.target].chr.hp <
                        g_Game.members[g_Battle.target].chr.willpower) {
                        if (!(g_Game.members[g_Battle.target].u.turn.action_flags.value &
                              BATTLER_ACTION_DRAGON_FORM_QUEUED) &&
                            !(g_Game.members[g_Battle.target].u.turn.action_flags.value & BATTLER_ACTION_DRAGON_FORM)) {
                            g_Game.members[g_Battle.target].u.turn.damage_flags.value |=
                                BATTLER_DAMAGE_WILLPOWER_SURVIVED;
                        }
                    }
                    g_Game.members[g_Battle.target].chr.hp = 0;
                }
            } else if (g_Game.members[g_Battle.target].chr.hp - g_Battle.target_record->hp_change <
                       g_Game.members[g_Battle.target].chr.stats.max_hp) {
                g_Game.members[g_Battle.target].chr.hp -= g_Battle.target_record->hp_change;
            } else {
                g_Game.members[g_Battle.target].chr.hp = g_Game.members[g_Battle.target].chr.stats.max_hp;
                g_Game.members[g_Battle.target].u.turn.target_flags |= BATTLE_HIT_HP | BATTLE_HIT_HP_MAX;
                g_Game.members[g_Battle.target].u.turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
            }
        } else if (ENEMY_COMBATANT(g_Battle.target).hp != 0xFFFF) {
            if (g_Battle.target_record->hp_change > 0) {
                if (g_Battle.target_record->hp_change < ENEMY_COMBATANT(g_Battle.target).hp) {
                    ENEMY_COMBATANT(g_Battle.target).hp -= g_Battle.target_record->hp_change;
                } else {
                    ENEMY_COMBATANT(g_Battle.target).hp = 0;
                }
            } else if (ENEMY_COMBATANT(g_Battle.target).hp - g_Battle.target_record->hp_change <
                       ENEMY_COMBATANT(g_Battle.target).stats.max_hp) {
                ENEMY_COMBATANT(g_Battle.target).hp -= g_Battle.target_record->hp_change;
            } else {
                ENEMY_COMBATANT(g_Battle.target).hp = ENEMY_COMBATANT(g_Battle.target).stats.max_hp;
                ENEMY_COMBATANT(g_Battle.target).turn.target_flags |= BATTLE_HIT_HP | BATTLE_HIT_HP_MAX;
                ENEMY_COMBATANT(g_Battle.target).turn.target_flags &= ~BATTLE_HIT_HP_LANDED;
            }
        }
    }

    if (g_Battle.target_record->ap_change >= 10000) {
        g_Battle.target_record->ap_change = 9999;
    }
    CLAMP_MIN(g_Battle.target_record->ap_change, -9999);
    if (g_Battle.target_record->ap_change != 0) {
        if (BATTLER_IS_PLAYER(g_Battle.target)) {
            if (g_Battle.target_record->ap_change > 0) {
                if (g_Battle.target_record->ap_change < g_Game.members[g_Battle.target].chr.ap) {
                    g_Game.members[g_Battle.target].chr.ap -= g_Battle.target_record->ap_change;
                } else {
                    g_Game.members[g_Battle.target].chr.ap = 0;
                }
            } else if (g_Game.members[g_Battle.target].chr.ap - g_Battle.target_record->ap_change <
                       g_Game.members[g_Battle.target].chr.stats.max_ap) {
                g_Game.members[g_Battle.target].chr.ap -= g_Battle.target_record->ap_change;
            } else {
                g_Game.members[g_Battle.target].chr.ap = g_Game.members[g_Battle.target].chr.stats.max_ap;
                g_Game.members[g_Battle.target].u.turn.target_flags |= BATTLE_HIT_AP | BATTLE_HIT_AP_MAX;
                g_Game.members[g_Battle.target].u.turn.target_flags &= ~BATTLE_HIT_AP_LANDED;
            }
        } else if (ENEMY_COMBATANT(g_Battle.target).ap != 0xFFFF) {
            if (g_Battle.target_record->ap_change > 0) {
                if (g_Battle.target_record->ap_change < ENEMY_COMBATANT(g_Battle.target).ap) {
                    ENEMY_COMBATANT(g_Battle.target).ap -= g_Battle.target_record->ap_change;
                } else {
                    ENEMY_COMBATANT(g_Battle.target).ap = 0;
                }
            } else if (ENEMY_COMBATANT(g_Battle.target).ap - g_Battle.target_record->ap_change <
                       ENEMY_COMBATANT(g_Battle.target).stats.max_hp) {
                /* Retail compares the AP overflow against max_hp, not max_ap. */
                ENEMY_COMBATANT(g_Battle.target).ap -= g_Battle.target_record->ap_change;
            } else {
                ENEMY_COMBATANT(g_Battle.target).ap = ENEMY_COMBATANT(g_Battle.target).stats.max_ap;
                ENEMY_COMBATANT(g_Battle.target).turn.target_flags |= BATTLE_HIT_AP | BATTLE_HIT_AP_MAX;
                ENEMY_COMBATANT(g_Battle.target).turn.target_flags &= ~BATTLE_HIT_AP_LANDED;
            }
        }
    }
}

/* func_8009DA94 */
MATCH static void Battle_DealNoDamage(void) {
    Battle_MarkDamageApplied();
}

/* FAKE: the call arguments are read into locals first and the barrier keeps the
 * type-0xFFFF materialization out of the load-delay path, so it lands in the
 * jal delay slot as retail has it.
 */
/* func_8009DAB4 */
MATCH static void Battle_CastNueStomp(void) {
    /* FAKE: retail keeps the enemy row index in v0. */
    FAKE_REG(u32, enemy_index, "v0");
    u8  battler;
    u16 value;
    u8  battler_index;
    u8  selection_type;
    s16 res;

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
            case 0: {
                u16* cell = (u16*)&g_BattleCalcAttackerPower;
                *cell     = (*cell >> 1);
                break;
            }
            case 3: {
                volatile u16* cell = &g_BattleCalcAttackerPower;
                u16           half = *cell;
                *cell              = half + (half >> 1);
                break;
            }
        }
    battler_index                     = g_Battle.active_battler;
    selection_type                    = g_Battle.target;
    res                               = Battle_CalcDamage(battler_index, selection_type, BATTLE_ELEMENT_FROM_WEAPON);
    g_Battle.target_record->hp_change = res;
}

/* Non-volatile view of the battler selection index (0x80146394): battle_15.h
 * declares it volatile, whose byte load cannot feed the index arithmetic
 * without an extra mask. */

/* func_8009DBA4 */
MATCH static void Battle_CastThunderStrike(void) {
    u32 index;
    u16 base;
    s16 value;

    g_Battle.target_record->hp_change = Battle_CalcDamage(g_Battle.active_battler, g_Battle.target, ELEM_ELECTRIC);
    index                             = g_Battle.target;
    if (index < 3u) {
        base = g_Game.members[index].chr.hp;
    } else {
        base = ENEMY_COMBATANT(index).hp;
    }
    value = g_Battle.target_record->hp_change;
    if ((value < base) && (value != 0)) {
        Battle_TryAddStatus(STATUS_PARALYZED);
    }
}

/* func_8009DC6C */
MATCH static void Battle_CastBoneDart(void) {
    Battle_ApplyHalfDamageAnim(0x20);
}

/* func_8009DCC8 */
MATCH void Battle_ApplyAbilityDamage(void) {
    s32 index;
    u8  battler_index;
    u8  selection_type;
    u8  base_value;

    index                             = g_Battle.action_id;
    battler_index                     = *(u8*)(void*)&g_Battle.active_battler;
    selection_type                    = *(u8*)(void*)&g_Battle.target;
    /* kept: the volatile table read changes the retail register schedule. */
    base_value                        = ((Ability*)g_Abilities)[index].power;
    g_Battle.target_record->hp_change = Battle_RollActionDamage(battler_index, selection_type, base_value, 0);
}

/* func_8009DD20 */
MATCH static void Battle_CurePoison(void) {
    Battle_CureStatus(g_Battle.target, STATUS_POISONED);
    Battle_MarkDamageApplied();
}

/* func_8009DD50 */
MATCH static void Battle_CastWhelpBreath(void) {
    s16              value;
    BattlePanelTask* panel;

    if (g_Game.members[g_Battle.active_battler].chr.character_id == CHAR_ID_WHELP) {
        Battle_MarkDamageApplied();
        ((BattlePanelTask*)g_Battle.target_record)->x.signed_value = 9999;
    } else {
        value = Battle_RollHPDamage(3) - ENEMY_COMBATANT(g_Battle.target).stats.defense;
        ((BattlePanelTask*)g_Battle.target_record)->x.signed_value = value;
    }
    panel = (BattlePanelTask*)g_Battle.target_record;
    CLAMP_MIN(panel->x.signed_value, 0);
}

/* func_8009DE18 */
MATCH void Battle_ApplyHeal(void) {
    g_Battle.target_record->hp_change = Battle_CalcHeal(g_Battle.active_battler, g_Battle.target);
}

/* Sets the action target's hp change to -20, a heal of 20. */
/* func_8009DE50 */
MATCH static void Battle_Heal20HP(void) {
    g_Battle.target_record->hp_change = -20;
}

/* Sets the panel task's x half to -40. */
/* func_8009DE64 */
MATCH static void Battle_Heal40HP(void) {
    g_Battle.target_record->hp_change = -40;
}

/* Sets the panel task's x half to -100. */
/* func_8009DE78 */
MATCH static void Battle_Heal100HP(void) {
    g_Battle.target_record->hp_change = -100;
}

/* Active battle-selection record head (0x80146394). */

/* func_8009DE8C */
MATCH void Battle_HealFullHP(void) {
    BattleTargetSelection* ctx;
    u32                    sel;
    u16                    value;
    s64                    negated;

    ctx = (BattleTargetSelection*)&g_Battle.target;
    sel = ctx->sel;
    if (BATTLER_IS_PLAYER(sel)) {
        g_Battle.target_record->hp_change = -g_Game.members[sel].chr.stats.max_hp;
    } else {
        value = ENEMY_COMBATANT(sel).stats.max_hp;
        if (value == 0xFFFFu) {
            g_Battle.target_record->hp_change = -1;
            ENEMY_COMBATANT(ctx->sel).turn.target_flags |= BATTLE_HIT_HP_MAX;
            return;
        }
        /* Negation materialized first, matching the original's evaluation order. */
        /* FAKE: scheduler rows j-target/negu/tail need s64 temp;
         * plain/s32/s16/order/hi-lo ladders miss. */
        negated = (g_Battle.target_record->hp_change = -value);
    }
}

/* func_8009DF70 */
MATCH static void Battle_CureStatusChance(void) {
    g_Battle.target_record->hp_change = -5;
    if (RANDOM_MASK(0x7F) < 0x27) {
        Battle_CureStatus(g_Battle.target, 0x68);
    }
}

/* func_8009DFBC */
MATCH static void Battle_ItemCurePoison(void) {
    Battle_CureStatus(g_Battle.target, STATUS_POISONED);
    Battle_MarkDamageApplied();
}

/* func_8009DFEC */
MATCH static void Battle_CureBlindness(void) {
    Battle_CureStatus(g_Battle.target, STATUS_BLIND);
    Battle_MarkDamageApplied();
}

/* func_8009E01C */
MATCH static void Battle_CurePetrification(void) {
    Battle_CureStatus(g_Battle.target, STATUS_PETRIFIED);
    Battle_MarkDamageApplied();
}

/* func_8009E04C */
MATCH static void Battle_CureAilments(void) {
    Battle_CureStatus(g_Battle.target, 0xBFC);
    Battle_MarkDamageApplied();
}

/* Battler status words, one u16 per 0x140-byte player row. */
/* Battler status words, one u16 per 0x118-byte enemy row. */

/* func_8009E07C */
MATCH static void Battle_ReviveOneHP(void) {
    volatile u8* state;
    s32          battler;
    u16          status;

    battler = LOBU(g_Battle.target);
    if (battler < 3u) {
        status = g_Game.members[battler].chr.status & STATUS_KO;
    } else {
        battler -= 3;
        status = g_BattleEnemyBattlers[battler].status & STATUS_KO;
    }
    if (status != 0) {
        state                             = &g_Battle.target;
        g_Battle.target_record->hp_change = -1;
        Battle_CureStatus(*state, STATUS_KO);
        if (*state < 3u) {
            g_Battle.living_party_count += 1;
        } else {
            g_Battle.living_enemy_count += 1;
        }
    } else {
        g_Battle.target_record->hp_change = 0;
    }
}

/* func_8009E184 */
MATCH static void Battle_CastChlorine(void) {
    Battle_ApplyHalfDamageAnim(0x80);
}

/* @calls Battle_ApplyStatChange with argument 0
 */
/* func_8009E1E0 */
MATCH static void Battle_ChangePower(void) {
    Battle_ApplyStatChange(0);
}

/* func_8009E200 */
MATCH static void Battle_Heal20AP(void) {
    g_Battle.target_record->target_flags = 2;
    g_Battle.target_record->ap_change    = -0x14;
}

/* func_8009E224 */
MATCH static void Battle_Heal100AP(void) {
    g_Battle.target_record->target_flags = 2;
    g_Battle.target_record->ap_change    = -0x64;
}

/* Takes a fifth of the target's HP and gives it to the active battler. */
/* func_8009E248 */
MATCH static void Battle_DrainHP(void) {
    s16 gained;

    if (!(Battle_PickAbility(g_Battle.active_battler, g_Battle.target) & BYTE_MASK)) {
        if (BATTLER_IS_PLAYER(g_Battle.target)) {
            if (g_Game.members[g_Battle.target].u.turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
                g_Battle.target_record->hp_change = 0;
            } else {
                g_Battle.target_record->hp_change = g_Game.members[g_Battle.target].chr.hp / 5;
            }
        } else if (ENEMY_COMBATANT(g_Battle.target).turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            g_Battle.target_record->hp_change = 0;
        } else {
            g_Battle.target_record->hp_change = ENEMY_COMBATANT(g_Battle.target).hp / 5;
        }
        g_Battle.action->drain_flags = 1;
        if (g_Battle.active_battler < 3) {
            if (g_Game.members[g_Battle.active_battler].chr.stats.max_hp <
                g_Game.members[g_Battle.active_battler].chr.hp + g_Battle.target_record->hp_change) {
                g_Battle.action->drain_flags |= 4;
            }
            gained = Char_AddPoints(&g_Game.members[g_Battle.active_battler].chr.hp,
                                    g_Game.members[g_Battle.active_battler].chr.stats.max_hp,
                                    g_Battle.target_record->hp_change);
        } else {
            if (ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp <
                ENEMY_COMBATANT(g_Battle.active_battler).hp + g_Battle.target_record->hp_change) {
                g_Battle.action->drain_flags |= 4;
            }
            gained = Char_AddPoints(&ENEMY_COMBATANT(g_Battle.active_battler).hp,
                                    ENEMY_COMBATANT(g_Battle.active_battler).stats.max_hp,
                                    g_Battle.target_record->hp_change);
        }
        Battle_QueueAction(-gained, g_BattleActiveBattler_nv);
        g_Battle.action->drain_flags = 0;
        return;
    }
    g_Battle.target_record->target_flags = 1;
}

/* Takes a fifth of the target's AP and gives it to the active battler. */
/* func_8009E500 */
MATCH void Battle_DrainAP(void) {
    s16 gained;

    if (!(Battle_PickAbility(g_Battle.active_battler, g_Battle.target) & BYTE_MASK)) {
        if (BATTLER_IS_PLAYER(g_Battle.target)) {
            if (g_Game.members[g_Battle.target].u.turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
                g_Battle.target_record->ap_change = 0;
            } else {
                g_Battle.target_record->ap_change = g_Game.members[g_Battle.target].chr.ap / 5;
            }
        } else if (ENEMY_COMBATANT(g_Battle.target).turn.damage_flags.value & BATTLER_DAMAGE_IMMUNE) {
            g_Battle.target_record->ap_change = 0;
        } else {
            g_Battle.target_record->ap_change = ENEMY_COMBATANT(g_Battle.target).ap / 5;
        }
        g_Battle.action->drain_flags         = 2;
        g_Battle.target_record->target_flags = 2;
        if (g_Battle.active_battler < 3) {
            if (g_Game.members[g_Battle.active_battler].chr.stats.max_ap <
                g_Game.members[g_Battle.active_battler].chr.ap + g_Battle.target_record->ap_change) {
                g_Battle.action->drain_flags |= 8;
            }
            gained = Char_AddPoints(&g_Game.members[g_Battle.active_battler].chr.ap,
                                    g_Game.members[g_Battle.active_battler].chr.stats.max_ap,
                                    g_Battle.target_record->ap_change);
        } else {
            if (ENEMY_COMBATANT(g_Battle.active_battler).stats.max_ap <
                ENEMY_COMBATANT(g_Battle.active_battler).ap + g_Battle.target_record->ap_change) {
                g_Battle.action->drain_flags |= 8;
            }
            gained = Char_AddPoints(&ENEMY_COMBATANT(g_Battle.active_battler).ap,
                                    ENEMY_COMBATANT(g_Battle.active_battler).stats.max_ap,
                                    g_Battle.target_record->ap_change);
        }
        Battle_QueueActionEffect(-gained, g_BattleActiveBattler_nv);
        g_Battle.action->drain_flags = 0;
        return;
    }
    g_Battle.target_record->target_flags = 2;
}

/* @calls Battle_ApplyStatChange with argument 1
 */
/* func_8009E7C4 */
MATCH static void Battle_ChangeDefense(void) {
    Battle_ApplyStatChange(1);
}

/* @calls Battle_ApplyStatChange with argument 2
 */
/* func_8009E7E4 */
MATCH static void Battle_ChangeAgility(void) {
    Battle_ApplyStatChange(2);
}

/* @calls Battle_InflictStatus with argument 0x40
 */
/* func_8009E804 */
MATCH static void Battle_InflictSleep(void) {
    Battle_InflictStatus(STATUS_SLEEPING);
}

/* @calls Battle_InflictStatus with argument 0x20
 */
/* func_8009E824 */
MATCH static void Battle_InflictConfusion(void) {
    Battle_InflictStatus(STATUS_CONFUSED);
}

/* Base halfwords, one u16 per 0x140-byte player row. */
/* Value halfwords, one u16 per 0x140-byte player row. */

/* func_8009E844 */
MATCH static void Battle_ReviveQuarterHP(void) {
    volatile u8* slot;
    u8           battler;
    u16          base;

    slot    = &g_Battle.target;
    battler = LOBU(*slot);
    if (BATTLER_IS_PLAYER(battler)) {
        base = g_Game.members[battler].chr.status;
        if ((RANDOM_MASK(3) != 0) && ((base & 0x4000) != 0)) {
            battler = LOBU(*slot);
            if (BATTLER_IS_PLAYER(battler)) {
                g_Battle.target_record->hp_change = (-g_Game.members[battler].chr.stats.max_hp >> 2);
                g_Battle.living_party_count++;
            } else {
                g_Battle.target_record->hp_change = (-ENEMY_COMBATANT(battler).stats.max_hp >> 2);
                g_Battle.living_enemy_count++;
            }
            Battle_CureStatus(g_Battle.target, STATUS_KO);
            return;
        }
        g_Battle.target_record->target_flags = 1;
    }
}

/* Battler status words, one u16 per 0x140-byte player row. */

/* func_8009E98C */
MATCH static void Battle_ReviveFullHP(void) {
    volatile u8* state;
    s32          battler;
    s32          selection;

    state   = &g_Battle.target;
    battler = LOBU(*state);
    if (battler < 3u) {
        if (HAS_STATUS(g_Game.members[battler], STATUS_KO)) {
            selection                         = -10000;
            g_Battle.target_record->hp_change = selection;
            /* FAKE: retail schedules the call arguments after the count store. */
            do {
                g_BattleLivingPartyCount += 1;
            } while (0);
            Battle_CureStatus(*state, STATUS_KO);
            return;
        }
        g_Battle.target_record->hp_change = 0;
    }
}

/* D_800B45E0 */
static u8 g_BattleItemEffectIds[BATTLE_ITEM_EFFECT_ID_COUNT] = {
    0x00, 0x08, 0x08, 0x09, 0x0A, 0x0B, 0x0A, 0x14, 0x15, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x54,
    0x2C, 0x2D, 0x2E, 0x7B, 0x00, 0x31, 0x32, 0x33, 0x34, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x61, 0x5F, 0x00, 0x55, 0x0C, 0x00, 0x00, 0x0A, 0x08, 0x55, 0x76, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4D, 0x08, 0x34, 0x09, 0x50, 0x2C, 0x4E, 0x7D,
    0x4E, 0x4F, 0x4D, 0x08, 0x0D, 0x50, 0x4E, 0x14, 0x7D, 0x52, 0x53, 0x4F, 0x54, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x55, 0x00, 0x00, 0x00, 0x0A, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_800B4640 */
static u8 g_BattleWeaponEffectIds[BATTLE_WEAPON_EFFECT_ID_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x36,
    0x00, 0x00, 0x00, 0x37, 0x00, 0x2E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x38, 0x34, 0x39, 0x00,
    0x3A, 0x3B, 0x1C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x3C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_800B469C */
static u8 g_BattleArmorEffectIds[BATTLE_ARMOR_EFFECT_ID_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3D, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_800B46E4 */
static u8 g_BattleAccessoryEffectIds[BATTLE_ACCESSORY_EFFECT_ID_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
/* D_800B470C */
u8* g_BattleCategoryEffectIds[ITEM_STANDARD_CATEGORY_COUNT] = {g_BattleItemEffectIds, g_BattleWeaponEffectIds,
                                                               g_BattleArmorEffectIds, g_BattleAccessoryEffectIds};
/* D_800B471C */
PORT(const)
Callback g_BattleItemEffects[BATTLE_ITEM_EFFECT_COUNT]              = {Battle_DealNoDamage,
                                                                       Battle_CastNueStomp,
                                                                       Battle_CastThunderStrike,
                                                                       Battle_CastBoneDart,
                                                                       Battle_ApplyAbilityDamage,
                                                                       Battle_CurePoison,
                                                                       Battle_CastWhelpBreath,
                                                                       Battle_ApplyHeal,
                                                                       Battle_Heal20HP,
                                                                       Battle_Heal40HP,
                                                                       Battle_Heal100HP,
                                                                       Battle_HealFullHP,
                                                                       Battle_CureStatusChance,
                                                                       Battle_ItemCurePoison,
                                                                       Battle_CureBlindness,
                                                                       Battle_CurePetrification,
                                                                       Battle_CureAilments,
                                                                       Battle_ReviveOneHP,
                                                                       Battle_CastChlorine,
                                                                       Battle_ChangePower,
                                                                       Battle_Heal20AP,
                                                                       Battle_Heal100AP,
                                                                       Battle_DrainHP,
                                                                       Battle_DrainAP,
                                                                       Battle_ChangeDefense,
                                                                       Battle_ChangeAgility,
                                                                       Battle_InflictSleep,
                                                                       Battle_InflictConfusion,
                                                                       Battle_ReviveQuarterHP,
                                                                       Battle_ReviveFullHP,
                                                                       Battle_CastBlind,
                                                                       Battle_DealHalfWeaponDamage,
                                                                       Battle_CastSnap,
                                                                       Battle_CastAirRaid,
                                                                       Battle_CastShadowwalk,
                                                                       Battle_CastCharge,
                                                                       Battle_CastChill,
                                                                       Battle_ChangeIntelligence,
                                                                       Battle_CastRiskyBlow,
                                                                       Battle_DealActionElementDamage,
                                                                       Battle_CastMindSword,
                                                                       Battle_CastFlyingKick,
                                                                       Battle_CastAura,
                                                                       Battle_InflictSilence,
                                                                       Battle_CastQuake,
                                                                       Battle_CastTyphoon,
                                                                       Battle_CastLightning,
                                                                       Battle_HalveDamage,
                                                                       Battle_CastMight,
                                                                       Battle_CastInferno,
                                                                       Battle_CastBlizzard,
                                                                       Battle_CastSirocco,
                                                                       Battle_CastFlare,
                                                                       Battle_CastProtect,
                                                                       Battle_CastWeaken,
                                                                       Battle_CastFireblast,
                                                                       Battle_CastCyclone,
                                                                       Battle_CastSilence,
                                                                       Battle_CastJolt,
                                                                       Battle_CastHeal,
                                                                       Battle_CastSimoon,
                                                                       Battle_CastBarrier,
                                                                       Battle_CastBonebreak,
                                                                       Battle_DealQuarterWeaponDamage,
                                                                       Battle_ThirdHPDamage,
                                                                       Battle_FullHPDamage,
                                                                       Battle_HalfHPDamage,
                                                                       Battle_InflictParalysis,
                                                                       Battle_CastFrostStrike,
                                                                       Battle_InflictBlindness,
                                                                       Battle_InflictPoison,
                                                                       Battle_CastHowling,
                                                                       Battle_CastRest,
                                                                       Battle_DealMultiHitDamage,
                                                                       Battle_CastInfluence,
                                                                       Battle_CastWeretiger,
                                                                       Battle_CastSnooze,
                                                                       Battle_Heal1HP,
                                                                       Battle_Heal80HP,
                                                                       Battle_Heal240HP,
                                                                       Battle_Heal5AP,
                                                                       Battle_Heal40AP,
                                                                       Battle_UseAngler,
                                                                       Battle_CastMyollnir,
                                                                       Battle_FullRestore,
                                                                       Battle_Heal5HP,
                                                                       Battle_DoNothing,
                                                                       Battle_CastCharm,
                                                                       Battle_CastBackhand,
                                                                       Battle_CastTsunami,
                                                                       Battle_CastOvum,
                                                                       Battle_InflictInstantDeath,
                                                                       Battle_CastJump,
                                                                       Battle_CastDouse,
                                                                       Battle_CastTarget,
                                                                       Battle_DoubleRewards,
                                                                       Battle_CastIntimidate,
                                                                       Battle_StopTurns,
                                                                       Battle_CastWardOfLight,
                                                                       Battle_CastTimedBlow,
                                                                       Battle_CastSacrifice,
                                                                       Battle_CastCure,
                                                                       Battle_CastTransfer,
                                                                       Battle_CastSuperCombo,
                                                                       Battle_CastMagicBall,
                                                                       Battle_CastBoneDance,
                                                                       Battle_CastDisembowel,
                                                                       Battle_GrantReprisal,
                                                                       Battle_CastFocus,
                                                                       Battle_CastMeditation,
                                                                       Battle_GrantAlwaysHits,
                                                                       Battle_CastSanctuary,
                                                                       Battle_CastTornado,
                                                                       Battle_GrantDamageImmunity,
                                                                       Battle_CastDepress,
                                                                       Battle_CastKyrie,
                                                                       Battle_CastFullHPBreath,
                                                                       Battle_CastMonopolize,
                                                                       Battle_UseMandrake,
                                                                       Battle_CastLastResort,
                                                                       Battle_CastGloom,
                                                                       Battle_CastBerserk,
                                                                       Battle_CastVenom,
                                                                       Battle_CastDeath,
                                                                       Battle_CastDragonBreath,
                                                                       Battle_InflictInkBlindness,
                                                                       Battle_LeechPowerDrain,
                                                                       Battle_CastDemonbane,
                                                                       Battle_CastParalyzer,
                                                                       Battle_CastNoting};
/* D_800B4924 */
s8       g_BattleSuperComboWeights[BATTLE_SUPER_COMBO_WEIGHT_COUNT] = {
    0x05, 0x05, 0x05, 0x04, 0x04, 0x04, 0x03, 0x03,
};

#ifdef BOF3_GODOT_ONLINE
/* Classify recovery by the original effect dispatcher, including learned
 * skill aliases and consumable/equipment aliases. The native ability/item
 * tables can permit either-side targeting, but ONLINE recovery defaults to
 * the caster unless a friendly actor is explicitly focused. */
int OnlineRt_NativeRecoveryKind(unsigned action_type,unsigned id) {
    Callback effect;
    unsigned index;
    if(action_type==BATTLE_ACTION_ABILITY) {
        if(id>=ABILITY_COUNT)return 0;
        index=g_BattleAbilityEffectIds[id];
    }else if(action_type==BATTLE_ACTION_ITEM) {
        static const unsigned sizes[4]={ITEM_COUNT,WEAPON_COUNT,ARMOR_COUNT,ACCESSORY_COUNT};
        if((id>>8)>=4||(id&255u)>=sizes[id>>8])return 0;
        index=g_BattleCategoryEffectIds[id>>8][id&255u];
    }else return 0;
    if(index>=BATTLE_ITEM_EFFECT_COUNT)return 0;
    effect=g_BattleItemEffects[index];
    if(effect==Battle_ReviveOneHP||effect==Battle_ReviveQuarterHP||effect==Battle_ReviveFullHP)return 2;
    if(effect==Battle_ApplyHeal||effect==Battle_Heal20HP||effect==Battle_Heal40HP||
       effect==Battle_Heal100HP||effect==Battle_HealFullHP||effect==Battle_CastHeal||
       effect==Battle_Heal1HP||effect==Battle_Heal5HP||effect==Battle_Heal80HP||effect==Battle_Heal240HP||
       effect==Battle_Heal5AP||effect==Battle_Heal20AP||effect==Battle_Heal40AP||effect==Battle_Heal100AP||
       effect==Battle_FullRestore||effect==Battle_CurePoison||effect==Battle_ItemCurePoison||
       effect==Battle_CureBlindness||effect==Battle_CurePetrification||effect==Battle_CureAilments||
       effect==Battle_CureStatusChance||effect==Battle_CastCure||effect==Battle_CastRest)return 1;
    return 0;
}
#endif
