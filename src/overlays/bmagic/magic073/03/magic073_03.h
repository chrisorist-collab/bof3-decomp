#ifndef OVERLAY_BMAGIC_MAGIC073_03_H
#define OVERLAY_BMAGIC_MAGIC073_03_H

/* The bmagic/magic073/03 overlay. Only this image includes the file. */

#include "overlays/bmagic/bmagic.h"

typedef struct BMagicVitalizeStepHandlers {
    Callback steps[6];
} BMagicVitalizeStepHandlers;

ASSERT_PSX_SIZE(BMagicVitalizeStepHandlers, 0x18);

/* D_801EEC04 */
extern const BMagicVitalizeStepHandlers g_BMagicVitalizeRunStepHandlers;
extern BMagicEffect*                    D_801F21F0;

/* func_801F04A4 */
u8 BMagic_VitalizeCountBusy(void);

/* The effect slot table BMagic_AllocEffect scans, and its row count. */
extern BMagicEffect D_801F0670[];
#define BMAGIC_EFFECT_SLOTS    D_801F0670
#define BMAGIC_EFFECT_COUNT    160

/* The sparkle record being updated, its launch offset row and the shortest rise per type. */
#define EFFECT_SPARKLE_TASK    D_801F21F0
#define EFFECT_SPARKLE_OFFSETS D_801F05A4
#define EFFECT_SPARKLE_RISE    D_801F0664
extern Pos2 D_801F05A4[];
extern u8   D_801F0664[];
/* The sparkle count of each type, and the launch delay step between its groups of four. */
#define EFFECT_SPARKLE_COUNTS D_801F065C
#define EFFECT_SPARKLE_DELAYS D_801F0660
extern u8 D_801F065C[];
extern u8 D_801F0660[];
/* The colour rows of each type. */
#define EFFECT_SPARKLE_COLORS D_801F0644
extern u8 D_801F0644[][4][3];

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
