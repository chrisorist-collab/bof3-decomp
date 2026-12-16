/* magic098: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic098_03.h"

/* func_801EEC5C */
static void BMagic_LightningStart(void);

/* func_801EEC04 */
MATCH static void BMagic_LightningTask(void) {
    BMagic_DispatchTaskPair(BMagic_LightningStart, Effect_StartOnZeroTick);
}

#include "overlays/bmagic/shared/BMagic_SpawnAtTargets.h"

/* func_801EEC5C */
MATCH static void BMagic_LightningStart(void) {
    u32          i;
    u32          slot;
    PartyMember* work;

    BMAGIC_SPAWN_AT_TARGETS(14);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEF84 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEFC8 */
MATCH static void BMagic_LightningBoltUpdate(void) {
    SYS_DISPATCH_BYTE((g_BMagicEffectModeHandlers + 1), SELF(PartyMember)->header.step);
    Battle_ProjectRange();
    if (SELF(PartyMember)->header.step != 0 && SELF(PartyMember)->header.flags != 0) {
        Effect_SetActorMatrixRolled();
        BMagic_LightningBoltDrawBand(24, 32, 3);
        SELF(PartyMember)->param.timer += 8;
        BMagic_LightningBoltDrawBand(16, 80, 0xF);
        SELF(PartyMember)->param.timer += 2;
        BMagic_LightningBoltDrawArcs();
        SELF(PartyMember)->param.timer += 6;
        BMagic_LightningBoltDrawBand(16, 128, 0x1F);
        SELF(PartyMember)->param.timer -= 16;
        SELF(PartyMember)->screen_x.value += 24;
        BMagic_LightningBoltDrawFlash();
        SELF(PartyMember)->screen_x.value -= 48;
        BMagic_LightningBoltDrawFlash();
        PopMatrix();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownAndPickRandom.inc.c"

/* Counts up and, at sixteen, swaps the target battler's palette fade for a black one. */
/* func_801EF1B4 */
MATCH static void BMagic_LightningBoltRise(void) {
    PartyMember* battler;

    SELF(PartyMember)->timer = SELF(PartyMember)->timer + 4;
    SELF(PartyMember)->param.timer += 1;
    if (SELF(PartyMember)->timer == 16) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            battler = (PartyMember*)&g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler];
            GFX_PaletteFreeFadeTarget(battler);
            GFX_PaletteAllocFade(battler, -8, -8, -8, 1);
            Battle_ApplyDamageFlags((u8)(SELF(PartyMember)->sub.battler + 3), 0x10);
        } else {
            battler = &g_Game.members[SELF(PartyMember)->sub.battler];
            GFX_PaletteFreeFadeTarget(battler);
            GFX_PaletteAllocFade(battler, -8, -8, -8, 1);
            Battle_ApplyDamageFlags(SELF(PartyMember)->sub.battler, 0x10);
        }
        SELF(PartyMember)->arg.count = 8;
        SELF(PartyMember)->header.step += 1;
    }
}

/* func_801EF334 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ReleaseTarget.inc.c"

/* D_801F0340 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {
    BMagic_LightningBoltUpdate, Effect_CountDownAndPickRandom, BMagic_LightningBoltRise, Effect_ReleaseTarget,
    Effect_CountDownByTwoAndEnd};
