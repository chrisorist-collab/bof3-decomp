#include "area030_04.h"

/* 0x801E31E0 */
/* D_801E31E0 */
u8 g_FishingTechSteps[FISHING_TECH_STEP_COUNT] = {0};

/* 0x801E31E4 */
/* D_801E31E4 */
u8 g_FishingTechTimers[FISHING_TECH_TIMER_COUNT] = {0};

/* 0x801E31F0 */
/* D_801E31F0 */
u8 g_FishingTechPressed ALIGNED(4) = 0;

/* 0x801E31F4 */
/* D_801E31F4 */
u8 g_FishingTechPrevPressed ALIGNED(4) = 0;

/* 0x801E31F8 */
/* D_801E31F8 */
u8 g_FishingReelState ALIGNED(4) = 0;

/* 0x801E31FC */
/* D_801E31FC */
u8 g_FishingReelPrevState ALIGNED(4) = 0;

/* 0x801E3200 */
/* D_801E3200 */
u8 g_FishingSplashActive ALIGNED(4) = 0;

/* 0x801E3204 */
/* D_801E3204 */
u8 g_FishingFullNoticeShown ALIGNED(4) = 0;

/* 0x801E3208 */
/* D_801E3208 */
u8 g_FishingHookedFish ALIGNED(4) = 0;

/* 0x801E320C */
/* D_801E320C */
FishingRod* g_FishingRodRow = 0;

/* 0x801E3210 */
/* D_801E3210 */
FishingTarget* g_FishingLureRow = 0;
