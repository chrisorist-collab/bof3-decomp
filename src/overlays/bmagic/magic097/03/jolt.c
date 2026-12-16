/* magic097: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic097_03.h"

/* func_801EEC5C */
static void BMagic_JoltStart(void);

/* func_801EEC04 */
MATCH static void BMagic_JoltTask(void) {
    BMagic_DispatchTaskPair(BMagic_JoltStart, Effect_StartOnZeroTick);
}

#include "overlays/bmagic/shared/BMagic_SpawnAtTargets.h"

/* func_801EEC5C */
MATCH static void BMagic_JoltStart(void) {
    u32          i;
    u32          slot;
    PartyMember* work;

    BMAGIC_SPAWN_AT_TARGETS(20);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEF84 */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEFC8 */
MATCH static void BMagic_JoltBoltUpdate(void) {
    SYS_DISPATCH_BYTE((g_BMagicEffectModeHandlers + 1), SELF(PartyMember)->header.step);
    Battle_ProjectRange();
    if (SELF(PartyMember)->header.step != 0 && SELF(PartyMember)->header.flags != 0) {
        Effect_SetActorMatrixRolled();
        BMagic_JoltBoltDrawBand(MAGIC097_BAND_HEIGHT, 32, 0x7);
        SELF(PartyMember)->param.timer += 4;
        BMagic_JoltBoltDrawBand(MAGIC097_BAND_HEIGHT, 64, 0xF);
        Effect_DrawBolt();
        SELF(PartyMember)->param.timer += 4;
        BMagic_JoltBoltDrawBand(MAGIC097_BAND_HEIGHT, 96, 0x1F);
        Effect_DrawBolt();
        SELF(PartyMember)->param.timer -= 8;
        SELF(PartyMember)->screen_x.value += 16;
        BMagic_JoltBoltDrawFlash();
        SELF(PartyMember)->screen_x.value -= 32;
        BMagic_JoltBoltDrawFlash();
        PopMatrix();
    }
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_CountDownAndPickRandom.inc.c"

/* func_801EF1A4 */
MATCH static void BMagic_JoltBoltRise(void) {
    void* battler;

    SELF(PartyMember)->param.timer += 1;
    SELF(PartyMember)->timer += 4;
    if (SELF(PartyMember)->timer == 16) {
        if (g_Battle.target_selector & BATTLE_TARGET_ENEMY_SIDE) {
            battler = &g_BattleEnemyBattlers[SELF(PartyMember)->sub.battler];
            GFX_PaletteFreeFadeTarget(battler);
            GFX_PaletteAllocFade(battler, -8, -8, -8, 1);
            Battle_ApplyDamageFlags((SELF(PartyMember)->sub.battler + 3) & BYTE_MASK, 0x10);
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

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_ReleaseTarget.inc.c"

/* D_801F0AC0 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] = {BMagic_JoltBoltUpdate, Effect_CountDownAndPickRandom,
                                                                 BMagic_JoltBoltRise, Effect_ReleaseTarget,
                                                                 Effect_CountDownByTwoAndEnd};
