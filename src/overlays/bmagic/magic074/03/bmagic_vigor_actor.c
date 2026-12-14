/* magic074: code that recurs in other battle magic overlays. */
#include "magic074_03.h"

typedef struct BMagicVigorSparkleStepHandlers {
    Callback steps[3];
} BMagicVigorSparkleStepHandlers;

static const BMagicVigorSparkleStepHandlers s_BMagicVigorSparkleStepHandlers;

#include "overlays/bmagic/shared/Effect_LaunchSparkleBurst.inc.c"

/* func_801EF058 */
MATCH static void BMagic_VigorActorStart(void) {
    PartyMember* battler;
    u8           slot;
    u8           index;
    u8           count;
    u8           i;

    EFFECT_LAUNCH_SPARKLE_BURST();
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PaletteFadeIn.inc.c"

/* func_801EF4D0 */
#include "overlays/bmagic/shared/Effect_NextStepUnderTickLimit.inc.c"

/* func_801EF518 */
/* func_801EF6A4 */
#include "overlays/bmagic/shared/Effect_PoisonFade.inc.c"

/* func_801EF6A4 */

static void Effect_SparkleDrawDisc(void);
static void Effect_SparkleDrawRays(u16 angle, u16 radius);
static void Effect_SparkleDrawWedges(u16 angle, u16 radius);

/* func_801EF710 */
MATCH void BMagic_VigorSlotUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicVigorSlotModeHandlers, mode, D_801F20DC);
}

/* func_801EF754 */
#include "overlays/bmagic/shared/Effect_SparkleStepBody.inc.c"

/* func_801EF754 */
MATCH void BMagic_VigorSparkleUpdate(void) {
    EFFECT_SPARKLE_STEP_BODY(BMagicVigorSparkleStepHandlers, s_BMagicVigorSparkleStepHandlers, D_801F20DC,
                             BMAGIC_EFFECT_IN_USE);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SparkleLaunch.inc.c"

/* func_801EFA50 */
MATCH static void BMagic_VigorSparkleSway(void) {
    s32 wave;
    u16 phase;
    u8  tick;

    BMAGIC_SWAY_ADVANCE_WORK(D_801F20DC)
}

/* func_801EFB00 */
MATCH static void BMagic_VigorSparkleSwayEnd(void) {
    u16 phase;
    u8  timer;

    BMAGIC_SWAY_EFFECT_WORK(D_801F20DC, BMagic_VigorEffectClear)
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SparkleDraw.inc.c"

/* D_801EEC04 */
const BMagicVigorStepHandlers g_BMagicVigorRunStepHandlers = {
    {BMagic_VigorActorStart, Effect_ReplaceSlotPaletteFade, Effect_FadePaletteIn, Effect_NextStepUnderTickLimit,
     Effect_FadePoisonedBattlerPalette, Effect_EndRecovery}
};

/* D_801EEC1C */
static const BMagicVigorSparkleStepHandlers s_BMagicVigorSparkleStepHandlers = {
    {Effect_SparkleLaunch, BMagic_VigorSparkleSway, BMagic_VigorSparkleSwayEnd}
};
