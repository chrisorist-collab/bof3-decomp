#ifndef SHARED_BMAGIC_SPARKLE_H
#define SHARED_BMAGIC_SPARKLE_H

/* The sparkle pool and tables of magic070, magic071, magic072, magic162 and magic168. */

#include "overlays/bmagic/bmagic.h"

/* The records in the sparkle pool g_BMagicSparkles. */
#define EFFECT_SPARKLE_COUNT    128
/* Set in the header flags of a sparkle record that is in use. */
#define EFFECT_SPARKLE_IN_USE   0x01
/* The live sparkles under which the task stops waiting and fades out. */
#define EFFECT_SPARKLE_FEW_LEFT 5
/* The sparkle record being updated and its launch offset row. */
#define EFFECT_SPARKLE_TASK     g_BMagicSparkle
#define EFFECT_SPARKLE_OFFSETS  g_BMagicSparkleOffsets
/* The shortest rise of each type. */
#define EFFECT_SPARKLE_RISE     g_BMagicSparkleRises
/* The colour rows of each type. */
#define EFFECT_SPARKLE_COLORS   g_BMagicSparkleColors

typedef StepHandlers6 BMagicSparkleModeHandlers;

ASSERT_PSX_SIZE(BMagicSparkleModeHandlers, 0x18);

typedef StepHandlers3 BMagicSparkleStepHandlers;

ASSERT_PSX_SIZE(BMagicSparkleStepHandlers, 0x0C);

/* Sizes of the shared healing-sparkle overlay tables. */
#define EFFECT_SPARKLE_RECORD_MODE_COUNT 1
#define EFFECT_SPARKLE_OFFSET_COUNT      40
#define EFFECT_SPARKLE_TYPE_COUNT        5
#define EFFECT_SPARKLE_COLOR_STOP_COUNT  4
#define EFFECT_SPARKLE_RGB_CHANNELS      3
#define EFFECT_SPARKLE_PARAM_COUNT       8

/* D_801EEC04 */
extern BMagicSparkleModeHandlers g_BMagicSparkleModeHandlers;
/* D_801EEC1C */
extern BMagicSparkleStepHandlers g_BMagicSparkleStepHandlers;
/* D_801F01B0 (magic070, magic071, magic072), D_801F01AC (magic162, magic168) */
extern Callback                  g_BMagicSparkleRecordModeHandlers[EFFECT_SPARKLE_RECORD_MODE_COUNT];
/* D_801F00BC (magic070, magic071, magic072), D_801F00B8 (magic162, magic168): the launch offset of each sparkle row from the screen point of the battler. */
extern Pos2                      g_BMagicSparkleOffsets[EFFECT_SPARKLE_OFFSET_COUNT];
/* D_801F015C (magic070, magic071, magic072), D_801F0158 (magic162, magic168): the four colour rows of each type. */
extern u8                        g_BMagicSparkleColors[EFFECT_SPARKLE_TYPE_COUNT][EFFECT_SPARKLE_COLOR_STOP_COUNT]
                                                      [EFFECT_SPARKLE_RGB_CHANNELS];
/* D_801F0198 (magic070, magic071, magic072), D_801F0194 (magic162, magic168): the number of sparkles each type spawns. */
extern u8                        g_BMagicSparkleCounts[EFFECT_SPARKLE_PARAM_COUNT];
/* D_801F01A0 (magic070, magic071, magic072), D_801F019C (magic162, magic168): the launch delay between each group of four sparkles, per type. */
extern u8                        g_BMagicSparkleDelays[EFFECT_SPARKLE_PARAM_COUNT];
/* D_801F01A8 (magic070, magic071, magic072), D_801F01A4 (magic162, magic168): the shortest rise of each type. */
extern u8                        g_BMagicSparkleRises[EFFECT_SPARKLE_PARAM_COUNT];
/* D_801F01B4 (magic070, magic071, magic072), D_801F01B0 (magic162, magic168) */
extern BMagicEffect              g_BMagicSparkles[EFFECT_SPARKLE_COUNT];
/* D_801F17B4 (magic070, magic071, magic072), D_801F17B0 (magic162, magic168) */
extern BMagicEffect*             g_BMagicSparkle;

/* func_801EF33C */
void Effect_SparkleUpdateMode(void);
/* func_801F0000 */
u8   Effect_SparkleAlloc(void);

#endif
