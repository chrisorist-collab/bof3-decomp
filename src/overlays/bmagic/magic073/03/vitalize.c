#include "magic073_03.h"
#include "platform/seams.h"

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

typedef StepHandlers3 BMagicVitalizeSparkleStepHandlers;

static const BMagicVitalizeSparkleStepHandlers s_BMagicVitalizeSparkleStepHandlers;

#include "overlays/bmagic/shared/Effect_LaunchSparkleBurst.inc.c"

/* func_801EF06C */
MATCH static void BMagic_VitalizeActorStart(void) {
    PartyMember* battler;
    u8           slot;
    u8           index;
    u8           count;
    u8           i;

    EFFECT_LAUNCH_SPARKLE_BURST();
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_PaletteFadeIn.inc.c"

/* func_801EF4E4 */
#include "overlays/bmagic/shared/Effect_NextStepUnderTickLimit.inc.c"

/* func_801EF52C */
/* func_801EF6B8 */
#include "overlays/bmagic/shared/Effect_PoisonFade.inc.c"

/* func_801EF6B8 */

static void Effect_SparkleDrawDisc(void);
static void Effect_SparkleDrawRays(u16 angle, u16 radius);
static void Effect_SparkleDrawWedges(u16 angle, u16 radius);

/* func_801EF724 */
MATCH void BMagic_VitalizeSlotUpdate(void) {
    SYS_DISPATCH_TASK(g_BMagicVitalizeSlotModeHandlers, mode, g_BMagicVitalizeSparkle);
}

/* func_801EF768 */
#include "overlays/bmagic/shared/Effect_SparkleStepBody.inc.c"

/* func_801EF768 */
MATCH void BMagic_VitalizeSparkleUpdate(void) {
    EFFECT_SPARKLE_STEP_BODY(BMagicVitalizeSparkleStepHandlers, s_BMagicVitalizeSparkleStepHandlers,
                             g_BMagicVitalizeSparkle, BMAGIC_EFFECT_IN_USE);
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SparkleLaunch.inc.c"

/* func_801EFA64 */
MATCH static void BMagic_VitalizeSparkleSway(void) {
    s32 wave;
    u16 phase;
    u8  tick;

    BMAGIC_SWAY_ADVANCE_WORK(g_BMagicVitalizeSparkle)
}

/* func_801EFB14 */
MATCH static void BMagic_VitalizeSparkleSwayEnd(void) {
    u16 phase;
    u8  timer;

    BMAGIC_SWAY_EFFECT_WORK(g_BMagicVitalizeSparkle, BMagic_VitalizeEffectClear)
}

/* Shared code, placed here for link order. */
#include "overlays/bmagic/shared/Effect_SparkleDraw.inc.c"

/* D_801EEC04 */
const BMagicVitalizeStepHandlers g_BMagicVitalizeRunStepHandlers = {
    {BMagic_VitalizeActorStart, Effect_ReplaceSlotPaletteFade, Effect_FadePaletteIn, Effect_NextStepUnderTickLimit,
     Effect_FadePoisonedBattlerPalette, Effect_EndRecovery}
};

/* D_801EEC1C */
static const BMagicVitalizeSparkleStepHandlers s_BMagicVitalizeSparkleStepHandlers = {
    {Effect_SparkleLaunch, BMagic_VitalizeSparkleSway, BMagic_VitalizeSparkleSwayEnd}
};

/* func_801F03E8 */
#include "overlays/bmagic/shared/BMagic_AllocEffect.inc.c"

/* func_801F0454 */
MATCH void BMagic_VitalizeEffectClear(void) {
    BMAGIC_CLEAR_ORBIT_HEADER(g_BMagicVitalizeSparkle);
}

/* func_801F04A4 */
MATCH u8 BMagic_VitalizeCountBusy(void) {
    s32 i;
    s32 count;

    count = 0;
    i     = 0;
    do {
        if (!(Battle_SlotIsBlocked((i + 3) & BYTE_MASK) & BYTE_MASK) &&
            SEAM_EXPR(g_BattleEnemyBattlers[(i & BYTE_MASK) + 3].header.mode == 6,
                      ((i & BYTE_MASK) < BATTLE_ENEMY_SLOT_COUNT) &&
                          g_BattleEnemyBattlers[i & BYTE_MASK].header.mode == 6)) {
            count++;
        }
        i++;
    } while ((u32)(i & BYTE_MASK) < 8);
    i = 0;
    do {
        if (!(Battle_SlotIsBlocked(i & BYTE_MASK) & BYTE_MASK) && g_Game.members[i & BYTE_MASK].header.mode == 6) {
            count++;
        }
        i++;
    } while ((u32)(i & BYTE_MASK) < 3);
    return count;
}

/* D_801F05A4 */
Pos2 g_BMagicVitalizeSparkleOffsets[BMAGIC_VITALIZE_SPARKLE_OFFSET_COUNT] ALIGNED(4) = {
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
/* D_801F0644 */
u8 g_BMagicVitalizeSparkleColors[BMAGIC_VITALIZE_SPARKLE_COLOR_SET_COUNT][BMAGIC_VITALIZE_SPARKLE_COLOR_STOP_COUNT]
                                [BMAGIC_RGB_CHANNELS] ALIGNED(4) = {
                                    {{0x08, 0x0E, 0x06}, {0x06, 0x0E, 0x08}, {0x03, 0x0E, 0x03}, {0x07, 0x0E, 0x07}},
                                    {{0x0E, 0x0E, 0x07}, {0x0A, 0x0E, 0x07}, {0x07, 0x0E, 0x07}, {0x0C, 0x0E, 0x07}}
};
/* D_801F065C */
u8 g_BMagicVitalizeSparkleCounts[BMAGIC_VITALIZE_SPARKLE_COUNT_COUNT] ALIGNED(4) = {0x14, 0x14, 0x00, 0x00};
/* D_801F0660 */
u8 g_BMagicVitalizeSparkleDelays[BMAGIC_VITALIZE_SPARKLE_DELAY_COUNT] ALIGNED(4) = {0x05, 0x04, 0x00, 0x00};
/* D_801F0664 */
u8 g_BMagicVitalizeSparkleRises[BMAGIC_VITALIZE_SPARKLE_RIS_COUNT] ALIGNED(4)    = {0x06, 0x0C, 0x00, 0x00};
/* D_801F0668 */
PORT(const)
Callback g_BMagicEffectModeHandlers[BMAGIC_EFFECT_MODE_COUNT] ALIGNED(4) = {(Callback)BMagic_VitalizeRunStep};
/* D_801F066C */
Callback g_BMagicVitalizeSlotModeHandlers[BMAGIC_VITALIZE_SLOT_MODE_COUNT] ALIGNED(4) = {
    (Callback)BMagic_VitalizeSparkleUpdate};
/* D_801F0670 */
BMagicEffect                          g_BMagicVitalizeSparkles[BMAGIC_VITALIZE_SPARKLE_COUNT] ALIGNED(4) = {{0}};
/* D_801F21F0 */
BMagicEffect* g_BMagicVitalizeSparkle ALIGNED(4)                                                         = NULL;
