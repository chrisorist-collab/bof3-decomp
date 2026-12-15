/* magic144: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic144_03.h"

static void BMagic_WallOfFireInit(void);

/* func_801EEC04 */
MATCH static void BMagic_WallOfFireUpdate(void) {
    PartyMember* saved_task;
    PartyMember* saved_battler;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_WallOfFireInit, Effect_StartOnZeroTick);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_WallOfFireSlotUpdate);
}

/* func_801EED04 */
MATCH static void BMagic_WallOfFireInit(void) {
    PartyMember* actor;
    PartyMember* task;
    u32          i;
    u32          slot;
    u16*         src;
    u16*         dest;

    SELF(PartyMember)->param.timer = 0;
    BMAGIC_CLEAR_EFFECTS(i);
    actor = g_Battle.selected_actor;
    slot  = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, BMAGIC_EFFECT_WALL_OF_FIRE) & BYTE_MASK;
    i     = 1;
    dest  = BATTLE_EFFECT_PALETTE_COLORS;
    src   = BATTLE_PALETTE_SOURCE_COLORS;
    task  = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = BMAGIC_WALL_OF_FIRE_EFFECT_TARGET;
    g_BattleEffects[slot].target.party = task;
    g_BattleEffects[slot].pos.x.fixed  = actor->pos.x.fixed;
    g_BattleEffects[slot].pos.y.fixed  = actor->pos.y.fixed;
    g_BattleEffects[slot].pos.z.fixed  = actor->pos.z.fixed;
    SELF(PartyMember)->param.timer     = 1;
    for (; i < 16; i++) {
        *dest++ = *src++ | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = 0;
    g_GfxPalettePending                             = 1;
    SELF(PartyMember)->header.mode += 1;
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEE9C */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEEE0 */
MATCH void BMagic_WallOfFireTargetUpdate(void) {
    BMAGIC_DISPATCH_AND_DRAW(g_BMagicWallOfFireTargetStepHandlers, BMagic_WallOfFireDrawShadow);
}

/* func_801EEF68 */
MATCH void BMagic_WallOfFireTargetSpawn(void) {
    PartyMember* work;
    u8           i;
    u8           effect_index;

    SELF(PartyMember)->arg.count   = 0;
    SELF(PartyMember)->param.timer = 0;
    for (i = 0; i < 3; i++) {
        effect_index = BMagic_AllocEffect();
        if (effect_index != GAME_NONE) {
            work = SELF(PartyMember);
            BMAGIC_EFFECT_SLOTS[effect_index].header.mode =
                (i != 0) ? BMAGIC_WALL_OF_FIRE_SLOT_GLOW : BMAGIC_WALL_OF_FIRE_SLOT_FLAME;
            BMAGIC_EFFECT_SLOTS[effect_index].header.step = 0;
            BMAGIC_EFFECT_SLOTS[effect_index].param.timer = i;
            BMAGIC_EFFECT_SLOTS[effect_index].header.flags |= BMAGIC_EFFECT_IN_USE | ACTOR_FLAG_HIDDEN;
            BMAGIC_EFFECT_SLOTS[effect_index].target.party = work;
            SELF(PartyMember)->param.timer += 1;
        }
    }
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    SELF(PartyMember)->header.step += 1;
}

/* func_801EF078 */
MATCH void BMagic_WallOfFireTargetHit(void) {
    u8            timer;
    PartyMember** actor;
    timer                        = SELF(PartyMember)->arg.count + 2;
    SELF(PartyMember)->arg.count = timer;
    if (timer == 16) {
        actor = &g_Battle.selected_actor;
        GFX_PaletteFreeFadeTarget(*actor);
        GFX_PaletteAllocFade(*actor, -8, -8, -8, 1);
        Battle_MarkDamaged(g_Battle.target_selector);
        SELF(PartyMember)->header.step += 1;
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StepOnOwnTickFlag.inc.c"

/* func_801EF154 */
MATCH void BMagic_WallOfFireTargetEnd(void) {
    u8 count;

    count = SELF(PartyMember)->arg.count;
    if (count != 0) {
        SELF(PartyMember)->arg.count = count - 1;
    }
    if (SELF(PartyMember)->param.timer == 128) {
        GFX_PaletteFreeFadeTarget(g_Battle.selected_actor);
        Battle_FadePoisonedBattler(g_Battle.target_selector);
        g_BattleEffectBattler->param.timer -= 1;
        Effect_Reset();
    }
}

#include "overlays/bmagic/shared/Effect_SetActorMatrix.inc.c"
