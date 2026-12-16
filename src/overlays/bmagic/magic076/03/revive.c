/* magic076: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic076_03.h"

/* func_801EEC28 */
MATCH static void BMagic_ReviveUpdate(void) {
    BMagicReviveStepHandlers handlers;
    PartyMember*             saved_task;
    PartyMember*             saved_battler;
    u8                       i;

    handlers = g_BMagicReviveModeHandlers;
    SYS_DISPATCH_TASK(handlers.steps, mode, g_Self);

    BMAGIC_RUN_EFFECT_SLOTS(BMAGIC_EFFECT_SLOTS, BMagic_ReviveSlotUpdate);
}

/* func_801EED48 */
MATCH void BMagic_ReviveStart(void) {
    PartyMember* actor;
    PartyMember* owner;
    u16          i;
    u8           slot;

    BMAGIC_CLEAR_EFFECTS(i);
    SELF(PartyMember)->pick.vars = BMagic_ActionIsNotRaiseDead();
    actor                        = g_Battle.selected_actor;
    SELF(PartyMember)->facing    = actor->facing;
    COORD3_COPY(SELF(PartyMember)->pos, actor->pos);
    SELF(PartyMember)->param.timer = 0;
    SELF(PartyMember)->arg.count   = 60;
    SELF(PartyMember)->timer       = 0;
    SELF(PartyMember)->header.mode += 1;
    slot                               = Battle_AllocEffect(BATTLE_EFFECT_MODE_MAGIC, 98);
    owner                              = SELF(PartyMember);
    g_BattleEffects[slot].header.mode  = 0;
    g_BattleEffects[slot].arg.count    = 1;
    g_BattleEffects[slot].target.party = owner;
    SELF(PartyMember)->param.timer += 1;
    SND_SEQueueSelection(EMI_SE_ID(SND_BANK_COMMON, 0x00));
    for (i = 0; i < AREA_PALETTE_COLORS; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][i] =
            g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][i] | PSX_COLOR_STP_BIT;
    }
    for (i = 0; i < 16; i++) {
        g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][i] = g_AreaPaletteArena[2][i] | PSX_COLOR_STP_BIT;
    }
    g_AreaPaletteCopy[AREA_PALETTE_BATL_OVR_ROW][0] = g_AreaPaletteArena[AREA_PALETTE_BATL_OVR_ROW][0];
    g_AreaPaletteCopy[AREA_PALETTE_BMAGIC_ROW][0]   = g_AreaPaletteArena[AREA_PALETTE_BMAGIC_ROW][0];
    g_GfxPalettePending                             = 1;
}

/* func_801EEF5C */
#include "overlays/bmagic/shared/Effect_PreparePalette.inc.c"
