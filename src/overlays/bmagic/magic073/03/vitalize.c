/* magic073: the overlay's own code, ahead of the first recurring or proven edge. */
#include "magic073_03.h"

#include "overlays/bmagic/shared/Effect_LaunchSparkleBurst.inc.c"

#include "overlays/bmagic/shared/Effect_SpawnTargetFades.inc.c"

static void BMagic_VitalizeSpawn(void);
static void BMagic_VitalizeEnd(void);

/* func_801EEC28 */
MATCH static void BMagic_VitalizeTask(void) {
    PartyMember* saved;
    u8           i;

    BMagic_DispatchTaskPair(BMagic_VitalizeSpawn, BMagic_VitalizeEnd);

    for (i = 0; i < BMAGIC_EFFECT_COUNT; i++) {
        if (BMAGIC_EFFECT_SLOTS[i].header.flags & BMAGIC_EFFECT_IN_USE) {
            saved                   = g_BattleEffectBattler;
            g_BMagicVitalizeSparkle = &BMAGIC_EFFECT_SLOTS[i];
            g_BattleEffectBattler   = BMAGIC_EFFECT_SLOTS[i].battler;
            BMagic_VitalizeSlotUpdate();
            g_BattleEffectBattler = saved;
        }
    }
}

/* func_801EED18 */
MATCH static void BMagic_VitalizeSpawn(void) {
    u32 slot;
    u8  i;
    u8  battler;
    u8  count;

    EFFECT_SPAWN_TARGET_FADES(0x26, 0);
}

/* func_801EEF50 */
MATCH static void BMagic_VitalizeEnd(void) {
    u16* flags;

    if (SELF(PartyMember)->param.timer == 0 && BMagic_VitalizeCountBusy() == 0) {
        BATTLE_RAISE_STATE(BATTLE_STATE_EFFECT_PLAYING);
        Effect_Reset();
    }
}

/* func_801EEFB0 */
/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/BMagic_DispatchEffectMode.inc.c"

/* func_801EEFF4 */
MATCH void BMagic_VitalizeRunStep(void) {
    BMagicVitalizeStepHandlers handlers;

    BMAGIC_DISPATCH_STEP_HANDLERS(g_BMagicVitalizeRunStepHandlers, header.step);
}
