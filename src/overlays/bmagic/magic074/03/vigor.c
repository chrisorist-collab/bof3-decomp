/* magic074: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic074_03.h"

#include "overlays/bmagic/shared/Effect_LaunchSparkleBurst.inc.c"

#include "overlays/bmagic/shared/Effect_SpawnTargetFades.inc.c"

static void BMagic_VigorSpawn(void);

/* func_801EEC28 */
MATCH static void BMagic_VigorTask(void) {
    PartyMember* saved;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_VigorSpawn, Effect_StartOnZeroTick);

    for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {
        if (BMAGIC_EFFECT_SLOTS[i].header.flags & BMAGIC_EFFECT_IN_USE) {
            saved                 = g_BattleEffectBattler;
            g_BMagicVigorSparkle  = &BMAGIC_EFFECT_SLOTS[i];
            g_BattleEffectBattler = BMAGIC_EFFECT_SLOTS[i].battler;
            BMagic_VigorSlotUpdate();
            g_BattleEffectBattler = saved;
        }
    }
}

/* func_801EED18 */
MATCH static void BMagic_VigorSpawn(void) {
    u32 slot;
    u8  i;
    u8  battler;
    u8  count;

    EFFECT_SPAWN_TARGET_FADES(0x24, 1);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_StartOnZeroTick.inc.c"

/* func_801EEF9C */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEFE0 */
MATCH void BMagic_VigorRunStep(void) {
    BMagicVigorStepHandlers handlers;

    BMAGIC_DISPATCH_STEP_HANDLERS(g_BMagicVigorRunStepHandlers, header.step);
}
