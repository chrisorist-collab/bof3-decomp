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

typedef StepHandlers3 BMagicVigorSparkleStepHandlers;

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
    SYS_DISPATCH_TASK(g_BMagicVigorSlotModeHandlers, mode, g_BMagicVigorSparkle);
}

/* func_801EF754 */
#include "overlays/bmagic/shared/Effect_SparkleStepBody.inc.c"

/* func_801EF754 */
MATCH void BMagic_VigorSparkleUpdate(void) {
    EFFECT_SPARKLE_STEP_BODY(BMagicVigorSparkleStepHandlers, s_BMagicVigorSparkleStepHandlers, g_BMagicVigorSparkle,
                             BMAGIC_EFFECT_IN_USE);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SparkleLaunch.inc.c"

/* func_801EFA50 */
MATCH static void BMagic_VigorSparkleSway(void) {
    s32 wave;
    u16 phase;
    u8  tick;

    BMAGIC_SWAY_ADVANCE_WORK(g_BMagicVigorSparkle)
}

/* func_801EFB00 */
MATCH static void BMagic_VigorSparkleSwayEnd(void) {
    u16 phase;
    u8  timer;

    BMAGIC_SWAY_EFFECT_WORK(g_BMagicVigorSparkle, BMagic_VigorEffectClear)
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

/* func_801F03D4 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0440 */
MATCH void BMagic_VigorEffectClear(void) {
    BMAGIC_CLEAR_ORBIT_HEADER(g_BMagicVigorSparkle);
}

/* D_801F0490 */
Pos2 g_BMagicVigorSparkleOffsets[BMAGIC_VIGOR_SPARKLE_OFFSET_COUNT] ALIGNED(4) = {
    {8,   56},
    {-16, 56},
    {0,   24},
    {-16, 32},
    {-8,  48},
    {0,   40},
    {-8,  40},
    {16,  32},
    {0,   24},
    {16,  56},
    {8,   40},
    {16,  48},
    {-8,  56},
    {-16, 24},
    {0,   32},
    {-16, 40},
    {0,   48},
    {-8,  32},
    {8,   48},
    {16,  24},
    {8,   48},
    {-16, 48},
    {0,   16},
    {-16, 22},
    {-8,  40},
    {0,   32},
    {-8,  32},
    {16,  22},
    {0,   16},
    {16,  48},
    {8,   40},
    {16,  48},
    {-8,  56},
    {-16, 24},
    {0,   32},
    {-16, 40},
    {0,   48},
    {-8,  32},
    {8,   48},
    {16,  24}
};
/* D_801F0530 */
u8 g_BMagicVigorSparkleColors[BMAGIC_VIGOR_SPARKLE_COLOR_SET_COUNT][BMAGIC_VIGOR_SPARKLE_COLOR_STOP_COUNT]
                             [BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
                                 {{0x08, 0x0E, 0x06}, {0x06, 0x0E, 0x08}, {0x03, 0x0E, 0x03}, {0x07, 0x0E, 0x07}},
                                 {{0x0E, 0x0E, 0x07}, {0x0A, 0x0E, 0x07}, {0x07, 0x0E, 0x07}, {0x0C, 0x0E, 0x07}}
};
/* D_801F0548 */
u8 g_BMagicVigorSparkleCounts[BMAGIC_VIGOR_SPARKLE_COUNT_COUNT] ALIGNED(4)           = {0x14, 0x14, 0x00, 0x00};
/* D_801F054C */
u8 g_BMagicVigorSparkleDelays[BMAGIC_VIGOR_SPARKLE_DELAY_COUNT] ALIGNED(4)           = {0x05, 0x04, 0x00, 0x00};
/* D_801F0550 */
u8 g_BMagicVigorSparkleRises[BMAGIC_VIGOR_SPARKLE_RIS_COUNT] ALIGNED(4)              = {0x06, 0x0C, 0x00, 0x00};
/* D_801F0554 */
PORT(const) Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_VigorRunStep};
/* D_801F0558 */
Callback g_BMagicVigorSlotModeHandlers[BMAGIC_VIGOR_SLOT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_VigorSparkleUpdate};
/* D_801F055C */
BMagicEffect                       g_BMagicVigorSparkles[BMAGIC_VIGOR_SPARKLE_COUNT] ALIGNED(4) = {{0}};
/* D_801F20DC */
BMagicEffect* g_BMagicVigorSparkle ALIGNED(4)                                                   = NULL;
