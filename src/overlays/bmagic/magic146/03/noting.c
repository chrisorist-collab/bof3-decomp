#include "magic146_03.h"

static void BMagic_NotingQuadUpdate(void);

/* func_801EEC10 */
MATCH static void BMagic_NotingRun(void) {
    MagicModuleStepHandlers handlers = g_BMagicNotingModeHandlers;
    PartyMember*            saved_task;
    PartyMember*            saved_battler;
    u8                      i;

    SYS_DISPATCH_BYTE(handlers.steps, SELF(PartyMember)->header.mode);

    BMAGIC_RUN_EFFECT_SLOTS(g_BMagicNotingTargetEffects, BMagic_NotingQuadUpdate);
}

/* func_801EED18 */
MATCH void BMagic_NotingStart(void) {
    PartyMember* owner;
    u16*         dest;
    u16*         src;
    u8           slot;
    u8           index;
    u8           i;

    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 8;
    SELF(PartyMember)->header.mode++;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            index = i + 3;
            if (!(Battle_SlotIsBlocked(index) & BYTE_MASK)) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 109) & BYTE_MASK;
                owner                              = SELF(PartyMember);
                g_BattleEffects[slot].header.mode  = 0;
                g_BattleEffects[slot].pick.battler = index;
                g_BattleEffects[slot].target.party = owner;
                g_BattleEffects[slot].param.timer  = SELF(PartyMember)->param.timer;
                g_BattleEffects[slot].arg.count    = (SELF(PartyMember)->param.timer << 4) + 1;
                SELF(PartyMember)->param.timer++;
            }
        }
    } else {
        for (i = 0; i < 3; i++) {
            if (!(Battle_SlotIsBlocked(i) & BYTE_MASK)) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 109) & BYTE_MASK;
                owner                              = SELF(PartyMember);
                g_BattleEffects[slot].header.mode  = 0;
                g_BattleEffects[slot].pick.battler = i;
                g_BattleEffects[slot].target.party = owner;
                g_BattleEffects[slot].param.timer  = SELF(PartyMember)->param.timer;
                g_BattleEffects[slot].arg.count    = (SELF(PartyMember)->param.timer << 4) + 1;
                SELF(PartyMember)->param.timer++;
            }
        }
    }
    i    = 1;
    dest = g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW];
    src  = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW];
    for (; i < 16; i++) {
        dest[i + 32] = src[i + 32] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][32] = 0;
    g_GfxPalettePending                              = 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_NextStepOnZeroTick.inc.c"

#include "shared/Effect_PlayOnce.inc.c"

/* func_801EF04C */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF090 */
MATCH void BMagic_NotingTargetUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicNotingTargetStepHandlers, step, g_Self);
}

/* func_801EF0D4 */
MATCH void BMagic_NotingTargetStart(void) {
    PartyMember* battler;
    PartyMember* task;
    PartyMember* owner;
    u8           slot;
    u8           i;

    if (--SELF(PartyMember)->arg.count == 0) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            battler = (PartyMember*)&ENEMY_COMBATANT(SELF(PartyMember)->pick.battler);
        } else {
            battler = &g_Game.members[SELF(PartyMember)->pick.battler];
        }
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
        SELF(PartyMember)->facing = battler->facing;
        task                      = SELF(PartyMember);
        WorldPos_Copy(&task->pos, &battler->pos);
        task->param.timer = 0;
        SELF(PartyMember)->header.step++;
        for (i = 0; i < 3; i++) {
            slot = BMagic_AllocEffect();
            if (slot != 0xFF) {
                owner                                  = SELF(PartyMember);
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
                BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
                BMAGIC_EFFECT_SLOTS[slot].arg.count    = i * 2 + 1;
                BMAGIC_EFFECT_SLOTS[slot].target.party = owner;
                SELF(PartyMember)->param.timer++;
            }
        }
        Battle_ApplyDamageFlags(SELF(PartyMember)->pick.battler, 0x10);
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_EndOnZeroTick.inc.c"

/* func_801EF2FC */
MATCH static void BMagic_NotingQuadUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicNotingQuadModeHandlers, mode, g_Self);
}

/* func_801EF340 */
MATCH void BMagic_NotingQuadDraw(void){
    BMAGIC_DISPATCH_AND_CALL_RUNNING(g_BMagicNotingQuadStepHandlers, Effect_DrawTexturedQuad)}

/* func_801EF3B8 */
MATCH void BMagic_NotingQuadPlace(void) {
    PartyMember* battler;
    PartyMember* member;

    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->facing = g_BattleEffectBattler->facing;
        battler                   = g_BattleEffectBattler;
        member                    = SELF(PartyMember);
        WorldPos_Copy(&member->pos, &battler->pos);
        member->vars[0] = g_BMagicNotingTargetQuadOffsets[member->param.timer].x;
        member->vars[1] = g_BMagicNotingTargetQuadOffsets[member->param.timer].y;
        Effect_RotatePosition(member);
        SELF(PartyMember)->pos.x.fixed += SELF(PartyMember)->vars[0];
        SELF(PartyMember)->pos.y.fixed += SELF(PartyMember)->vars[1];
        SELF(PartyMember)->pos.z.fixed += g_BMagicNotingTargetQuadOffsets[SELF(PartyMember)->param.timer].z;
        Battle_ProjectRange();
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->timer     = 0;
        SELF(PartyMember)->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountUpTimersByTwoNextStep.inc.c"

/* func_801EF58C */
MATCH void BMagic_NotingQuadEnd(void) {
    PartyMember* work;
    PartyMember* active;
    u8           count;

    work = SELF(PartyMember);
    work->arg.count++;
    work        = SELF(PartyMember);
    count       = work->timer - 1;
    work->timer = count;
    if (count == 0) {
        active = g_BattleEffectBattler;
        active->param.timer--;
        Actor_Clear();
    }
}

#include "overlays/bmagic/shared/Effect_DrawTexturedQuad.inc.c"

/* func_801EF900 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801EF964 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"
