#include "magic004_03.h"

typedef StepHandlers4 BMagicElementalStrikeCopyStepHandlers;

static const BMagicElementalStrikeCopyStepHandlers s_BMagicElementalStrikeCopyStepHandlers;

#include "overlays/bmagic/shared/BMagic_UpdateEffectSteps.inc.c"

#include "overlays/bmagic/shared/Effect_CopyActiveBattlerToSlot.inc.c"

/* func_801EF490 */
static void BMagic_ElementalStrikeSelect(void);
static void Effect_DrawScreenFade(void);

/* func_801EEC98 */
MATCH void BMagic_ElementalStrikeStart(void) {
    PartyMember* battler;
    PartyMember* task;
    PartyMember* owner;
    PartyMember* parent;
    u16*         dest;
    u16*         src;
    u32          slot;
    s32          i;

    SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
    battler                   = g_BattleEffectBattler;
    task                      = SELF(PartyMember);
    WorldPos_Copy(&task->pos, &battler->pos);
    task->param.timer            = 0;
    SELF(PartyMember)->arg.count = 0;
    SELF(PartyMember)->header.mode++;
    Battle_SelectActiveBattlerScript(12, 2);
    BMagic_ElementalStrikeSelect();
    slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 70) & BYTE_MASK;
    Effect_CopyActiveBattlerToSlot(slot);
    owner                              = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].header.step  = 0;
    g_BattleEffects[slot].slot_mode    = 1;
    g_BattleEffects[slot].effect_type  = 70;
    g_BattleEffects[slot].target.party = owner;
    SELF(PartyMember)->param.timer++;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 70) & BYTE_MASK;
    parent                             = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 1;
    g_BattleEffects[slot].target.party = parent;
    g_BattleEffects[slot].sub.sub_step = SELF(PartyMember)->sub.sub_step;
    g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
    SELF(PartyMember)->param.timer++;
    g_BattleEffectBattler->header.flags |= ACTOR_FLAG_HIDDEN;
    g_Battle.flags |= BATTLE_STATE_DAMAGE_APPLIED;
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < AREA_PALETTE_COLORS; i++) {
        *dest++ = *src++;
    }
    g_GfxPalettePending = 1;
}

/* func_801EEF8C */
MATCH void BMagic_ElementalStrikeTint(void) {
    PartyMember* battler;
    u8           selector;

    if (SELF(PartyMember)->param.timer < 2) {
        BMAGIC_SELECT_TARGET_BATTLER();
        SELF(PartyMember)->tint.rgb.r = g_BMagicElementalStrikeTints[SELF(PartyMember)->pick.variant].r;
        SELF(PartyMember)->tint.rgb.g = g_BMagicElementalStrikeTints[SELF(PartyMember)->pick.variant].g;
        SELF(PartyMember)->tint.rgb.b = g_BMagicElementalStrikeTints[SELF(PartyMember)->pick.variant].b;
        GFX_PaletteFreeFadeTarget(battler);
        SELF(PartyMember)->timer =
            GFX_PaletteAllocFade(battler, (s8)SELF(PartyMember)->tint.rgb.r, (s8)SELF(PartyMember)->tint.rgb.g,
                                 (s8)SELF(PartyMember)->tint.rgb.b, 0);
        Battle_SelectActiveBattlerScript(4, 0);
        g_BattleEffectBattler->header.flags &= ~ACTOR_FLAG_HIDDEN;
        Battle_ApplyDamageFlags(LOBU(g_Battle.target_selector), 0x20);
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
        if ((u32)(g_Battle.action_id - 0x85) < 4) {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        }
        SELF(PartyMember)->header.mode += 1;
    }
}

/* func_801EF158 */
MATCH void BMagic_ElementalStrikeHit(void) {
    u16 cue;

    if (SELF(PartyMember)->param.timer == 0) {
        cue = g_BMagicElementalStrikeHitCues[SELF(PartyMember)->pick.variant];
        if (cue != 0) {
            SND_SEQueueSelection(cue);
        }
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EF1F0 */
MATCH void BMagic_ElementalStrikeFade(void) {
    PartyMember* battler;
    u8           selector;

    if (SELF(PartyMember)->arg.count < 12) {
        Effect_DrawScreenFade();
        SELF(PartyMember)->arg.count += 4;
    }
    if ((s8)SELF(PartyMember)->tint.rgb.r != 0) {
        SELF(PartyMember)->tint.rgb.r -= 2;
    }
    if ((s8)SELF(PartyMember)->tint.rgb.g != 0) {
        SELF(PartyMember)->tint.rgb.g -= 2;
    }
    if ((s8)SELF(PartyMember)->tint.rgb.b != 0) {
        SELF(PartyMember)->tint.rgb.b -= 2;
    }
    g_PaletteFades[SELF(PartyMember)->timer].offset.r = SELF(PartyMember)->tint.rgb.r;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g = SELF(PartyMember)->tint.rgb.g;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b = SELF(PartyMember)->tint.rgb.b;
    if ((LOWU(SELF(PartyMember)->tint.rgb.flags) & ~0xFF) == 0) {
        BMAGIC_SELECT_TARGET_BATTLER();
        GFX_PaletteFreeFadeTarget(battler);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        SELF(PartyMember)->header.mode++;
    }
}

/* func_801EF3E0 */
MATCH void BMagic_ElementalStrikeEnd(void) {
    u8           slot;
    PartyMember* battler;

    slot = g_Battle.target_selector;
    if (slot < BATTLE_PARTY_CHARACTERS_COUNT) {
        battler = &g_Game.members[slot];
    } else {
        battler = (PartyMember*)&ENEMY_COMBATANT(slot);
    }
    if (!(Battle_SlotIsBlocked(g_Battle.target_selector) & BYTE_MASK) && battler->header.mode == 6) {
        return;
    }
    g_Battle.flags |= BATTLE_STATE_EFFECT_PLAYING;
    Effect_Reset();
}

/* func_801EF490 */
MATCH static void BMagic_ElementalStrikeSelect(void) {
    switch (g_Battle.action_id) {
        case ABILITY_THUNDER_STRIKE:
            SELF(PartyMember)->sub.sub_step = 0;
            SELF(PartyMember)->pick.variant = 0;
            break;
        case ABILITY_FLAME_STRIKE:
            SELF(PartyMember)->sub.sub_step = 1;
            SELF(PartyMember)->pick.variant = 1;
            break;
        case ABILITY_MIND_FLAY:
            SELF(PartyMember)->sub.sub_step = 0;
            SELF(PartyMember)->pick.variant = 2;
            break;
        case ABILITY_WIND_STRIKE:
            SELF(PartyMember)->sub.sub_step = 1;
            SELF(PartyMember)->pick.variant = 3;
            break;
        case ABILITY_FROST_STRIKE:
            SELF(PartyMember)->sub.sub_step = 0;
            SELF(PartyMember)->pick.variant = 4;
            break;
        case ABILITY_PYROKINESIS:
            SELF(PartyMember)->sub.sub_step = 1;
            SELF(PartyMember)->pick.variant = 5;
            break;
        case ABILITY_HOLY_STRIKE:
            SELF(PartyMember)->sub.sub_step = 0;
            SELF(PartyMember)->pick.variant = 6;
            break;
        /* FAKE: retail bounds the compare tree above ABILITY_HOLY_STRIKE, so one id there shares the default body; the bytes do not say which id, ABILITY_DEMONBANE is the nearest. */
        case ABILITY_DEMONBANE:
        default:
            SELF(PartyMember)->sub.sub_step = 0;
            SELF(PartyMember)->pick.variant = 7;
            break;
        case ABILITY_FLAME_CLAW:
            SELF(PartyMember)->sub.sub_step = 1;
            SELF(PartyMember)->pick.variant = 8;
            break;
        case ABILITY_FROST_CLAW:
            SELF(PartyMember)->sub.sub_step = 1;
            SELF(PartyMember)->pick.variant = 9;
            break;
        case ABILITY_THUNDER_CLAW:
            SELF(PartyMember)->sub.sub_step = 1;
            SELF(PartyMember)->pick.variant = 10;
            break;
        case ABILITY_SHINING_CLAW:
            SELF(PartyMember)->sub.sub_step = 1;
            SELF(PartyMember)->pick.variant = 11;
            break;
    }
}

/* func_801EF6E0 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_DrawScreenFade.inc.c"

/* func_801EF8CC */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF910 */
MATCH void BMagic_ElementalStrikeCopyUpdate(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_ALIVE(BMagicElementalStrikeCopyStepHandlers, s_BMagicElementalStrikeCopyStepHandlers)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetDuration.inc.c"

/* func_801EF9E8 */
MATCH static void BMagic_ElementalStrikeCopyPlay(void) {
    u8 counter;

    Script_AnimStepOnce();
    counter                      = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = counter;
    if (!(counter & BYTE_MASK)) {
        if (g_Battle.action_id > 0x84) {
            Battle_PlayActiveBattlerSE(2, 4);
        } else {
            Battle_PlayActiveBattlerSE(0, 4);
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_LowerTickerStepOnReady.inc.c"

/* func_801EFAD4 */
MATCH static void BMagic_ElementalStrikeCopyEnd(void) {
    Effect_Reset();
}

/* func_801EFAF4 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_UpdateStep.inc.c"

#include "overlays/bmagic/shared/Effect_StepWhileTickUnderTwo.inc.c"

/* func_801EFBEC */
MATCH void BMagic_ElementalStrikePlaceAtActor(void) {
    PartyMember* work;

    work                          = SELF(PartyMember);
    work->pos.x.fixed             = g_Battle.selected_actor->pos.x.fixed;
    work->pos.y.fixed             = g_Battle.selected_actor->pos.y.fixed;
    work->pos.z.fixed             = g_Battle.selected_actor->pos.z.fixed + 0x800000;
    SELF(PartyMember)->sheet_page = 0x1D;
    SELF(PartyMember)->sheet_row  = 0;
    if (SELF(PartyMember)->sub.sub_step != 0) {
        SELF(PartyMember)->clut_select  = 0x1A;
        SELF(PartyMember)->palette_8bit = 1;
        SELF(PartyMember)->active_flags = 0;
    } else {
        SELF(PartyMember)->clut_select  = 0xA0;
        SELF(PartyMember)->palette_8bit = 0;
        SELF(PartyMember)->active_flags = 4;
    }
    SELF(PartyMember)->tint.rgb.r           = 0;
    SELF(PartyMember)->tint.rgb.g           = 0;
    SELF(PartyMember)->tint.rgb.b           = 0;
    SELF(PartyMember)->tint.rgb.flags       = 0;
    SELF(PartyMember)->mirror               = 0;
    SELF(PartyMember)->draw_layer           = 4;
    SELF(PartyMember)->script_section.value = 0;
    SELF(PartyMember)->rotation             = 1;
    Script_Select(0);
    SELF(PartyMember)->arg.vars = g_BMagicElementalStrikePlaceStepHandlers[SELF(PartyMember)->pick.variant];
    SELF(PartyMember)->header.step += 1;
}

/* func_801EFD84 */
MATCH void BMagic_ElementalStrikeBurst(void) {
    u8 count;

    count = SELF(PartyMember)->arg.count;
    if (count != 0) {
        count -= 1;
        SELF(PartyMember)->arg.count = count;
        if (!(count & BYTE_MASK)) {
            SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 1));
        }
    }
    if (Script_AnimStepOnce() & BYTE_MASK) {
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
        return;
    }
    Area_AddGridActor();
}

/* D_801EEC18 */
static const BMagicElementalStrikeCopyStepHandlers s_BMagicElementalStrikeCopyStepHandlers = {
    {Effect_SetDuration, BMagic_ElementalStrikeCopyPlay, Effect_LowerTickerStepOnReady, BMagic_ElementalStrikeCopyEnd}
};

/* D_801EFE10 */
RGBU8 g_BMagicElementalStrikeTints[ELEMENTAL_STRIKE_TINT_COUNT] ALIGNED(4) = {
    {16, 16, 0 },
    {16, 4,  4 },
    {16, 16, 16},
    {4,  16, 4 },
    {8,  8,  16},
    {16, 4,  4 },
    {8,  8,  8 },
    {8,  0,  8 },
    {16, 4,  4 },
    {8,  8,  16},
    {16, 16, 0 },
    {8,  8,  8 }
};
/* D_801EFE34 */
u8 g_BMagicElementalStrikePlaceStepHandlers[BMAGIC_ELEMENTAL_STRIKE_PLACE_STEP_COUNT] ALIGNED(4) = {
    0x00, 0x00, 0x00, 0x00, 0x0F, 0x00, 0x00, 0x1E, 0x00, 0x00, 0x00, 0x00};
/* D_801EFE40 */
u16 g_BMagicElementalStrikeHitCues[BMAGIC_ELEMENTAL_STRIKE_HIT_CUE_COUNT] ALIGNED(4) = {
    0x0101, 0x0101, 0x0000, 0x0101, 0x0102, 0x0101, 0x0101, 0x0102, 0x0000, 0x0000, 0x0000, 0x0000};
/* D_801EFE58 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_ElementalStrikeCopyUpdate,
                                                                            (Callback)BMagic_UpdateStep};
/* D_801EFE60 */
PORT(const)
Callback BMagic_StepHandlers[BMAGIC_STEP_COUNT] ALIGNED(4) = {(Callback)Effect_StepWhileTickUnderTwo,
                                                              (Callback)BMagic_ElementalStrikePlaceAtActor,
                                                              (Callback)BMagic_ElementalStrikeBurst};
