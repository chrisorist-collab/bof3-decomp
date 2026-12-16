#ifndef OVERLAY_BMAGIC_MAGIC074_03_H
#define OVERLAY_BMAGIC_MAGIC074_03_H

/* The bmagic/magic074/03 overlay. Only this image includes the file. */

#define BMAGIC_EFFECT_MODE_COUNT 1

#include "overlays/bmagic/bmagic.h"

#define BMAGIC_VIGOR_SPARKLE_COLOR_SET_COUNT  2
#define BMAGIC_VIGOR_SPARKLE_COLOR_STOP_COUNT 4
#define BMAGIC_VIGOR_SPARKLE_COUNT_COUNT      4
#define BMAGIC_VIGOR_SPARKLE_DELAY_COUNT      4
#define BMAGIC_VIGOR_SPARKLE_OFFSET_COUNT     40
#define BMAGIC_VIGOR_SPARKLE_RIS_COUNT        4
#define BMAGIC_VIGOR_SPARKLE_COUNT            160

typedef StepHandlers6 BMagicVigorStepHandlers;

ASSERT_PSX_SIZE(BMagicVigorStepHandlers, 0x18);

/* D_801EEC04 */
extern const BMagicVigorStepHandlers g_BMagicVigorRunStepHandlers;
extern BMagicEffect*                 g_BMagicVigorSparkle;

/* func_801EF710 */
void BMagic_VigorSlotUpdate(void);
/* func_801F0440 */
void BMagic_VigorEffectClear(void);

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BMagicEffect g_BMagicVigorSparkles[BMAGIC_VIGOR_SPARKLE_COUNT];
#define BMAGIC_EFFECT_SLOTS    g_BMagicVigorSparkles
#define BMAGIC_EFFECT_COUNT    160

/* The sparkle record being updated, its launch offset row and the shortest rise per type. */
#define EFFECT_SPARKLE_TASK    g_BMagicVigorSparkle
#define EFFECT_SPARKLE_OFFSETS g_BMagicVigorSparkleOffsets
#define EFFECT_SPARKLE_RISE    g_BMagicVigorSparkleRises
extern Pos2 g_BMagicVigorSparkleOffsets[BMAGIC_VIGOR_SPARKLE_OFFSET_COUNT];
extern u8   g_BMagicVigorSparkleRises[BMAGIC_VIGOR_SPARKLE_RIS_COUNT];
/* The sparkle count of each type, and the launch delay step between its groups of four. */
#define EFFECT_SPARKLE_COUNTS g_BMagicVigorSparkleCounts
#define EFFECT_SPARKLE_DELAYS g_BMagicVigorSparkleDelays
extern u8 g_BMagicVigorSparkleCounts[BMAGIC_VIGOR_SPARKLE_COUNT_COUNT];
extern u8 g_BMagicVigorSparkleDelays[BMAGIC_VIGOR_SPARKLE_DELAY_COUNT];
/* The colour rows of each type. */
#define EFFECT_SPARKLE_COLORS g_BMagicVigorSparkleColors
extern u8 g_BMagicVigorSparkleColors[BMAGIC_VIGOR_SPARKLE_COLOR_SET_COUNT][BMAGIC_VIGOR_SPARKLE_COLOR_STOP_COUNT]
                                    [BMAGIC_RGB_CHANNELS];

void Effect_SparkleLaunch(void);

void Effect_EndRecovery(void);
void Effect_FadePaletteIn(void);
void Effect_FadePoisonedBattlerPalette(void);
void Effect_NextStepUnderTickLimit(void);
void Effect_ReplaceSlotPaletteFade(void);

void BMagic_VigorRunStep(void);
void BMagic_VigorSparkleUpdate(void);

#define BMAGIC_VIGOR_SLOT_MODE_COUNT 1
/* D_801F0558 */
extern Callback g_BMagicVigorSlotModeHandlers[BMAGIC_VIGOR_SLOT_MODE_COUNT];

#endif
