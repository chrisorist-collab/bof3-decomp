/* magic154: one source file; the bytes show no boundary inside this image. */
#include "magic154_03.h"

typedef StepHandlers4 BMagicMightyChopCopyStepHandlers;

static const BMagicMightyChopCopyStepHandlers s_BMagicMightyChopCopyStepHandlers;

#include "overlays/bmagic/shared/BMagic_UpdateRingSteps.inc.c"

#include "overlays/bmagic/shared/Effect_CopyActiveBattlerToSlot.inc.c"

/* func_801EEC90 */
MATCH void BMagic_MightyChopStart(void) {
    PartyMember* work;
    u32          slot;
    u32          i;
    u16*         dest;
    u16*         src;

    Battle_SelectActiveBattlerScript(12, 2);
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 82) & BYTE_MASK;
    Effect_CopyActiveBattlerToSlot(slot);
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    work                               = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;
    g_BattleEffects[slot].slot_mode    = 1;
    g_BattleEffects[slot].header.step  = 0;
    g_BattleEffects[slot].effect_type  = 82;
    g_BattleEffects[slot].target.party = work;
    for (; i < 16; i++) {
        *dest++ = *src++;
    }
    g_GfxPalettePending = 1;
    g_BattleEffectBattler->header.flags |= 0x40;
    SELF(PartyMember)->param.timer = 1;
    SELF(PartyMember)->arg.count   = 1;
    SELF(PartyMember)->header.mode++;
}

/* func_801EEE94 */
MATCH void BMagic_MightyChopThrow(void) {
    u32          i;
    s8           anchor;
    u8           slot;
    PartyMember* actor;
    PartyMember* work;

    if (SELF(PartyMember)->param.timer == 0) {
        actor                      = g_Battle.selected_actor;
        SELF(PartyMember)->facing  = actor->facing;
        SELF(PartyMember)->vars[0] = 0;
        SELF(PartyMember)->vars[1] = -TO_COORD_HALF(1);
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed = actor->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed = actor->pos.y.fixed + SELF(PartyMember)->vars[1];
        SELF(PartyMember)->pos.z.fixed = actor->pos.z.fixed;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
        for (i = 0, anchor = 1; i < 6; i++) {
            slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 82) & BYTE_MASK;
            work                               = SELF(PartyMember);
            g_BattleEffects[slot].header.mode  = 0;
            g_BattleEffects[slot].param.timer  = i;
            g_BattleEffects[slot].arg.count    = anchor;
            g_BattleEffects[slot].target.party = work;
            SELF(PartyMember)->param.timer += 1;
            anchor += 3;
        }
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EEFE0 */
MATCH void BMagic_MightyChopEnd(void) {
    if (SELF(PartyMember)->arg.count == 0) {
        Battle_SelectActiveBattlerScript(4, 0);
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        Battle_ApplyDamageFlags(g_Battle.target_selector, 0x10U);
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_MarkDamagedOnZeroTick.inc.c"

/* func_801EF0C0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF104 */
MATCH static void BMagic_MightyChopBladeUpdate(void) {
    GFX_AddDitheredDrawMode(BMAGIC_LAYER_OVER_BATTLERS, getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 320, 256));
    g_Scripts = BMAGIC_SCRIPT_TABLE;
    SYS_DISPATCH_BYTE(g_BMagicEffectModeHandlers + 2, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Area_AddGridActor();
    }
    g_Scripts = AREA_SCRIPT_TABLE;
}

/* func_801EF1EC */
MATCH static void BMagic_MightyChopBladeStart(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        SELF(PartyMember)->facing  = g_BattleEffectBattler->facing;
        SELF(PartyMember)->vars[0] = 0;
        SELF(PartyMember)->vars[1] = SELF(PartyMember)->param.timer << 0xF;
        Effect_RotatePosition(SELF(PartyMember));
        SELF(PartyMember)->pos.x.fixed          = g_BattleEffectBattler->pos.x.fixed + SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed          = g_BattleEffectBattler->pos.y.fixed + SELF(PartyMember)->vars[1];
        SELF(PartyMember)->pos.z.fixed          = g_BattleEffectBattler->pos.z.fixed;
        SELF(PartyMember)->scale.x              = 0x8000;
        SELF(PartyMember)->scale.y              = 0x8000;
        SELF(PartyMember)->scale_flag           = 2;
        SELF(PartyMember)->sheet_page           = 0x1D;
        SELF(PartyMember)->sheet_row            = 0;
        SELF(PartyMember)->clut_select          = 0xA0;
        SELF(PartyMember)->palette_8bit         = 0;
        SELF(PartyMember)->mirror               = SELF(PartyMember)->facing & 0x1;
        SELF(PartyMember)->draw_layer           = 3;
        SELF(PartyMember)->active_flags         = 4;
        SELF(PartyMember)->script_section.value = 0;
        SELF(PartyMember)->rotation             = 0;
        Script_Select(0U);
        Script_AnimStepLoop();
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF380 */
MATCH static void BMagic_MightyChopBladeGrow(void) {
    PartyMember* work;
    u8           count;

    work = SELF(PartyMember);
    work->scale.x += 0x4000;
    count           = work->arg.count + 1;
    work->arg.count = count;
    work->scale.y += 0x8000;
    if (count == 4) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF3E4 */
MATCH static void BMagic_MightyChopBladeShrink(void) {
    PartyMember* work = SELF(PartyMember);
    u8           timer;
    work->scale.x -= 0x4000;
    timer           = work->arg.count - 1;
    work->arg.count = timer;
    work->scale.y -= 0x8000;
    if (timer == 0) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801EF454 */
MATCH static void BMagic_MightyChopBladeFade(void) {
    SELF(PartyMember)->scale.y -= 0x1000;
    if ((s8)SELF(PartyMember)->tint.rgb.b == -0x80) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

/* func_801EF4B4 */
MATCH static void BMagic_MightyChopCopyUpdate(void) {
    BMagicMightyChopCopyStepHandlers handlers = s_BMagicMightyChopCopyStepHandlers;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0) {
        Area_AddGridActor();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetDuration.inc.c"

/* func_801EF58C */
MATCH static void BMagic_MightyChopCopyPlay(void) {
    u8 timer;

    timer                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = timer;
    if (!(timer & BYTE_MASK)) {
        Script_AnimStepOnce();
        Battle_PlayActiveBattlerSE(2, 4);
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    } else if (Script_AnimStepOnce() & BYTE_MASK) {
        Battle_PlayActiveBattlerSE(2, 4);
        SELF(PartyMember)->arg.count = 0;
        g_BattleEffectBattler->param.timer -= 1;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF648 */
MATCH static void Effect_LowerTickerStepOnReady(void) {
    if (Script_AnimStepOnce() & BYTE_MASK) {
        g_BattleEffectBattler->arg.count--;
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF6AC */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* D_801EEC14 */
static const BMagicMightyChopCopyStepHandlers s_BMagicMightyChopCopyStepHandlers = {
    {Effect_SetDuration, BMagic_MightyChopCopyPlay, Effect_LowerTickerStepOnReady, Effect_End}
};

/* D_801EF6CC */
Callback g_BMagicEffectModeHandlers[6] = {BMagic_MightyChopBladeUpdate, BMagic_MightyChopCopyUpdate,
                                          BMagic_MightyChopBladeStart,  BMagic_MightyChopBladeGrow,
                                          BMagic_MightyChopBladeShrink, BMagic_MightyChopBladeFade};
