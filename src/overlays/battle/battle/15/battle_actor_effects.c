/* The effects on battle actors: hiding, fading, scrolling to a target and the effect battler. */
#include "battle_15.h"

static void Battle_EffectActivateMember(void);
static void Battle_EffectWaitPending(void);

/* Opens the battle choice panel (panel task 16) on its first entry and its cursor frame (panel task 19). */
/* func_800A8360 */
MATCH static void Battle_ChoicePanelOpen(void) {
    MenuChoicePanel* panel;

    panel               = &g_BattleChoicePanel.items;
    panel->active       = 1;
    panel->mode         = 1;
    panel->panel        = 8;
    panel->state        = 2;
    panel->drawn_cursor = GAME_NONE;
    panel->pos.vx       = -0xAA;
    panel->group        = 0;
    panel->group_first  = 0;
    panel->group_cursor = 0;
    panel->flags        = 0;
    panel->message_id   = 0;
    panel->pos.vy       = 0x3F;
    panel               = (MenuChoicePanel*)&((MenuPanelTask*)panel)[3];
    panel->active       = 0;
    panel->panel        = 8;
    panel->mode         = 0;
}

/* func_800A83F8 */
MATCH void Battle_UpdateMemberActEffect(void) {
    Callback handlers[BATTLE_MEMBER_ACT_MODE_COUNT] = {Battle_EffectActivateMember, Battle_EffectWaitPending};

    handlers[SELF(Actor)->header.mode]();
}

/* func_800A8450 */
MATCH static void Battle_EffectActivateMember(void) {
    volatile u8* selection_index;
    u8           step;

    selection_index                               = &g_Battle.active_battler;
    g_Game.members[*selection_index].header.mode  = 6u;
    step                                          = 4u;
    g_Game.members[*selection_index].header.step  = step;
    g_Game.members[*selection_index].sub.sub_step = step;
    g_Game.members[*selection_index].pick.vars    = 0u;
    SELF(PartyMember)->header.mode++;
}

/* func_800A84FC */
MATCH static void Battle_EffectWaitPending(void) {
    if (g_Battle.pending_slot_flags == 0) {
        g_BattleState |= BATTLE_STATE_EFFECT_PLAYING;
        Effect_Reset();
    }
}

/* func_800A8540 */
MATCH void Battle_UpdateJumpAttack(void) {
    g_BattleJumpAttackModeHandlers[SELF(PartyMember)->header.mode]();
    if (SELF(PartyMember)->header.flags != 0) {
        Area_AddGridActor();
    }
}

/* func_800A85A8 */
MATCH static void Battle_JumpAttackTakeOff(void) {
    PartyMember* member;

    member          = SELF(PartyMember);
    member->vars[5] = member->pos.z.fixed + 0x04000000;
    Script_Select((member->facing + 0x38) & BYTE_MASK);
    SELF(PartyMember)->param.timer = 16;
    SELF(PartyMember)->header.mode++;
}

/* func_800A8610 */
MATCH static void Battle_JumpAttackWaitTakeOff(void) {
    if (Battle_IsPartyMemberBlocked() & BYTE_MASK) {
        Script_Select((SELF(PartyMember)->facing + 0x3C) & BYTE_MASK);
        SELF(PartyMember)->header.mode++;
    }
}

/* func_800A8678 */
MATCH static void Battle_JumpAttackAscend(void) {
    PartyMember* member;
    u32          offset;
    u32          value;

    member = SELF(PartyMember);
    if (member->pos.z.fixed < member->vars[5]) {
        member->pos.z.fixed = member->pos.z.fixed + 0x01000000;
    } else {
        if (g_Battle.target_selector >= 3u) {
            member->pos.x.fixed = g_AreaScrollTargetCoordX.fixed + g_BattleScrollDeltas[g_Battle.scroll_dir].x;
            offset              = g_Battle.scroll_dir;
        } else {
            member->facing ^= 2u;
            value               = g_AreaScrollTargetCoordX.fixed + g_BattleScrollDeltas[g_Battle.scroll_dir ^ 0x2].x;
            member              = SELF(PartyMember);
            member->pos.x.fixed = value;
            offset              = g_Battle.scroll_dir ^ 0x2;
        }
        LOW(member->pos.y.fixed) = g_AreaScrollTargetCoordY.fixed + g_BattleScrollDeltas[offset].y;
        Script_Select((SELF(PartyMember)->facing + 0x40) & BYTE_MASK);
        SELF(PartyMember)->header.mode++;
    }
    Battle_IsPartyMemberBlocked();
}

/* Copies the battle work record into a queued slot and arms the active actor. */
/* func_800A87D4 */
MATCH static void Battle_JumpAttackStrike(void) {
    u8*          type;
    PartyMember* work;
    Battler*     slot;
    u32          index;

    index = Battle_AllocEffect(BATTLE_EFFECT_MODE_BATTLER, 18);
    if ((index & BYTE_MASK) != GAME_NONE) {
        slot                                            = (Battler*)&g_BattleEffects[index & BYTE_MASK];
        /* one struct copy (the 16-byte block-move loop), read through the non-volatile cell */
        *slot                                           = *(Battler*)g_BattleWorkCell;
        g_BattleEffects[index & BYTE_MASK].slot_mode    = 0;
        g_BattleEffects[index & BYTE_MASK].effect_type  = 0x12;
        g_BattleEffects[index & BYTE_MASK].header.mode  = 0;
        g_BattleEffects[index & BYTE_MASK].header.step  = 0;
        g_BattleEffects[index & BYTE_MASK].sub.sub_step = 0;
        g_BattleEffects[index & BYTE_MASK].pick.vars    = 0;
        g_BattleEffects[index & BYTE_MASK].header.flags = g_BattleEffects[index & BYTE_MASK].header.flags & 0xBF;
        work                                            = SELF(PartyMember);
        g_BattleEffects[index & BYTE_MASK].target.party = work;
        g_BattleEffects[index & BYTE_MASK].param.timer  = work->param.timer;
        work                                            = SELF(PartyMember);
        if (work->param.timer != 0) {
            work->param.timer--;
        }
    }
    type = &g_Battle.target_selector;
    if (*type < 3) {
        Battle_MoveRangeToward((BattleRange*)&g_Game.members[*type], 0x50);
        if (Battle_IsInRangeDepth((BattleRange*)&g_Game.members[*type], 0x10000) != 0) {
            Script_Select((SELF(PartyMember)->facing + 0x44) & BYTE_MASK);
            Battle_MarkDamaged(*type);
            SELF(PartyMember)->header.mode++;
        }
    } else {
        Battle_MoveRangeToward((BattleRange*)&ENEMY_COMBATANT(*type), 0x50);
        if (Battle_IsInRangeDepth((BattleRange*)&ENEMY_COMBATANT(*type), 0x10000) != 0) {
            Script_Select((SELF(PartyMember)->facing + 0x44) & BYTE_MASK);
            Battle_MarkDamaged(*type);
            SELF(PartyMember)->header.mode++;
        }
    }
    Battle_IsPartyMemberBlocked();
}

/* func_800A8A28 */
MATCH static void Battle_JumpAttackReturnStart(void) {
    volatile u8* battler;
    PartyMember* member;
    u8           index;
    s32          delta_x;
    s32          delta_y;
    s32          delta_z;

    if ((Battle_IsPartyMemberBlocked() & BYTE_MASK) != 0) {
        battler = &g_Battle.active_battler;
        index   = *battler;
        member  = SELF(PartyMember);
        delta_x = g_Game.members[index].pos.x.fixed - member->pos.x.fixed;
        if (delta_x < 0) {
            delta_x += 0xF;
        }
        member->vars[0] = delta_x >> 4;
        delta_y         = g_Game.members[*battler].pos.y.fixed - member->pos.y.fixed;
        if (delta_y < 0) {
            delta_y += 0xF;
        }
        member->vars[1] = delta_y >> 4;
        member->vars[2] = 0x40;
        member->vars[5] = -8;
        delta_z         = g_Game.members[*battler].pos.z.fixed - member->pos.z.fixed;
        if (delta_z < 0) {
            delta_z += 0xF;
        }
        member->vars[3] = delta_z >> 4;
        member->header.mode++;
        Battle_IsPartyMemberBlocked();
    }
}

/* func_800A8B40 */
MATCH static void Battle_JumpAttackReturnArc(void) {
    PartyMember* member;

    member = SELF(PartyMember);
    member->pos.x.fixed += member->vars[0];
    member->pos.y.fixed += member->vars[1];
    COORD_INT(member->pos.z) += member->vars[2];
    member->pos.z.fixed += member->vars[3];
    member->vars[2] += member->vars[5];
    if (member->vars[2] == -0x40) {
        member->header.mode++;
    }
    Battle_IsPartyMemberBlocked();
}

/* func_800A8BD0 */
MATCH static void Battle_JumpAttackEnd(void) {
    u8*   work;
    void* saved;

    BATTLE_ACTIVE_PARTY.header.flags &= ~ACTOR_FLAG_HIDDEN;
    work  = (u8*)g_BattleEffectBattler;
    saved = SELF(void);
    SELF_SET(work);
    Script_Select((((PartyMember*)work)->facing + 4) & BYTE_MASK);
    SELF_SET(saved);
    Effect_Reset();
}

/* func_800A8C60 */
MATCH void Battle_UpdateOverlayActor(void) {
    g_BattleOverlayActorModeHandlers[SELF(PartyMember)->header.mode]();
    if (SELF(PartyMember)->header.flags != 0) {
        Area_AddGridActor();
    }
}

/* func_800A8CC8 */
MATCH static void Battle_OverlayActorStart(void) {
    Script_Select((SELF(PartyMember)->facing + 0x50) & BYTE_MASK);
    Battle_IsPartyMemberBlocked();
    SELF(PartyMember)->draw_layer = 3;
    SELF(PartyMember)->arg.count  = 8;
    SELF(PartyMember)->header.mode++;
}

/* Battle-readiness helper lifted with target emi/battle/battle/03. */
/* EXE-side pointer to the shared battle state record. */

/* func_800A8D3C */
MATCH static void Battle_OverlayActorWait(void) {
    Battle_IsPartyMemberBlocked();
    if (g_BattleEffectBattler->header.mode == 5) {
        Effect_Reset();
    }
}

/* func_800A8D80 */
MATCH void Battle_UpdateAfterimage(void) {
    g_BattleUpdateAfterimageModeHandlers[SELF(PartyMember)->header.mode]();
    if (SELF(PartyMember)->header.flags != 0) {
        Area_AddGridActor();
    }
}

/* func_800A8DE8 */
MATCH static void Battle_AfterimageStart(void) {
    PartyMember* work;

    work = SELF(PartyMember);
    work->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    work                 = SELF(PartyMember);
    work->tint.rgb.flags = 3u;
    work                 = SELF(PartyMember);
    work->tint.rgb.r     = -(work->param.timer * 16);
    work                 = SELF(PartyMember);
    work->tint.rgb.b     = -(work->param.timer * 16);
    work                 = SELF(PartyMember);
    work->tint.rgb.g     = -(work->param.timer * 16);
    work                 = SELF(PartyMember);
    work->arg.count      = 8u;
    work                 = SELF(PartyMember);
    work->header.mode++;
    Script_AnimStepOnce();
}

/* D_800B50B0 */
PORT(const)
Callback g_BattleJumpAttackModeHandlers[BATTLE_JUMP_ATTACK_MODE_COUNT] = {
    Battle_JumpAttackTakeOff,     Battle_JumpAttackWaitTakeOff, Battle_JumpAttackAscend, Battle_JumpAttackStrike,
    Battle_JumpAttackReturnStart, Battle_JumpAttackReturnArc,   Battle_JumpAttackEnd};
/* D_800B50CC */
PORT(const)
Callback g_BattleOverlayActorModeHandlers[BATTLE_OVERLAY_ACTOR_MODE_COUNT] = {Battle_OverlayActorStart,
                                                                              Battle_OverlayActorWait};
/* D_800B50D4 */
PORT(const)
Callback g_BattleUpdateAfterimageModeHandlers[BATTLE_AFTERIMAGE_MODE_COUNT] = {Battle_AfterimageStart,
                                                                               Effect_ShakeScreen};
/* D_800B50DC */
u8       g_BattleLearnOdds[BATTLE_LEARN_ODDS_COUNT]                         = {
    0x01, 0x02, 0x04, 0x08, 0x0C, 0x10, 0x18, 0x30, 0x01, 0x02, 0x03, 0x06, 0x08, 0x0C, 0x12, 0x24,
};
/* D_800B50EC */
u16 g_BattleAttackSounds[BATTLE_ATTACK_SOUND_HIT_STATE_COUNT][BATTLE_ATTACK_SOUND_ID_COUNT] = {
    {EMI_SE_ID(2, 2), EMI_SE_ID(2, 0), EMI_SE_ID(2, 0), EMI_SE_ID(2, 0), EMI_SE_ID(2, 2), EMI_SE_ID(2, 2),
     EMI_SE_ID(2, 0)},
    {EMI_SE_ID(2, 3), EMI_SE_ID(2, 1), EMI_SE_ID(2, 1), EMI_SE_ID(2, 1), EMI_SE_ID(2, 3), EMI_SE_ID(2, 3),
     EMI_SE_ID(2, 1)},
};
