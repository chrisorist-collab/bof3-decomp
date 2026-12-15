/* magic017: one source file; the bytes show no boundary inside this image. */
#include "magic017_03.h"

static void BMagic_AstralWarpImageApproach(void);
static void BMagic_AstralWarpImageBrighten(void);
static void BMagic_AstralWarpImageDim(void);
static void BMagic_AstralWarpImageLeap(void);
static void BMagic_AstralWarpImageReturn(void);
static void BMagic_AstralWarpImageScript(void);
static void BMagic_AstralWarpImageStart(void);
static void BMagic_AstralWarpImageStrike(void);
static void Effect_End(void);
/* func_801EF6EC */
static void BMagic_AstralWarpFade(void);

typedef struct BMagicAstralWarpImageStepHandlers {
    Callback steps[10];
} BMagicAstralWarpImageStepHandlers;

/* D_801EEC10 */
static const BMagicAstralWarpImageStepHandlers s_BMagicAstralWarpImageStepHandlers = {
    {BMagic_AstralWarpImageStart, BMagic_AstralWarpImageApproach, BMagic_AstralWarpImageLeap,
     BMagic_AstralWarpImageReturn, BMagic_AstralWarpImageStrike, BMagic_AstralWarpImageScript, BMagic_AstralWarpFade,
     BMagic_AstralWarpImageDim, BMagic_AstralWarpImageBrighten, Effect_End}
};

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

#include "overlays/bmagic/shared/Effect_CopyActiveBattlerToSlot.inc.c"

/* func_801EEC98 */
MATCH void BMagic_AstralWarpStart(void) {
    PartyMember* work;
    u32          index;
    u8           i;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    WorldPos_Copy(&SELF(PartyMember)->pos, &g_BattleEffectBattler->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(0xC, 0);
    for (i = 0; i < 6; i++) {
        index = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 33);
        Effect_CopyActiveBattlerToSlot(index);
        work                                            = SELF(PartyMember);
        g_BattleEffects[index & BYTE_MASK].slot_mode    = 1;
        g_BattleEffects[index & BYTE_MASK].effect_type  = 33;
        g_BattleEffects[index & BYTE_MASK].header.mode  = 0;
        g_BattleEffects[index & BYTE_MASK].header.step  = 0;
        g_BattleEffects[index & BYTE_MASK].param.timer  = i;
        g_BattleEffects[index & BYTE_MASK].arg.count    = (i & 0xFE) + 1;
        g_BattleEffects[index & BYTE_MASK].target.party = work;
        SELF(PartyMember)->param.timer++;
    }
    SELF(PartyMember)->clut_select  = Battle_CopyCellPalette(g_BattleEffectBattler);
    SELF(PartyMember)->palette_8bit = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->active_flags = g_BattleEffectBattler->active_flags;
    Battle_SetCellPaletteStp(SELF(PartyMember));
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ReleaseActiveBattlerOnTickerZero.inc.c"

/* func_801EEFD8 */
MATCH void BMagic_AstralWarpEnd(void) {
    u16* flags;

    func_800AFC54();
    BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_PLAYING);
    Effect_Reset();
}

/* func_801EF014 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF058 */
MATCH static void BMagic_AstralWarpImageRun(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_RUNNING(BMagicAstralWarpImageStepHandlers, s_BMagicAstralWarpImageStepHandlers)}

/* func_801EF11C */
MATCH static void BMagic_AstralWarpImageStart(void) {
    s8 tint;
    u8 count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count != 0) {
        return;
    }
    SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
    tint                              = -64;
    SELF(PartyMember)->tint.rgb.flags = 1;
    SELF(PartyMember)->rotation       = 1;
    SELF(PartyMember)->tint.rgb.r     = tint;
    SELF(PartyMember)->tint.rgb.g     = tint;
    SELF(PartyMember)->tint.rgb.b     = tint;
    SELF(PartyMember)->clut_select    = g_BattleEffectBattler->clut_select;
    if ((SELF(PartyMember)->param.timer & 1) == 0) {
        SELF(PartyMember)->vars[0] = 0;
        SELF(PartyMember)->vars[1] = -ONE;
    } else {
        SELF(PartyMember)->vars[0] = 0;
        SELF(PartyMember)->vars[1] = ONE;
    }
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->arg.count = 16;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF248 */
MATCH static void BMagic_AstralWarpImageApproach(void) {
    SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
    SELF(PartyMember)->tint.rgb.r -= 4;
    SELF(PartyMember)->tint.rgb.g -= 4;
    SELF(PartyMember)->tint.rgb.b -= 4;
    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF300 */
MATCH static void BMagic_AstralWarpImageLeap(void) {
    u8 count;

    count                        = SELF(PartyMember)->arg.count + 1;
    SELF(PartyMember)->arg.count = count;
    if ((count & BYTE_MASK) != 0x10) {
        return;
    }
    if ((SELF(PartyMember)->param.timer & 1) != 0) {
        SELF(PartyMember)->vars[0] = -0x20000;
        SELF(PartyMember)->vars[1] = -0x10000;
    } else {
        SELF(PartyMember)->vars[0] = -0x20000;
        SELF(PartyMember)->vars[1] = 0x10000;
    }
    Effect_RotatePosition(SELF(PartyMember));
    SELF(PartyMember)->pos.x.fixed = g_Battle.selected_actor->pos.x.fixed + SELF(PartyMember)->vars[0];
    SELF(PartyMember)->pos.y.fixed = g_Battle.selected_actor->pos.y.fixed + SELF(PartyMember)->vars[1];
    SELF(PartyMember)->pos.z.fixed = g_Battle.selected_actor->pos.z.fixed;
    if ((SELF(PartyMember)->param.timer & 1) != 0) {
        SELF(PartyMember)->vars[0] = 0;
        SELF(PartyMember)->vars[1] = 0x1000;
    } else {
        SELF(PartyMember)->vars[0] = 0;
        SELF(PartyMember)->vars[1] = -0x1000;
    }
    Effect_RotatePosition(SELF(PartyMember));
    if (SELF(PartyMember)->param.timer == 0) {
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    SELF(PartyMember)->arg.count = 0x10;
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF460 */
MATCH static void BMagic_AstralWarpImageReturn(void) {
    PartyMember* task;
    u8           timer;

    task = SELF(PartyMember);
    task->pos.x.fixed += task->vars[0];
    task->tint.rgb.r += 4;
    task->pos.y.fixed += task->vars[1];
    SELF(PartyMember)->tint.rgb.g += 4;
    SELF(PartyMember)->tint.rgb.b += 4;
    timer                       = SELF(PartyMember)->arg.vars - 1;
    SELF(PartyMember)->arg.vars = timer;
    if (timer == 0) {
        if (SELF(PartyMember)->param.timer == 0) {
            SELF(PartyMember)->header.flags &= 0xDF;
            SELF(PartyMember)->tint.rgb.flags = 0;
            SELF(PartyMember)->rotation       = 0;
            SELF(PartyMember)->tint.rgb.r     = 0;
            SELF(PartyMember)->tint.rgb.g     = 0;
            SELF(PartyMember)->tint.rgb.b     = 0;
            if (g_Battle.active_battler >= 3) {
                Battle_RequestScriptForEnemy(g_Battle.active_battler, 2);
            }
            SELF(PartyMember)->arg.vars = Battle_SelectStepRule();
            SELF(PartyMember)->header.step += 1;
            return;
        }
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801EF5FC */
MATCH static void BMagic_AstralWarpImageStrike(void) {
    u8 counter;

    if (g_BattleEffectBattler->param.timer == 1) {
        Script_AnimStepOnce();
        counter                      = SELF(PartyMember)->arg.count - 1;
        SELF(PartyMember)->arg.count = counter;
        if (!(counter & BYTE_MASK)) {
            Battle_MarkDamaged(g_Battle.target_selector);
            Battle_PlayActiveBattlerSE(2, 4);
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* func_801EF694 */
MATCH static void BMagic_AstralWarpImageScript(void) {
    if (Script_AnimStepOnce() != 0u) {
        SELF(PartyMember)->arg.count   = 8;
        SELF(PartyMember)->header.step = SELF(PartyMember)->header.step + 1;
    }
}

/* func_801EF6EC */
MATCH static void BMagic_AstralWarpFade(void) {
    s8 tone;
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        if (g_Battle.active_battler >= 3U) {
            Battle_RequestScriptForEnemy(g_Battle.active_battler, 0);
        }
        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.rgb.flags = 1;
        SELF(PartyMember)->rotation       = 1;
        tone                              = -0x40;
        SELF(PartyMember)->tint.rgb.r     = tone;
        SELF(PartyMember)->tint.rgb.g     = tone;
        SELF(PartyMember)->tint.rgb.b     = tone;
        SELF(PartyMember)->arg.count      = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF7E0 */
MATCH static void BMagic_AstralWarpImageDim(void) {
    u8 timer;

    SELF(PartyMember)->tint.rgb.r -= 8;
    SELF(PartyMember)->tint.rgb.g -= 8;
    SELF(PartyMember)->tint.rgb.b -= 8;
    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 0) {
        SELF(PartyMember)->pos.x.fixed = g_BattleEffectBattler->pos.x.fixed;
        SELF(PartyMember)->pos.y.fixed = g_BattleEffectBattler->pos.y.fixed;
        SELF(PartyMember)->pos.z.fixed = g_BattleEffectBattler->pos.z.fixed;
        SELF(PartyMember)->arg.count   = 8;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF8B4 */
MATCH static void BMagic_AstralWarpImageBrighten(void) {
    u8 count;

    SELF(PartyMember)->tint.rgb.r += 8;
    SELF(PartyMember)->tint.rgb.g += 8;
    SELF(PartyMember)->tint.rgb.b += 8;
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF970 */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* D_801EF990 */
Callback g_BMagicEffectModeHandlers[1] = {BMagic_AstralWarpImageRun};
