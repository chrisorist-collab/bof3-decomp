/* magic008: one source file; the bytes show no boundary inside this image. */
#include "magic008_00.h"

/* func_801EECF0 */
MATCH static void BMagic_SkillStrikeGrowUpdate(void) {
    BMagicSkillStrikeStepHandlers handlers;

    handlers = g_BMagicSkillStrikeGrowModeHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}

/* func_801EED5C */
MATCH void BMagic_SkillStrikeGrowInit(void) {
    BattleEffect* slot;
    PartyMember*  work;
    u32           index;
    u8            active;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(0xC, 2);
    BMAGIC_ALLOC_BATTLER_EFFECT();
    work                                            = SELF(PartyMember);
    g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[index & BYTE_MASK].header.mode  = 0;
    g_BattleEffects[index & BYTE_MASK].header.step  = 0;
    g_BattleEffects[index & BYTE_MASK].effect_type  = BMAGIC_EFFECT_SKILL_STRIKE;
    g_BattleEffects[index & BYTE_MASK].target.party = work;
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* func_801EEF6C */
MATCH void BMagic_SkillStrikeRecover(void) {
    if (SELF(PartyMember)->param.timer == 0xFF) {
        Battle_SelectActiveBattlerScript(4, 0);
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

#include "shared/Effect_PlayOnce.inc.c"

/* func_801EF058 */
MATCH static void BMagic_SkillStrikeGlowUpdate(void) {
    BMagicSkillStrikeModeHandlers handlers;

    handlers = g_BMagicSkillStrikeGlowModeHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}

/* func_801EF0B8 */
MATCH void BMagic_SkillStrikeGlowInit(void) {
    BattleEffect* slot;
    PartyMember*  work;
    u32           index;
    u8            active;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(0xC, 2);
    BMAGIC_ALLOC_BATTLER_EFFECT();
    work                                            = SELF(PartyMember);
    g_BattleEffects[index & BYTE_MASK].header.mode  = 1;
    g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[index & BYTE_MASK].header.step  = 0;
    g_BattleEffects[index & BYTE_MASK].effect_type  = BMAGIC_EFFECT_SKILL_STRIKE;
    g_BattleEffects[index & BYTE_MASK].target.party = work;
    SELF(PartyMember)->clut_select                  = Battle_CopyCellPalette(g_BattleEffectBattler);
    SELF(PartyMember)->palette_8bit                 = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->active_flags                 = g_BattleEffectBattler->active_flags;
    Battle_SetCellPaletteStp(SELF(PartyMember));
    Battle_ClearCellPaletteEntry(SELF(PartyMember));
}

/* func_801EF324 */
MATCH void BMagic_SkillStrikeGlowEnd(void) {
    u16* battle_flags;

    if (SELF(PartyMember)->param.timer == 0xFF) {
        Battle_CopyPalette();
        Battle_SelectActiveBattlerScript(4, 0);
        battle_flags = &g_Battle.flags;
        *battle_flags |= 4;
        Effect_Reset();
    }
}

/* func_801EF384 */
MATCH static void BMagic_SkillStrikeDashUpdate(void) {
    BMagicSkillStrikeStepHandlers handlers;

    handlers = g_BMagicSkillStrikeDashModeHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}

/* func_801EF3F0 */
MATCH void BMagic_SkillStrikeDashInit(void) {
    BattleEffect* slot;
    PartyMember*  work;
    u32           index;
    u8            active;
    u8            i;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(0xC, 2);
    for (i = 0; i < 3; i++) {
        BMAGIC_ALLOC_BATTLER_EFFECT();
        work                                            = SELF(PartyMember);
        g_BattleEffects[index & BYTE_MASK].header.mode  = 3;
        g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
        g_BattleEffects[index & BYTE_MASK].header.step  = 0;
        g_BattleEffects[index & BYTE_MASK].effect_type  = BMAGIC_EFFECT_SKILL_STRIKE;
        g_BattleEffects[index & BYTE_MASK].param.timer  = i;
        g_BattleEffects[index & BYTE_MASK].target.party = work;
        SELF(PartyMember)->param.timer++;
    }
    SELF(PartyMember)->clut_select  = Battle_CopyCellPalette(g_BattleEffectBattler);
    SELF(PartyMember)->palette_8bit = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->active_flags = g_BattleEffectBattler->active_flags;
    Battle_SetCellPaletteStp(SELF(PartyMember));
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RestorePaletteAndReleaseActive.inc.c"

/* func_801EF6AC */
MATCH void BMagic_SkillStrikeDashEnd(void) {
    EFFECT_RESTORE_PALETTE_AND_RELEASE_ACTIVE();
}

/* func_801EF728 */
MATCH void BMagic_SkillStrikeDashStartPlay(void) {
    u16* flags;

    BATTLE_RAISE_EFFECT_PLAYING();
}

/* func_801EF75C */
MATCH static void BMagic_SkillStrikeSurgeUpdate(void) {
    BMagicSkillStrikeStepHandlers handlers;

    handlers = g_BMagicSkillStrikeSurgeModeHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}

/* func_801EF7C8 */
MATCH void BMagic_SkillStrikeTwoBlowsInit(void) {
    BattleEffect* slot;
    PartyMember*  work;
    u32           index;
    u8            active;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(0xC, 2);
    BMAGIC_ALLOC_BATTLER_EFFECT();
    work                                            = SELF(PartyMember);
    g_BattleEffects[index & BYTE_MASK].header.mode  = 4;
    g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[index & BYTE_MASK].header.step  = 0;
    g_BattleEffects[index & BYTE_MASK].effect_type  = BMAGIC_EFFECT_SKILL_STRIKE;
    g_BattleEffects[index & BYTE_MASK].target.party = work;
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
}

/* func_801EF9D4 */
MATCH void BMagic_SkillStrikeTwoBlowsEnd(void) {
    MAGIC008_RELEASE_ACTIVE_AT_END();
}

/* func_801EFA40 */
MATCH void BMagic_SkillStrikeTwoBlowsStartPlay(void) {
    u16* flags;

    BATTLE_RAISE_EFFECT_PLAYING();
}

/* func_801EFA74 */
MATCH static void BMagic_SkillStrikeThreeBlowsUpdate(void) {
    BMagicSkillStrikeModeHandlers handlers;

    handlers = g_BMagicSkillStrikeThreeBlowsStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CopyActiveBattlerToSlot.inc.c"

static u32  BMagic_SkillStrikeFollowUp(void);
static void Effect_DrawScreenFade(void);

/* func_801EFAD4 */
MATCH void BMagic_SkillStrikeThreeBlowsInit(void) {
    BattleEffect* slot;
    PartyMember*  work;
    u32           index;
    u8            active;

    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(0xC, 2);
    BMAGIC_ALLOC_BATTLER_EFFECT();
    work                                            = SELF(PartyMember);
    g_BattleEffects[index & BYTE_MASK].header.mode  = 5;
    g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[index & BYTE_MASK].header.step  = 0;
    g_BattleEffects[index & BYTE_MASK].effect_type  = BMAGIC_EFFECT_SKILL_STRIKE;
    g_BattleEffects[index & BYTE_MASK].target.party = work;
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
}

/* func_801EFC90 */
MATCH void BMagic_SkillStrikeThreeBlowsEnd(void) {
    MAGIC008_RELEASE_ACTIVE_AT_END();
}

/* func_801EFCFC */
MATCH void BMagic_SkillStrikeThreeBlowsStartPlay(void) {
    u16* flags;

    BATTLE_RAISE_EFFECT_PLAYING();
}

/* func_801EFD30 */
MATCH static void BMagic_SkillStrikeUpdate(void) {
    BMagicSkillStrikeModeHandlers handlers;

    handlers = g_BMagicSkillStrikeModeHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);
}

/* func_801EFD90 */
MATCH void BMagic_SkillStrikeInit(void) {
    BattleEffect* slot;
    PartyMember*  work;
    u32           index;
    u8            active;
    u8            i;
    u16*          dest;
    u16*          src;
    PartyMember*  actor;

    SELF(PartyMember)->facing       = g_BattleEffectBattler->facing;
    actor                           = g_BattleEffectBattler;
    work                            = SELF(PartyMember);
    work->pos.x.fixed               = actor->pos.x.fixed;
    work->pos.y.fixed               = actor->pos.y.fixed;
    work->pos.z.fixed               = actor->pos.z.fixed;
    SELF(PartyMember)->pick.variant = BMagic_SkillStrikeFollowUp();
    SELF(PartyMember)->param.timer  = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(0xC, 2);
    BMAGIC_ALLOC_BATTLER_EFFECT();
    work                                            = SELF(PartyMember);
    g_BattleEffects[index & BYTE_MASK].header.mode  = BMAGIC_SKILL_STRIKE_EFFECT_STRIKE;
    g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[index & BYTE_MASK].header.step  = 0;
    g_BattleEffects[index & BYTE_MASK].effect_type  = BMAGIC_EFFECT_SKILL_STRIKE;
    g_BattleEffects[index & BYTE_MASK].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
}

/* func_801F0018 */
MATCH void BMagic_SkillStrikeSpawnFollowUp(void) {
    PartyMember* actor;
    PartyMember* work;
    u8           slot;

    if (SELF(PartyMember)->param.timer != 0) {
        return;
    }
    if (SELF(PartyMember)->pick.variant != BMAGIC_SKILL_STRIKE_FOLLOW_UP_NONE) {
        actor                          = g_Battle.selected_actor;
        SELF(PartyMember)->pos.x.fixed = actor->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = actor->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = actor->pos.z.fixed;
        if (Battle_TryStatChange(g_BattleStatChangeStats[SELF(PartyMember)->pick.variant & 3],
                                 g_Battle.target_selector) &
            BYTE_MASK) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72);
            g_BattleEffects[slot].target.party = SELF(PartyMember);
            g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
            g_BattleEffects[slot].arg.count    = 21;
            g_BattleEffects[slot].timer        = 8;
            SELF(PartyMember)->param.timer++;
        } else {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 72) & BYTE_MASK;
            work                               = SELF(PartyMember);
            g_BattleEffects[slot].pick.variant = 8;
            g_BattleEffects[slot].arg.count    = 21;
            g_BattleEffects[slot].timer        = 8;
            g_BattleEffects[slot].target.party = work;
            SELF(PartyMember)->param.timer++;
        }
    }
    Battle_SelectActiveBattlerScript(4, 0);
    g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
    SELF(PartyMember)->header.mode++;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801F0230 */
MATCH static u32 BMagic_SkillStrikeFollowUp(void) {
    return g_Battle.action_id == ABILITY_MIND_FLAY ? BMAGIC_SKILL_STRIKE_FOLLOW_UP_MIND_FLAY
                                                   : BMAGIC_SKILL_STRIKE_FOLLOW_UP_NONE;
}

/* func_801F0250 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801F0294 */
MATCH void BMagic_SkillStrikeGrowRun(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_ALIVE(BMagicSkillStrikeSequenceStepHandlers, g_BMagicSkillStrikeGrowStepHandlers)}

/* func_801F0330 */
MATCH void BMagic_SkillStrikeGrowStart(void) {
    SELF(PartyMember)->scale.x    = COORD_ONE;
    SELF(PartyMember)->scale.y    = COORD_ONE;
    SELF(PartyMember)->scale_flag = 2;
    SELF(PartyMember)->arg.count  = 0x1E;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F037C */
MATCH void BMagic_SkillStrikeGrowScaleUp(void) {
    PartyMember* work = SELF(PartyMember);
    u8           timer;

    timer          = work->arg.vars - 1;
    work->arg.vars = timer;
    work->scale.x += 0x400;
    work->scale.y += 0x800;
    if (timer == 0) {
        SELF(PartyMember)->arg.vars = Battle_SelectStepRule();
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F03FC */
MATCH void BMagic_SkillStrikeGrowStrike(void) {
    u8 counter;

    Script_AnimStepOnce();
    counter                      = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = counter;
    if (!(counter & BYTE_MASK)) {
        Battle_MarkDamaged(g_Battle.target_selector);
        Battle_PlayActiveBattlerSE(2, 4);
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F047C */
MATCH void BMagic_SkillStrikeGrowWait(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        SELF(PartyMember)->arg.count = 0xF;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F04DC */
MATCH void BMagic_SkillStrikeGrowScaleDown(void) {
    Actor* work;
    u8     timer;

    work          = SELF(Actor);
    timer         = work->timer - 1;
    work->timer   = timer;
    work->scale.x = work->scale.x - 0x800;
    work->scale.y = work->scale.y - 0x1000;
    if (timer == 0) {
        g_BattleEffectBattler->param.timer = 0xFF;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0548 */
MATCH void Effect_End(void) {
    Effect_Reset();
}

/* func_801F0568 */
MATCH void BMagic_SkillStrikeGlowRun(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_ALIVE(BMagicSkillStrikeGlowStepHandlers, g_BMagicSkillStrikeGlowStepHandlers)}

/* Starts the effect: semi-transparent, tinted, at the scroll target on the battler's depth. */
/* func_801F05FC */
MATCH void BMagic_SkillStrikeGlowStart(void) {
    PartyMember* work;
    s8           value;

    SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    value                             = 1;
    SELF(PartyMember)->tint.rgb.flags = value;
    SELF(PartyMember)->rotation       = value;
    value                             = -0x80;
    SELF(PartyMember)->tint.rgb.r     = value;
    SELF(PartyMember)->tint.rgb.g     = value;
    SELF(PartyMember)->tint.rgb.b     = value;
    work                              = SELF(PartyMember);
    work->pos.x.fixed                 = ((AreaScrollTarget*)&g_AreaScrollTargetX)->x;
    work->pos.y.fixed                 = ((AreaScrollTarget*)&g_AreaScrollTargetX)->y;
    work->pos.z.fixed                 = g_BattleEffectBattler->pos.z.fixed;
    work->scale_flag                  = 2;
    work->scale.x                     = 0x18000;
    work->scale.y                     = 0x28000;
    SELF(PartyMember)->clut_select    = g_BattleEffectBattler->clut_select;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
    SELF(PartyMember)->arg.count = 0x20;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F0710 */
MATCH void BMagic_SkillStrikeGlowBrighten(void) {
    u8 count;

    SELF(PartyMember)->tint.rgb.r += 3;
    SELF(PartyMember)->tint.rgb.g += 3;
    SELF(PartyMember)->tint.rgb.b += 3;
    count                       = SELF(PartyMember)->arg.vars - 1;
    SELF(PartyMember)->arg.vars = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->arg.vars = Battle_SelectStepRule();
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F07D4 */
MATCH void BMagic_SkillStrikeGlowStrike(void) {
    u8 counter;

    Script_AnimStepOnce();
    counter                      = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = counter;
    if (!(counter & BYTE_MASK)) {
        Battle_MarkDamaged(g_Battle.target_selector);
        Battle_PlayActiveBattlerSE(2, 4);
        SELF(PartyMember)->arg.count = 0x20;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0864 */
MATCH void BMagic_SkillStrikeGlowWait(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        SELF(PartyMember)->arg.count = 0x20;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F08C4 */
MATCH void BMagic_SkillStrikeGlowDim(void) {
    u8 counter;

    SELF(PartyMember)->tint.rgb.r -= 3;
    SELF(PartyMember)->tint.rgb.g -= 3;
    SELF(PartyMember)->tint.rgb.b -= 3;
    counter                      = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = counter;
    if (!(counter & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer = 0xFF;
        Effect_Reset();
    }
}

/* func_801F0964 */
MATCH void BMagic_SkillStrikeEffectUpdate(void) {
    BMagicSkillStrikeStepHandlers handlers;

    handlers = g_BMagicSkillStrikeStepHandlers;
    SYS_DISPATCH_TASK(handlers.steps, step, g_Self);
}

/* func_801F09D0 */
MATCH void BMagic_SkillStrikeEffectStart(void) {
    SELF(PartyMember)->arg.vars    = Battle_SelectStepRule();
    SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    Area_AddGridActor();
}

/* func_801F0A20 */
MATCH void BMagic_SkillStrikeEffectSwing(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        Script_AnimStepOnce();
        Battle_PlayActiveBattlerSE(2, 4);
        SELF(PartyMember)->header.step += 1;
    } else if (Script_AnimStepOnce() & BYTE_MASK) {
        Battle_PlayActiveBattlerSE(2, 4);
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.step += 1;
    }
    Area_AddGridActor();
}

/* func_801F0AC8 */
MATCH void BMagic_SkillStrikeEffectHit(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        Battle_MarkDamaged(g_Battle.target_selector);
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
    Area_AddGridActor();
}

/* func_801F0B44 */
MATCH void BMagic_SkillStrikeEffectEnd(void) {
    if (SELF(PartyMember)->arg.count < 0xCU) {
        if (g_Battle.action_id != ABILITY_FEIGN_SWING) {
            Effect_DrawScreenFade();
        }
        SELF(PartyMember)->arg.count += 4;
        return;
    }
    Effect_Reset();
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DrawScreenFade.inc.c"

/* func_801F0DA8 */
MATCH void BMagic_SkillStrikeDashRun(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_RUNNING(BMagicSkillStrikeSequenceStepHandlers, g_BMagicSkillStrikeDashStepHandlers)}

/* func_801F0E54 */
MATCH void BMagic_SkillStrikeDashStart(void) {
    s8 tint;

    SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    SELF(PartyMember)->tint.rgb.flags = 1;
    SELF(PartyMember)->rotation       = 1;
    tint                              = -0x50;
    SELF(PartyMember)->tint.rgb.r     = tint;
    SELF(PartyMember)->tint.rgb.g     = tint;
    SELF(PartyMember)->tint.rgb.b     = tint;
    SELF(PartyMember)->clut_select    = g_BattleEffectBattler->clut_select;
    SELF(PartyMember)->facing         = g_BattleEffectBattler->facing;
    SELF(PartyMember)->pos.x.fixed    = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed    = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed    = g_BattleEffectBattler->pos.z.fixed;
    SELF(PartyMember)->vars[0]        = g_BMagicSkillStrikeDashOffsets[SELF(PartyMember)->param.timer].x;
    SELF(PartyMember)->vars[1]        = g_BMagicSkillStrikeDashOffsets[SELF(PartyMember)->param.timer].y;
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->arg.vars = Battle_SelectStepRule();
    SELF(PartyMember)->header.step += 1;
}

/* func_801F0FA4 */
MATCH void BMagic_SkillStrikeDashFlicker(void) {
    u8 frames_left;

    if (g_FrameCount & 0x1) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        Script_AnimStepOnce();
        frames_left                  = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count = frames_left;
        if (!(frames_left & BYTE_MASK)) {
            SELF(PartyMember)->arg.count = SELF(PartyMember)->param.timer + 4;
            SELF(PartyMember)->header.step += 1;
        }
    } else {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
    }
}

/* func_801F1090 */
MATCH void BMagic_SkillStrikeDashStrike(void) {
    u8 frames_left;

    if (g_FrameCount & 0x1) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        frames_left                    = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count   = frames_left;
        if (!(frames_left & BYTE_MASK)) {
            if (SELF(PartyMember)->param.timer == 0) {
                Battle_PlayActiveBattlerSE(2, 4);
                Battle_MarkDamaged(g_BattleTargetSelector);
            }
            SELF(PartyMember)->header.step += 1;
        }
    } else {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
    }
}

/* func_801F117C */
MATCH void BMagic_SkillStrikeDashWait(void) {
    if ((Script_AnimStepOnce() & BYTE_MASK) != 0u) {
        SELF(PartyMember)->header.step += 1u;
    }
}

/* func_801F11C4 */
MATCH void BMagic_SkillStrikeDashFade(void) {
    SELF(PartyMember)->tint.rgb.r -= 3;
    SELF(PartyMember)->tint.rgb.g -= 3;
    SELF(PartyMember)->tint.rgb.b -= 3;
    if ((s8)SELF(PartyMember)->tint.rgb.r == -0x80) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F1274 */
MATCH void BMagic_SkillStrikeDashClear(void) {
    Effect_Reset();
}

/* func_801F1294 */
MATCH void BMagic_SkillStrikeTwoBlowsUpdate(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_ALIVE(BMagicSkillStrikeTwoBlowsStepHandlers, g_BMagicSkillStrikeTwoBlowsStepHandlers)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetDuration.inc.c"

/* func_801F1384 */
MATCH void BMagic_SkillStrikeTwoBlowsStrike(void) {
    u8 timer;

    MAGIC008_COUNT_DOWN_MARK_DAMAGED(2);
}

/* func_801F1400 */
MATCH void BMagic_SkillStrikeTwoBlowsWait(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        if (SELF(PartyMember)->header.step == 5) {
            g_BattleEffectBattler->param.timer = 0xFF;
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F1474 */
MATCH void BMagic_SkillStrikeTwoBlowsHit(void) {
    /* FAKE: retail reserves 16 bytes of frame that no statement uses; pure C differs only in that frame. */
    FAKE_STACK_PADS(u8, 16);
    u8 count;

    MAGIC008_HIT_OR_ABORT(6);
}

/* func_801F16E8 */
MATCH void BMagic_SkillStrikeTwoBlowsClear(void) {
    Effect_Reset();
}

/* func_801F1708 */
MATCH void BMagic_SkillStrikeThreeBlowsRun(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_ALIVE(BMagicSkillStrikeThreeBlowsStepHandlers, g_BMagicSkillStrikeComboStepHandlers)}

/* func_801F17BC */
MATCH void BMagic_SkillStrikeThreeBlowsStart(void) {
    BMAGIC_RELOAD_TIMER_AND_STEP();
}

/* func_801F1804 */
MATCH void BMagic_SkillStrikeThreeBlowsStrike(void) {
    u8 timer;

    MAGIC008_COUNT_DOWN_MARK_DAMAGED(2);
}

/* func_801F1880 */
MATCH void BMagic_SkillStrikeThreeBlowsWait(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        if (SELF(PartyMember)->header.step == 8) {
            g_BattleEffectBattler->param.timer = 0xFF;
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F18F4 */
MATCH void BMagic_SkillStrikeThreeBlowsHit(void) {
    /* FAKE: retail reserves 16 bytes of frame that no statement uses; pure C differs only in that frame. */
    FAKE_STACK_PADS(u8, 16);
    u8 count;

    MAGIC008_HIT_OR_ABORT(9);
    if (SELF(PartyMember)->header.step != 9 && g_Battle.action_id == ABILITY_MULTISTRIKE && RANDOM_MASK(7) == 0) {
        g_BattleEffectBattler->param.timer = 0xFF;
        SELF(PartyMember)->header.step     = 9;
    }
}

/* func_801F1BCC */
MATCH void BMagic_SkillStrikeThreeBlowsClear(void) {
    Effect_Reset();
}
