#ifndef OVERLAY_BMAGIC_MAGIC074_03_H
#define OVERLAY_BMAGIC_MAGIC074_03_H

/* The bmagic/magic074/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

typedef struct BMagicVigorStepHandlers {
    Callback steps[6];
} BMagicVigorStepHandlers;

ASSERT_PSX_SIZE(BMagicVigorStepHandlers, 0x18);

/* D_801EEC04 */
extern const BMagicVigorStepHandlers g_BMagicVigorRunStepHandlers;
extern BMagicEffect*                 D_801F20DC;

/* func_801EF710 */
void BMagic_VigorSlotUpdate(void);
/* func_801F0440 */
void BMagic_VigorEffectClear(void);

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BMagicEffect D_801F055C[];
#define BMAGIC_EFFECT_SLOTS    D_801F055C
#define BMAGIC_EFFECT_COUNT    160

/* The sparkle record being updated, its launch offset row and the shortest rise per type. */
#define EFFECT_SPARKLE_TASK    D_801F20DC
#define EFFECT_SPARKLE_OFFSETS D_801F0490
#define EFFECT_SPARKLE_RISE    D_801F0550
extern Pos2 D_801F0490[];
extern u8   D_801F0550[];
/* The sparkle count of each type, and the launch delay step between its groups of four. */
#define EFFECT_SPARKLE_COUNTS D_801F0548
#define EFFECT_SPARKLE_DELAYS D_801F054C
extern u8 D_801F054C[];
/* The colour rows of each type. */
#define EFFECT_SPARKLE_COLORS D_801F0530
extern u8 D_801F0530[][4][3];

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
