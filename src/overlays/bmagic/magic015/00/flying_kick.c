/* magic015: one source file; the bytes show no boundary inside this image. */
#include "magic015_00.h"

/* func_801EECA0 */
MATCH void BMagic_ChargeUpdate(void) {
    BMagicFlyingKickModeHandlers table = g_BMagicChargeTaskModeHandlers;

    SYS_DISPATCH_TASK(table.steps, mode, g_Self);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CopyActiveBattlerToSlot.inc.c"

/* func_801EED0C */
MATCH void BMagic_ChargeInit(void) {
    PartyMember* work;
    u32          index;
    PartyMember* owner;
    u8           i;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(8, 2);
    for (i = 0; i < 4; i++) {
        index = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_CHARGE_FLYING_KICK);
        Effect_CopyActiveBattlerToSlot(index);
        work                                            = SELF(PartyMember);
        g_BattleEffects[index & BYTE_MASK].effect_type  = BMAGIC_EFFECT_CHARGE_FLYING_KICK;
        g_BattleEffects[index & BYTE_MASK].header.mode  = BMAGIC_CHARGE_EFFECT_TRAIL;
        g_BattleEffects[index & BYTE_MASK].header.step  = 0;
        g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
        g_BattleEffects[index & BYTE_MASK].arg.count    = (i ^ 3) + 1;
        g_BattleEffects[index & BYTE_MASK].param.timer  = i ^ 3;
        g_BattleEffects[index & BYTE_MASK].target.party = work;
        SELF(PartyMember)->param.timer++;
    }
    index = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_CHARGE_FLYING_KICK);
    Effect_CopyActiveBattlerToSlot(index);
    owner                                           = SELF(PartyMember);
    g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[index & BYTE_MASK].header.mode  = BMAGIC_CHARGE_EFFECT_LEAD;
    g_BattleEffects[index & BYTE_MASK].header.step  = 0;
    g_BattleEffects[index & BYTE_MASK].effect_type  = BMAGIC_EFFECT_CHARGE_FLYING_KICK;
    g_BattleEffects[index & BYTE_MASK].target.party = owner;
    SELF(PartyMember)->param.timer++;
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
    SELF(PartyMember)->clut_select  = Battle_CopyCellPalette(g_BattleEffectBattler);
    SELF(PartyMember)->palette_8bit = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->active_flags = g_BattleEffectBattler->active_flags;
    Battle_SetCellPaletteStp(SELF(PartyMember));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RestorePaletteAndReleaseActive.inc.c"

/* func_801EF150 */
MATCH void BMagic_ChargeEnd(void) {
    EFFECT_RESTORE_PALETTE_AND_RELEASE_ACTIVE();
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

#include "shared/Effect_PlayOnce.inc.c"

/* func_801EF248 */
MATCH void BMagic_AirRaidUpdate(void) {
    BMagicFlyingKickModeHandlers table = g_BMagicAirRaidModeHandlers;

    SYS_DISPATCH_TASK(table.steps, mode, g_Self);
}

/* func_801EF2B4 */
MATCH void BMagic_ChargeCopyBattler(void) {
    PartyMember* work;
    u32          index;
    u8           i;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->clut_select  = Battle_CopyCellPalette(g_BattleEffectBattler);
    SELF(PartyMember)->palette_8bit = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->active_flags = g_BattleEffectBattler->active_flags;
    Battle_SetCellPaletteStp(SELF(PartyMember));
    Battle_ClearCellPaletteEntry(SELF(PartyMember));
    Battle_SelectActiveBattlerScript(8, 2);
    SELF(PartyMember)->param.timer = 0;
    for (i = 0; i < 3; i++) {
        index = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_CHARGE_FLYING_KICK);
        Effect_CopyActiveBattlerToSlot(index);
        work                                            = SELF(PartyMember);
        g_BattleEffects[index & BYTE_MASK].header.mode  = 2;
        g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
        g_BattleEffects[index & BYTE_MASK].effect_type  = BMAGIC_EFFECT_CHARGE_FLYING_KICK;
        g_BattleEffects[index & BYTE_MASK].header.step  = 0;
        g_BattleEffects[index & BYTE_MASK].param.timer  = i;
        g_BattleEffects[index & BYTE_MASK].arg.count    = i * 2 + 1;
        g_BattleEffects[index & BYTE_MASK].target.party = work;
        SELF(PartyMember)->param.timer++;
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
    SELF(PartyMember)->header.mode++;
}

/* func_801EF594 */
MATCH void BMagic_AirRaidEnd(void) {
    EFFECT_RESTORE_PALETTE_AND_RELEASE_ACTIVE();
}

/* func_801EF610 */
MATCH void BMagic_AirRaidStartPlay(void) {
    u16* flags;

    BATTLE_RAISE_EFFECT_PLAYING();
}

/* func_801EF644 */
MATCH void BMagic_FlyingKickUpdate(void) {
    BMagicFlyingKickModeHandlers table = g_BMagicFlyingKickTaskModeHandlers;

    SYS_DISPATCH_TASK(table.steps, mode, g_Self);
}

/* func_801EF6B0 */
MATCH void BMagic_FlyingKickInit(void) {
    PartyMember* work;
    u32          index;

    SELF(PartyMember)->facing           = g_BattleEffectBattler->facing;
    SELF(PartyMember)->pos.x.fixed      = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed      = g_BattleEffectBattler->pos.y.fixed;
    COORD_INT(SELF(PartyMember)->pos.z) = COORD_INT(g_BattleEffectBattler->pos.z);
    SELF(PartyMember)->param.timer      = 1;
    Battle_SelectActiveBattlerScript(8, 0);
    index = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_CHARGE_FLYING_KICK);
    Effect_CopyActiveBattlerToSlot(index);
    work                                            = SELF(PartyMember);
    g_BattleEffects[index & BYTE_MASK].header.mode  = BMAGIC_FLYING_KICK_EFFECT_IMAGE;
    g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
    g_BattleEffects[index & BYTE_MASK].header.step  = 0;
    g_BattleEffects[index & BYTE_MASK].effect_type  = BMAGIC_EFFECT_CHARGE_FLYING_KICK;
    g_BattleEffects[index & BYTE_MASK].arg.count    = 0;
    g_BattleEffects[index & BYTE_MASK].target.party = work;
    SELF(PartyMember)->clut_select                  = Battle_CopyCellPalette(g_BattleEffectBattler);
    SELF(PartyMember)->palette_8bit                 = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->active_flags                 = g_BattleEffectBattler->active_flags;
    Battle_SetCellPaletteStp(SELF(PartyMember));
    Battle_ClearCellPaletteEntry(SELF(PartyMember));
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
    SELF(PartyMember)->header.mode++;
}

/* func_801EF93C */
MATCH void BMagic_FlyingKickEnd(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        Battle_CopyPalette();
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        Battle_SelectActiveBattlerScript(4, 0);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF9B0 */
MATCH void BMagic_FlyingKickStartPlay(void) {
    u16* flags;

    BATTLE_RAISE_EFFECT_PLAYING();
}

/* func_801EF9E4 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EFA28 */
MATCH void BMagic_ChargeLeadUpdate(void) {
    BMagicChargeLeadStepHandlers handlers = g_BMagicChargeLeadStepHandlers;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Area_AddGridActor();
    }
}

/* func_801EFAE4 */
MATCH void BMagic_ChargeLeadStart(void) {
    if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
        SELF(PartyMember)->header.step += 1;
    } else {
        SELF(PartyMember)->header.step += 2;
    }
    SELF(PartyMember)->clut_select = g_BattleEffectBattler->clut_select;
    SELF(PartyMember)->rotation    = 1;
    SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
}

/* func_801EFB90 */
MATCH void BMagic_ChargeLeadWaitAnim(void) {
    if ((Script_AnimStepOnce() & BYTE_MASK) != 0u) {
        SELF(PartyMember)->header.step += 1u;
    }
}

/* func_801EFBD8 */
MATCH void BMagic_ChargeLeadStrike(void) {
    PartyMember** actor_cell;
    PartyMember*  record;
    PartyMember*  member;
    s32           heading;

    actor_cell = &g_Battle.selected_actor;
    Battle_MoveRangeToward((BattleRange*)*actor_cell, 0x60);
    if (Battle_IsInRange((BattleRange*)*actor_cell, 0xC000) != 0) {
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            Battle_PlayActiveBattlerSE(2, 0);
        }
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 0x03));
        Battle_MarkDamaged(g_Battle.target_selector);
        record            = SELF(PartyMember);
        heading           = ratan2(g_BattleEffectBattler->pos.x.fixed - record->pos.x.fixed,
                                   g_BattleEffectBattler->pos.y.fixed - record->pos.y.fixed);
        member            = SELF(PartyMember);
        member->vars[0]   = heading;
        member->vars[2]   = 0x40;
        member->arg.count = 0x10;
        member->vars[5]   = -8;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EFCC4 */
MATCH void BMagic_ChargeLeadReturn(void) {
    PartyMember* member;
    s32          dz;
    u8           timer;

    SELF(PartyMember)->pos.x.fixed += FIXED_MUL(rsin(SELF(PartyMember)->vars[0]), 0x2000);
    SELF(PartyMember)->pos.y.fixed += FIXED_MUL(rcos(SELF(PartyMember)->vars[0]), 0x2000);
    member                   = SELF(PartyMember);
    dz                       = member->vars[2] + member->vars[5];
    timer                    = member->arg.count - 1;
    member->arg.count        = timer;
    member->vars[2]          = dz;
    COORD_INT(member->pos.z) = (u16)COORD_INT(member->pos.z) + dz;
    if (timer == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFD7C */
MATCH void BMagic_ChargeLeadWaitTrail(void) {
    if (g_BattleEffectBattler->param.timer == 1) {
        SELF(PartyMember)->scale.x    = COORD_ONE;
        SELF(PartyMember)->scale.y    = COORD_ONE;
        SELF(PartyMember)->scale_flag = 2;
        SELF(PartyMember)->arg.count  = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFDE8 */
MATCH void BMagic_ChargeLeadStretch(void) {
    u8 timer;

    timer = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->scale.x -= 0x2000;
    SELF(PartyMember)->scale.y += 0x3000;
    COORD_INT(SELF(PartyMember)->pos.z) = (u16)COORD_INT(SELF(PartyMember)->pos.z) + 0x20;
    SELF(PartyMember)->arg.count        = timer;
    if (timer == 0) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        SELF(PartyMember)->arg.count   = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFE84 */
MATCH void BMagic_ChargeLeadRestore(void) {
    PartyMember* work = SELF(PartyMember);
    u8           timer;

    timer           = work->arg.count - 1;
    work->arg.count = timer;
    work->scale.x += 0x2000;
    work->scale.y -= 0x3000;
    if (timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EFEFC */
MATCH void Effect_End(void) {
    Effect_Reset();
}

/* func_801EFF1C */
MATCH void BMagic_ChargeTrailUpdate(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_RUNNING(BMagicChargeTrailStepHandlers, g_BMagicChargeTrailStepHandlers)}

/* func_801EFFC0 */
MATCH void BMagic_ChargeTrailStart(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.rgb.flags = 1;
        SELF(PartyMember)->tint.rgb.r     = (u8) - ((SELF(PartyMember)->param.timer + 1) * 0x14);
        SELF(PartyMember)->tint.rgb.g     = (u8) - ((SELF(PartyMember)->param.timer + 1) * 0x14);
        SELF(PartyMember)->tint.rgb.b     = (u8) - ((SELF(PartyMember)->param.timer + 1) * 0x14);
        SELF(PartyMember)->rotation       = 0;
        SELF(PartyMember)->clut_select    = g_BattleEffectBattler->clut_select;
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            SELF(PartyMember)->header.step += 1;
        } else {
            SELF(PartyMember)->header.step += 2;
        }
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
    }
}

/* func_801F014C */
MATCH void BMagic_ChargeTrailWaitAnim(void) {
    if ((Script_AnimStepOnce() & BYTE_MASK) != 0u) {
        SELF(PartyMember)->header.step += 1u;
    }
}

/* func_801F0194 */
MATCH void BMagic_ChargeTrailApproach(void) {
    PartyMember** selected;
    PartyMember*  member;

    selected = &g_Battle.selected_actor;
    Battle_MoveRangeToward((BattleRange*)*selected, 0x60);
    if (Battle_IsInRange((BattleRange*)*selected, 0xC000) != 0) {
        SELF(PartyMember)->vars[0] = ratan2(g_BattleEffectBattler->pos.x.fixed - SELF(PartyMember)->pos.x.fixed,
                                            g_BattleEffectBattler->pos.y.fixed - SELF(PartyMember)->pos.y.fixed);
        member                     = SELF(PartyMember);
        member->vars[2]            = 0x40;
        member->arg.count          = 0x10;
        member->vars[5]            = -8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0248 */
MATCH void BMagic_ChargeTrailReturn(void) {
    u8 timer;

    SELF(PartyMember)->pos.x.fixed += FIXED_MUL(rsin(SELF(PartyMember)->vars[0]), 0x2000);
    SELF(PartyMember)->pos.y.fixed += FIXED_MUL(rcos(SELF(PartyMember)->vars[0]), 0x2000);
    SELF(PartyMember)->vars[2] += SELF(PartyMember)->vars[5];
    COORD_INT(SELF(PartyMember)->pos.z) = (u16)COORD_INT(SELF(PartyMember)->pos.z) + SELF(PartyMember)->vars[2];
    timer                               = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count        = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickDownAndClear.inc.c"

static void BMagic_PushGroundMatrix(void);
static void BMagic_PushTargetMatrix(void);
static void BMagic_DrawShadow(void);

/* func_801F0334 */
MATCH void BMagic_ChargeImageUpdate(void) {
    Callback handlers[BMAGIC_BATTLER_MODE_COUNT];

    memcpy(handlers, g_BMagicChargeImageStepHandlers, sizeof(handlers));
    SYS_DISPATCH_BYTE(handlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Area_AddGridActor();
        if (SELF(PartyMember)->arg.count != 0 && SELF(PartyMember)->param.timer == 0 &&
            SELF(PartyMember)->header.step < 5) {
            if (SELF(PartyMember)->header.step < 4) {
                BMagic_PushGroundMatrix();
            } else {
                BMagic_PushTargetMatrix();
            }
            BMagic_DrawShadow();
            PopMatrix();
        }
    }
}

/* func_801F045C */
MATCH void BMagic_ChargeImageStart(void) {
    PartyMember* task;
    s8           tint;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->clut_select = g_BattleEffectBattler->clut_select;
        SELF(PartyMember)->rotation    = SELF(PartyMember)->param.timer == 0;
        if (SELF(PartyMember)->param.timer != 0) {
            SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
            SELF(PartyMember)->tint.rgb.flags = 1;
            task                              = SELF(PartyMember);
            tint                              = -0x40;
            task->tint.rgb.b                  = tint;
            task->tint.rgb.g                  = tint;
            task->tint.rgb.r                  = tint;
        }
        task                         = SELF(PartyMember);
        task->vars[2]                = 0x80;
        task->vars[5]                = -2;
        task->scale.x                = 0x10000;
        task->scale.y                = 0x10000;
        task->scale_flag             = 2;
        SELF(PartyMember)->arg.count = 0x10;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0570 */
MATCH void BMagic_ChargeImageRise(void) {
    PartyMember** selected;
    PartyMember*  member;
    s32           dz;
    u8            timer;

    selected = &g_Battle.selected_actor;
    Battle_StepRangeTowardOffset((BattleRange*)*selected, 0x1800, 0);
    member                   = SELF(PartyMember);
    timer                    = member->arg.count - 1;
    dz                       = member->vars[2] + member->vars[5];
    member->vars[2]          = dz;
    COORD_INT(member->pos.z) = (u16)COORD_INT(member->pos.z) + dz;
    member->scale.x          = member->scale.x - 0x800;
    member->scale.y          = member->scale.y + 0x1000;
    member->arg.count        = timer;
    if (timer == 0) {
        SELF(PartyMember)->pos.x.fixed      = (*selected)->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed      = (*selected)->pos.y.fixed;
        COORD_INT(SELF(PartyMember)->pos.z) = (u16)COORD_INT((*selected)->pos.z) + 0xC00;
        Battle_StepRangeTowardOffset((BattleRange*)g_BattleEffectBattler, 0x20000, 0);
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0654 */
MATCH void BMagic_ChargeImageStrike(void) {
    PartyMember* task;
    s8           tint;
    u8           timer;

    timer                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 4) {
        task          = SELF(PartyMember);
        task->scale.x = 0x8000;
        task->scale.y = 0x18000;
        if (task->param.timer != 0) {
            task->tint.rgb.r              = -((task->param.timer * 16) + 0x30);
            SELF(PartyMember)->tint.rgb.g = -((SELF(PartyMember)->param.timer * 16) + 0x40);
            SELF(PartyMember)->tint.rgb.b = -((SELF(PartyMember)->param.timer * 16) + 0x40);
        } else {
            SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
            SELF(PartyMember)->tint.rgb.flags = 1;
            SELF(PartyMember)->tint.rgb.r     = 0x30;
            tint                              = -0x40;
            SELF(PartyMember)->tint.rgb.g     = tint;
            SELF(PartyMember)->tint.rgb.b     = tint;
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0770 */
MATCH void BMagic_ChargeImageFall(void) {
    PartyMember* work;
    PartyMember* member;
    PartyMember* flag;
    u8           countdown;

    Battle_StepRangeTowardOffset((BattleRange*)g_Battle.selected_actor, 0x2000, 0);
    work                   = SELF(PartyMember);
    countdown              = work->arg.count + 1;
    work->arg.count        = countdown;
    COORD_INT(work->pos.z) = (u16)COORD_INT(work->pos.z) - 0xC0;
    if (countdown == 0x14) {
        member             = SELF(PartyMember);
        member->scale_flag = 0;
        flag               = SELF(PartyMember);
        member->vars[2]    = 0x48;
        member->vars[5]    = -8;
        member->scale.x    = COORD_ONE;
        member->scale.y    = COORD_ONE;
        if (flag->param.timer == 0) {
            Battle_MarkDamaged(g_Battle.target_selector);
            if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
                Battle_PlayActiveBattlerSE(2, 0);
            }
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 0x03));
        }
        SELF(PartyMember)->header.step++;
    }
}

/* func_801F0864 */
MATCH void BMagic_ChargeImageRejoin(void) {
    s32 speed;

    if (SELF(PartyMember)->param.timer != 0) {
        if ((s8)SELF(PartyMember)->tint.rgb.r != -0x80) {
            SELF(PartyMember)->tint.rgb.r -= g_BMagicChargeImageTintSteps[SELF(PartyMember)->param.timer - 1].r;
            SELF(PartyMember)->tint.rgb.g -= g_BMagicChargeImageTintSteps[SELF(PartyMember)->param.timer - 1].gb;
            SELF(PartyMember)->tint.rgb.b -= g_BMagicChargeImageTintSteps[SELF(PartyMember)->param.timer - 1].gb;
        }
    } else {
        if ((s8)SELF(PartyMember)->tint.rgb.r != 0) {
            SELF(PartyMember)->tint.rgb.r -= 3;
            SELF(PartyMember)->tint.rgb.g += 4;
            SELF(PartyMember)->tint.rgb.b += 4;
        }
    }
    if (SELF(PartyMember)->arg.count != 16) {
        SELF(PartyMember)->arg.count--;
    }
    Script_AnimStepOnce();
    Battle_StepRangeTowardOffset((BattleRange*)g_BattleActiveActor, 0x2000, 0);
    speed                               = SELF(PartyMember)->vars[2] + SELF(PartyMember)->vars[5];
    SELF(PartyMember)->vars[2]          = speed;
    COORD_INT(SELF(PartyMember)->pos.z) = (u16)COORD_INT(SELF(PartyMember)->pos.z) + speed;
    if ((SELF(PartyMember)->vars[2] < 0) && (SELF(PartyMember)->pos.z.fixed < g_Battle.selected_actor->pos.z.fixed)) {
        if (SELF(PartyMember)->param.timer != 0) {
            g_BattleEffectBattler->param.timer--;
            Effect_Reset();
        } else {
            SELF(PartyMember)->tint.rgb.r  = 0;
            SELF(PartyMember)->tint.rgb.g  = 0;
            SELF(PartyMember)->tint.rgb.b  = 0;
            SELF(PartyMember)->pos.z.fixed = g_Battle.selected_actor->pos.z.fixed;
            SELF(PartyMember)->header.step++;
        }
    }
}

/* func_801F0A94 */
MATCH void BMagic_ChargeImageReturn(void) {
    s8 tint;

    EFFECT_APPEAR_AT_BATTLER();
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_RampTintAndFinish.inc.c"

/* func_801F0B8C */
MATCH void BMagic_ChargeImageFade(void) {
    EFFECT_RAMP_TINT_AND_END();
}

/* func_801F0C30 */
MATCH void BMagic_FlyingKickImageUpdate(void) {
    Callback handlers[BMAGIC_BATTLER_MODE_COUNT];

    memcpy(handlers, g_BMagicFlyingKickImageStepHandlers, sizeof(handlers));
    SYS_DISPATCH_BYTE(handlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Area_AddGridActor();
        if (SELF(PartyMember)->arg.count != 0 && SELF(PartyMember)->header.step < 4) {
            if (SELF(PartyMember)->header.step < 3) {
                BMagic_PushGroundMatrix();
            } else {
                BMagic_PushTargetMatrix();
            }
            BMagic_DrawShadow();
            PopMatrix();
        }
    }
}

/* func_801F0D48 */
MATCH void BMagic_FlyingKickImageStart(void) {
    SELF(PartyMember)->vars[2]     = 0x80;
    SELF(PartyMember)->vars[5]     = -0x10;
    SELF(PartyMember)->clut_select = g_BattleEffectBattler->clut_select;
    SELF(PartyMember)->arg.count   = 0x14;
    SELF(PartyMember)->timer       = 7;
    SELF(PartyMember)->header.step += 1;
}

/* func_801F0DB4 */
MATCH void BMagic_FlyingKickImageRise(void) {
    PartyMember* member;
    s32          dz;
    u8           timer;
    Battle_StepRangeTowardOffset((BattleRange*)g_BattleSelectedActor, 0x3800, 0);
    member = SELF(PartyMember);
    dz     = member->vars[2] + member->vars[5];
    member->arg.count -= 1;
    member->vars[2]          = dz;
    COORD_INT(member->pos.z) = (u16)COORD_INT(member->pos.z) + dz;
    timer                    = SELF(PartyMember)->timer - 1;
    SELF(PartyMember)->timer = timer;
    if (timer == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0E54 */
MATCH void BMagic_FlyingKickImageStrike(void) {
    PartyMember** selected;
    u8            count;

    selected = &g_Battle.selected_actor;
    Battle_MoveRangeToward((BattleRange*)*selected, 0x60);
    count = SELF(PartyMember)->arg.count;
    if (count < 20) {
        SELF(PartyMember)->arg.count = count + 1;
    }
    if (Battle_IsInRangeDepth((BattleRange*)*selected, 0xC000) != 0) {
        SELF(PartyMember)->vars[2] = 0x48;
        SELF(PartyMember)->vars[5] = -8;
        Battle_MarkDamaged(g_Battle.target_selector);
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            Battle_PlayActiveBattlerSE(2, 0);
        }
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_AREA, 0x03));
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0F2C */
MATCH void BMagic_FlyingKickImageFall(void) {
    s32 speed;
    u8  timer;

    Script_AnimStepOnce();
    Battle_StepRangeTowardOffset((BattleRange*)g_BattleActiveActor, 0x2000, 0);
    speed                               = SELF(PartyMember)->vars[2] + SELF(PartyMember)->vars[5];
    SELF(PartyMember)->vars[2]          = speed;
    COORD_INT(SELF(PartyMember)->pos.z) = (u16)COORD_INT(SELF(PartyMember)->pos.z) + speed;
    if (SELF(PartyMember)->vars[2] < 0) {
        timer = SELF(PartyMember)->arg.count;
        if (timer < 20) {
            SELF(PartyMember)->arg.count = timer + 1;
        }
    } else if (g_FrameCount & 0x1) {
        SELF(PartyMember)->arg.count -= 1;
    }
    if ((SELF(PartyMember)->vars[2] < 0) && (SELF(PartyMember)->pos.z.fixed < g_Battle.selected_actor->pos.z.fixed)) {
        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.rgb.flags = 1;
        SELF(PartyMember)->tint.rgb.r     = 0;
        SELF(PartyMember)->tint.rgb.g     = 0;
        SELF(PartyMember)->tint.rgb.b     = 0;
        SELF(PartyMember)->pos.z.fixed    = g_Battle.selected_actor->pos.z.fixed;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801F1088 */
MATCH void BMagic_FlyingKickImageRejoin(void) {
    s8 tint;

    EFFECT_APPEAR_AT_BATTLER();
}

/* func_801F1180 */
MATCH void BMagic_FlyingKickImageFade(void) {
    SELF(PartyMember)->tint.rgb.r += 0x10;
    SELF(PartyMember)->tint.rgb.g += 0x10;
    SELF(PartyMember)->tint.rgb.b += 0x10;
    if ((s8)SELF(PartyMember)->tint.rgb.r == -0x40) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F1230 */
MATCH void BMagic_FlyingKickImageEnd(void) {
    Effect_Reset();
}

/* func_801F1250 */
MATCH static void BMagic_PushGroundMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;
    s16     height;

    PushMatrix();
    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;
    pos.vx = (SELF(PartyMember)->pos.x.fixed >> 9) - AREA_CELL_ORIGIN;
    pos.vy = (SELF(PartyMember)->pos.y.fixed >> 9) - AREA_CELL_ORIGIN;
    height = Area_HeightSample(SELF(PartyMember)->pos.x.fixed, SELF(PartyMember)->pos.y.fixed);
    pos.vz = -height / 2;
    RotTransMatrix(&pos, matrix, &flags);
    Camera_SetModelMatrix(&rot, &matrix);
}

/* func_801F131C */
MATCH static void BMagic_PushTargetMatrix(void) {
    SVECTOR pos;
    SVECTOR rot;
    MATRIX  matrix;
    s32     flags;

    PushMatrix();
    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;
    BMAGIC_PROJECT_ACTOR_MATRIX(g_Battle.selected_actor);
}

/* func_801F13D4 */
MATCH static void BMagic_DrawShadow(void) {
    POLY_G3* prim;
    s32      depth;
    s32      flag;
    s32      i;
    s32      tpage;

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_SUB, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
    g_ScratchPad.cells.halves[0] = SELF(PartyMember)->arg.count << 2;
    g_ScratchPadVectors[2].vx    = FIXED_MUL(rsin(0), g_ScratchPad.cells.halves[0]);
    g_ScratchPadVectors[2].vy    = FIXED_MUL(rcos(0), g_ScratchPad.cells.halves[0]);

    for (i = 1; i <= 8; i++) {
        prim                      = GFX_BeginPolyG3(1);
        g_ScratchPadVectors[0].vx = 0;
        g_ScratchPadVectors[0].vy = 0;
        g_ScratchPadVectors[1].vx = g_ScratchPadVectors[2].vx;
        g_ScratchPadVectors[1].vy = g_ScratchPadVectors[2].vy;
        setVector(&g_ScratchPadVectors[2], FIXED_MUL(rsin(i << 9), g_ScratchPad.cells.halves[0]),
                  FIXED_MUL(rcos(i << 9), g_ScratchPad.cells.halves[0]), 0);
        g_ScratchPadVectors[1].vz = 0;
        g_ScratchPadVectors[0].vz = 0;
        RotTransPers3(&g_ScratchPadVectors[0], &g_ScratchPadVectors[1], &g_ScratchPadVectors[2], (s32*)&prim->x0,
                      (s32*)&prim->x1, (s32*)&prim->x2, &depth, &flag);
        PSX_SET_NEUTRAL_RGB(prim);
        setRGB1(prim, 1, 1, 1);
        setRGB2(prim, 1, 1, 1);
        GFX_AddPrim(BMAGIC_LAYER_BEHIND_BATTLERS, sizeof(POLY_G3));
    }

    tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_HALF, 320, 256);
    GFX_ADD_DITHERED_DRAW_MODE(BMAGIC_LAYER_BEHIND_BATTLERS, tpage);
}
