/* The enemy actors: scripts, target choice and actions. */
#include "battle_03.h"

static void Battle_ChooseEnemyTarget(u8 enemy_index);
static u8   Battle_PickEnemyTarget(u8 enemy_index);
static u8   Battle_PickRandomTarget(u8 excluded_slot);
static u8   Battle_PickFormationTarget(void);
static u8   Battle_PickRandomUnlessAlone(u8 slot_offset);
static u8   Battle_PickWeakestPartySlot(u8 slot_offset);
static u8   Battle_PickFormationOrRandom(u8 slot_offset);
static u8   Battle_PickLowestHPTarget(void);
static u8   Battle_CanEnemyReprisal(void);
static void Battle_EnemyResetWhenEffectPlaying(void);

/* func_801E2170 */
MATCH void Battle_UpdateEnemies(void) {
    EnemyBattler* enemy;
    u8            i;

    for (i = 0; i < ENCOUNTER_ENEMY_COUNT; i++) {
        if (g_BattleEnemyBattlers[i].header.flags != 0u) {
            enemy = &g_BattleEnemyBattlers[i];
            SELF_SET(enemy);
            g_BattleCurrentEnemy = enemy;
            if (BATTLE_IS_SCRIPTED()) {
                if (enemy->header.mode != BATTLE_ENEMY_MODE_INIT) {
                    enemy->script_handler(BOSS_SCRIPT_TICK);
                }
                /* Native builds skip the empty scripted-enemy slot instead of calling through NULL. */
                PORT(if (g_BattleCurrentEnemy->voice_bank_offset != 0))
                g_BattleEnemyAIHandlers[g_BattleCurrentEnemy->voice_bank_offset]();
            } else {
                g_BattleUpdateEnemiesHandlers[enemy->voice_bank_offset]();
            }
        }
    }
}

/* func_801E2284 */
MATCH void Battle_UpdateEnemyActors(void) {
    EnemyBattler* enemy;
    u8            i;

    for (i = 0; i < ENCOUNTER_ENEMY_COUNT; i++) {
        if (g_BattleEnemyBattlers[i].header.flags != 0u) {
            enemy = &g_BattleEnemyBattlers[i];
            SELF_SET(enemy);
            g_BattleCurrentEnemy = enemy;
            Area_AddGridActor();
        }
    }
}

#define ENEMY_SCRIPT_PTR(i) (g_BattleCurrentEnemy->script + (i))

static inline u32 Battle_RequestFacingScript(u32 script_index, u32 side) {
    u8 index = script_index & BYTE_MASK;

    /* Adding side to index swaps the addu operands at +0x11C in Battle_RequestEnemyScript. */
    Script_Request(ENEMY_SCRIPT_PTR(index)[side] & 0x7F);
    return ENEMY_SCRIPT_PTR(index)[side] & 0x80;
}

/* func_801E2314 */
MATCH void Battle_RequestEnemyScript(u32 script_index) {
    switch (SELF(PartyMember)->facing) {
        case 0:
            if (Battle_RequestFacingScript(script_index, 0)) {
                SELF(PartyMember)->mirror = 1;
            } else {
                SELF(PartyMember)->mirror = 0;
            }
            break;
        case 1:
            if (Battle_RequestFacingScript(script_index, 0)) {
                SELF(PartyMember)->mirror = 0;
            } else {
                SELF(PartyMember)->mirror = 1;
            }
            break;
        case 2:
            if (Battle_RequestFacingScript(script_index, 1)) {
                SELF(PartyMember)->mirror = 1;
            } else {
                SELF(PartyMember)->mirror = 0;
            }
            break;
        case 3:
            if (Battle_RequestFacingScript(script_index, 1)) {
                SELF(PartyMember)->mirror = 0;
            } else {
                SELF(PartyMember)->mirror = 1;
            }
            break;
    }
}

/* func_801E24F8 */
MATCH void Battle_RequestScriptAsEnemyActor(u32 enemy_index, u32 script_index) {
    PartyMember*  saved_work;
    EnemyBattler* saved_enemy;
    EnemyBattler* enemy;

    saved_work  = SELF(PartyMember);
    saved_enemy = g_BattleCurrentEnemy;
    enemy       = &ENEMY_COMBATANT(enemy_index & BYTE_MASK);
    SELF_SET(enemy);
    g_BattleCurrentEnemy = enemy;
    Battle_RequestEnemyScript(script_index & BYTE_MASK);
    SELF_SET(saved_work);
    g_BattleCurrentEnemy = saved_enemy;
}

/* func_801E257C */
MATCH void Battle_RequestScriptForEnemy(u32 enemy_index, u32 script_index) {
    EnemyBattler* saved;

    saved                = g_BattleCurrentEnemy;
    g_BattleCurrentEnemy = &ENEMY_COMBATANT(enemy_index & BYTE_MASK);
    Battle_RequestEnemyScript(script_index & BYTE_MASK);
    g_BattleCurrentEnemy = saved;
}

/* Advances the active enemy battler's AI state: rolls the next state from its behavior row, gates it on
 * health and flags, then dispatches the state update and records it.
 */
/* func_801E25E0 */
MATCH void Battle_ChooseEnemyAction(u8 battler) {
    EnemyBattler* enemy;

    g_Battle.action_type =
        (g_BattleAIActionSlots[g_BattleEnemyBattlers[battler].choice_ai] >> (RANDOM_MASK(3) * 2)) & 3;
    if ((g_Battle.flags & BATTLE_STATE_INFLUENCE) && g_BattleEnemyBattlers[battler].stats.intelligence < 2) {
        g_Battle.action_type = BATTLE_AI_ACTION_ATTACK;
    }
    switch (g_Battle.action_type) {
        case BATTLE_AI_ACTION_ATTACK:
            g_Battle.action_type = BATTLE_ACTION_ATTACK;
            break;
        case BATTLE_AI_ACTION_DEFEND:
            if (g_BattleEnemyBattlers[battler].event_flags & ENEMY_EVENT_DEFEND) {
                g_Battle.action_type = BATTLE_ACTION_DEFEND;
                g_BattleEnemyBattlers[battler].turn.damage_flags.value |= BATTLER_DAMAGE_DEFENDING;
            } else {
                g_Battle.action_type = BATTLE_ACTION_ATTACK;
            }
            break;
        case BATTLE_AI_ACTION_ESCAPE:
            if (g_BattleEnemyBattlers[battler].event_flags & ENEMY_EVENT_ESCAPE) {
                g_Battle.action_type = BATTLE_ACTION_ESCAPE;
            } else {
                g_Battle.action_type = BATTLE_ACTION_ATTACK;
            }
            break;
        case BATTLE_AI_ACTION_ABILITY:
            if (g_BattleEnemyBattlers[battler].event_flags & ENEMY_EVENT_ABILITY) {
                g_Battle.action_type                           = BATTLE_ACTION_ABILITY;
                g_BattleEnemyBattlers[battler].turn.command.id = g_BattleEnemyBattlers[battler].skills[RANDOM_MASK(7)];
            } else {
                g_Battle.action_type = BATTLE_ACTION_ATTACK;
            }
            break;
    }
    if ((g_BattleEnemyBattlers[battler].status & STATUS_CONFUSED) ||
        (g_BattleEnemyBattlers[battler].turn.action_flags.value & BATTLER_ACTION_CHARGING)) {
        g_Battle.action_type = BATTLE_ACTION_ATTACK;
        if (Battle_CheckInfluenceTarget(battler + 3)) {
            Battle_ChooseEnemyTarget(battler);
        }
    } else if (Battle_CheckInfluenceTarget(battler + 3)) {
        g_Battle.target_selector = Battle_PickEnemyTarget(battler);
    }
    if (BATTLE_IS_SCRIPTED()) {
        enemy                = &g_BattleEnemyBattlers[battler];
        g_BattleCurrentEnemy = enemy;
        SELF_SET(enemy);
        enemy->script_handler(BOSS_SCRIPT_CHOOSE);
    }
    if (g_Battle.target_selector == GAME_NONE) {
        g_Battle.action_type                             = BATTLE_ACTION_NONE;
        g_BattleEnemyBattlers[battler].turn.command.type = BATTLE_COMMAND_EXAMINE;
    } else {
        g_BattleEnemyBattlers[battler].turn.command.type = g_Battle.action_type;
    }
}

/* func_801E2948 */
MATCH static void Battle_ChooseEnemyTarget(u8 enemy_index) {
    if (!((RANDOM_MASK(7) < 3) || (g_Battle.living_enemy_count == 1u))) {
        g_Battle.target_selector = Battle_PickRandomTarget((enemy_index + 3));
    } else {
        g_Battle.target_selector = Battle_PickFormationTarget();
    }
}

#include "overlays/battle/battle/Battle_PickRandomTarget.h"

/* picks the auto-target result byte for one enemy slot: dispatches on the global battle mode byte (1 =
 * enemy-state helper, 4 = decide from enemy targeting flags, otherwise read the preset table entry directly).
 */
/* func_801E2A88 */
MATCH static u8 Battle_PickEnemyTarget(u8 enemy_index) {
    u16 flags;
    u8  targeting_flags;
    u8  index;
    u8  picked;

    index = enemy_index;
    switch (g_Battle.action_type) {
        case BATTLE_ACTION_ATTACK:
            if (g_BattleEnemyBattlers[index].event_flags & 1) {
                picked = Battle_PickRandomUnlessAlone(index);
                if (picked == GAME_NONE) {
                    return Battle_PickFormationTarget();
                }
                return picked;
            }
            if (g_BattleEnemyBattlers[index].event_flags & 0x10) {
                return Battle_PickWeakestPartySlot(index);
            }
            return Battle_PickFormationTarget();
        case BATTLE_ACTION_ABILITY:
            targeting_flags = g_Abilities[g_BattleEnemyBattlers[index].turn.command.id].targeting_flags;
            flags           = g_BattleEnemyBattlers[index].event_flags;
            if (flags & 1) {
                if (targeting_flags & ABILITY_TARGET_FLAG_ALL) {
                    if (targeting_flags & ABILITY_TARGET_FLAG_BOTH_SIDES) {
                        if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
                            return 0xC0;
                        }
                    }
                    if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                        return 0x40;
                    }
                    return 0x80;
                }
                if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
                    return index + 3;
                }
                if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                    return Battle_PickFormationOrRandom(index);
                }
                if (flags & 0x10) {
                    return Battle_PickWeakestPartySlot(index);
                }
                return Battle_PickFormationTarget();
            }
            if (targeting_flags & ABILITY_TARGET_FLAG_ALL) {
                if (targeting_flags & ABILITY_TARGET_FLAG_BOTH_SIDES) {
                    if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
                        return 0xC0;
                    }
                }
                if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                    return 0x80;
                }
                return 0x40;
            }
            if (!(targeting_flags & ABILITY_TARGET_FLAG_SELECT)) {
                return index + 3;
            }
            if (targeting_flags & ABILITY_TARGET_FLAG_OPPONENT) {
                if (flags & 0x10) {
                    return Battle_PickWeakestPartySlot(index);
                }
                return Battle_PickFormationTarget();
            }
            return Battle_PickLowestHPTarget();
        default:
            return g_BattleEnemyBattlers[enemy_index].slot;
    }
}

/* func_801E2CA4 */
MATCH static u8 Battle_PickLowestHPTarget(void) {
    u8  best_slot;
    u16 best_hp;
    u8  slot;
    u16 hp;

    best_slot = 0u;
    best_hp   = 0xFFFFu;
    for (slot = 3u; slot < 11u; slot++) {
        if (Battle_SlotIsBlocked(slot) == 0u) {
            hp = ENEMY_COMBATANT(slot).hp;
            if (hp < best_hp) {
                best_hp   = hp;
                best_slot = slot;
            }
        }
    }

    return best_slot;
}

/* func_801E2D4C */
MATCH static u8 Battle_PickFormationOrRandom(u8 slot_offset) {
    u8 slot;

    if (g_Battle.living_enemy_count == 1u) {
        slot = Battle_PickFormationTarget();
    } else {
        slot = Battle_PickRandomTarget((slot_offset + 3));
    }

    return slot;
}

/* func_801E2D90 */
MATCH static u8 Battle_PickWeakestPartySlot(u8 slot_offset) {
    u8  best_slot;
    u16 best_hp;
    u8  slot;
    u16 hp;

    best_slot = 0u;
    best_hp   = 10000u;
    for (slot = 0u; slot < BATTLE_PARTY_CHARACTERS_COUNT; slot++) {
        if (Battle_SlotIsBlocked(slot) == 0u) {
            hp = g_Game.members[slot].chr.hp;
            if (hp < best_hp) {
                best_hp   = hp;
                best_slot = slot;
            }
        }
    }

    return best_slot;
}

/* The battler counts the two weight tables are sized for. */
#define BATTLE_TWO_TARGET_COUNT   2
#define BATTLE_THREE_TARGET_COUNT 3

/* Picks a random live target slot weighted by the formation table. */
/* func_801E2E30 */
MATCH static u8 Battle_PickFormationTarget(void) {
    u8 total   = 0;
    u8 running = 0;
    u8 index;
    u8 pick;

    PORT(if (g_Battle.party_count == BATTLE_TWO_TARGET_COUNT || g_Battle.party_count == BATTLE_THREE_TARGET_COUNT) {
        u8 party_limit     = g_Battle.party_count;
        u8 formation_limit = party_limit == BATTLE_TWO_TARGET_COUNT ? ARRAY_COUNT(s_BattlePartialPartyTargetWeights)
                                                                    : ARRAY_COUNT(s_BattleFullPartyTargetWeights);
        if (g_SaveData.party.formation >= formation_limit) {
            for (index = 0; index < party_limit; index++) {
                if (!Battle_SlotIsBlocked(index)) {
                    total++;
                }
            }
            if (total == 0) {
                return GAME_NONE;
            }
            pick = RANDOM_MOD(total);
            for (index = 0; index < party_limit; index++) {
                if (Battle_SlotIsBlocked(index)) {
                    continue;
                }
                running++;
                if (pick < running) {
                    return index;
                }
            }
            return GAME_NONE;
        }
    })
    switch (g_Battle.party_count) {
        default:
            return 0;
        case 1:
            return 0;
        case BATTLE_TWO_TARGET_COUNT:
            for (index = 0; index < BATTLE_TWO_TARGET_COUNT; index++) {
                if (!Battle_SlotIsBlocked(index)) {
                    total += s_BattlePartialPartyTargetWeights[g_SaveData.party.formation][index];
                }
            }
            PORT(if (total == 0) { return GAME_NONE; })
            pick = RANDOM_MOD(total);
            for (index = 0; index < BATTLE_TWO_TARGET_COUNT; index++) {
                if (Battle_SlotIsBlocked(index)) {
                    continue;
                }
                running += s_BattlePartialPartyTargetWeights[g_SaveData.party.formation][index];
                if (pick < running) {
                    return index;
                }
            }
            return index;
        case BATTLE_THREE_TARGET_COUNT:
            for (index = 0; index < BATTLE_THREE_TARGET_COUNT; index++) {
                if (!Battle_SlotIsBlocked(index)) {
                    total += s_BattleFullPartyTargetWeights[g_SaveData.party.formation][index];
                }
            }
            PORT(if (total == 0) { return GAME_NONE; })
            pick = RANDOM_MOD(total);
            for (index = 0; index < BATTLE_THREE_TARGET_COUNT; index++) {
                if (Battle_SlotIsBlocked(index)) {
                    continue;
                }
                running += s_BattleFullPartyTargetWeights[g_SaveData.party.formation][index];
                if (pick < running) {
                    return index;
                }
            }
            return index;
    }
}

/* func_801E30B8 */
MATCH static u8 Battle_PickRandomUnlessAlone(u8 slot_offset) {
    if (g_Battle.living_enemy_count != 1u) {
        return Battle_PickRandomTarget((slot_offset + 3));
    }

    return 0xFF;
}

/* Sharing the animation gate adds a jump and changes the branch at +0x1C in both routines. */
/* func_801E30F8 */
MATCH u8 Battle_IsEnemyBlocked(void) {
    EnemyBattler* enemy = g_BattleCurrentEnemy;

    if ((enemy->status & (STATUS_PARALYZED | STATUS_SLEEPING)) != 0u) {
        return 1u;
    }

    if ((g_Battle.action_lock != 0u) && ((enemy->turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u)) {
        return 1u;
    }

    return Script_AnimStepLoop();
}

/* func_801E3160 */
MATCH u8 Battle_IsEnemyBlockedOnce(void) {
    EnemyBattler* enemy = g_BattleCurrentEnemy;

    if ((enemy->status & (STATUS_PARALYZED | STATUS_SLEEPING)) != 0u) {
        return 1u;
    }

    if ((g_Battle.action_lock != 0u) && ((enemy->turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u)) {
        return 1u;
    }

    return Script_AnimStepOnce();
}

/* func_801E31C8 */
MATCH void Battle_DispatchEnemyMode(void) {
    g_BattleEnemyModeHandlers[SELF(PartyMember)->header.mode]();
}

/* func_801E320C */
MATCH void Battle_EnemyModeInit(void) {
    g_BattleCurrentEnemy->script = g_BattleDesertScript;
    g_Battle.choose_ending_hook  = Battle_RunDesertDefeat;
    g_Battle.end_hook            = Battle_EndDesertDefeat;
    Battle_RequestEnemyScript(0);
    SELF(PartyMember)->header.flags |= ACTOR_FLAG_HIDDEN;
    Battle_StartStatusFade(g_BattleCurrentEnemy->status);
    SELF(PartyMember)->header.mode += 1;
}

/* func_801E32AC */
MATCH void Battle_EnemyRunEntrance(void) {
    g_BattleEnemyEntranceStepHandlers[SELF(PartyMember)->header.step]();
}

/* func_801E32F0 */
MATCH void Battle_EnemyRunAppear(void) {
    g_BattleEnemyAppearStepHandlers[SELF(PartyMember)->sub.sub_step]();
}

/* clears local work flag 0x40, selects enemy mode 0, then resets the
 * local work timers and counters and enters substate 1.
 */
/* func_801E3334 */
MATCH void Battle_EnemyStartAppear(void) {
    PartyMember* member;

    SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_HIDDEN;
    Battle_RequestEnemyScript(0);
    member               = SELF(PartyMember);
    member->scale_flag   = 2u;
    member               = SELF(PartyMember);
    member->vars[3]      = 0x666u;
    member->scale.y      = 0u;
    member->scale.x      = 0u;
    member->vars[0]      = 0u;
    member->sub.sub_step = 1u;
}

/* integrates the local work velocity into its position fields, or
 * resets the local step when the position passes 0xFFFF, then refreshes the
 * battle update.
 */
/* func_801E3398 */
MATCH void Battle_EnemyGrowIn(void) {
    PartyMember* member;

    member = SELF(PartyMember);
    if ((s32)member->scale.x < COORD_ONE) {
        member->scale.x += member->vars[0];
        member->scale.y += member->vars[0];
        member->vars[0] += member->vars[3];
    } else {
        member->scale_flag              = 0;
        SELF(PartyMember)->header.mode  = BATTLE_ENEMY_MODE_IDLE;
        SELF(PartyMember)->header.step  = 0;
        SELF(PartyMember)->sub.sub_step = 0;
    }
    Battle_IsEnemyBlocked();
}

/* func_801E3438 */
MATCH void Battle_EnemyRunEntryStep(void) {
    g_BattleEnemyEntryMoveStepHandlers[SELF(PartyMember)->sub.sub_step]();
}

/* func_801E347C */
MATCH void Battle_EnemyStartEntryMove(void) {
    PartyMember* work;
    s32          start_y;
    s32          start_x;

    work = SELF(PartyMember);
    work->header.flags &= ~ACTOR_FLAG_HIDDEN;
    Battle_RequestEnemyScript(0);
    start_x                    = SELF(PartyMember)->pos.x.fixed;
    start_y                    = SELF(PartyMember)->pos.y.fixed;
    SELF(PartyMember)->vars[0] = 8 * COORD_ONE;
    SELF(PartyMember)->vars[1] = 0;
    SELF(PartyMember)->vars[3] = start_x;
    work                       = SELF(PartyMember);
    work->vars[4]              = start_y;
    Effect_RotatePosition(work);
    {
        s32 dx;
        s32 dy;
        s32 depth;

        depth                      = SELF(PartyMember)->pos.x.fixed;
        dx                         = SELF(PartyMember)->vars[0];
        dy                         = SELF(PartyMember)->vars[1];
        SELF(PartyMember)->vars[0] = COORD_ONE / 2;
        SELF(PartyMember)->vars[1] = 0;
        depth -= dx;
        /* Without volatile the intermediate x store at +0x78 disappears. */
        SELF(volatile PartyMember)->pos.x.fixed = depth;
        depth -= dy;
        work              = SELF(PartyMember);
        work->pos.x.fixed = depth;
        Effect_RotatePosition(work);
    }
    work              = SELF(PartyMember);
    work->header.step = work->header.step + 1;
}

/* func_801E352C */
MATCH void Battle_EnemyRunEntryMove(void) {
    PartyMember* member;
    PartyMember* work2;
    s32          y;
    s16          value;

    Battle_IsEnemyBlocked();
    member = SELF(PartyMember);
    member->pos.x.fixed += member->vars[0];
    y                       = member->pos.y.fixed + member->vars[1];
    member->pos.y.fixed     = y;
    value                   = Area_HeightSample(member->pos.x.fixed, y);
    work2                   = SELF(PartyMember);
    COORD_INT(work2->pos.z) = value;
    if (work2->pos.x.fixed == work2->vars[3]) {
        if (work2->pos.y.fixed == work2->vars[4]) {
            work2->header.mode              = BATTLE_ENEMY_MODE_IDLE;
            SELF(PartyMember)->header.step  = 0;
            SELF(PartyMember)->sub.sub_step = 0;
        }
    }
}

/* func_801E35D8 */
MATCH void Battle_EnemyRequestStance(void) {
    EnemyBattler* enemy;

    enemy = g_BattleCurrentEnemy;
    if ((enemy->turn.damage_flags.value & BATTLER_DAMAGE_DEFENDING) != 0u) {
        Battle_RequestEnemyScript(8);
    } else {
        Battle_RequestEnemyScript(0);
    }
    Battle_IsEnemyBlocked();
    SELF(PartyMember)->header.mode += 1;
}

/* runs the work area's step handler (g_BattleEnemyMode3StepHandlers[unk_02]); while bit 0x20 of the enemy's reach is set it
 * steps the active queued slot's signed level (flipping at 12 and -12) and sets the area's unk_34 or unk_38 from the
 * slot word plus level << 9; calls Battle_IsEnemyBlocked unless bit 0x1000 of unk_100 is set.
 */
/* func_801E3638 */
MATCH void Battle_EnemyUpdateIdle(void) {
    PartyMember* work;

    g_BattleEnemyMode3StepHandlers[SELF(PartyMember)->header.step]();
    if (g_BattleCurrentEnemy->status & STATUS_CONFUSED) {
        if (g_BattleCurrentEnemy->turn.damage_flags.value & BATTLER_DAMAGE_UNK_11) {
            if (++g_BattleEffects[SELF(PartyMember)->slot].arg.sway >= 12) {
                g_BattleCurrentEnemy->turn.damage_flags.value ^= 0x800;
            }
        } else {
            if (--g_BattleEffects[SELF(PartyMember)->slot].arg.sway < -11) {
                g_BattleCurrentEnemy->turn.damage_flags.value ^= 0x800;
            }
        }
        work = SELF(PartyMember);
        if (work->facing == FACING_UP || work->facing == FACING_RIGHT) {
            work->pos.x.fixed = g_BattleEffects[work->slot].pos.x.fixed + (g_BattleEffects[work->slot].arg.sway << 9);
        } else {
            work->pos.y.fixed = g_BattleEffects[work->slot].pos.y.fixed + (g_BattleEffects[work->slot].arg.sway << 9);
        }
    }
    if (!(g_BattleCurrentEnemy->turn.damage_flags.value & BATTLER_DAMAGE_SKIP_ACTION_STEP)) {
        Battle_IsEnemyBlocked();
    }
}

/* func_801E383C */
MATCH void Battle_EnemyStartTargetFlash(void) {
    u8 target;

    if (g_Battle.selection_latch != 0) {
        target = g_BattleActorTurn->command.target;
        if ((target == SELF(PartyMember)->slot) || (target & BATTLE_TARGET_ENEMY_SIDE)) {
            SELF(PartyMember)->fade.slot   = GFX_PaletteAllocFade(SELF(void), 0, 0, 0, 0);
            SELF(PartyMember)->header.step = 1;
        }
    }
}

/* func_801E38C0 */
MATCH void Battle_EnemyRunTargetFlash(void) {
    u8           slot  = SELF(PartyMember)->fade.slot;
    PaletteFade* entry = &g_PaletteFades[slot];
    u8           blink = g_Battle.blink;
    u8           value;

    entry->offset.b               = blink;
    entry->offset.g               = blink;
    /* Using entry for red too changes the slot load from v0 to v1 at +0x10. */
    g_PaletteFades[slot].offset.r = blink;
    if ((g_Battle.selection_latch == 0) || (((value = g_BattleActorTurn->command.target) != SELF(PartyMember)->slot) &&
                                            ((value & BATTLE_TARGET_ENEMY_SIDE) == 0))) {
        GFX_PaletteFreeFade(SELF(PartyMember)->fade.slot);
        SELF(PartyMember)->header.step = 0;
    }
}

/* func_801E3980 */
MATCH void Battle_EnemyModeStartAction(void) {
    u8 type;

    Battle_RequestEnemyScript(2);
    type                        = g_BattleCurrentEnemy->type;
    SELF(PartyMember)->arg.vars = ENCOUNTER_ENEMIES[type].script_args[2];
    SELF(PartyMember)->header.mode += 1;
    SELF(PartyMember)->header.step = 0;
}

/* func_801E3A00 */
MATCH void Battle_EnemyUpdateStrike(void) {
    g_BattleEnemyStrikeStepHandlers[SELF(PartyMember)->header.step]();
}

/* func_801E3A44 */
MATCH void Battle_EnemyPlayStrikeSEAfterAnim(void) {
    PartyMember* work;
    u8           count;

    Battle_IsEnemyBlocked();
    work            = SELF(PartyMember);
    count           = work->arg.count - 1;
    work->arg.count = count;
    if (count == 0) {
        if (BATTLE_IS_SCRIPTED()) {
            Battle_PlayEnemySE(*g_BattleCurrentEnemy->sound_ids);
        } else {
            SND_SEPlay((g_BattleCurrentEnemy->type * 2) | 0x600);
        }
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801E3B04 */
MATCH void Battle_EnemyEndStrike(void) {
    if (Battle_IsEnemyBlocked() != 0u) {
        Battle_MarkDamaged(g_Battle.target_selector);
        Battle_TriggerCritical();
        g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
        Battle_ResetEnemyTurn();
    }
}

/* func_801E3B68 */
MATCH void Battle_EnemyUpdateHit(void) {
    g_BattleEnemyHitStepHandlers[SELF(PartyMember)->header.step]();
}

/* func_801E3BAC */
MATCH void Battle_EnemyEnterStep1(void) {
    SELF(PartyMember)->pick.vars   = 0u;
    SELF(PartyMember)->header.step = 1u;
}

/* func_801E3BD0 */
MATCH void Battle_EnemyUpdateDamage(void) {
    g_BattleEnemyDamageStepHandlers[SELF(PartyMember)->sub.sub_step]();
}

/* func_801E3C14 */
MATCH void Battle_EnemyDamageStart(void) {
    EnemyBattler* self;
    EnemyBattler* lock_work;
    EnemyBattler* hit_work;
    EnemyBattler* tail_work;
    u8            slot;

    g_Battle.wake_cure_flags             = 0;
    g_Battle.pending_status              = 0;
    slot                                 = SELF(PartyMember)->slot;
    self                                 = g_BattleCurrentEnemy;
    g_Battle.actor_self                  = SELF(PartyMember);
    g_Battle.target_record               = &self->turn;
    g_Battle.target                      = slot;
    self->turn.hp_change                 = 0;
    g_Battle.target_record->ap_change    = 0;
    g_Battle.target_record->target_flags = 0;
    g_BattleCalcStats[0]                 = g_BattleCurrentEnemy->stats;
    switch (g_Battle.action_type) {
        case BATTLE_ACTION_ATTACK:
            g_Battle.target_record->hp_change = Battle_ApplyDamage(g_Battle.active_battler, g_Battle.target_selector);
            break;
        case BATTLE_ACTION_ABILITY:
        case BATTLE_ACTION_ITEM:
            Battle_ApplyQueuedHit();
            break;
    }
    if (BATTLE_IS_SCRIPTED()) {
        g_BattleCurrentEnemy->script_handler(BOSS_SCRIPT_HIT);
    }
    lock_work = g_BattleCurrentEnemy;
    if ((lock_work->turn.target_flags & BATTLE_HIT_HP) && lock_work->turn.hp_change == 0) {
        SELF(PartyMember)->header.step = 3;
        return;
    }
    if (!(g_BattleCurrentEnemy->turn.damage_flags.value & BATTLER_DAMAGE_ROW_PRESENT)) {
        if (g_Battle.action_type == BATTLE_ACTION_ATTACK) {
            Battle_RequestEnemyScript(4);
        }
        if (g_Battle.action_type == BATTLE_ACTION_ITEM &&
            !(Item_GetFlags(g_Battle.action_id >> 8, g_Battle.action_id & BYTE_MASK) & ITEM_TARGET_ENEMY_DEFAULT)) {
            Battle_RequestEnemyScript(4);
        }
        if (g_Battle.action_type == BATTLE_ACTION_ABILITY &&
            !(g_Abilities[g_Battle.action_id].targeting_flags & ABILITY_TARGET_FLAG_NO_HIT_REACT)) {
            Battle_RequestEnemyScript(4);
        }
    }
    hit_work = g_BattleCurrentEnemy;
    if (hit_work->turn.target_flags & BATTLE_HIT_HP) {
        Battle_QueueAction(hit_work->turn.hp_change, SELF(PartyMember)->slot);
        hit_work = g_BattleCurrentEnemy;
    }
    if (hit_work->turn.target_flags & BATTLE_HIT_AP) {
        Battle_QueueActionEffect(hit_work->turn.ap_change, SELF(PartyMember)->slot);
    }
    g_BattleCurrentEnemy->status |= g_Battle.pending_status;
    g_Battle.pending_status = 0;
    Battle_TriggerEnemyEvents();
    tail_work = g_BattleCurrentEnemy;
    if (tail_work->turn.hp_change > 0) {
        if (tail_work->hp == 0) {
            SELF(PartyMember)->arg.count = 0;
            if (g_Battle.flags & BATTLE_STATE_CRITICAL) {
                GFX_PaletteAllocFade(SELF(void), 16, 16, 16, 0);
            }
            g_BattleCurrentEnemy->status = STATUS_KO;
        } else if (BATTLE_IS_SCRIPTED()) {
            Battle_PlayEnemySE(tail_work->sound_ids[2]);
        }
    }
    if (g_BattleCurrentEnemy->turn.hp_change < 0 || g_BattleCurrentEnemy->turn.ap_change < 0) {
        SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
    }
    if (!(g_Battle.flags & BATTLE_STATE_DAMAGE_APPLIED)) {
        if (g_Battle.action_type == BATTLE_ACTION_ATTACK) {
            Battle_PlayActionSound();
            Battle_StartHitEffect();
        }
        if (g_Battle.action_type == BATTLE_ACTION_ABILITY && (g_AbilityTraits[g_Battle.action_id].mask & 0x800)) {
            Battle_PlayActionSound();
            Battle_StartHitEffect();
        }
    }
    g_Battle.flags &= ~BATTLE_STATE_CRITICAL;
    Battle_IsEnemyBlocked();
    SELF(PartyMember)->sub.sub_step += 1;
}

/* func_801E4104 */
MATCH void Battle_EnemyNextSubStepAfterAnim(void) {
    if ((Battle_IsEnemyBlockedOnce() & BYTE_MASK) != 0u) {
        SELF(PartyMember)->sub.sub_step += 1u;
    }
}

/* func_801E414C */
MATCH void Battle_EnemyDamageEnd(void) {
    u16*          half;
    u16*          half2;
    u8            action_type;
    u32           flags;
    EnemyBattler* enemy;

    Script_AnimStepOnce();
    if ((g_BattleCurrentEnemy->status & STATUS_KO) != 0) {
        GFX_PaletteFreeFadeTarget(SELF(void));
        half = &g_Battle.flags;
        *half &= ~BATTLE_STATE_REPRISAL_PENDING;
        SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_HIT;
        SELF(PartyMember)->header.step = 4;
    } else {
        half2 = &g_Battle.flags;
        if ((*half2 & BATTLE_STATE_REPRISAL_PENDING) != 0) {
            *half2 = (*half2 & ~BATTLE_STATE_REPRISAL_PENDING) | BATTLE_STATE_REPRISAL_DONE;
        } else if ((g_Battle.target_selector & BATTLE_TARGET_BOTH_SIDES) == 0) {
            action_type = g_Battle.action_type;
            if (action_type == BATTLE_ACTION_ATTACK) {
                if ((Battle_CanEnemyReprisal() & BYTE_MASK) != 0) {
                    *half2 |= BATTLE_STATE_REPRISAL_PENDING;
                }
            }
            action_type = g_Battle.action_type;
            if ((action_type == BATTLE_ACTION_ABILITY) &&
                ((LOHU(g_Abilities[g_Battle.action_id].element) & 0x800) != 0) &&
                ((Battle_CanEnemyReprisal() & BYTE_MASK) != 0) &&
                ((g_Abilities[g_Battle.action_id].targeting_flags & ABILITY_TARGET_FLAG_ALL) == 0)) {
                g_Battle.flags |= BATTLE_STATE_REPRISAL_PENDING;
            }
        }
        Battle_ClearSlotPending(SELF(PartyMember)->slot);
        enemy = g_BattleCurrentEnemy;
        flags = enemy->turn.damage_flags.value & ~(BATTLER_DAMAGE_UNK_4 | BATTLER_DAMAGE_UNK_5 | BATTLER_DAMAGE_TAKEN);
        enemy->turn.damage_flags.value = flags & ~0x200;
        SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_STANCE;
        SELF(PartyMember)->header.step = 0;
    }
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_801E4368 */
MATCH static u8 Battle_CanEnemyReprisal(void) {
    if ((g_BattleCurrentEnemy->status & (STATUS_PARALYZED | STATUS_CONFUSED | STATUS_SLEEPING | STATUS_KO)) != 0u) {
        return 0u;
    }
    if (BATTLER_IS_PLAYER(g_Battle.active_battler)) {
        if ((g_Battle.action_type == BATTLE_ACTION_ABILITY) && (g_Battle.action_id == ABILITY_TIMED_BLOW)) {
            return 0u;
        }
        if ((g_Battle.action_lock != 0u) &&
            ((g_BattleCurrentEnemy->turn.action_flags.value & BATTLER_ACTION_SUPPRESSION_EXEMPT) == 0u)) {
            return 0u;
        }
        if ((g_BattleCurrentEnemy->event_flags & ENEMY_EVENT_REPRISAL) == 0u) {
            return 0u;
        }
        if ((g_BattleCurrentEnemy->turn.damage_flags.value & BATTLER_DAMAGE_REPRISAL) != 0u) {
            return 1u;
        }
        if ((RANDOM_PERCENT()) < 0x46) {
            return 1u;
        }
    }
    return 0u;
}

/* func_801E4490 */
MATCH void Battle_EnemyUpdateRecoil(void) {
    g_BattleEnemyRecoilStepHandlers[SELF(PartyMember)->sub.sub_step]();
}

/* clears the current enemy's deferred halfword, resets the local work point pair, runs the mirror helper,
 * selects local work mode 4, runs the battle update, posts event 0x205 and advances the local substate.
 */
/* func_801E44D4 */
MATCH void Battle_EnemyRecoilStart(void) {
    PartyMember* member;

    member                               = SELF(PartyMember);
    g_BattleCurrentEnemy->turn.hp_change = 0;
    member->vars[0]                      = -0x2000;
    member->vars[1]                      = 0;
    Effect_RotatePosition(member);
    SELF(PartyMember)->timer = 4;
    Battle_IsEnemyBlocked();
    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 5));
    SELF(PartyMember)->sub.sub_step += 1;
}

/* func_801E4544 */
MATCH void Battle_EnemyRecoilSlide(void) {
    Battle_AdvanceCoords(Battle_IsEnemyBlocked);
}

/* func_801E45DC */
MATCH void Battle_EnemyRecoilApply(void) {
    PartyMember* work;
    u32          slot;
    u8           count;

    work        = SELF(PartyMember);
    count       = work->timer - 1;
    work->timer = count;
    if (count == 0) {
        if ((g_BattleCurrentEnemy->turn.target_flags & BATTLE_HIT_HP_LANDED) != 0) {
            Battle_QueueAction(g_BattleCurrentEnemy->turn.hp_change, SELF(PartyMember)->slot);
        } else {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 1) & BYTE_MASK;
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            g_BattleEffects[slot].detail.label = 3;
            g_BattleEffects[slot].palette      = 0;
        }
        SELF(PartyMember)->sub.sub_step = SELF(PartyMember)->sub.sub_step + 1;
    }
    SELF(PartyMember)->pos.x.fixed -= SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed -= SELF(PartyMember)->vars[1];
    Battle_IsEnemyBlocked();
}

/* func_801E46EC */
MATCH void Battle_EnemyRecoilWaitAnim(void) {
    if (Battle_IsEnemyBlockedOnce() != 0u) {
        SELF(PartyMember)->sub.sub_step += 1;
        if ((g_BattleCurrentEnemy->turn.damage_flags.value & BATTLER_DAMAGE_DEFENDING) != 0u) {
            Battle_RequestEnemyScript(8);
        } else {
            Battle_RequestEnemyScript(0);
        }
    }
}

/* func_801E4760 */
MATCH void Battle_EnemyRunDefeat(void) {
    g_BattleEnemyDefeatStepHandlers[SELF(PartyMember)->sub.sub_step]();
}

/* func_801E47A4 */
MATCH void Battle_EnemyStartDefeatEffect(void) {
    PartyMember* work;

    SELF(PartyMember)->scale_flag = 2;
    work                          = SELF(PartyMember);
    work->scale.y                 = COORD_ONE;
    work->scale.x                 = COORD_ONE;
    work->vars[3]                 = 0x666u;
    work->vars[0]                 = 0;
    work->sub.sub_step            = 1;
}

/* Advances local-work fields +0x40/+0x44 by +0x0C and then +0x0C by
 * +0x18 while signed +0x40 is at most 0x13FFF; otherwise sets byte +0x03 to 2.
 */
/* func_801E47E0 */
MATCH void Battle_EnemyGrowDefeat(void) {
    PartyMember* member;

    member = SELF(PartyMember);
    if ((s32)member->scale.x <= 0x13FFF) {
        member->scale.x += member->vars[0];
        member->scale.y += member->vars[0];
        member->vars[0] += member->vars[3];
    } else {
        member->sub.sub_step = 2;
    }
}

/* func_801E483C */
MATCH void Battle_EnemyFlashDefeat(void) {
    PartyMember* work;

    SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 4));
    if (g_Battle.encounter != 0u) {
        Battle_PlayEnemySE(g_BattleCurrentEnemy->sound_ids[3]);
    }
    GFX_PaletteFreeFadeTarget(SELF(void));
    GFX_PaletteAllocFade(SELF(void), 255, 255, 255, 0);
    work               = SELF(PartyMember);
    work->vars[4]      = -0x2000;
    work->vars[1]      = 0;
    work->sub.sub_step = 3;
}

/* advances the active local-work timers by adding +0x10 into +0x44
 * and +0x1C into +0x10, then re-arms the effect when +0x44 went negative.
 */
/* func_801E48D4 */
MATCH void Battle_EnemyShrinkDefeat(void) {
    PartyMember* member;
    s32          timer;

    member = SELF(PartyMember);
    member->scale.y += member->vars[1];
    member->vars[1] += member->vars[4];
    timer = member->scale.y;
    if (timer < 0) {
        Battle_DefeatEnemy();
    }
}

/* func_801E4928 */
MATCH void Battle_EnemyRunHPChange(void) {
    g_BattleEnemyHPChangeStepHandlers[SELF(PartyMember)->sub.sub_step]();
}

/* func_801E496C */
MATCH void Battle_EnemyApplyHPChange(void) {
    u16 remainder;
    u16 cap;

    /* The bar's cap is read before the damage, so the test is written cap-first. */
    if (g_BattleCurrentEnemy->hp <= g_BattleCurrentEnemy->turn.hp_change) {
        g_BattleCurrentEnemy->hp     = 0;
        g_BattleCurrentEnemy->status = STATUS_KO;
    } else {
        if (g_BattleCurrentEnemy->turn.hp_change < 0) {
            SND_SEPlay(EMI_SE_ID(SND_BANK_AREA, 6));
        }
        remainder                = g_BattleCurrentEnemy->hp - g_BattleCurrentEnemy->turn.hp_change;
        cap                      = g_BattleCurrentEnemy->stats.max_hp;
        g_BattleCurrentEnemy->hp = remainder;
        if (cap < remainder) {
            g_BattleCurrentEnemy->hp = cap;
        }
    }
    if ((g_BattleCurrentEnemy->turn.target_flags & BATTLE_HIT_HP) != 0) {
        Battle_QueueAction(g_BattleCurrentEnemy->turn.hp_change, SELF(PartyMember)->slot);
    }
    Battle_IsEnemyBlocked();
    SELF(PartyMember)->sub.sub_step = SELF(PartyMember)->sub.sub_step + 1;
}

/* func_801E4A50 */
MATCH void Battle_EnemyEndHPChange(void) {
    if ((g_BattleCurrentEnemy->status & STATUS_KO) != 0u) {
        SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_HIT;
        SELF(PartyMember)->header.step = 4;
    } else {
        Battle_ClearSlotPending(SELF(PartyMember)->slot);
        SELF(PartyMember)->header.mode = BATTLE_ENEMY_MODE_STANCE;
        SELF(PartyMember)->header.step = 0;
    }
    SELF(PartyMember)->sub.sub_step = 0;
}

/* func_801E4AE8 */
MATCH void Battle_EnemyUpdateCast(void) {
    g_BattleEnemyCastStepHandlers[SELF(PartyMember)->header.step]();
}

/* func_801E4B2C */
MATCH void Battle_EnemyStartCast(void) {
    PartyMember* work;

    if (EMI_IsReady() != 0) {
        if (g_BattleCurrentEnemy->turn.command.type == BATTLE_COMMAND_ABILITY) {
            if (BATTLE_IS_SCRIPTED()) {
                if (!(Battle_PlayVoiceLine((g_BattleCurrentEnemy->voice_bank_offset + 0x20) & BYTE_MASK,
                                           g_Battle.last_action) &
                      BYTE_MASK)) {
                    SELF(PartyMember)->arg.vars = 0x1EU;
                } else {
                    /* Shared zero store: blocked ability or non-4 state. */
                    goto next_step;
                }
            }
        } else {
        next_step:
            SELF(PartyMember)->arg.vars = 0U;
        }
        if (!(g_AbilityTraits[g_Battle.action_id].mask & 0x800)) {
            SELF(PartyMember)->arg.vars = ENCOUNTER_ENEMIES[g_BattleCurrentEnemy->type].script_args[3];
            Battle_RequestEnemyScript(6U);
            work              = SELF(PartyMember);
            work->header.step = (work->header.step + 1);
        } else {
            SELF(PartyMember)->header.mode = (SELF(PartyMember)->header.mode + 1);
        }
        Battle_IsEnemyBlockedOnce();
    }
}

/* func_801E4C7C */
MATCH void Battle_EnemyPlayCastSE(void) {
    PartyMember* work;
    u8           count;

    work  = SELF(PartyMember);
    count = work->arg.count;
    if (count == 0) {
        if (BATTLE_IS_SCRIPTED()) {
            Battle_PlayEnemySE(g_BattleCurrentEnemy->sound_ids[1]);
        } else {
            SND_SEPlay((g_BattleCurrentEnemy->type * 2) | 0x601);
        }
        work              = SELF(PartyMember);
        work->header.step = work->header.step + 1;
    } else {
        work->arg.count = count - 1;
    }
    Battle_IsEnemyBlockedOnce();
}

/* func_801E4D34 */
MATCH void Battle_EnemyAdvanceMode(void) {
    if (Battle_IsEnemyBlockedOnce() != 0u) {
        SELF(PartyMember)->header.mode = (SELF(PartyMember)->header.mode + 1u);
        SELF(PartyMember)->header.step = 0u;
    }
}

/* func_801E4D8C */
MATCH void Battle_EnemyUpdateAction(void) {
    g_BattleEnemyActionStepHandlers[SELF(PartyMember)->header.step]();
    Battle_EnemyResetWhenEffectPlaying();
}

/* func_801E4DD8 */
MATCH void Battle_EnemyWaitAnimNextStep(void) {
    PartyMember* work;

    Battle_IsEnemyBlockedOnce();
    work = SELF(PartyMember);
    work->header.step += 1;
}

/* func_801E4E10 */
MATCH void Battle_EnemyPayCommandAP(void) {
    if (g_BattleCurrentEnemy->turn.command.type == BATTLE_COMMAND_ABILITY) {
        g_BattleCurrentEnemy->ap -= g_Battle.ap_cost;
    }
    g_Battle.flags |= BATTLE_STATE_AP_PAID;
    g_BattleCurrentEnemy->turn.command.type = BATTLE_COMMAND_EXAMINE;
    if ((g_AbilityTraits[g_Battle.action_id].mask & 0x800u) == 0u) {
        Battle_IsEnemyBlockedOnce();
    }
    SELF(PartyMember)->header.step += 1;
}

/* func_801E4ECC */
MATCH void Battle_EnemyWaitAction(void) {
    if ((g_AbilityTraits[g_Battle.action_id].mask & 0x800u) == 0u) {
        Battle_IsEnemyBlockedOnce();
    }
    SELF(PartyMember)->arg.count += 1u;
}

/* func_801E4F34 */
MATCH static void Battle_EnemyResetWhenEffectPlaying(void) {
    if ((g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) == 0u) {
        return;
    }

    Battle_ResetEnemyTurn();
}

/* func_801E4F64 */
MATCH void Battle_EnemyRunEscapeStep(void) {
    g_BattleEnemyEscapeStepHandlers[SELF(PartyMember)->header.step]();
}

/* func_801E4FA8 */
MATCH void Battle_EnemyStartEscape(void) {
    PartyMember* work;

    SELF(PartyMember)->vars[3] = -ONE;
    SELF(PartyMember)->vars[4] = 0;
    Battle_RotateEscapeVelocity(SELF(PartyMember));
    work                     = SELF(PartyMember);
    work->facing             = work->facing ^ 0x2;
    work                     = SELF(PartyMember);
    work->vars[0]            = 0;
    work->vars[1]            = 0;
    work->arg.count          = 0x10;
    SELF(PartyMember)->timer = 8;
    Battle_RequestEnemyScript(0);
    GFX_PaletteAllocFade(SELF(void), -4, -4, -4, 1);
    work                              = SELF(PartyMember);
    work->header.flags                = work->header.flags | ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(PartyMember)->tint.rgb.flags = 2;
    SELF(PartyMember)->tint.rgb.r     = 0;
    SELF(PartyMember)->tint.rgb.g     = 0;
    SELF(PartyMember)->tint.rgb.b     = 0;
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 2));
    Battle_IsEnemyBlocked();
    work              = SELF(PartyMember);
    work->header.step = work->header.step + 1;
}

/* func_801E50C0 */
MATCH void Battle_EnemyRunEscape(void) {
    u8 countdown;

    {
        PartyMember* work;

        work      = SELF(PartyMember);
        countdown = work->arg.count;
        if (countdown != 0) {
            work->arg.count = countdown - 1;
        } else {
            countdown   = work->timer - 1;
            work->timer = countdown;
            if (countdown != 0) {
                SELF(PartyMember)->tint.rgb.r -= 0x10;
                SELF(PartyMember)->tint.rgb.g -= 0x10;
                SELF(PartyMember)->tint.rgb.b -= 0x10;

                {
                    PartyMember* motion_work;

                    motion_work = SELF(PartyMember);
                    motion_work->vars[0] += motion_work->vars[3];
                    motion_work->vars[1] += motion_work->vars[4];
                    motion_work->pos.x.fixed += motion_work->vars[0];
                    motion_work->pos.y.fixed += motion_work->vars[1];
                }
                Battle_IsEnemyBlocked();
            } else {
                SELF(PartyMember)->header.step += 1;
            }
        }
    }
}

/* primes the active work area's sprite type, counts the shared panel
 * timer down and raises its pending bit on expiry, then queues the work area's
 * step and closes the sequence.
 */
/* func_801E51DC */
MATCH void Battle_EnemyEndEscape(void) {
    Battle_CancelTurn(SELF(PartyMember)->slot);
    if (--g_Battle.living_enemy_count == 0) {
        g_BattleResult |= BATTLE_RESULT_VICTORY;
    }
    GFX_PaletteFreeFadeTarget(SELF(void));
    Battle_ClearSlotPending(SELF(PartyMember)->slot);
    g_BattleMessageState = 2;
    Battle_ClearEventSlots();
    func_800ACFF4();
}

/* func_801E5288 */
MATCH void Battle_EnemyReact(void) {
    EnemyBattler* enemy;

    Battle_RequestEnemyScript(4);
    enemy = g_BattleCurrentEnemy;
    if ((enemy->turn.damage_flags.value & BATTLER_DAMAGE_UNK_4) != 0u) {
        Battle_IsEnemyBlocked();
    } else if ((enemy->turn.damage_flags.value & BATTLER_DAMAGE_UNK_5) != 0u) {
        Battle_IsEnemyBlockedOnce();
    }
}

/* func_801E52E8 */
MATCH void Battle_EnemyDoNothing(void) {
}
