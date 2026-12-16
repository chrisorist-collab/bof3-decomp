#ifndef OVERLAY_BMAGIC_MAGIC073_03_H
#define OVERLAY_BMAGIC_MAGIC073_03_H

/* The bmagic/magic073/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_VITALIZE_SPARKLE_COLOR_SET_COUNT  2
#define BMAGIC_VITALIZE_SPARKLE_COLOR_STOP_COUNT 4
#define BMAGIC_VITALIZE_SPARKLE_COUNT_COUNT      4
#define BMAGIC_VITALIZE_SPARKLE_DELAY_COUNT      4
#define BMAGIC_VITALIZE_SPARKLE_OFFSET_COUNT     40
#define BMAGIC_VITALIZE_SPARKLE_RIS_COUNT        4
#define BMAGIC_VITALIZE_SPARKLE_COUNT            160

typedef StepHandlers6 BMagicVitalizeStepHandlers;

ASSERT_PSX_SIZE(BMagicVitalizeStepHandlers, 0x18);

/* D_801EEC04 */
extern const BMagicVitalizeStepHandlers g_BMagicVitalizeRunStepHandlers;
extern BMagicEffect*                    g_BMagicVitalizeSparkle;

/* func_801F04A4 */
u8 BMagic_VitalizeCountBusy(void);

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BMagicEffect g_BMagicVitalizeSparkles[BMAGIC_VITALIZE_SPARKLE_COUNT];
#define BMAGIC_EFFECT_SLOTS    g_BMagicVitalizeSparkles
#define BMAGIC_EFFECT_COUNT    160

/* The sparkle record being updated, its launch offset row and the shortest rise per type. */
#define EFFECT_SPARKLE_TASK    g_BMagicVitalizeSparkle
#define EFFECT_SPARKLE_OFFSETS g_BMagicVitalizeSparkleOffsets
#define EFFECT_SPARKLE_RISE    g_BMagicVitalizeSparkleRises
extern Pos2 g_BMagicVitalizeSparkleOffsets[BMAGIC_VITALIZE_SPARKLE_OFFSET_COUNT];
extern u8   g_BMagicVitalizeSparkleRises[BMAGIC_VITALIZE_SPARKLE_RIS_COUNT];
/* The sparkle count of each type, and the launch delay step between its groups of four. */
#define EFFECT_SPARKLE_COUNTS g_BMagicVitalizeSparkleCounts
#define EFFECT_SPARKLE_DELAYS g_BMagicVitalizeSparkleDelays
extern u8 g_BMagicVitalizeSparkleCounts[BMAGIC_VITALIZE_SPARKLE_COUNT_COUNT];
extern u8 g_BMagicVitalizeSparkleDelays[BMAGIC_VITALIZE_SPARKLE_DELAY_COUNT];
/* The colour rows of each type. */
#define EFFECT_SPARKLE_COLORS g_BMagicVitalizeSparkleColors
extern u8 g_BMagicVitalizeSparkleColors[BMAGIC_VITALIZE_SPARKLE_COLOR_SET_COUNT]
                                       [BMAGIC_VITALIZE_SPARKLE_COLOR_STOP_COUNT][BMAGIC_RGB_CHANNELS];

void Effect_SparkleLaunch(void);

void BMagic_VitalizeSlotUpdate(void);
void Effect_EndRecovery(void);
void Effect_FadePaletteIn(void);
void Effect_FadePoisonedBattlerPalette(void);
void Effect_NextStepUnderTickLimit(void);
void Effect_ReplaceSlotPaletteFade(void);

/* func_801F0454 */
void BMagic_VitalizeEffectClear(void);

void BMagic_VitalizeRunStep(void);
void BMagic_VitalizeSparkleUpdate(void);

#define BMAGIC_VITALIZE_SLOT_MODE_COUNT 1
/* D_801F066C */
extern Callback g_BMagicVitalizeSlotModeHandlers[BMAGIC_VITALIZE_SLOT_MODE_COUNT];

#endif
