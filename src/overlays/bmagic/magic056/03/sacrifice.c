/* magic056: one source file; the bytes show no boundary inside this image. */
#include "magic056_03.h"
#include "overlays/bmagic/shared/dome.h"

#define BMAGIC_SACRIFICE_DOME_STEP_COUNT   3
#define BMAGIC_SACRIFICE_SHADOW_STEP_COUNT 4

typedef StepHandlers9 BMagicSacrificeCloneStepHandlers;

static const BMagicSacrificeCloneStepHandlers s_BMagicSacrificeCloneStepHandlers;
static PORT(const) Callback s_BMagicSacrificeDomeStepHandlers[BMAGIC_SACRIFICE_DOME_STEP_COUNT];
static PORT(const) Callback s_BMagicSacrificeShadowStepHandlers[BMAGIC_SACRIFICE_SHADOW_STEP_COUNT];

#include "overlays/bmagic/shared/BMagic_DispatchMode.inc.c"

/* Starts the effect: centres the camera, queues a copy of the acting battler as effect 0x55 in mode 3, sets STP on colours 1 to 15 of the first two palettes of work row 26 and clears their colour 0, then fills bytes 0x24, 0x27 and 0x28 of the effect from the effect battler and marks the battler busy. */
/* func_801EEC94 */
MATCH void BMagic_SacrificeInit(void) {
    PartyMember* work;
    u16*         dest;
    u16*         src;
    u32          i;
    u32          index;
    u8           active;
    Battler*     slot;
    Battler*     image;
    u32          enemy;
    PartyMember* member;

    Battle_CenterCamera();
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->header.mode += 1;
    Battle_SelectActiveBattlerScript(8, 0);
    index  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SACRIFICE) & BYTE_MASK;
    active = g_Battle.active_battler;
    if (BATTLER_IS_PLAYER(active)) {
        slot   = (Battler*)&g_BattleEffects[index];
        member = &g_Game.members[active];
        *slot  = *(Battler*)member;
    } else {
        slot  = (Battler*)&g_BattleEffects[index];
        enemy = active - BATTLE_PARTY_CHARACTERS_COUNT;
        image = (Battler*)&g_BattleEnemyBattlers[enemy];
        *slot = *image;
    }
    work                                = SELF(PartyMember);
    g_BattleEffects[index].header.mode  = BMAGIC_SACRIFICE_EFFECT_CLONE;
    g_BattleEffects[index].slot_mode    = 1;
    g_BattleEffects[index].header.step  = 0;
    g_BattleEffects[index].effect_type  = BMAGIC_EFFECT_SACRIFICE;
    g_BattleEffects[index].target.party = work;
    SELF(PartyMember)->param.timer += 1;
    BMAGIC_COPY_OVR_PALETTE_STP(dest, src, i);
    SELF(PartyMember)->clut_select  = Battle_CopyCellPalette(g_BattleEffectBattler);
    SELF(PartyMember)->palette_8bit = g_BattleEffectBattler->palette_8bit;
    SELF(PartyMember)->active_flags = g_BattleEffectBattler->active_flags;
    Battle_SetCellPaletteStp(SELF(PartyMember));
    g_BattleEffectBattler->header.flags |= PARTY_MEMBER_FLAG_HANDLER_BUSY;
}

/* func_801EEF3C */
MATCH void BMagic_SacrificeEnd(void) {
    if (SELF(PartyMember)->param.timer == 0) {
        g_BattleEffectBattler->header.flags &= ~PARTY_MEMBER_FLAG_HANDLER_BUSY;
        Battle_CopyPalette();
        Battle_SelectActiveBattlerScript(0x1C, 0);
        Battle_MarkDamaged(g_Battle.target_selector);
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            g_Game.members[g_Battle.active_battler].header.mode = 6;
            g_Game.members[g_Battle.active_battler].header.step = 4;
            g_Game.members[g_Battle.active_battler].chr.hp      = 0;
            g_Game.members[g_Battle.active_battler].chr.status  = STATUS_KO;
            GFX_PaletteFreeFadeTarget(&g_Game.members[g_Battle.active_battler]);
        } else {
            ENEMY_COMBATANT(g_Battle.active_battler).header.mode = 6;
            ENEMY_COMBATANT(g_Battle.active_battler).header.step = 4;
            ENEMY_COMBATANT(g_Battle.active_battler).hp          = 0;
            ENEMY_COMBATANT(g_Battle.active_battler).status      = STATUS_KO;
            GFX_PaletteFreeFadeTarget(&ENEMY_COMBATANT(g_Battle.active_battler));
        }
        SELF(PartyMember)->header.mode += 1;
    }
}

/* Shared code, placed here for link order. */
#include "shared/Effect_StartPlaying.inc.c"

/* func_801EF1B0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

static void BMagic_SacrificeDrawDome(void);
static void BMagic_SacrificeDrawShadow(void);

/* func_801EF1F4 */
MATCH static void BMagic_SacrificeDomeUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicSacrificeDomeStepHandlers, BMagic_SacrificeDrawDome);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CopyBattlerCoords.inc.c"

/* func_801EF2DC */
MATCH static void BMagic_SacrificeDomeExpand(void){BMAGIC_STEP_DOME_GROW(0xC)}

/* func_801EF37C */
MATCH static void BMagic_SacrificeDomeEnd(void){BMAGIC_STEP_DOME_END(0x120)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* func_801EF4C0 */
MATCH static void BMagic_SacrificeDrawDome(void){BMAGIC_DRAW_DOME((band - 16) * 8 + 0x20, (band - 16) * 8 + 0x28)}

/* func_801EFA50 */
MATCH static void BMagic_SacrificeShadowUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(s_BMagicSacrificeShadowStepHandlers, BMagic_SacrificeDrawShadow);
}

/* func_801EFAD8 */
MATCH static void BMagic_SacrificeCopyCoords(void) {
    BMAGIC_COPY_BATTLER_COORDS();
}

/* func_801EFB38 */
MATCH static void BMagic_SacrificeShadowGrow(void){BMAGIC_STEP_SHADOW_GROW(12)}
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TimerSteps.inc.c"

/* Draws the shadow disc of sixteen subtractive triangles behind the battlers round the effect point. */
/* func_801EFC74 */
MATCH static void BMagic_SacrificeDrawShadow(void){BMAGIC_DRAW_SHADOW_DISC(0x210)}

/* func_801EFF28 */
MATCH static void BMagic_SacrificeCloneUpdate(void){
    BMAGIC_DISPATCH_STEPS_GRID_IF_RUNNING(BMagicSacrificeCloneStepHandlers, s_BMagicSacrificeCloneStepHandlers)}

/* func_801EFFE8 */
MATCH static void BMagic_SacrificeCloneStart(void) {
    SELF(PartyMember)->clut_select = g_BattleEffectBattler->clut_select;
    SELF(PartyMember)->header.step++;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PrimeTintOnScriptReady.inc.c"

/* func_801F00C8 */
MATCH static void BMagic_SacrificeCloneHide(void) {
    PartyMember* work;
    PartyMember* source;

    SELF(PartyMember)->tint.rgb.r -= 16;
    SELF(PartyMember)->tint.rgb.g -= 16;
    SELF(PartyMember)->tint.rgb.b -= 16;
    if ((s8)SELF(PartyMember)->tint.rgb.r == -128) {
        work   = SELF(PartyMember);
        source = g_BattleEffectBattler;
        WorldPos_Copy(&work->pos, &source->pos);
        work->header.step += 1;
    }
}

/* func_801F0178 */
MATCH static void BMagic_SacrificeCloneShow(void) {
    SELF(PartyMember)->tint.rgb.r += 0x10;
    SELF(PartyMember)->tint.rgb.g += 0x10;
    SELF(PartyMember)->tint.rgb.b += 0x10;
    if ((s8)SELF(PartyMember)->tint.rgb.r == 0) {
        SELF(PartyMember)->header.flags &= ~ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.rgb.flags = 0;
        SELF(PartyMember)->arg.count      = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F023C */
MATCH static void BMagic_SacrificeCloneCast(void) {
    PartyMember* saved;
    PartyMember* task;
    u8           slot;
    u8           count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SACRIFICE);
        g_BattleEffects[slot].target.party = g_BattleEffectBattler;
        g_BattleEffects[slot].header.mode  = BMAGIC_SACRIFICE_EFFECT_DOME;
        g_BattleEffectBattler->param.timer += 1;
        slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SACRIFICE);
        g_BattleEffects[slot].target.party = g_BattleEffectBattler;
        g_BattleEffects[slot].header.mode  = BMAGIC_SACRIFICE_EFFECT_SHADOW;
        g_BattleEffectBattler->param.timer += 1;
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            saved       = g_GameState;
            g_GameState = &g_Game.members[g_Battle.active_battler];
            Battle_PlayEffectSE(0);
            g_GameState = saved;
        }
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            task = SELF(PartyMember);
            SELF_SET(&g_Game.members[g_Battle.active_battler]);
            Script_Select(SELF(PartyMember)->facing + 16);
            SELF_SET(task);
            Script_Select(task->facing + 16);
        } else {
            Battle_RequestScriptForEnemy(g_Battle.active_battler, 4);
        }
        SELF(PartyMember)->arg.count = 30;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F042C */
MATCH static void BMagic_SacrificeCloneHold(void) {
    u8 count;

    Script_AnimStepLoop();
    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (!(count & BYTE_MASK)) {
        SELF(PartyMember)->header.flags |= ACTOR_FLAG_SEMI_TRANSPARENT;
        SELF(PartyMember)->tint.rgb.flags = 1;
        SELF(PartyMember)->tint.rgb.r     = 0;
        SELF(PartyMember)->tint.rgb.g     = 0;
        SELF(PartyMember)->tint.rgb.b     = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F04EC */
MATCH static void BMagic_SacrificeCloneVanish(void) {
    PartyMember* member;
    PartyMember* work;

    Script_AnimStepLoop();
    SELF(PartyMember)->tint.rgb.r -= 0x10;
    SELF(PartyMember)->tint.rgb.g -= 0x10;
    SELF(PartyMember)->tint.rgb.b -= 0x10;
    if ((s8)SELF(PartyMember)->tint.rgb.r == -0x80) {
        work              = SELF(PartyMember);
        work->pos.x.fixed = g_BattleActiveActor->pos.x.fixed;
        /* FAKE: retail re-reads the party cell for the next copy. */
        FAKE_BARRIER();
        work->pos.y.fixed = g_BattleActiveActor->pos.y.fixed;
        /* FAKE: retail re-reads the party cell for the next copy. */
        FAKE_BARRIER();
        work->pos.z.fixed = g_BattleActiveActor->pos.z.fixed;
        if (g_Battle.active_battler < BATTLE_PARTY_CHARACTERS_COUNT) {
            member = &g_Game.members[g_Battle.active_battler];
            SELF_SET(member);
            Script_Select(member->facing + 0x1C);
            SELF_SET(work);
            Script_Select(work->facing + 0x1C);
        } else {
            Battle_RequestScriptForEnemy(g_Battle.active_battler, 4);
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801F0658 */
MATCH static void BMagic_SacrificeCloneReturn(void) {
    if (g_BattleEffectBattler->param.timer == 1) {
        SELF(PartyMember)->tint.rgb.r += 0x10;
        SELF(PartyMember)->tint.rgb.g += 0x10;
        SELF(PartyMember)->tint.rgb.b += 0x10;
        if ((s8)SELF(PartyMember)->tint.rgb.r == 0) {
            g_BattleEffectBattler->param.timer -= 1;
            SELF(PartyMember)->header.step += 1;
        }
    }
}

/* func_801F0724 */
MATCH static void Effect_End(void) {
    Effect_Reset();
}

/* D_801EEC10 */
static const BMagicSacrificeCloneStepHandlers s_BMagicSacrificeCloneStepHandlers = {
    {BMagic_SacrificeCloneStart, Effect_PrimeTintOnScriptReady, BMagic_SacrificeCloneHide, BMagic_SacrificeCloneShow,
     BMagic_SacrificeCloneCast, BMagic_SacrificeCloneHold, BMagic_SacrificeCloneVanish, BMagic_SacrificeCloneReturn,
     Effect_End}
};

/* D_801F0744 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_SacrificeDomeUpdate, BMagic_SacrificeDomeUpdate, BMagic_SacrificeShadowUpdate, BMagic_SacrificeCloneUpdate};

/* D_801F0754 */
static PORT(const) Callback s_BMagicSacrificeDomeStepHandlers[BMAGIC_SACRIFICE_DOME_STEP_COUNT] = {
    Effect_CopyBattlerCoords, BMagic_SacrificeDomeExpand, BMagic_SacrificeDomeEnd};

/* D_801F0760 */
static PORT(const) Callback s_BMagicSacrificeShadowStepHandlers[BMAGIC_SACRIFICE_SHADOW_STEP_COUNT] = {
    BMagic_SacrificeCopyCoords, BMagic_SacrificeShadowGrow, Effect_HoldShadowStep, Effect_CountDownTimerCapped};
