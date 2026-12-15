/* magic092: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic092_03.h"

static void BMagic_FireblastInit(void);

/* func_801EEC04 */
MATCH static void BMagic_FireblastUpdate(void) {
    PartyMember* saved_task;
    PartyMember* saved_battler;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_FireblastInit, Effect_StartOnZeroTick);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_FireblastSlotUpdate);
}

/* func_801EED04 */
MATCH static void BMagic_FireblastInit(void) {
    u32 i;
    u32 slot;
    u32 count;
    u8  index;
    u8  battler;

    count = 0;
    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->param.timer = 0;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            index   = i;
            battler = i + BATTLE_PARTY_CHARACTERS_COUNT;
            if (!Battle_SlotIsBlocked(battler)) {
                slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_FIREBLAST) & BYTE_MASK;
                g_BattleEffects[slot].target.party = SELF(PartyMember);
                g_BattleEffects[slot].sub.battler  = index;
                g_BattleEffects[slot].pos.x.fixed  = g_BattleEnemyBattlers[i].pos.x.fixed;
                g_BattleEffects[slot].pos.y.fixed  = g_BattleEnemyBattlers[i].pos.y.fixed;
                g_BattleEffects[slot].pos.z.fixed  = g_BattleEnemyBattlers[i].pos.z.fixed;
                g_BattleEffects[slot].arg.count    = count * BMAGIC_FIREBLAST_TARGET_DELAY + 1;
                count++;
                SELF(PartyMember)->param.timer += 1;
            }
        }
    } else {
        for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
            if (!Battle_SlotIsBlocked(i & BYTE_MASK)) {
                slot = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_FIREBLAST) & BYTE_MASK;
                g_BattleEffects[slot].target.party = SELF(PartyMember);
                g_BattleEffects[slot].sub.battler  = i;
                g_BattleEffects[slot].pos.x.fixed  = g_Game.members[i].pos.x.fixed;
                g_BattleEffects[slot].pos.y.fixed  = g_Game.members[i].pos.y.fixed;
                g_BattleEffects[slot].pos.z.fixed  = g_Game.members[i].pos.z.fixed;
                g_BattleEffects[slot].arg.count    = count * BMAGIC_FIREBLAST_TARGET_DELAY + 1;
                count++;
                SELF(PartyMember)->param.timer += 1;
            }
        }
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = 0;
    for (i = 1; i < 16; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i] =
            g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][i] | PSX_COLOR_STP_BIT;
    }
    g_GfxPalettePending = 1;
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EF000 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF044 */
MATCH void BMagic_FireblastTargetUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(g_BMagicFireblastTargetStepHandlers, BMagic_FireblastDrawShadow);
}

/* func_801EF0CC */
MATCH void BMagic_FireblastTargetSpawn(void) {
    PartyMember* work;
    u8           count;
    u8           i;
    u8           slot;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        SELF(PartyMember)->param.timer = 0;
        for (i = 0; i < 3; i++) {
            slot = BMagic_AllocEffect();
            if (slot != GAME_NONE) {
                work = SELF(PartyMember);
                BMAGIC_EFFECT_SLOTS[slot].header.mode =
                    (i != 0) ? BMAGIC_FIREBLAST_SLOT_GLOW : BMAGIC_FIREBLAST_SLOT_FLAME;
                BMAGIC_EFFECT_SLOTS[slot].header.step = 0;
                BMAGIC_EFFECT_SLOTS[slot].param.timer = i;
                BMAGIC_EFFECT_SLOTS[slot].header.flags |= BMAGIC_EFFECT_IN_USE | ACTOR_FLAG_HIDDEN;
                BMAGIC_EFFECT_SLOTS[slot].target.party = work;
                SELF(PartyMember)->param.timer += 1;
            }
        }
        SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF1F0 */
MATCH void BMagic_FireblastTargetHit(void) {
    void* battler;
    u8    count;

    count                        = SELF(PartyMember)->arg.count + 2;
    SELF(PartyMember)->arg.count = count;
    if (count == 0x10) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            battler = &g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler];
            GFX_PaletteFreeFadeTarget(battler);
            GFX_PaletteAllocFade(battler, -8, -8, -8, 1);
            Battle_ApplyDamageFlags((SELF(PartyMember)->sub.battler + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK, 0x10);
        } else {
            battler = &g_Game.members[SELF(PartyMember)->sub.battler];
            GFX_PaletteFreeFadeTarget(battler);
            GFX_PaletteAllocFade(battler, -8, -8, -8, 1);
            Battle_ApplyDamageFlags(SELF(PartyMember)->sub.battler, 0x10);
        }
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepOnOwnTickFlag.inc.c"

/* func_801EF388 */
MATCH void BMagic_FireblastTargetEnd(void) {
    u8 count;

    count = SELF(PartyMember)->arg.count;
    if (count != 0) {
        SELF(PartyMember)->arg.count = count - 1;
    }
    if (SELF(PartyMember)->param.timer == 128) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            GFX_PaletteFreeFadeTarget(&g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler]);
            Battle_FadePoisonedBattler((SELF(PartyMember)->sub.battler + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK);
            Battle_MarkDamaged((SELF(PartyMember)->sub.battler + BATTLE_PARTY_CHARACTERS_COUNT) & BYTE_MASK);
        } else {
            GFX_PaletteFreeFadeTarget((EnemyBattler*)&g_Game.members[SELF(PartyMember)->sub.battler]);
            Battle_FadePoisonedBattler(SELF(PartyMember)->sub.battler);
            Battle_MarkDamaged(SELF(PartyMember)->sub.battler);
        }
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"
