/* magic083: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic083_03.h"

#define BMAGIC_SHIELD_BATTLER_STEP_COUNT 5

static PORT(const) Callback s_BMagicShieldBattlerStepHandlers[BMAGIC_SHIELD_BATTLER_STEP_COUNT];

static void BMagic_ShieldStart(void);
static s32  BMagic_ShieldVariant(void);

#define BMAGIC_EFFECT_SETUP_HANDLER BMagic_ShieldStart
#include "overlays/bmagic/shared/Effect_RunSlotsWithSetup.inc.c"

/* Clears the effect slot table, then spawns one effect on each selectable battler of the targeted side at its position. */
/* BMagic_ShieldStart */
/* func_801EED04 */
MATCH static void BMagic_ShieldStart(void) {
    PartyMember* owner;
    u16*         dest;
    u16*         src;
    u8           slot;
    u8           count;
    u8           index;
    u8           i;

    count = 0;
    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->pick.variant = BMagic_ShieldVariant();
    SELF(PartyMember)->param.timer  = 0;
    SELF(PartyMember)->header.mode++;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            index = i + 3;
            if (!(Battle_SlotIsBlocked(index) & BYTE_MASK)) {
                slot  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SHIELD) & BYTE_MASK;
                owner = SELF(PartyMember);
                g_BattleEffects[slot].header.mode  = 0;
                g_BattleEffects[slot].sub.battler  = i;
                g_BattleEffects[slot].target.party = owner;
                g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
                g_BattleEffects[slot].param.timer  = count;
                g_BattleEffects[slot].arg.count    = (count * 16) + 1;
                g_BattleEffects[slot].pos.x.fixed  = g_BattleEnemyBattlers[i].pos.x.fixed;
                g_BattleEffects[slot].pos.y.fixed  = g_BattleEnemyBattlers[i].pos.y.fixed;
                g_BattleEffects[slot].pos.z.fixed  = g_BattleEnemyBattlers[i].pos.z.fixed;
                SELF(PartyMember)->param.timer++;
                count++;
            }
        }
    } else {
        for (i = 0; i < PARTY_SLOT_COUNT; i++) {
            if (!(Battle_SlotIsBlocked(i) & BYTE_MASK)) {
                slot  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_SHIELD) & BYTE_MASK;
                owner = SELF(PartyMember);
                g_BattleEffects[slot].header.mode  = 0;
                g_BattleEffects[slot].sub.battler  = i;
                g_BattleEffects[slot].target.party = owner;
                g_BattleEffects[slot].pick.variant = SELF(PartyMember)->pick.variant;
                g_BattleEffects[slot].param.timer  = count;
                g_BattleEffects[slot].arg.count    = (count * 16) + 1;
                g_BattleEffects[slot].pos.x.fixed  = g_Game.members[i].pos.x.fixed;
                g_BattleEffects[slot].pos.y.fixed  = g_Game.members[i].pos.y.fixed;
                g_BattleEffects[slot].pos.z.fixed  = g_Game.members[i].pos.z.fixed;
                SELF(PartyMember)->param.timer++;
                count++;
            }
        }
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i]      = src[i];
        dest[i + 16] = src[i + 16];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EF0CC */
MATCH static s32 BMagic_ShieldVariant(void) {
    if (g_Battle.action_type != BATTLE_ACTION_ABILITY && g_Battle.action_id == 0x136) {
        g_Battle.action_id = ABILITY_SHIELD;
    }
    return 0;
}

/* func_801EF108 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF14C */
MATCH void BMagic_ShieldBattlerUpdate(void) {
    SYS_DISPATCH_BYTE(s_BMagicShieldBattlerStepHandlers, SELF(PartyMember)->header.step);
    if (SELF(PartyMember)->header.flags != 0 && SELF(PartyMember)->header.step != 0) {
        Effect_SetActorMatrix();
        BMagic_ShieldDrawRing();
        BMagic_ShieldDrawDisc();
        PopMatrix();
    }
}

/* func_801EF1DC */
MATCH static void BMagic_ShieldBattlerStart(void) {
    void* battler;
    u8    count;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            battler = &g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler];
        } else {
            battler = &g_Game.members[SELF(PartyMember)->sub.battler];
        }
        GFX_PaletteFreeFadeTarget(battler);
        SELF(PartyMember)->timer     = GFX_PaletteAllocFade(battler, 0, 0, 0, 1);
        SELF(PartyMember)->arg.count = 0;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF2F8 */
MATCH static void BMagic_ShieldBattlerGlow(void) {
    PartyMember* owner;
    u8           slot;
    u8           base;
    u8           i;

    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r != 8) {
        g_PaletteFades[SELF(PartyMember)->timer].offset.r++;
        g_PaletteFades[SELF(PartyMember)->timer].offset.g++;
        g_PaletteFades[SELF(PartyMember)->timer].offset.b++;
    }
    if (++SELF(PartyMember)->arg.count == 16) {
        base                           = SELF(PartyMember)->param.timer;
        SELF(PartyMember)->param.timer = 0;
        for (i = 0; i < 3; i++) {
            slot = BMagic_AllocEffect();
            if (slot != 0xFF) {
                owner                                  = SELF(PartyMember);
                BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
                BMAGIC_EFFECT_SLOTS[slot].header.step  = 0;
                BMAGIC_EFFECT_SLOTS[slot].sub.battler  = base + (i << 4);
                BMAGIC_EFFECT_SLOTS[slot].target.party = owner;
                BMAGIC_EFFECT_SLOTS[slot].pick.variant = SELF(PartyMember)->pick.variant;
                BMAGIC_EFFECT_SLOTS[slot].param.timer  = i * 10;
                BMAGIC_EFFECT_SLOTS[slot].arg.count    = i * 8 + 1;
                BMAGIC_EFFECT_SLOTS[slot].timer        = 1;
                SELF(PartyMember)->param.timer++;
            }
        }
        SELF(PartyMember)->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepOnZeroTick.inc.c"

/* func_801EF55C */
MATCH static void BMagic_ShieldBattlerRestore(void) {
    PartyMember* battler;
    u8           slot;

    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        slot    = SELF(PartyMember)->sub.battler + 3;
        battler = (PartyMember*)&g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler];
    } else {
        slot    = SELF(PartyMember)->sub.battler;
        battler = &g_Game.members[slot];
    }
    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r != 0) {
        g_PaletteFades[SELF(PartyMember)->timer].offset.r--;
        g_PaletteFades[SELF(PartyMember)->timer].offset.g--;
        g_PaletteFades[SELF(PartyMember)->timer].offset.b--;
    }
    if (--SELF(PartyMember)->arg.count == 0) {
        GFX_PaletteFreeFadeTarget(battler);
        Battle_FadePoisonedBattler(slot);
        Battle_QueueModeEffect(SELF(PartyMember)->pick.variant, SELF(PartyMember)->sub.battler);
        SELF(PartyMember)->param.timer++;
        SELF(PartyMember)->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnZeroTick.inc.c"

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"

/* D_801F0EF0 */
static PORT(const) Callback s_BMagicShieldBattlerStepHandlers[BMAGIC_SHIELD_BATTLER_STEP_COUNT] = {
    BMagic_ShieldBattlerStart, BMagic_ShieldBattlerGlow, Effect_StepOnZeroTick, BMagic_ShieldBattlerRestore,
    Effect_TickOnZeroTick};
