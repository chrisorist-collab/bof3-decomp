/* magic213: one source file; the bytes show no boundary inside this image. */
#include "magic213_03.h"

#define BMAGIC_NOTING_TARGET_STEP_COUNT  4
#define BMAGIC_NOTING_SPARKLE_STEP_COUNT 3

static PORT(const) Callback g_BMagicNotingTargetStepHandlers[BMAGIC_NOTING_TARGET_STEP_COUNT];
static PORT(const) Callback s_BMagicNotingSparkleStepHandlers[BMAGIC_NOTING_SPARKLE_STEP_COUNT];

static void BMagic_NotingStart(void);
static void BMagic_NotingSparkleUpdate(void);

#include "overlays/bmagic/shared/Effect_RunSlotsWithSetup.inc.c"

/* func_801EED04 */
MATCH static void BMagic_NotingStart(void) {
    PartyMember* work;
    u16*         dest;
    u16*         src;
    u32          slot;
    u8           index;
    u8           i;

    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->header.mode += 1;
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        for (i = 0; i < 8; i++) {
            index = i + BATTLE_PARTY_CHARACTERS_COUNT;
            if (!(Battle_SlotIsBlocked(index) & BYTE_MASK)) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 107) & BYTE_MASK;
                work                               = SELF(PartyMember);
                g_BattleEffects[slot].header.mode  = 0;
                g_BattleEffects[slot].pick.battler = index;
                g_BattleEffects[slot].target.party = work;
                g_BattleEffects[slot].arg.count    = SELF(PartyMember)->param.timer * 16 + 1;
                SELF(PartyMember)->param.timer += 1;
            }
        }
    } else {
        for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; i++) {
            if (!(Battle_SlotIsBlocked(i) & BYTE_MASK)) {
                slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 107) & BYTE_MASK;
                work                               = SELF(PartyMember);
                g_BattleEffects[slot].header.mode  = 0;
                g_BattleEffects[slot].pick.battler = i;
                g_BattleEffects[slot].target.party = work;
                g_BattleEffects[slot].arg.count    = SELF(PartyMember)->param.timer * 16 + 1;
                SELF(PartyMember)->param.timer += 1;
            }
        }
    }
    BMAGIC_POINT_AT_PALETTE_ROW(dest, src, i);
    for (; i < 16; i++) {
        dest[i] = src[i];
    }
    g_GfxPalettePending = 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEFC0 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EF004 */
MATCH static void BMagic_NotingTargetUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicNotingTargetStepHandlers, step, g_Self);
}

/* func_801EF048 */
MATCH static void BMagic_NotingTargetStart(void) {
    PartyMember* battler;
    PartyMember* work;
    u8           count;
    u8           slot;
    u8           i;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count != 0) {
        return;
    }
    if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
        battler = (PartyMember*)&ENEMY_COMBATANT(SELF(PartyMember)->pick.battler);
    } else {
        battler = &g_Game.members[SELF(PartyMember)->pick.battler];
    }
    SELF(PartyMember)->pos.x.fixed = battler->pos.x.fixed;
    SELF(PartyMember)->pos.y.fixed = battler->pos.y.fixed;
    SELF(PartyMember)->pos.z.fixed = battler->pos.z.fixed;
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 0x10;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.step += 1;
    for (i = 0; i < 7; i++) {
        slot = BMagic_AllocEffect();
        if (slot != 0xFF) {
            work                                   = SELF(PartyMember);
            BMAGIC_EFFECT_SLOTS[slot].header.mode  = 0;
            BMAGIC_EFFECT_SLOTS[slot].param.timer  = i;
            BMAGIC_EFFECT_SLOTS[slot].arg.count    = i * 4 + 1;
            BMAGIC_EFFECT_SLOTS[slot].target.party = work;
            SELF(PartyMember)->param.timer += 1;
        }
    }
    GFX_PaletteFreeFadeTarget(battler);
    SELF(PartyMember)->timer = GFX_PaletteAllocFade(battler, 0, 0, 0, 1);
}

/* func_801EF23C */
MATCH static void BMagic_NotingTargetFadeUp(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r += 1;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g += 1;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b += 1;
    if (--SELF(PartyMember)->arg.count == 0) {
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF348 */
MATCH static void BMagic_NotingTargetFadeDown(void) {
    g_PaletteFades[SELF(PartyMember)->timer].offset.r -= 1;
    g_PaletteFades[SELF(PartyMember)->timer].offset.g -= 1;
    g_PaletteFades[SELF(PartyMember)->timer].offset.b -= 1;
    if (g_PaletteFades[SELF(PartyMember)->timer].offset.r == 0) {
        GFX_PaletteFreeFade(SELF(PartyMember)->timer);
        Battle_MarkDamaged(SELF(PartyMember)->pick.battler);
        SELF(PartyMember)->header.step++;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_TickOnZeroTick.inc.c"

/* func_801EF4E0 */
MATCH static void BMagic_NotingSparkleUpdate(void) {
    SYS_DISPATCH_TASK(s_BMagicNotingSparkleStepHandlers, mode, g_Self);
}

/* func_801EF524 */
MATCH static void BMagic_NotingSparkleDraw(void) {
    BMAGIC_DISPATCH_SCRIPT_GRID(s_BMagicNotingSparkleStepHandlers + 1);
}

/* func_801EF5BC */
MATCH static void BMagic_NotingSparklePlace(void) {
    s32          angle;
    u8           count;
    PartyMember* work;

    count                        = SELF(PartyMember)->arg.count - 1;
    SELF(PartyMember)->arg.count = count;
    if (count == 0) {
        angle                           = SELF(PartyMember)->param.timer & 0x7;
        g_ScratchPad.cells.halves[0]    = angle << 9;
        SELF(PartyMember)->pos.x.fixed  = g_BattleEffectBattler->pos.x.fixed + rsin(g_ScratchPad.cells.halves[0]) * 0xC;
        SELF(PartyMember)->pos.y.fixed  = g_BattleEffectBattler->pos.y.fixed + rcos(g_ScratchPad.cells.halves[0]) * 0xC;
        SELF(PartyMember)->pos.z.fixed  = g_BattleEffectBattler->pos.z.fixed + 0x01800000;
        SELF(PartyMember)->sheet_page   = 0x1D;
        SELF(PartyMember)->sheet_row    = 0;
        SELF(PartyMember)->clut_select  = 0xA0;
        SELF(PartyMember)->palette_8bit = 0;
        SELF(PartyMember)->tint.rgb.r   = 0;
        SELF(PartyMember)->tint.rgb.g   = 0;
        SELF(PartyMember)->tint.rgb.b   = 0;
        SELF(PartyMember)->tint.rgb.flags = 0;
        SELF(PartyMember)->mirror         = 0;
        SELF(PartyMember)->draw_layer     = 4;
        SELF(PartyMember)->active_flags   = 4;
        work                              = SELF(PartyMember);
        work->rotation                    = 1;
        work->script_section.value        = 0;
        Script_Select((SELF(PartyMember)->param.timer % 3) & BYTE_MASK);
        SELF(PartyMember)->header.step++;
    }
}

/* func_801EF7A0 */
MATCH static void BMagic_NotingSparkleEnd(void) {
    PartyMember* work;

    if (Script_AnimStepOnce() != 0u) {
        work              = (PartyMember*)g_BattleEffectBattler;
        work->param.timer = work->param.timer - 1;
        Actor_Clear();
    }
}

/* func_801EF7EC */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801EF850 */
#include "overlays/bmagic/shared/Actor_Clear.inc.c"

/* D_801EF8A0 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_NotingTargetUpdate};

/* D_801EF8A4 */
static PORT(const) Callback g_BMagicNotingTargetStepHandlers[BMAGIC_NOTING_TARGET_STEP_COUNT] = {
    BMagic_NotingTargetStart, BMagic_NotingTargetFadeUp, BMagic_NotingTargetFadeDown, Effect_TickOnZeroTick};
/* D_801EF8B4 */
static PORT(const) Callback s_BMagicNotingSparkleStepHandlers[BMAGIC_NOTING_SPARKLE_STEP_COUNT] = {
    BMagic_NotingSparkleDraw, BMagic_NotingSparklePlace, BMagic_NotingSparkleEnd};

/* D_801EF8C0 */
BattleEffect g_BMagicNotingEffects[BMAGIC_NOTING_EFFECT_COUNT] = {0};
