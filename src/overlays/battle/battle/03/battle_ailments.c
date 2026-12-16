/* The ailment actors and the battler ghosts. */
#include "battle_03.h"

static void Battle_CopyBattlerGhost(void);

/* func_801E6C84 */
MATCH void Battle_UpdateAilmentActor(void) {
    StepHandlers5 handlers;

    handlers = g_BattleAilmentActorStepHandlers;
    if (g_Battle.phase.mode != BATTLE_MODE_RESULT) {
        g_Scripts = BATTLE_SCRIPT_TABLE;
        handlers.steps[SELF(PartyMember)->header.mode]();
        g_Scripts = AREA_SCRIPT_TABLE;
    }
}

/* func_801E6D28 */
MATCH void Battle_WaitAilment(void) {
    u8  slot;
    u16 flags;

    if ((g_Battle.flags & BATTLE_STATE_EFFECT_LOADING) != 0 && g_BattleEffectBattler->slot == g_Battle.active_battler) {
        return;
    }
    slot = g_BattleEffectBattler->slot;
    if (BATTLER_IS_PLAYER(slot)) {
        if (Battle_SlotIsBlocked(slot) & BYTE_MASK) {
            return;
        }
        flags = g_Game.members[g_BattleEffectBattler->slot].chr.status;
    } else {
        if (Battle_SlotIsBlocked(slot) & BYTE_MASK) {
            return;
        }
        flags = ENEMY_COMBATANT(g_BattleEffectBattler->slot).status;
    }
    flags &= STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING;
    if (flags != 0) {
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801E6E54 */
MATCH void Battle_StartAilmentActor(void) {
    PartyMember* sprite;
    PartyMember* work;
    s32          index;
    u8           slot;

    SELF(PartyMember)->param.timer = 0;
    slot                           = Battle_NextAilment();
    index                          = slot & BYTE_MASK;
    if ((index != GAME_NONE) && (s_BattleBattlerStepIds[index] != 0xFF)) {
        SELF(PartyMember)->param.timer  = slot;
        SELF(PartyMember)->draw_layer   = 2;
        SELF(PartyMember)->sheet_page   = 5;
        SELF(PartyMember)->sheet_row    = 0xF0;
        SELF(PartyMember)->active_flags = 0x80;
        SELF(PartyMember)->clut_select  = 0xFF;
        SELF(PartyMember)->palette_8bit = 0;

        sprite                        = SELF(PartyMember);
        sprite->rotation              = 0;
        sprite->script_section.value  = 1;
        SELF(PartyMember)->scale_flag = 0;

        work          = SELF(PartyMember);
        work->scale.y = COORD_ONE;
        work->scale.x = COORD_ONE;
        work->vars[3] = 0x666;
        work->vars[0] = 0;
        work->timer   = 60;
        Battle_PlaceAilmentActor();
        Script_Select(s_BattleBattlerStepIds[index]);
        SELF(PartyMember)->header.mode += 2;
    }
}

/* func_801E6FA0 */
MATCH void Battle_RestartAilmentActor(void) {
    SELF(PartyMember)->header.mode = 0;
}

static inline u32 Battle_AilmentFlags(u8 slot) {
    if (BATTLER_IS_PLAYER(slot)) {
        return g_Game.members[slot].chr.status & (STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING);
    }
    return ENEMY_COMBATANT(slot).status & (STATUS_BLIND | STATUS_SILENCED | STATUS_SLEEPING);
}

/* func_801E6FB0 */
MATCH void Battle_RunAilmentActor(void) {
    u8 id;

    if ((g_Battle.flags & BATTLE_STATE_EFFECT_LOADING) &&
        ((g_BattleEffectBattler->slot == g_Battle.active_battler) ||
         ((g_Battle.action_type == BATTLE_ACTION_ABILITY) &&
          ((g_Battle.action_id == ABILITY_ACCESSION) || (g_Battle.action_id == ABILITY_TEMPTATION))))) {
        SELF(PartyMember)->header.mode += 1;
        return;
    }
    if (SELF(PartyMember)->timer == 0) {
        id = Battle_NextAilment();
        if (id == GAME_NONE) {
            Effect_Reset();
            return;
        }
        SELF(PartyMember)->clut_select = 0xFF;
        SELF(PartyMember)->timer       = 60;
        if (SELF(PartyMember)->param.timer != id) {
            Script_Select(s_BattleBattlerStepIds[id]);
            SELF(PartyMember)->param.timer = id;
        }
    } else {
        SELF(PartyMember)->timer -= 1;
    }
    if (!Battle_AilmentFlags(g_BattleEffectBattler->slot)) {
        SELF(PartyMember)->header.mode = 0;
    }
    Battle_PlaceAilmentActor();
    Script_AnimStepLoop();
    Area_AddActor();
    if ((Battle_SlotIsBlocked(g_BattleEffectBattler->slot) & BYTE_MASK) && !ACTOR_IN_USE(*g_BattleEffectBattler)) {
        SELF(PartyMember)->header.mode = 0;
    }
}

/* func_801E71EC */
MATCH void Battle_WaitAilmentEffect(void) {
    if ((g_Battle.flags & BATTLE_STATE_EFFECT_PLAYING) != 0) {
        if (!Battle_AilmentFlags(g_BattleEffectBattler->slot)) {
            SELF(PartyMember)->header.mode = 0;
            return;
        }
        SELF(PartyMember)->header.mode = SELF(PartyMember)->header.mode - 1;
    }
}

#define BATTLE_GHOST_MODE_COUNT 2

/* func_801E72A8 */
MATCH void Battle_UpdateBattlerGhost(void) {
    Callback handlers[BATTLE_GHOST_MODE_COUNT];

    handlers[0] = Battle_CopyBattlerGhost;
    handlers[SELF(PartyMember)->header.mode]();
}

/* func_801E72F4 */
MATCH static void Battle_CopyBattlerGhost(void) {
    PartyMember* work;

    SELF(PartyMember)->header.flags = (g_BattleEffectBattler->header.flags | ACTOR_FLAG_SEMI_TRANSPARENT);
    SELF(PartyMember)->scale_flag   = g_BattleEffectBattler->scale_flag;

    work                = SELF(PartyMember);
    work->scale.x       = g_BattleEffectBattler->scale.x;
    work->scale.y       = g_BattleEffectBattler->scale.y;
    work->script_pc     = g_BattleEffectBattler->script_pc;
    work->frame_cells   = g_BattleEffectBattler->frame_cells;
    work->script_record = g_BattleEffectBattler->script_record;

    SELF(PartyMember)->anim_delay        = g_BattleEffectBattler->anim_delay;
    SELF(PartyMember)->script_step_count = g_BattleEffectBattler->script_step_count;

    work              = SELF(PartyMember);
    work->linked      = g_BattleEffectBattler->linked;
    work->script      = g_BattleEffectBattler->script;
    work->range_54    = g_BattleEffectBattler->range_54;
    work->clut_select = g_BattleEffectBattler->clut_select;

    SELF(PartyMember)->palette_8bit = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->mirror       = g_BattleEffectBattler->mirror;

    work              = SELF(PartyMember);
    work->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    work->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    work->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;

    Area_AddGridActor();
    if (!ACTOR_IN_USE(*g_BattleEffectBattler)) {
        Effect_Reset();
    }
    if (g_Battle.phase.mode != BATTLE_MODE_COMMANDS) {
        Effect_Reset();
    }
}

/* func_801E74B8 */
MATCH void Battle_DispatchAilmentMode(void) {
    StepHandlers5 handlers;

    handlers = g_BattleAilmentModeStepHandlers;
    handlers.steps[SELF(PartyMember)->header.mode]();
}

/* func_801E7528 */
MATCH void Battle_GhostStart(void) {
    g_BattleEffectBattler->scale_flag = 2;
    SELF(PartyMember)->header.mode++;
}

/* func_801E7558 */
MATCH void Battle_GhostWait(void) {
    Battle_DrainWorkCounter();
}

/* func_801E75B0 */
MATCH void Battle_GhostLoad(void) {
    u32 slot;

    if (g_BattleEffectBattler->script_section.value == 0) {
        slot = EMI_SLOT_REIU00;
        if (g_BattleEffectBattler->facing < 2u) {
            slot = EMI_SLOT_REID00;
        }
    } else {
        slot = EMI_SLOT_REIU01;
        if (g_BattleEffectBattler->facing < 2u) {
            slot = EMI_SLOT_REID01;
        }
    }
    EMI_ArchiveLoad(slot);
    SELF(PartyMember)->header.mode++;
}

/* installs the active battler's local work record as the scratchpad work record, refreshes the battle
 * tables and cursors for its slot, clears the record's low flag, then restores the previous record and advances its
 * counter.
 */
/* func_801E7634 */
MATCH void Battle_GhostApply(void) {
    PartyMember* saved;

    if (EMI_IsReady() != 0) {
        saved = SELF(PartyMember);
        SELF_SET(g_BattleEffectBattler);
        g_GameState = &g_Game.members[g_BattleEffectBattler->slot];
        Script_Select((g_BattleEffectBattler->facing + 4) & BYTE_MASK);
        GFX_PaletteFreeFadeTarget(&g_Game.members[SELF(PartyMember)->slot]);
        GFX_PaletteLoad((SELF(PartyMember)->slot << 6) + BATTLE_ACTION_BLOCK_TABLE, 0);
        Battle_StartStatusFade(g_Game.members[SELF(PartyMember)->slot].chr.status);
        GFX_PaletteUploadRows();
        g_Game.current->u.turn.action_flags.value &= ~BATTLER_ACTION_DRAGON_FORM_QUEUED;
        Battle_RebuildPartyStats();
        SELF_SET(saved);
        saved->header.mode++;
    }
}

/* clears one local work flag bit, then either integrates the local
 * velocity or resets the step and clears the selected record's pending flag.
 */
/* func_801E7778 */
MATCH void Battle_GhostGrow(void) {
    PartyMember* work;
    u8           flag;
    u32          index;
    u32          step;
    u32          value;

    g_BattleEffectBattler->header.flags &= ~ACTOR_FLAG_HIDDEN;
    work = g_BattleEffectBattler;
    step = work->scale.x;
    if (step != COORD_ONE) {
        work->scale.x = step + 0x2000;
    } else {
        work->scale_flag = 0;
        index            = g_BattleEffectBattler->slot;
        value            = g_Game.members[index].u.turn.damage_flags.value & ~BATTLER_DAMAGE_FORM_EFFECT_PLAYING;
        g_Game.members[index].u.turn.damage_flags.value = value;
        Effect_Reset();
    }
}
